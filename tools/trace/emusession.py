"""emusession: one long-lived melonDS GDB-stub session, served to short-lived clients.

The melonDS 1.1 stub accepts ONE client per launch, and a client that dies
without sending `D` wedges it (see README "GDB-stub quirks"). So the connection
lives in a daemon (`ask.py serve`) and every script talks to the daemon over a
local JSON-lines socket instead (`Client`). A client can crash or be killed
without touching the stub.

What the session adds over rsp.py:
- keepalive: a 4-byte read every few seconds while idle, plus TCP keepalive;
  a closed or silent stub raises StubDropped (the daemon reports
  `stub_dropped` to every later call instead of hanging).
- pause without 0x03: a "frame" breakpoint on a once-per-frame function. A pause
  is "run to the next frame-bp hit"; step(n) is "run n frame-bp hits".
- residency canaries: every breakpoint carries the 8 bytes its module image
  has at that address. A hit whose live bytes differ (another overlay is
  loaded at that address) is counted as a skip and continued, never reported.
- overlay suspension: a probe or trigger in an overlay the game has not
  loaded is taken out of the stub (`z0`) and put back (`Z0`) once the overlay
  appears in the game's loaded-overlay table (OVERLAY_TABLE below). Without
  it, every pass through whatever code sits at that address in another overlay
  stops the target for a canary skip, and posted button presses get lost.
- probes: log-and-continue breakpoints that dump registers and memory
  expressions, optionally catching the return value (a temporary breakpoint
  on lr, matched by sp).
- address expressions: `r0+0x1b`, `[0x020ad634]+4`, `u8[[obj+4]+0x113]`, ...
- framing: project(): an actor position through the live view matrix and the
  clipper's field of view, to say whether it is on the top screen.
- savestate files: any .ml file can be loaded (copied over a slot file that
  melonDS has enabled) and saved out, with a RAM check that the load happened.
"""
import json
import math
import os
import re
import select
import socket
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from rsp import RspClient, RspError  # noqa: E402

DEFAULT_RPC_PORT = 3390
MAX_READ = 0x80          # longer `m` reads time out on the melonDS stub

# EU addresses (this repo's ROM).
# The game's loaded-overlay table: 12 slots of {s32 id (-1 = free), u32 start, u32 size}.
# LoadOverlay (src/FileLoader.cpp) fills a slot before it calls FS_LoadOverlay;
# UnloadOverlay (src/FileLoader.cpp), UnloadOverlayIfLoaded and ClearLoadedOverlays free them.
OVERLAY_TABLE = 0x0209d3c4
OVERLAY_SLOTS = 12
# The live view matrix (Matrix4x3, Fix12): CopyToViewMat (src/engine/view/Graphics3D.cpp)
# copies dView_c::viewMat here every time a view renders. dCamera_c::Render
# (src/engine/view/d_camera.cpp) builds it with G3i::LookAt_ from positions shifted
# right by 3, so it maps (world >> 3) to camera space, camera looking down -z.
VIEW_MATRIX = 0x0209b3ec
# The dClipper singleton (include/dClipper.h). dCamera_c::Render hands it the same
# aspect / half field-of-view angle / near / far it gives G3i::PerspectiveW_
# (func_0200d954), so it describes the projection the frame was drawn with.
CLIPPER = 0x0209f43c
CLIPPER_ASPECT, CLIPPER_NEAR, CLIPPER_FAR, CLIPPER_FOV = 0x4c, 0x50, 0x54, 0x58
TOP_W, TOP_H = 256, 192
# melonDS savestate: 'MELN' header, then section 'NDSG' whose payload starts with
# the 4 MB main RAM (0x02000000) at file offset 0x24 (melonDS 1.1, checked
# against the arm9 image in savestate_ram_offset).
SAVESTATE_MAGIC = b'MELN'


class StubDropped(RuntimeError):
    pass


# --------------------------------------------------------------------- images
def repo_root():
    return os.path.dirname(os.path.dirname(HERE))


def main_checkout():
    """The main checkout (holds the gitignored ROM inputs) even from a worktree."""
    root = repo_root()
    try:
        common = subprocess.run(['git', '-C', root, 'rev-parse', '--git-common-dir'],
                                capture_output=True, text=True, timeout=10).stdout.strip()
        if common:
            if not os.path.isabs(common):
                common = os.path.join(root, common)
            return os.path.dirname(os.path.abspath(common))
    except Exception:
        pass
    return root


def find_input(rel):
    for base in (repo_root(), main_checkout()):
        p = os.path.join(base, rel)
        if os.path.exists(p):
            return p
    raise FileNotFoundError(rel + ' (not in this checkout or the main checkout)')


class Images:
    """Module images from extracted/dsd, for residency canaries."""

    def __init__(self, extracted=None):
        self.dir = extracted or find_input(os.path.join('extracted', 'dsd'))
        self.mods = {}   # name -> (base, path)
        ay = open(os.path.join(self.dir, 'arm9', 'arm9.yaml')).read()
        self.mods['arm9'] = (int(re.search(r'^base_address:\s*(\d+)', ay, re.M).group(1)),
                             os.path.join(self.dir, 'arm9', 'arm9.bin'))
        iy = os.path.join(self.dir, 'arm9', 'itcm.yaml')
        if os.path.exists(iy):          # ITCM code (0x01ff8000), copied there at boot
            self.mods['itcm'] = (int(re.search(r'^base_address:\s*(\d+)', open(iy).read(), re.M).group(1)),
                                 os.path.join(self.dir, 'arm9', 'itcm.bin'))
        oy = open(os.path.join(self.dir, 'arm9_overlays', 'overlays.yaml')).read()
        for m in re.finditer(r'-\s*id:\s*(\d+)\s*\n\s*base_address:\s*(\d+)', oy):
            n = int(m.group(1))
            self.mods['ov%03d' % n] = (int(m.group(2)),
                                       os.path.join(self.dir, 'arm9_overlays', 'ov%03d.bin' % n))
        self._data = {}

    def data(self, mod):
        if mod not in self._data:
            self._data[mod] = open(self.mods[mod][1], 'rb').read()
        return self._data[mod]

    def bytes_at(self, mod, addr, n=8):
        base = self.mods[mod][0]
        d = self.data(mod)
        off = addr - base
        if off < 0 or off + n > len(d):
            raise ValueError('%08x is outside %s' % (addr, mod))
        return d[off:off + n]

    def marker_addr(self):
        """Address of MARKER_TEXT in the arm9 image (4-aligned), or None."""
        d = self.data('arm9')
        k = d.find(MARKER_TEXT)
        while k >= 0 and k % 4:
            k = d.find(MARKER_TEXT, k + 1)
        return None if k < 0 else self.mods['arm9'][0] + k

    def default_module(self, addr):
        """'arm9' or 'itcm' when addr lies in that image, else None (overlays are ambiguous)."""
        for mod in ('arm9', 'itcm'):
            if mod in self.mods:
                base = self.mods[mod][0]
                if base <= addr < base + len(self.data(mod)):
                    return mod
        return None


# ------------------------------------------------------------------ savestates
def savestate_ram(path, images=None):
    """(read(addr, n) -> bytes) over the main RAM inside a melonDS savestate file.

    melonDS 1.1 keeps main RAM uncompressed at the start of the 'NDSG' section
    (file offset 0x24). The offset is confirmed by finding arm9 .text bytes where
    they belong; if they are not there, the file is searched for them."""
    data = open(path, 'rb').read()
    if data[:4] != SAVESTATE_MAGIC:
        raise ValueError('%s is not a melonDS savestate' % path)
    off = 0x24
    if images is not None:
        base = images.mods['arm9'][0]
        probe = images.data('arm9')[0x8000:0x8040]
        want = base + 0x8000 - 0x02000000
        if data[off + want:off + want + 64] != probe:
            k = data.find(probe)
            if k < 0:
                raise ValueError('main RAM not found in %s' % path)
            off = k - want

    def read(addr, n):
        a = off + addr - 0x02000000
        return data[a:a + n]
    return read


# Windows of RAM that tell two savestates apart: the loaded-overlay table, the
# current save file block (data_0209caa0), the scene/level globals around the
# player pointer (0x0209f394), a spread of arm9 .bss, and a spread of the heap
# (actors, so two states of one level differ too). Windows that change every
# frame match neither side after a load and drop out of the verdict.
VERIFY_WINDOWS = ([(OVERLAY_TABLE, 0x48), (OVERLAY_TABLE + 0x48, 0x48), (0x0209caa0, 0x80), (0x0209f2c0, 0x80)]
                  + [(0x02090000 + k * 0x1000, 0x20) for k in range(0x12)]
                  + [(0x02100000 + k * 0x8000, 0x20) for k in range(0x58)])

# The load marker: a RAM word that nothing writes and nothing reads while the game
# runs, so a sentinel poked there survives until a savestate load overwrites it.
# It is the start of the arm9 .rodata format string "ASSERTION FAILED  FILE=[%s]
# LINE=[%d] ...", printed only when an assertion fails. It is found by content in
# the arm9 image (Images.marker_addr), so another build of the ROM still works.
MARKER_TEXT = b'ASSERTION FAILED'
MARKER_XOR = 0xA5A55A5A


# ---------------------------------------------------------------- expressions
_TOK = re.compile(r'\s*(0x[0-9a-fA-F]+|\d+|u8\[|u16\[|u32\[|s8\[|s16\[|s32\[|[A-Za-z_]\w*|==|!=|[\[\]()+\-&|*])')


def parse_int(v):
    if isinstance(v, int):
        return v
    return int(str(v), 0)


def evaluate(expr, env, read):
    """Evaluate an address/value expression.

    env: name -> int (r0..r15, sp, lr, pc, obj, node, ...). read(addr, size) -> int.
    Grammar: cmp := or (('=='|'!=') or)?  (yields 1/0)
             or := and ('|' and)*; and := add ('&' add)*; add := mul (('+'|'-') mul)*;
             mul := atom ('*' atom)*; atom := number | name | [e] (u32) | u8[e] |
             u16[e] | s8[e] | s16[e] | s32[e] | (e)
    """
    if isinstance(expr, int):
        return expr
    toks = []
    s = str(expr)
    pos = 0
    while pos < len(s):
        m = _TOK.match(s, pos)
        if not m:
            raise ValueError('bad expression %r at %d' % (s, pos))
        toks.append(m.group(1))
        pos = m.end()
        while pos < len(s) and s[pos].isspace():
            pos += 1
    i = [0]

    def peek():
        return toks[i[0]] if i[0] < len(toks) else None

    def take(t=None):
        tok = peek()
        if t is not None and tok != t:
            raise ValueError('expected %r in %r' % (t, s))
        i[0] += 1
        return tok

    def atom():
        t = take()
        if t is None:
            raise ValueError('truncated expression %r' % s)
        if t == '(':
            v = e_or()
            take(')')
            return v
        if t == '-':
            return -atom()
        if t in ('[', 'u32[', 'u8[', 'u16[', 's8[', 's16[', 's32['):
            a = e_or()
            take(']')
            size = {'[': 4, 'u32[': 4, 's32[': 4, 'u8[': 1, 's8[': 1, 'u16[': 2, 's16[': 2}[t]
            v = read(a & 0xffffffff, size)
            if t.startswith('s') and v & (1 << (8 * size - 1)):
                v -= 1 << (8 * size)
            return v
        if t[0].isdigit():
            return int(t, 0)
        if t in env:
            return env[t]
        raise ValueError('unknown name %r in %r' % (t, s))

    def mul():
        v = atom()
        while peek() == '*':
            take()
            v = v * atom()
        return v

    def add():
        v = mul()
        while peek() in ('+', '-'):
            op = take()
            w = mul()
            v = v + w if op == '+' else v - w
        return v

    def e_and():
        v = add()
        while peek() == '&':
            take()
            v &= add()
        return v

    def e_or():
        v = e_and()
        while peek() == '|':
            take()
            v |= e_and()
        return v

    v = e_or()
    if peek() in ('==', '!='):
        op = take()
        w = e_or()
        v = int((v == w) if op == '==' else (v != w))
    if peek() is not None:
        raise ValueError('trailing tokens in %r' % s)
    return v


# --------------------------------------------------------------------- session
class Bp:
    def __init__(self, addr, role, name='', module=None, dump=(), ret=False, max_hits=0, when=None,
                 obj=None, thumb=False, this=False):
        self.addr = addr & ~1
        self.thumb = bool(thumb or (addr & 1))
        self.role = role            # frame | trigger | probe
        self.name = name or '%08x' % self.addr
        self.module = module
        self.canary = None
        self.dump = list(dump)      # [[label, expr, size], ...]
        self.ret = ret
        self.max_hits = max_hits
        self.when = when            # expression; trigger/probe only fires when nonzero
        self.obj = obj              # expression for `obj` at the hit
        self.this = bool(this)      # resolve r0 as `this` (vptr -> class, actor id) at each hit
        self.armed = False          # set in the stub right now
        self.want = False           # asked to be armed (armed unless suspended)
        self.suspended = False      # wanted, but held out: its overlay is not loaded
        self.hits = 0
        self.skips = 0

    def overlay_id(self):
        """The overlay number this breakpoint lives in, or None (arm9, itcm, unknown)."""
        m = self.module
        if m and m.startswith('ov') and m[2:].isdigit():
            return int(m[2:])
        return None

    def desc(self):
        return {'addr': '%08x' % self.addr, 'role': self.role, 'name': self.name, 'module': self.module,
                'armed': self.armed, 'suspended': self.suspended, 'hits': self.hits, 'canary_skips': self.skips}


class Session:
    def __init__(self, images, port=3333, log_path=None):
        self.images = images
        self.port = port
        self.cli = None
        self.running = False
        self.pending = None
        self.bps = {}              # addr -> Bp
        self.frame = None          # the frame Bp
        self.frames = 0            # frame-bp hits seen
        self.rets = {}             # lr addr -> {'kind': 2|4, 'waits': [call records]}
        self.held = None           # a trigger hit that arrived while no client was waiting
        self.events = []
        self.nevents = 0
        self.dead = None
        self.last_io = time.time()
        self.log = open(log_path, 'a', encoding='utf-8') if log_path else None
        self.loaded = None         # overlay ids in the game's table at the last read (None: unknown)
        self.ovl_read_at = 0.0     # time of that read
        self.ovl_poll = 0.25       # seconds between table reads while running (0: every chance)
        self.ovl_suspend = True    # suspend probes/triggers whose overlay is not loaded
        self._in_refresh = False

    # ------------------------------------------------------------ transport
    def connect(self, timeout=60.0):
        t0 = time.time()
        last = None
        while time.time() - t0 < timeout:
            try:
                self.cli = RspClient(port=self.port, timeout=5.0).connect(retries=4)
                self.cli.sock.setsockopt(socket.SOL_SOCKET, socket.SO_KEEPALIVE, 1)
                self.cli.read_mem(0x02000000, 4)
                break
            except (OSError, RspError) as e:
                last = e
                try:
                    if self.cli:
                        self.cli.close()
                except Exception:
                    pass
                self.cli = None
                time.sleep(1.0)
        if not self.cli:
            raise StubDropped('could not attach to the stub on port %d: %r' % (self.port, last))
        self.dead = None
        stop = self.cli.stop_reason()      # melonDS halts the target on attach
        self.running = False
        self.event({'ev': 'attach', 'stop': stop})
        try:
            self.refresh_overlays()
        except (RuntimeError, ValueError):
            self.loaded = None
        return stop

    def _drop(self, e):
        self.dead = repr(e)
        self.running = False
        try:
            self.cli.close()
        except Exception:
            pass
        self.event({'ev': 'stub_dropped', 'err': self.dead})
        raise StubDropped(self.dead)

    def _any_armed(self):
        return bool(self.rets) or any(b.armed for b in self.bps.values())

    def _quiesce(self, timeout=0.5):
        """melonDS 1.1 closes the connection when a request crosses an async stop
        packet (it wants '+' for its stop and reads our '$' instead). So while the
        target runs with breakpoints armed, wait for the next stop and send while
        halted. Returns 'resume' (cont afterwards), 'held' (a trigger: stay
        halted for its waiter) or None (no stop came; send anyway)."""
        pkt = self.poll_stop(timeout)
        if pkt is None:
            return None
        act, info = self._handle_stop(pkt)
        if act == 'hit' and info.get('role') == 'trigger':
            self.held = info
            return 'held'
        return 'resume'

    def _pkt(self, payload):
        if self.dead:
            raise StubDropped(self.dead)
        resume = self.running and self._any_armed() and self._quiesce() == 'resume'
        try:
            r = self.cli.send_packet(payload)
            while r and r[0] in 'ST' and not payload.startswith('?'):
                self.pending = r           # an async stop crossed our request
                r = self.cli._read_reply()
            self.last_io = time.time()
        except (OSError, RspError) as e:
            self._drop(e)
        if resume:
            self.cont()
        return r

    def poll_stop(self, timeout):
        """A stop packet if one arrives within timeout, else None."""
        if self.pending:
            p, self.pending = self.pending, None
            return p
        if not self.running:
            return None
        if not self.cli._buf:
            try:
                r, _, _ = select.select([self.cli.sock], [], [], max(0.0, timeout))
            except (OSError, ValueError) as e:
                self._drop(e)
            if not r:
                return None
        try:
            self.cli.sock.settimeout(5.0)
            p = self.cli._read_reply()
            self.last_io = time.time()
            return p
        except (OSError, RspError) as e:
            self._drop(e)

    # ------------------------------------------------------------ primitives
    def read(self, addr, n):
        out = b''
        while n > 0:
            k = min(n, MAX_READ)
            r = self._pkt('m%x,%x' % (addr, k))
            if not r or r.startswith('E'):
                raise RuntimeError('read %08x,%x -> %r' % (addr, k, r))
            out += bytes.fromhex(r)
            addr += k
            n -= k
        return out

    def read_int(self, addr, size=4):
        return int.from_bytes(self.read(addr, size), 'little')

    def write(self, addr, data):
        r = self._pkt('M%x,%x:%s' % (addr, len(data), data.hex()))
        if r != 'OK':
            raise RuntimeError('write %08x -> %r' % (addr, r))

    def regs(self):
        if self.running:
            raise RuntimeError('target is running')
        raw = self._pkt('g')
        w = [int.from_bytes(bytes.fromhex(raw[i:i + 8]), 'little') for i in range(0, len(raw) - len(raw) % 8, 8)]
        d = {'r%d' % i: w[i] for i in range(16)}
        d.update(sp=w[13], lr=w[14], pc=w[15], cpsr=w[16] if len(w) > 16 else 0)
        return d

    def cont(self):
        if self.running:
            return
        if self.dead:
            raise StubDropped(self.dead)
        try:
            self.cli.send_packet('c', expect_reply=False)
        except (OSError, RspError) as e:
            self._drop(e)
        self.running = True

    def ping(self):
        t = time.time()
        self.read(0x02000000, 4)
        return round((time.time() - t) * 1000, 1)

    def event(self, rec):
        rec.setdefault('t', round(time.time(), 3))
        rec.setdefault('frames', self.frames)
        self.nevents += 1
        rec['n'] = self.nevents
        self.events.append(rec)
        if len(self.events) > 5000:
            del self.events[:1000]
        if self.log:
            self.log.write(json.dumps(rec) + '\n')
            self.log.flush()

    # ------------------------------------------------------------ breakpoints
    def add_bp(self, bp, arm=True):
        if bp.module is None:
            bp.module = self.images.default_module(bp.addr)
        if bp.module:
            bp.canary = self.images.bytes_at(bp.module, bp.addr, 4 if bp.thumb else 8)
        old = self.bps.get(bp.addr)
        self.bps[bp.addr] = bp
        bp.armed = bool(old and old.armed)    # the stub holds one breakpoint per address
        bp.want = bool(arm)
        if bp.want and self._suspendable(bp):
            self.maybe_refresh(force=True)      # the table may have changed since the last read
        self._apply(bp)
        if bp.role == 'frame':
            self.frame = bp
        return bp

    def _z(self, bp, on):
        kind = 2 if bp.thumb else 4
        r = self._pkt(('Z0,%x,%d' if on else 'z0,%x,%d') % (bp.addr, kind))
        if r != 'OK':
            raise RuntimeError('%s breakpoint %08x -> %r' % ('set' if on else 'clear', bp.addr, r))
        bp.armed = on

    def arm(self, addr, on=True):
        bp = self.bps[addr & ~1]
        bp.want = bool(on)
        self._apply(bp)

    # ------------------------------------------------------------ overlay residency
    def _suspendable(self, bp):
        return self.ovl_suspend and bp.role in ('probe', 'trigger') and bp.overlay_id() is not None

    def _apply(self, bp):
        """Arm or disarm bp in the stub: armed iff wanted and (not suspendable, or its
        overlay is in the loaded-overlay table, or the table has not been read)."""
        on = bp.want
        if on and self._suspendable(bp) and self.loaded is not None and bp.overlay_id() not in self.loaded:
            on = False
        was = bp.suspended
        bp.suspended = bp.want and not on
        if bp.armed != on:
            self._z(bp, on)
        if bp.suspended != was:
            self.event({'ev': 'suspend' if bp.suspended else 'resume', 'name': bp.name, 'module': bp.module,
                        'addr': '%08x' % bp.addr})

    def read_overlay_table(self):
        """The game's loaded-overlay table as [(id, start, size)] for used slots."""
        raw = self.read(OVERLAY_TABLE, OVERLAY_SLOTS * 12)
        out = []
        for i in range(OVERLAY_SLOTS):
            oid, start, size = (int.from_bytes(raw[12 * i + 4 * k:12 * i + 4 * k + 4], 'little', signed=(k == 0))
                                for k in range(3))
            if oid >= 0 and size > 0:       # free slots are -1/0/0; all-zero before ClearLoadedOverlays runs
                out.append((oid, start, size))
        return out

    def refresh_overlays(self):
        """Re-read the loaded-overlay table and suspend / re-arm probes and triggers."""
        ids = set(o[0] for o in self.read_overlay_table())
        if ids != self.loaded:
            self.event({'ev': 'overlays', 'loaded': sorted(ids)})
        self.loaded = ids
        self.ovl_read_at = time.time()
        for bp in list(self.bps.values()):
            if bp.role in ('probe', 'trigger'):
                self._apply(bp)
        return ids

    def _watching(self):
        return any(bp.want and self._suspendable(bp) for bp in self.bps.values())

    def maybe_refresh(self, force=False):
        """Refresh the overlay table if it is due and safe: the target is halted, or
        nothing is armed (so no stop packet can cross the read)."""
        if self._in_refresh or not self._watching():
            return
        if not force and time.time() - self.ovl_read_at < self.ovl_poll:
            return
        if self.running and self._any_armed():
            return
        self._in_refresh = True
        try:
            self.refresh_overlays()
        finally:
            self._in_refresh = False

    def remove_bp(self, addr):
        bp = self.bps.get(addr & ~1)
        if bp and bp.armed:
            # clear it while it is still listed: _pkt quiesces only if something is armed,
            # and the stop this breakpoint is about to send would cross the z0 request
            self._z(bp, False)
        self.bps.pop(addr & ~1, None)
        if bp is self.frame:
            self.frame = None

    # ------------------------------------------------------------ framing
    def project(self, x, y, z, margin=0):
        """Where a world position (Fix12 ints, as actors store it at +0x5c) lands on the
        top screen, from the live view matrix and the clipper's projection.

        Camera space is (pos >> 3) * VIEW_MATRIX (Nitro row-vector convention:
        x' = x*m00 + y*m10 + z*m20 + m30); the camera looks down -z. The frustum is
        dClipper's: half-height = depth * tan(fov), half-width = aspect * half-height
        (dClipper::Func_0201559C builds its planes the same way). The viewport is
        assumed to be the whole 256x192 top screen (the game writes 0xbfff0000).
        Accuracy: this is the frame the game last rendered; the halted window shows
        about one frame earlier still. It projects a point, so an actor partly
        on screen can report off, and the reverse; use margin for slack."""
        raw = self.read(VIEW_MATRIX, 48)
        m = [int.from_bytes(raw[4 * i:4 * i + 4], 'little', signed=True) / 4096.0 for i in range(12)]
        c = self.read(CLIPPER + CLIPPER_ASPECT, CLIPPER_FOV + 2 - CLIPPER_ASPECT)
        aspect = int.from_bytes(c[0:4], 'little', signed=True) / 4096.0
        near = int.from_bytes(c[4:8], 'little', signed=True) / 4096.0
        far = int.from_bytes(c[8:12], 'little', signed=True) / 4096.0
        fov = int.from_bytes(c[12:14], 'little')
        p = [v / 4096.0 / 8.0 for v in (x, y, z)]
        cam = [p[0] * m[j] + p[1] * m[3 + j] + p[2] * m[6 + j] + m[9 + j] for j in range(3)]
        depth = -cam[2]
        tan_half = math.tan(fov * 2.0 * math.pi / 65536.0)
        out = {'cam': [round(v * 8.0, 2) for v in cam], 'depth': round(depth * 8.0, 2),
               'fov_half_deg': round(fov * 360.0 / 65536.0, 2), 'aspect': round(aspect, 4),
               'near': near * 8.0, 'far': far * 8.0, 'sx': None, 'sy': None,
               'in_front': depth > near, 'on_screen': False,
               'method': 'view matrix 0x%08x + clipper 0x%08x projection' % (VIEW_MATRIX, CLIPPER)}
        if depth <= near or tan_half <= 0 or aspect <= 0:
            out['why'] = 'behind the camera' if depth <= near else 'no projection set'
            return out
        sx = TOP_W / 2.0 * (1.0 + cam[0] / (depth * tan_half * aspect))
        sy = TOP_H / 2.0 * (1.0 - cam[1] / (depth * tan_half))
        out.update(sx=round(sx, 1), sy=round(sy, 1))
        inside = (margin <= sx < TOP_W - margin) and (margin <= sy < TOP_H - margin)
        out['on_screen'] = bool(inside and depth < far)
        if not out['on_screen']:
            out['why'] = 'beyond the far plane' if depth >= far else 'outside the screen'
        return out

    def resident(self, module, addr=None, n=16):
        """Does live RAM at addr (default: the module's first word) match the image?"""
        base = self.images.mods[module][0]
        a = addr if addr is not None else base
        return self.read(a, n) == self.images.bytes_at(module, a, n)

    # ------------------------------------------------------------ hits
    def env(self, regs, extra=None):
        e = dict(regs)
        if extra:
            e.update(extra)
        return e

    def ev(self, expr, env):
        return evaluate(expr, env, lambda a, n: self.read_int(a, n))

    def this_info(self, obj):
        """r0 (or any address) as an object: its vptr resolved to a _ZTV symbol in arm9
        or a loaded overlay, the RTTI base chain, and for a dActor_c its actor id."""
        import symtab
        if self.loaded is None:
            try:
                self.refresh_overlays()
            except (RuntimeError, ValueError):
                pass
        mods = ['arm9'] + ['ov%03d' % i for i in sorted(self.loaded or ())]
        cache = self.__dict__.setdefault('_vptr_cache', {})
        try:
            return symtab.resolve_object(self.read, obj & 0xffffffff, mods, symtab.table(), cache)
        except Exception as e:
            return {'obj': '%08x' % (obj & 0xffffffff), 'error': str(e)}

    def _dump(self, bp, env):
        out = {}
        for label, expr, size in bp.dump:
            try:
                a = self.ev(expr, env)
                out[label] = self.read(a & 0xffffffff, int(size)).hex()
            except Exception as e:
                out[label] = 'ERR %s' % e
        return out

    def _handle_stop(self, pkt):
        """Decode a stop. Returns ('go', None) to continue or ('hit', info) to report."""
        self.running = False
        regs = self.regs()
        pc = regs['pc']
        info = {'pc': '%08x' % pc, 'regs': {k: '%08x' % v for k, v in regs.items()}, 'stop': pkt}
        go = False
        if pc in self.rets:
            slot = self.rets[pc]
            waits = slot['waits']
            for k in range(len(waits) - 1, -1, -1):
                if waits[k]['sp'] == regs['sp']:
                    rec = waits.pop(k)
                    out = {'ev': 'ret', 'name': rec['name'], 'call': rec['call'], 'r0': '%08x' % regs['r0'],
                           'ret_at': '%08x' % pc}
                    src = self.bps.get(rec['addr'])
                    if src is not None and src.dump:
                        env = self.env(regs, {'obj': rec['obj']} if rec['obj'] is not None else None)
                        out.update(('ret_' + k2, v) for k2, v in self._dump(src, env).items())
                    self.event(out)
                    break
            if not waits:
                del self.rets[pc]
                if pc not in self.bps:
                    self._pkt('z0,%x,%d' % (pc, slot['kind']))
            go = True
        bp = self.bps.get(pc)
        if bp is None:
            if go:
                return 'go', None
            self.event({'ev': 'unknown_stop', 'pc': '%08x' % pc, 'stop': pkt})
            info['role'] = None
            return 'hit', info
        if bp.canary is not None and self.read(pc, len(bp.canary)) != bp.canary:
            bp.skips += 1
            if self._suspendable(bp) and time.time() - self.ovl_read_at > 0.05:
                self.maybe_refresh(force=True)     # another overlay sits here: is ours gone?
            return 'go', None
        self.maybe_refresh()
        env = self.env(regs)
        if bp.obj:
            try:
                env['obj'] = self.ev(bp.obj, env) & 0xffffffff
                info['obj'] = '%08x' % env['obj']
            except Exception as e:
                info['obj_error'] = str(e)
        if bp.when:
            try:
                if not self.ev(bp.when, env):
                    return 'go', None
            except Exception as e:
                self.event({'ev': 'when_error', 'name': bp.name, 'err': str(e)})
                return 'go', None
        bp.hits += 1
        info.update(role=bp.role, name=bp.name, hits=bp.hits)
        if bp.role == 'frame':
            self.frames += 1
            info['frames'] = self.frames
            return 'hit', info
        if bp.role == 'probe':
            rec = {'ev': 'probe', 'name': bp.name, 'pc': '%08x' % pc, 'lr': '%08x' % regs['lr'],
                   'r0': '%08x' % regs['r0'], 'r1': '%08x' % regs['r1'], 'r2': '%08x' % regs['r2'],
                   'r3': '%08x' % regs['r3'], 'sp': '%08x' % regs['sp']}
            if 'obj' in info:
                rec['obj'] = info['obj']
            if bp.this:
                rec['this'] = self.this_info(regs['r0'])
            rec.update(self._dump(bp, env))
            self.event(rec)
            if bp.ret:
                lr = regs['lr'] & ~1
                if lr not in self.rets:
                    self.rets[lr] = {'kind': 2 if regs['lr'] & 1 else 4, 'waits': []}
                    if lr not in self.bps:
                        self._pkt('Z0,%x,%d' % (lr, self.rets[lr]['kind']))
                self.rets[lr]['waits'].append({'sp': regs['sp'], 'name': bp.name, 'call': rec['n'],
                                               'addr': bp.addr, 'obj': env.get('obj')})
            if bp.max_hits and bp.hits >= bp.max_hits:
                bp.want = False
                self._apply(bp)
            return 'go', None
        # trigger
        info['dump'] = self._dump(bp, env)
        if bp.this:
            info['this'] = self.this_info(regs['r0'])
        self.event({'ev': 'trigger', 'name': bp.name, 'pc': info['pc'], 'obj': info.get('obj'),
                    'lr': '%08x' % regs['lr'], 'dump': info['dump'], 'this': info.get('this')})
        if bp.max_hits and bp.hits >= bp.max_hits:
            bp.want = False
            self._apply(bp)
        return 'hit', info

    def run(self, until, timeout):
        """Continue; service hits until until(info) is true (target left halted,
        info returned) or timeout (target left running, None returned)."""
        if self.held is not None:
            info, self.held = self.held, None
            if until(info):
                return info
        t_end = time.time() + timeout
        self.cont()
        while True:
            rem = t_end - time.time()
            if rem <= 0:
                return None
            pkt = self.poll_stop(min(rem, 0.1 if self._watching() else 0.5))
            if pkt is None:
                self.maybe_refresh()      # only acts when nothing is armed (all suspended)
                continue
            act, info = self._handle_stop(pkt)
            if act == 'hit' and until(info):
                return info
            if act == 'hit' and info.get('role') not in ('frame', None):
                pass   # an armed trigger nobody is waiting for: logged by _handle_stop
            self.cont()

    def idle_service(self):
        """Called by the daemon between requests: handle async stops."""
        if not self.running or self.dead:
            return
        pkt = self.poll_stop(0.0)
        if pkt is None:
            self.maybe_refresh()
            return
        act, info = self._handle_stop(pkt)
        if act == 'hit' and info.get('role') == 'frame':
            self.cont()            # frame bp left armed while idle: ignore it
        elif act == 'hit':
            self.held = info       # a trigger: keep the game paused for the next waiter
        else:
            self.cont()

    # ------------------------------------------------------------ high level
    def step(self, n=1, timeout=60.0):
        if self.frame is None:
            raise RuntimeError('no frame breakpoint configured (op set_frame)')
        if not self.frame.armed:
            self._z(self.frame, True)
        left = [int(n)]

        def until(info):
            if info.get('role') == 'frame':
                left[0] -= 1
                return left[0] <= 0
            return False
        held, self.held = self.held, None
        if held is not None:
            self.event({'ev': 'held_dropped', 'name': held.get('name')})
        info = self.run(until, timeout)
        if info is None:
            raise TimeoutError('frame breakpoint not hit %d times in %.0fs (module not resident?)' % (n, timeout))
        return info

    def go(self):
        if self.frame is not None and self.frame.armed:
            self._z(self.frame, False)
        self.cont()

    def wait_trigger(self, names=None, timeout=60.0):
        names = set(names or [])

        def until(info):
            return info.get('role') == 'trigger' and (not names or info.get('name') in names)
        if self.frame is not None and self.frame.armed:
            self._z(self.frame, False)
        return self.run(until, timeout)


# ------------------------------------------------------------------- daemon
class Daemon:
    """Owns the Session (and optionally the melonDS process); serves JSON-lines RPC."""

    def __init__(self, session, rpc_port=DEFAULT_RPC_PORT, proc=None, hwnd=None, pid=None, workdir=None):
        self.s = session
        self.workdir = workdir      # holds game.nds and its game.mlN slot files (None: unknown)
        self.rpc_port = rpc_port
        self.proc = proc
        self.pid = pid if pid is not None else (proc.pid if proc else None)
        self.hwnd = hwnd
        self.quit = False
        self.kill_emu = False
        self.clean = False
        self.emu_exited = None      # melonDS's exit code, if it exited while served

    # ---- ops: everything a client can ask for. Values are JSON-friendly.
    def op_status(self):
        s = self.s
        return {'running': s.running, 'dead': s.dead, 'frames': s.frames, 'held': s.held is not None,
                'pid': self.pid, 'emu_alive': self.emu_alive(), 'nevents': s.nevents,
                'bps': [b.desc() for b in s.bps.values()]}

    def op_ping(self):
        return self.s.ping()

    def op_read(self, addr, n=4):
        return self.s.read(parse_int(addr), parse_int(n)).hex()

    def op_write(self, addr, hex):
        a = parse_int(addr)
        before = self.s.read(a, len(bytes.fromhex(hex))).hex()
        self.s.write(a, bytes.fromhex(hex))
        after = self.s.read(a, len(bytes.fromhex(hex))).hex()
        self.s.event({'ev': 'write', 'addr': '%08x' % a, 'before': before, 'after': after})
        return {'before': before, 'after': after}

    def op_write_many(self, writes):
        """[[addr, hex], ...] written in order, no read-back and no event (per-frame
        input injection)."""
        for a, h in writes:
            self.s.write(parse_int(a), bytes.fromhex(h))
        return len(writes)

    def op_this(self, obj='r0', env=None):
        """Resolve an object pointer (an expression: default r0 at the current halt)
        to its class: vptr -> _ZTV symbol, RTTI chain, dActor_c actor id."""
        e = self._env(env)
        return self.s.this_info(self.s.ev(obj, e) & 0xffffffff)

    def op_eval(self, expr, env=None):
        regs = {} if self.s.running else self.s.regs()
        e = self.s.env(regs, {k: parse_int(v) for k, v in (env or {}).items()})
        return self.s.ev(expr, e)

    def op_regs(self):
        return {k: '%08x' % v for k, v in self.s.regs().items()}

    def op_set_frame(self, addr, module=None, name='frame'):
        if self.s.frame is not None:
            self.s.remove_bp(self.s.frame.addr)
        bp = self.s.add_bp(Bp(parse_int(addr), 'frame', name=name, module=module), arm=False)
        return bp.desc()

    def op_add_bp(self, addr, role='trigger', name='', module=None, dump=(), ret=False, max_hits=0,
                  when=None, obj=None, arm=True, this=False):
        """this: at each hit, resolve r0 as `this` (see op_this) into the event."""
        bp = Bp(parse_int(addr), role, name=name, module=module, dump=dump, ret=ret,
                max_hits=parse_int(max_hits), when=when, obj=obj, this=this)
        return self.s.add_bp(bp, arm=arm).desc()

    def op_arm(self, addr, on=True):
        self.s.arm(parse_int(addr), on)
        return True

    def op_remove_bp(self, addr):
        self.s.remove_bp(parse_int(addr))
        return True

    def op_clear_bps(self, role=None):
        for a, b in list(self.s.bps.items()):
            if role is None or b.role == role:
                self.s.remove_bp(a)
        return True

    def op_resident(self, module, addr=None):
        return self.s.resident(module, parse_int(addr) if addr is not None else None)

    def op_overlays(self):
        """The game's loaded-overlay table, and which probes/triggers are suspended."""
        tab = self.s.read_overlay_table()
        if not (self.s.running and self.s._any_armed()):
            self.s.refresh_overlays()
        return {'loaded': [{'id': o, 'module': 'ov%03d' % o, 'start': '%08x' % a, 'size': n} for o, a, n in tab],
                'suspended': [b.name for b in self.s.bps.values() if b.suspended],
                'suspend_enabled': self.s.ovl_suspend}

    def op_overlay_suspend(self, on=True, poll=None):
        """Turn overlay suspension on/off (off = every wanted breakpoint stays armed)."""
        self.s.ovl_suspend = bool(on)
        if poll is not None:
            self.s.ovl_poll = float(poll)
        for b in list(self.s.bps.values()):
            if b.role in ('probe', 'trigger'):
                self.s._apply(b)
        return {'suspend_enabled': self.s.ovl_suspend, 'poll': self.s.ovl_poll}

    def op_project(self, pos=None, xyz=None, env=None, margin=0, dy=0):
        """Screen position of a world point. pos: expression for the address of a
        Fix12 Vector3 (e.g. "[obj+4]+0x5c"); or xyz: [x, y, z] Fix12 ints. dy (Fix12)
        is added to y, e.g. to test a point above an actor's feet."""
        if xyz is None:
            e = self._env(env)
            a = self.s.ev(pos, e) & 0xffffffff
            raw = self.s.read(a, 12)
            xyz = [int.from_bytes(raw[4 * i:4 * i + 4], 'little', signed=True) for i in range(3)]
        xyz = [parse_int(v) for v in xyz]
        xyz[1] += parse_int(dy)
        out = self.s.project(xyz[0], xyz[1], xyz[2], margin=float(margin))
        out['world'] = xyz
        return out

    def op_step(self, n=1, timeout=60):
        return self.s.step(parse_int(n), float(timeout))

    def op_pause(self, timeout=60):
        return self.s.step(1, float(timeout))

    def op_go(self):
        self.s.go()
        return True

    def op_wait_trigger(self, names=None, timeout=60):
        return self.s.wait_trigger(names, float(timeout))

    def op_run_for(self, seconds):
        """Let the game run (probes keep logging) for a while; ends running."""
        self.s.go()
        t_end = time.time() + float(seconds)
        while time.time() < t_end:
            self.s.idle_service()
            if self.s.held is not None:
                self.s.held = None
                self.s.cont()
            time.sleep(0.005)
        return self.s.frames

    def op_events(self, since=0, max=500):
        ev = [e for e in self.s.events if e['n'] > int(since)]
        return ev[:int(max)]

    def _env(self, env):
        regs = {} if self.s.running else self.s.regs()
        return self.s.env(regs, {k: parse_int(v) for k, v in (env or {}).items()})

    def op_snapshot(self, fields, env=None):
        """fields: [{name, expr, size=1, signed=false}] -> {name: int | hex string | error}."""
        e = self._env(env)
        out = {}
        for f in fields:
            try:
                a = self.s.ev(f['expr'], e) & 0xffffffff
                size = parse_int(f.get('size', 1))
                b = self.s.read(a, size)
                if size <= 4:
                    v = int.from_bytes(b, 'little', signed=bool(f.get('signed')))
                    out[f['name']] = v
                else:
                    out[f['name']] = b.hex()
            except Exception as ex:
                out[f['name']] = 'ERR %s' % ex
        return out

    def op_locate(self, locate, env=None):
        """{'expr': e} or {'walk': {'heads': [e...], 'next': e(node), 'max': n}, 'where': [e(node)...]}
        -> first matching address (int) or None."""
        e = self._env(env)
        if 'expr' in locate:
            return self.s.ev(locate['expr'], e) & 0xffffffff
        w = locate['walk']
        seen = 0
        for h in w['heads']:
            node = self.s.ev(h, e) & 0xffffffff
            while 0x02000000 <= node < 0x02400000 and seen < parse_int(w.get('max', 256)):
                seen += 1
                e['node'] = node
                if all(self.s.ev(c, e) for c in locate.get('where', [])):
                    return node
                node = self.s.ev(w['next'], e) & 0xffffffff
        return None

    def op_poke(self, expr, op='set', mask=0xff, value=0, size=1, env=None):
        """Read-modify-write: op set|clear|flip (under mask), write (value under mask), same."""
        e = self._env(env)
        a = self.s.ev(expr, e) & 0xffffffff
        size = parse_int(size)
        mask = parse_int(mask)
        value = self.s.ev(value, e) if isinstance(value, str) else int(value)   # may read RAM
        old = int.from_bytes(self.s.read(a, size), 'little')
        full = (1 << (8 * size)) - 1
        new = {'set': old | mask, 'clear': old & ~mask, 'flip': old ^ mask, 'same': old,
               'write': (old & ~mask) | (value & mask)}[op] & full
        self.s.write(a, new.to_bytes(size, 'little'))
        back = int.from_bytes(self.s.read(a, size), 'little')
        self.s.event({'ev': 'poke', 'addr': '%08x' % a, 'op': op, 'mask': mask, 'old': old, 'new': back})
        return {'addr': '%08x' % a, 'old': old, 'new': back, 'size': size}

    def op_shot(self, path=None, which='top', settle_ms=250, stable_tries=6, require_framed=None, env=None,
                margin=8, dy=0):
        """Capture the DS screen(s). Waits settle_ms, then re-captures until two
        consecutive grabs agree (the halted frame has been repainted).

        require_framed (opt-in guard): an expression, or a list of them, for the
        address of a Fix12 world position, as for op_project (e.g. "[obj+4]+0x5c"
        with env {"obj": ...}). If any of them projects off the top screen (with
        `margin` px of slack; `dy` lifts the point), nothing is captured and
        NotFramed is raised, so a capture loop cannot waste shots on a subject
        that is not in view."""
        framing = None
        if require_framed:
            pts = require_framed if isinstance(require_framed, list) else [require_framed]
            framing = []
            for p in pts:
                r = self.op_project(pos=p, env=env, margin=margin, dy=dy)
                framing.append({'pos': p, 'sx': r.get('sx'), 'sy': r.get('sy'), 'depth': r.get('depth'),
                                'on_screen': r.get('on_screen'), 'why': r.get('why')})
            bad = [f for f in framing if not f['on_screen']]
            if bad:
                self.s.event({'ev': 'shot_refused', 'path': path, 'framing': framing})
                raise NotFramed('capture refused, target not framed: %s' % json.dumps(bad))
        prev, stable, retries = self._grab(which, settle_ms, stable_tries)
        if path:
            prev.save_png(path)
        out = {'w': prev.w, 'h': prev.h, 'path': path, 'stable': stable}
        if retries:
            out['capture_retries'] = retries
        if framing is not None:
            out['framing'] = framing
        return out

    def _grab(self, which, settle_ms, stable_tries):
        """(Frame, stable, capture retries): the window, re-captured until two grabs agree."""
        import emuwin
        log = self.s.event
        time.sleep(float(settle_ms) / 1000.0)
        prev = emuwin.capture_screens(self.window(), which, log=log)
        retries = getattr(prev, 'retries', 0)
        stable = False
        for _ in range(int(stable_tries)):
            time.sleep(0.08)
            cur = emuwin.capture_screens(self.window(), which, log=log)
            retries += getattr(cur, 'retries', 0)
            if cur.diff_fraction(prev, tol=4) == 0.0:
                stable = True
                break
            prev = cur
        return prev, stable, retries

    def op_backend(self):
        return {'backend': 'gdb', 'stub_port': self.s.port}

    def _read_ranges(self, ranges):
        """[(addr, size)] -> [bytes]. The stub reads them one after another (0x80 per packet)."""
        return [self.s.read(a, n) for a, n in ranges]

    def _ranges_meta(self):
        return {'atomic': not self.s.running}

    def op_ram_snapshot(self, ranges, path=None, env=None, data=False):
        """Read several RAM ranges in one call, for RAM-diff screening.

        ranges: [[addr, size], ...] or [{name, addr, size}, ...]; addr may be an
        expression ("[0x0209f394]", "obj+0x5c", with env). The control-socket
        backend reads them all at one emulated instant; the stub backend reads them
        in turn (consistent only while the target is halted).
        path: write the bytes, concatenated, to path and the index to path + '.json'.
        data: also return each range's bytes (hex) in the reply."""
        import hashlib
        e = self._env(env)
        rs = []
        for k, r in enumerate(ranges):
            if isinstance(r, dict):
                name, a, n = r.get('name'), r['addr'], r['size']
            else:
                a, n = r[0], r[1]
                name = r[2] if len(r) > 2 else None
            addr = self.s.ev(a, e) & 0xffffffff if isinstance(a, str) else parse_int(a)
            rs.append({'name': name or '%08x' % addr, 'addr': '%08x' % addr, 'size': parse_int(n)})
        blobs = self._read_ranges([(int(r['addr'], 16), r['size']) for r in rs])
        off = 0
        for r, b in zip(rs, blobs):
            r.update(offset=off, sha256=hashlib.sha256(b).hexdigest())
            off += len(b)
            if data:
                r['hex'] = b.hex()
        out = {'frames': self.s.frames, 'halted': not self.s.running, 'total': off, 'ranges': rs,
               'backend': self.op_backend()['backend'], 't': round(time.time(), 3)}
        out.update(self._ranges_meta())
        if path:
            path = os.path.abspath(path)
            os.makedirs(os.path.dirname(path), exist_ok=True)
            with open(path, 'wb') as f:
                for b in blobs:
                    f.write(b)
            with open(path + '.json', 'w', encoding='utf-8') as f:
                json.dump(dict(out, ranges=[{k: v for k, v in r.items() if k != 'hex'} for r in rs], bin=path),
                          f, indent=1)
            out['path'] = path
        self.s.event({'ev': 'ram_snapshot', 'ranges': len(rs), 'total': off, 'path': out.get('path')})
        return out

    def op_input(self, buttons=None, touch=None, frames=2):
        """Hold buttons and/or touch [x, y] for `frames` emulated frames. The stub
        backend can only post keys for the equivalent wall time while running."""
        import emuwin
        ms = int(round(parse_int(frames) * 1000.0 / 60.0))
        if touch:
            emuwin.touch(self.window(), int(touch[0]), int(touch[1]), ms)
        if buttons:
            self.op_press(buttons, ms)
        return {'exact': False, 'ms': ms}

    def op_press(self, buttons, ms=100):
        import emuwin
        if not self.s.running:
            raise RuntimeError('target is halted: the game cannot see input (op go first)')
        emuwin.press(self.window(), buttons if isinstance(buttons, list) else [buttons], int(ms))
        return True

    def op_touch(self, x, y, ms=120):
        import emuwin
        emuwin.touch(self.window(), int(x), int(y), int(ms))
        return True

    def slot_path(self, slot):
        if not self.workdir:
            raise RuntimeError('the daemon does not know the ROM folder (serve --attach needs --slot-dir)')
        return os.path.join(self.workdir, 'game.ml%d' % int(slot))

    def op_load_state(self, slot=1, settle=1.0):
        """Load a savestate slot through the File menu. The target must run while
        melonDS loads (a stub-halted emu thread would deadlock its UI)."""
        import emuwin
        if self.workdir:
            p = self.slot_path(slot)
            if not os.path.exists(p) or os.path.getsize(p) == 0:
                raise RuntimeError('slot %d holds no savestate (%s); use load_state_file' % (int(slot), p))
        return self._menu_unarmed(lambda: self._load_slot(slot, settle))

    def _load_slot(self, slot, settle):
        import emuwin
        out = emuwin.load_state_slot(self.pid, int(slot), log=self.s.event)
        time.sleep(float(settle))
        self.s.event({'ev': 'load_state', 'slot': int(slot)})
        return out

    def _menu_unarmed(self, fn):
        """Run a File-menu action with every breakpoint disarmed, then re-arm. The
        RPC thread is busy driving the menu meanwhile, so a probe hit would leave the
        emu thread halted and the melonDS UI deadlocked. Probes and triggers come back
        through the overlay table (a load can change it); others as they were."""
        self.s.held = None
        was = [b for b in self.s.bps.values() if b.armed]
        for b in was:
            self.s._z(b, False)
        self.s.go()
        try:
            return fn()
        finally:
            if self.s._watching():
                self.s.refresh_overlays()       # nothing is armed: safe while running
            for b in self.s.bps.values():
                if b.role in ('probe', 'trigger'):
                    self.s._apply(b)
                elif b in was and b is not self.s.frame and not b.armed:
                    self.s._z(b, True)

    def _verify_windows(self):
        return [self.s.read(a, n) for a, n in VERIFY_WINDOWS]

    def op_load_state_file(self, path, slot=8, settle=1.0, verify=True, tries=2, marker=True, dry_run=False):
        """Load any savestate file: copy it over slot file game.ml<slot> and load
        that slot. serve creates every slot file before melonDS loads the ROM,
        because melonDS enables a Load state slot only if its file existed then.

        verify, marker check (gives the verdict): before the load, a sentinel
        that differs from the file's value is written into the marker word
        (MARKER_TEXT: nothing writes or reads it while the game runs). If the
        word then holds the file's value, the load overwrote it: 'loaded'. If it
        still holds the sentinel: 'not_loaded', and the game's own value is
        written back. `marker` in the result holds the address and the values.

        verify, RAM windows (kept for compatibility: window_verdict, differ,
        match_file, match_before, match_file_all): read VERIFY_WINDOWS before and
        after, and compare with the RAM image inside the file. 'loaded' = after
        matches the file in more windows than it matches before;
        'indistinguishable' = before already matched the file in every window
        that did not change to a third value meanwhile; 'not_loaded' = some
        window kept a pre-load value the file does not have. Nearby states share
        most of these windows, so this can say 'indistinguishable' after a real
        load. It decides the verdict only when the marker cannot (marker=False,
        or no marker word in this ROM): see verdict_by.

        dry_run: everything but the menu click (a self-test of the check: the
        verdict must come back 'not_loaded' and the marker word be put back)."""
        import shutil
        path = os.path.abspath(path)
        dst = self.slot_path(slot)
        if os.path.abspath(dst) != path:
            shutil.copyfile(path, dst)
        file_ram = savestate_ram(path, self.s.images) if verify else None
        res = {'slot': int(slot), 'path': path}
        if dry_run:
            res['dry_run'] = True
        # the reads too run with nothing armed: fewer requests that can cross a stop
        self._menu_unarmed(lambda: self._load_verified(res, file_ram, slot, settle, verify, tries, marker,
                                                       dry_run))
        self.s.event(dict(res, ev='load_state_file'))
        return res

    def _marker_poke(self, file_ram):
        """Write a sentinel into the marker word. Returns the marker record, or None
        when this ROM has no marker word."""
        a = self.s.images.marker_addr()
        if a is None:
            return None
        fv = int.from_bytes(file_ram(a, 4), 'little')
        live = self.s.read_int(a, 4)
        sentinel = fv ^ MARKER_XOR
        if sentinel == live:
            sentinel = fv ^ (MARKER_XOR >> 1)
        self.s.write(a, sentinel.to_bytes(4, 'little'))
        back = self.s.read_int(a, 4)
        m = {'addr': '%08x' % a, 'file': '%08x' % fv, 'live_before': '%08x' % live, 'sentinel': '%08x' % sentinel}
        if back != sentinel:
            self.s.write(a, live.to_bytes(4, 'little'))
            m.update(verdict='unusable', why='the sentinel did not stick (read back %08x)' % back)
        return m

    def _marker_check(self, m):
        a = int(m['addr'], 16)
        got = self.s.read_int(a, 4)
        m['after'] = '%08x' % got
        if got == int(m['file'], 16):
            m['verdict'] = 'loaded'
        elif got == int(m['sentinel'], 16):
            m['verdict'] = 'not_loaded'
            self.s.write(a, int(m['live_before'], 16).to_bytes(4, 'little'))   # the game's value back
            m['put_back'] = True
        else:
            m.update(verdict='unknown', why='the word holds neither the file value nor the sentinel')
        return m['verdict']

    def _load_verified(self, res, file_ram, slot, settle, verify, tries, marker=True, dry_run=False):
        for attempt in range(int(tries)):
            pre = self._verify_windows() if verify else None
            mk = self._marker_poke(file_ram) if verify and marker else None
            try:
                if dry_run:
                    time.sleep(float(settle))
                    res['menu'] = 'dry run: no menu click'
                else:
                    res['menu'] = self._load_slot(slot, settle)
            except Exception:
                if mk is not None and 'verdict' not in mk:
                    self._marker_check(mk)      # writes the game's value back if nothing loaded
                raise
            if not verify:
                res['verdict'] = 'unchecked'
                break
            if mk is not None:
                if 'verdict' not in mk:
                    self._marker_check(mk)
                res['marker'] = mk
            post = self._verify_windows()
            want = [file_ram(a, n) for a, n in VERIFY_WINDOWS]
            differ = [i for i in range(len(want)) if pre[i] != want[i]]
            k_file = sum(post[i] == want[i] for i in differ)
            k_pre = sum(post[i] == pre[i] for i in differ)
            res.update(attempt=attempt + 1, windows=len(want), differ=len(differ), match_file=k_file,
                       match_before=k_pre, match_file_all=sum(post[i] == want[i] for i in range(len(want))))
            if k_file > k_pre:
                wv = 'loaded'
            elif k_pre == 0:
                # before already matched the file wherever it was stable: every window that
                # differed changed to neither value (a timer, say)
                wv = 'indistinguishable'
            else:
                wv = 'not_loaded'
            res['window_verdict'] = wv
            mv = mk.get('verdict') if mk is not None else None
            if mv in ('loaded', 'not_loaded'):
                res.update(verdict=mv, verdict_by='marker')
            else:
                res.update(verdict=wv, verdict_by='windows')
            if res['verdict'] != 'not_loaded':
                break

    def op_save_state(self, slot=1):
        import emuwin
        return self._menu_unarmed(lambda: emuwin.save_state_slot(self.pid, int(slot), log=self.s.event))

    def op_save_state_file(self, path, slot=8, timeout=30):
        """Save to slot <slot> through the File menu, wait until melonDS has written
        the slot file (newer and no longer growing), and copy it to path."""
        import shutil
        src = self.slot_path(slot)
        m0 = os.path.getmtime(src) if os.path.exists(src) else 0
        out = self.op_save_state(slot)
        t_end = time.time() + float(timeout)
        last = -1
        while True:
            if time.time() > t_end:
                raise RuntimeError('melonDS did not write %s within %ss' % (src, timeout))
            if os.path.exists(src) and os.path.getmtime(src) > m0:
                n = os.path.getsize(src)
                if n > 0 and n == last:
                    break
                last = n
            time.sleep(0.4)
        os.makedirs(os.path.dirname(os.path.abspath(path)), exist_ok=True)
        shutil.copyfile(src, path)
        self.s.event({'ev': 'save_state_file', 'slot': int(slot), 'path': os.path.abspath(path)})
        return {'menu': out, 'path': os.path.abspath(path), 'bytes': os.path.getsize(path)}

    def op_reconnect(self):
        """Re-attach after a dropped connection (works when melonDS rebuilt its listener)."""
        try:
            self.s.cli.close()
        except Exception:
            pass
        stop = self.s.connect(timeout=20)
        for b in self.s.bps.values():
            if b.armed:
                b.armed = False
                self.s._z(b, True)
        return stop

    def op_quit(self, kill_emu=False, clean=False):
        """Detach cleanly; optionally close melonDS and delete its work directory."""
        self.quit = True
        self.kill_emu = bool(kill_emu)
        self.clean = bool(clean) and self.kill_emu
        return True

    # ---- plumbing
    def window(self):
        import emuwin
        if not self.hwnd or not emuwin.user32.IsWindow(self.hwnd):
            self.hwnd = emuwin.find_window(self.pid)
        if not self.hwnd:
            raise RuntimeError('no melonDS window')
        return self.hwnd

    def emu_alive(self):
        if self.proc is not None:
            return self.proc.poll() is None
        if self.pid:
            r = subprocess.run(['tasklist', '/FI', 'PID eq %d' % self.pid, '/NH'], capture_output=True, text=True)
            return str(self.pid) in r.stdout
        return None

    def handle(self, req):
        op = req.get('op')
        fn = getattr(self, 'op_' + str(op), None)
        if fn is None:
            return {'id': req.get('id'), 'ok': False, 'error': 'unknown op %r' % op}
        try:
            res = fn(**req.get('args', {}))
            return {'id': req.get('id'), 'ok': True, 'result': res}
        except StubDropped as e:
            return {'id': req.get('id'), 'ok': False, 'error': 'stub_dropped', 'detail': str(e),
                    'emu_alive': self.emu_alive()}
        except Exception as e:
            return {'id': req.get('id'), 'ok': False, 'error': '%s: %s' % (type(e).__name__, e)}

    def listen(self):
        """Bind the RPC port (serve() does it if this was not called first)."""
        if getattr(self, '_ls', None) is None:
            ls = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
            ls.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
            ls.bind(('127.0.0.1', self.rpc_port))
            ls.listen(4)
            self._ls = ls
        return self._ls

    def serve(self, keepalive=2.0):
        ls = self.listen()
        clients = {}
        last_ka = time.time()
        while not self.quit:
            r, _, _ = select.select([ls] + list(clients), [], [], 0.02)
            for sock in r:
                if sock is ls:
                    c, _ = ls.accept()
                    clients[c] = b''
                    continue
                try:
                    data = sock.recv(65536)
                except OSError:
                    data = b''
                if not data:
                    clients.pop(sock, None)
                    sock.close()
                    continue
                clients[sock] += data
                while b'\n' in clients[sock]:
                    line, clients[sock] = clients[sock].split(b'\n', 1)
                    if not line.strip():
                        continue
                    try:
                        req = json.loads(line)
                    except ValueError:
                        req = {'op': None}
                    resp = self.handle(req)
                    try:
                        sock.sendall((json.dumps(resp) + '\n').encode())
                    except OSError:
                        pass
            if self.proc is not None and self.proc.poll() is not None:
                # the melonDS this daemon launched is gone (closed, or crashed: a savestate
                # with another melonDS major version did that): nothing is left to serve, so
                # stop, and `serve` puts the user's melonDS.toml back
                self.s.dead = self.s.dead or 'melonDS exited (%s)' % self.proc.returncode
                self.s.event({'ev': 'emu_exited', 'returncode': self.proc.returncode})
                self.emu_exited = self.proc.returncode
                self.quit = True
                continue
            if self.s.dead:
                continue
            try:
                self.s.idle_service()
                if time.time() - last_ka > keepalive and time.time() - self.s.last_io > keepalive:
                    self.s.ping()
                    last_ka = time.time()
            except StubDropped:
                pass
        # teardown: clear breakpoints, detach (D) so the stub stays usable
        if not self.s.dead:
            try:
                for a in list(self.s.bps):
                    self.s.remove_bp(a)
                for lr, slot in list(self.s.rets.items()):
                    self.s._pkt('z0,%x,%d' % (lr, slot['kind']))
                self.s.cli.detach()
                self.s.cli.close()
            except Exception:
                pass
        for c in clients:
            c.close()
        ls.close()
        if self.kill_emu and self.pid:
            import emuwin
            emuwin.kill(self.pid)


class RemoteError(RuntimeError):
    pass


class NotFramed(RuntimeError):
    """op_shot(require_framed=...) refused: the target projects off the top screen."""


class Client:
    """Talks to a running daemon. Every method maps to a Daemon op_<name>."""

    def __init__(self, port=DEFAULT_RPC_PORT, timeout=900):
        self.sock = socket.create_connection(('127.0.0.1', port), timeout=10)
        self.sock.settimeout(timeout)
        self.buf = b''
        self.n = 0

    def call(self, _op, **args):
        self.n += 1
        self.sock.sendall((json.dumps({'id': self.n, 'op': _op, 'args': args}) + '\n').encode())
        while b'\n' not in self.buf:
            d = self.sock.recv(65536)
            if not d:
                raise RemoteError('daemon closed the connection')
            self.buf += d
        line, self.buf = self.buf.split(b'\n', 1)
        r = json.loads(line)
        if not r.get('ok'):
            raise RemoteError('%s: %s' % (r.get('error'), r.get('detail', '')))
        return r.get('result')

    def __getattr__(self, op):
        if op.startswith('_'):
            raise AttributeError(op)
        return lambda **kw: self.call(op, **kw)

    def close(self):
        self.sock.close()


def daemon_up(port=DEFAULT_RPC_PORT):
    try:
        socket.create_connection(('127.0.0.1', port), timeout=0.5).close()
        return True
    except OSError:
        return False
