"""Build a playable .nds from source.

Runs the whole ds-decomp link pipeline: every `src/` file enrolled in a
`config/**/delinks.txt` file entry is compiled with mwccarm and linked by mwldarm
into the module it belongs to; every address range NOT enrolled is supplied by a
delinked gap object carrying the original ROM bytes. The result is packaged back
into a bootable ROM.

    dsd delink   -> build/delinks/*.o      (gap objects, ROM bytes)
    mwccarm      -> build/src/*.o          (our C/C++; one or more enrolled functions)
    dsd lcf      -> build/arm9.lcf + build/objects.txt
    mwldarm      -> build/final_link.o     + build/build/*.bin per region
    dsd rom config / rom build             -> build/sm64ds.nds
    rombuild_check.py                      -> byte-diff every module vs the ROM

A module is "green" when its linked bytes equal the retail module, so a green build
with N functions enrolled is proof those N functions' source is the real thing.

Usage:
    python tools/rombuild.py                 # stock ROM build + verify
    python tools/rombuild.py --profile mods  # explicitly include mods/
    python tools/rombuild.py --no-rom        # link and verify, skip .nds packaging
    python tools/rombuild.py --no-check      # skip fidelity analysis (unchecked output)
    python tools/rombuild.py -j 16           # parallel compiles
    python tools/rombuild.py --no-cache      # recompile everything, ignore build/objcache
    python tools/rombuild.py --partitioned-tu ov002/daObjAbuku_c
                                              # one proven merged TU, full production gates

Compiled objects are cached by content under `build/objcache`, so an incremental
build only runs mwccarm for the files a change actually reaches -- see
tools/rombuild_cache.py for the key and why it is safe to trust.

See notes/rom-build.md for the milestones and the enrollment rules.
"""
import argparse
import collections
import concurrent.futures
import hashlib
import io
import json
import os
import pathlib
import re
import shutil
import subprocess
import sys
import tempfile

REPO = pathlib.Path(__file__).resolve().parent.parent
DSD = REPO / "tools" / "bin" / "dsd.exe"
MW = REPO / "tools" / "mwccarm"
LICENSE = MW / "license.dat"
INCLUDE = REPO / "include"
CONFIG_ROOT = REPO / "config" / "arm9"
BUILD = REPO / "build"
sys.path.insert(0, str(REPO / "tools"))
import objisolate as OI  # noqa: E402
import rombuild_cache as RBK  # noqa: E402
import rombuild_check as RBC  # noqa: E402
import romdata_check as RDC  # noqa: E402
import layout_check as LAY  # noqa: E402
import lcf_interior as LI  # noqa: E402
import linker_alignment as LA  # noqa: E402
import rombuild_profile as RP  # noqa: E402
import srcpath as SP  # noqa: E402
import relocs as RL  # noqa: E402
import tu_manifest as TUM  # noqa: E402
import dsd_pin as DSP  # noqa: E402
import data_section_routes as DSR  # noqa: E402
import initialized_boundaries as IB  # noqa: E402


def source_is_cpp(path, text):
    """True when mwccarm should compile this source as C++.

    A `.cpp` file is C++. A `.c` file is C++ only when it starts with `//cpp`,
    which is how the older one-function files selected the language.
    """
    if pathlib.Path(str(path)).suffix == ".cpp":
        return True
    return text.startswith("//cpp")

# Default compiler for the ROM build — same as the matching pin (tools/match.py
# CANONICAL / notes/rom-build.md). config/rombuild-versions.txt carries per-file
# exceptions that still need a 1.2/* service pack.
VERSION = "2004/b56"
# 2004/b56 ships only mwccarm.exe - there is no mwldarm in it - so the link always
# uses the 1.2/sp2p3 linker regardless of which compiler produced the objects.
LD_VERSION = "1.2/sp2p3"
# tools/match.py's DEFAULT_FLAGS, plus one addition the match gate never needed.
# `-Cpp_exceptions off` suppresses the .exception/.exceptix unwind tables mwccarm
# otherwise emits alongside almost every function. The match gate only ever compared
# .text, so it never saw them; a ROM link does, and those sections would be duplicate
# content that grows the module and shifts every later address. Retail carries just
# 636 bytes of .exceptix in main, so the original build had them off too. Verified
# not to perturb .text codegen (see notes/rom-build.md, M2b).
CFLAGS = ("-O4,p -enum int -lang c99 -char signed -interworking "
          "-proc arm946e -gccext,on -msgstyle gcc -Cpp_exceptions off")
# The cartridge header's ARM9 entry address. `-m` wants the symbol there by name, so
# read whatever config/arm9/symbols.txt calls it instead of pinning one spelling,
# which a rename of the entry point would strand.
ARM9_ENTRY = 0x02004800


def entry_symbol(symbols=CONFIG_ROOT / "symbols.txt"):
    """The name symbols.txt gives the function at ARM9_ENTRY."""
    want = "addr:0x%08x" % ARM9_ENTRY
    for line in symbols.read_text(encoding="utf-8").splitlines():
        parts = line.split()
        if (len(parts) >= 3 and parts[1].startswith("kind:function")
                and parts[-1] == want):
            return parts[0]
    sys.exit("rombuild: %s names no function at 0x%08x, the ARM9 entry"
             % (symbols, ARM9_ENTRY))


LDFLAGS = ("-proc arm946e -nostdlib -interworking -m %s "
           "-map closure,unused -msgstyle gcc -nodead" % entry_symbol())


VERSIONS_FILE = REPO / "config" / "rombuild-versions.txt"


def versions():
    """symbol -> mwccarm version, for functions not matched under the default.

    A function counts as matched if *some* toolchain version reproduces it, and
    match.py sweeps a list - so a single-version link produces wrong bytes for the
    ones matched elsewhere, even though the source is right. See the file's comments.
    """
    out = {}
    if VERSIONS_FILE.is_file():
        for line in VERSIONS_FILE.read_text(encoding="utf-8").splitlines():
            line = line.strip()
            if line and not line.startswith("#"):
                parts = line.split()
                if len(parts) == 2:
                    out[parts[0]] = parts[1]
    return out


def audit_version_pins(vers, srcs):
    """Check every `config/rombuild-versions.txt` pin still names a real source file.

    The pin is keyed by FILE STEM -- `compile_one` does
    `vers.get(pathlib.Path(rel).stem, VERSION)` -- so renaming a pinned function's
    file silently DETACHES its pin. The build then falls back to the default
    compiler and emits wrong bytes for a function whose source is perfectly
    correct.

    Nothing else in the tree can see that. `build_pin.verify`, `pr_linkcheck` and
    `eligible.py` all compile with the pin (build_pin.version_for reads this same
    table), so they keep reporting the function exact; only the full-module compare
    disagrees, by a handful of bytes, in one module, outside every per-file check.
    That is the most expensive shape of failure this pipeline can produce, and it
    cost a day on #1607. A stale pin is therefore a hard error, checked before the
    first compile.

    A pin whose file EXISTS but carries no `complete` is inert, not broken: the
    function is configured and waiting to be enrolled. That is reported, not failed.

    Returns (applied, inert) as sorted stem lists.
    """
    stems = {p.stem for root in ("src", "mods")
             for p in (REPO / root).rglob("*")
             if p.suffix in (".c", ".cpp") and p.is_file()}
    enrolled_stems = {pathlib.Path(s).stem for s in srcs}

    stale = sorted(k for k in vers if k not in stems)
    if stale:
        raise BuildError("preflight", 1,
                         "stale entry in config/rombuild-versions.txt -- no src/ or "
                         "mods/ file has this stem, so the pin no longer applies and "
                         "the build would silently use " + VERSION + " instead:\n  "
                         + "\n  ".join(stale)
                         + "\nIf the function was renamed, re-key its pin to "
                           "the new file stem in the same commit.")

    # The preflight only proves the DEFAULT compiler is installed. A pin naming a
    # service pack that is not present would otherwise fail deep in the compile with
    # a path error, or -- worse, on a tree where the pin had already detached -- not
    # at all.
    for version in sorted(set(vers.values())):
        exe = MW / version / "mwccarm.exe"
        if not exe.is_file():
            raise BuildError("preflight", 1,
                             f"config/rombuild-versions.txt pins {version}, but "
                             f"{exe} is missing - see notes/setup-mwccarm.md")

    applied = sorted(k for k in vers if k in enrolled_stems)
    inert = sorted(k for k in vers if k in stems and k not in enrolled_stems)
    return applied, inert


def launcher():
    """Wine prefix on the Linux build box; empty on native Windows (see match.py)."""
    return os.environ.get("MWCCARM_LAUNCHER", "").split()


def cpu_quota():
    """Whole CPUs this process's cgroup is allowed, or None if uncapped."""
    # cgroup v2 keeps "<quota|max> <period>" in one file; v1 splits it across two.
    for quota_path, period_path in (
            ("/sys/fs/cgroup/cpu.max", None),
            ("/sys/fs/cgroup/cpu/cpu.cfs_quota_us", "/sys/fs/cgroup/cpu/cpu.cfs_period_us")):
        try:
            fields = pathlib.Path(quota_path).read_text().split()
            period = (fields[1] if period_path is None
                      else pathlib.Path(period_path).read_text().split()[0])
            if fields[0] == "max" or int(fields[0]) <= 0:
                return None
            return max(1, int(fields[0]) // int(period))
        except (OSError, ValueError, IndexError, ZeroDivisionError):
            continue
    return None


def default_jobs():
    """How many compiles to run at once.

    os.cpu_count() reports the host's cores and is blind to a cgroup quota, so in a
    CPU-capped container it scales with hardware the build cannot use -- harmless at
    the validator's 4-core box, pathological on a big host with a small quota.

    The cap is twice the quota rather than the quota itself. These compiles are not
    CPU-bound end to end: each one spawns a Wine process and talks to wineserver, and
    a thread parked in that startup leaves quota unspent. Running only as many threads
    as whole CPUs measurably underuses the allowance, so the default oversubscribes
    enough to keep it busy -- which is also what the previous host-core default
    happened to give this box. `-j` still overrides for anyone tuning it.
    """
    jobs = os.cpu_count() or 8
    try:
        jobs = min(jobs, len(os.sched_getaffinity(0)))
    except (AttributeError, OSError):
        pass
    quota = cpu_quota()
    if quota is not None:
        jobs = min(jobs, 2 * quota)
    return max(1, jobs)


class BuildError(RuntimeError):
    def __init__(self, phase, returncode, output):
        super().__init__(f"{phase} failed (exit {returncode})")
        self.phase = phase
        self.returncode = returncode
        self.output = output


def intact_rom_comparison(actual_sha256, verification):
    """Describe the final same-worker production/control ROM comparison."""
    baseline = verification["baseline"]
    expected = baseline["romSha256"]
    return {
        "expectedSha256": expected,
        "admittedBootstrapSha256": verification["admittedRomSha256"],
        "actualSha256": actual_sha256,
        "moduleSetSha256": baseline["moduleSetSha256"],
        "identical": actual_sha256 == expected,
    }


def run(cmd, what, quiet_patterns=()):
    r = subprocess.run(cmd, capture_output=True, text=True,
                       env=dict(os.environ, LM_LICENSE_FILE=str(LICENSE)), cwd=REPO)
    out = "\n".join(l for l in (r.stdout + r.stderr).splitlines()
                    if not any(p in l for p in quiet_patterns))
    if r.returncode != 0:
        raise BuildError(what, r.returncode, out)
    return out


def _bad_module_lines(verification):
    """Name the modules behind a failed `dsd check modules`, not just the count.

    dsd prints `Check <module>: checksum failed` per offending module into the
    captured output; surfacing it makes a remote-only mismatch actionable from
    the failure detail alone."""
    out = (verification.get("modulesOutput") or "").strip()
    bad = [line for line in out.splitlines()
           if "checksum failed" in line or "byte(s) differ" in line]
    if bad:
        return bad
    return [out[-1200:]] if out else []


def enrolled(config_root=CONFIG_ROOT, extra_roots=()):
    """Every `src/` file carved out by a `complete` file entry in a delinks.txt.

    A file entry is an unindented path ending in ':'; the indented lines that follow
    hold `complete` and its section ranges. Without `complete`, dsd supplies the range
    from ROM bytes instead, so the file is configured but not yet source-built.

    `extra_roots` widens the set of allowed top-level source directories beyond
    `src/` and `mods/`, for a caller that has deliberately generated a scratch
    delinks tree naming sources elsewhere -- `tools/tubuild.py linkcheck` passes
    ("src_tu",) so a shadow TU can be linked without ever being written into the
    tracked config. It defaults to empty, so the production build's allowlist is
    unchanged and a tracked delinks.txt naming anything but src/ or mods/ still
    fails exactly as before. Every other safety check (no absolute path, no `..`,
    no escape from the repository, no symlink anywhere on the path) still applies.
    """
    files, path, saw_complete = [], None, False
    for delinks in sorted(pathlib.Path(config_root).rglob("delinks.txt")):
        for line in delinks.read_text(encoding="utf-8").splitlines():
            if not line.strip():
                continue
            if not line[0].isspace():
                if path and saw_complete:
                    files.append(path)
                path = line.strip().rstrip(":") if line.rstrip().endswith(":") else None
                saw_complete = False
            elif line.strip() == "complete":
                saw_complete = True
        if path and saw_complete:
            files.append(path)
        path, saw_complete = None, False
    normalized = [pathlib.PurePosixPath(rel.replace("\\", "/")).as_posix()
                  for rel in files]
    duplicates = sorted(rel for rel, count in collections.Counter(normalized).items()
                        if count != 1)
    if duplicates:
        raise BuildError("profile", 1, "complete source path enrolled more than once: "
                         + ", ".join(duplicates))
    checked = []
    for rel in sorted(normalized):
        pure = pathlib.PurePosixPath(rel)
        if (pure.is_absolute() or ".." in pure.parts or len(pure.parts) < 2
                or pure.parts[0] not in ("src", "mods", *extra_roots)
                or pure.suffix not in (".c", ".cpp")):
            raise BuildError("profile", 1, f"unsafe complete delinks source path: {rel}")
        raw_target = REPO / pathlib.Path(*pure.parts)
        target = raw_target.resolve()
        try:
            target.relative_to(REPO.resolve())
        except ValueError:
            raise BuildError("profile", 1, f"source path escapes repository: {rel}")
        path_parts = (raw_target, *raw_target.parents)
        crosses_symlink = any(
            part.is_symlink() for part in path_parts
            if part != REPO and REPO in part.parents
        )
        if not target.is_file() or crosses_symlink:
            raise BuildError("profile", 1, f"missing or symlinked complete source: {rel}")
        checked.append(pure.as_posix())
    return checked


def init_section_sources():
    """{rel} for enrolled sources whose function lives in .init rather than .text.

    dsd's linker script selects each object's code by section name -- `File.o(.init)`
    for these -- but mwccarm always emits compiled code into `.text`, whatever the
    ROM's own layout calls it. The names never match, so ~300 otherwise-eligible
    functions, almost all __sinit_* static initialisers, could not be built from
    source at all.
    """
    import enroll as E
    cands, _ = E.candidates()
    return {rel for (_d, _name, rel, _addr, _size, sec) in cands if sec == ".init"}


def _isolate(obj, rel, syms, data_sink=None, compiler_only=None, intact_tus=None):
    """Reduce a compiled `src/` object to its declared function(s).

    A legacy source owns one function and takes the unchanged singular isolation path.
    A consolidated source owns several functions in ROM order and takes objisolate's
    separate fail-closed intact-object path, which admits no content the manifest has
    not licensed -- including the vtable a key function drags in. Returns an error or
    None.

    `mods/` is deliberately exempt. A mod is not a recovered ROM function: it may
    legitimately define helpers and data alongside its entry point, and isolation
    would strip them and externalise their symbols, which weak gap-object imports
    then bind to 0 at runtime. Silently producing a mod that jumps through null is
    far worse than a mod that fails to link, so mods keep the whole object.
    """
    if not rel.replace("\\", "/").startswith("src/"):
        return None
    if data_sink is not None:
        # THE ONLY MOMENT THIS IS POSSIBLE. The object still carries every `.data`
        # section mwcc emitted -- the vtable, the typeinfo record, the typeinfo name --
        # and `OI.isolate` on the next line zeroes all of them and rebinds their symbols
        # to the ROM's carved-out addresses. After that the bytes are gone from the
        # pipeline and the link compares the cartridge's own data against itself.
        #
        # Measurement only: check_object swallows its own exceptions, and nothing here
        # can fail the build. See tools/romdata_check.py for why it is not a gate.
        data_sink.extend(RDC.check_object(obj, rel))
    selected = (syms or {}).get(rel, pathlib.Path(rel).stem)
    intact = (intact_tus or {}).get(rel.replace("\\", "/"))
    if intact is not None:
        if not isinstance(selected, (list, tuple)) or not selected:
            return "intact TU policy requires one or more enrolled function symbols"
        try:
            import tu_production as TP  # noqa: PLC0415 - only intact TUs need it
            prepared, _evidence = TP.prepare_intact_object(obj.read_bytes(), intact)
        except Exception as exc:  # noqa: BLE001 - one source gets one build verdict
            return f"intact TU preparation refused: {exc}"
        obj.write_bytes(prepared)
        return None
    pol = (compiler_only or {}).get(rel.replace("\\", "/")) or {}
    if pol.get("canonical") and not isinstance(selected, (list, tuple)):
        return "canonical duplicate policy requires explicit enrolled function ownership"
    if isinstance(selected, (list, tuple)):
        if not selected:
            return "source owns no enrolled functions"
        if len(selected) == 1 and not pol.get("canonical"):
            plan = OI.isolate(obj, selected[0])
        else:
            dead = pol.get("deadstrip") or []
            if dead:
                canonical = pol.get("canonical", [])
                if canonical:
                    import tubuild as TB
                    errors = TB.verify_canonical_duplicates(obj.read_bytes(), canonical)
                    if errors:
                        return "canonical duplicate policy: " + "; ".join(errors)
                # Before the surgery, not after: once the sections are zeroed there is
                # nothing left to compare against the cartridge.
                differ = _data_body_reasons(obj, rel, pol.get("data") or [])
                if differ:
                    return "compiler-only data policy: " + "; ".join(differ)
                differ = retargeted_data_reasons(
                    obj.read_bytes(), pol.get("retarget") or [], pol.get("data") or [])
                if differ:
                    return "compiler-only data policy: " + "; ".join(differ)
                differ = _duplicate_body_reasons(
                    obj, rel, pol.get("expect") or {}, pol.get("homes") or {})
                if differ:
                    return "compiler-only duplicate policy: " + "; ".join(differ)
                reduced, dead_plan = OI.derive_deadstrip(
                    obj.read_bytes(), dead, pol.get("expect") or {})
                if reduced is None:
                    return ("compiler-only deadstrip refused: "
                            + str(dead_plan.get("error")))
                if canonical:
                    reduced, rename_plan = OI.rename_undefined_symbols(
                        reduced, {r["symbol"]: r["canonical_symbol"] for r in canonical})
                    if reduced is None:
                        return "canonical duplicate rename refused: " + rename_plan["error"]
                # The coined records are imports now. Name them as the cartridge
                # symbols the proof just compared, so a homeless spelling is not
                # what the link looks up.
                retarget = pol.get("retarget") or []
                if retarget:
                    reduced, rename_plan = OI.rename_undefined_symbols(
                        reduced, {r["symbol"]: r["canonical_symbol"] for r in retarget})
                    if reduced is None:
                        return "RTTI retarget rename refused: " + rename_plan["error"]
                obj.write_bytes(reduced)
            # deadstrip has already turned mwcc's vtable-object addends into the
            # ROM slot-array convention. isolate_many does not rewrite them.
            # rtti_rebased and public_vtables both keep a secondary _ZTV
            # remainder of at least 16 that is 4-aligned (a thunk-table offset).
            # They share that floor, so passing both after a deadstrip still
            # refuses an unrebased +8 primary. Both stay false when this object
            # was not deadstripped.
            plan = (OI.isolate(obj, selected[0]) if len(selected) == 1
                    else OI.isolate_many(
                        obj, selected, rtti_rebased=bool(dead),
                        public_vtables=bool(dead)))
    else:
        plan = OI.isolate(obj, selected)
    if plan.get("kind") == OI.NOT_A_FUNCTION:
        return None          # nothing to reduce; other gates judge this file
    return plan.get("error")


def _retarget(obj, rel, init_srcs):
    """retarget_text_section as a per-file verdict. Returns an error or None.

    The helper raises, which is right for a helper -- but these calls run under
    `ex.map`, where a raise escapes the result loop and ends the whole build with a
    traceback instead of failing the one file that provoked it. A malformed object
    is one source's problem; `eligible.py` reaches the same conclusion for the same
    reason, and the two now agree.
    """
    if not (init_srcs and rel in init_srcs):
        return None
    try:
        retarget_text_section(obj)
    except RuntimeError as e:
        return str(e)
    return None


def enrolled_symbols():
    """{rel: [symbols in ROM order]} for enrolled sources.

    objisolate needs every disjoint function definition a source emits, and the file
    stem is NOT that ownership contract. Grouping matters as soon as one consolidated
    source replaces several legacy files; a dict comprehension silently retained only
    the last member. Candidate ranges recognize the one exact legacy outer-owner alias
    shape and otherwise provide the linker/ROM order required by the fail-closed intact
    multi-function object path.
    """
    import enroll as E
    cands, _ = E.candidates()
    grouped = {}
    for _d, name, rel, addr, _size, _sec in cands:
        grouped.setdefault(rel, []).append((addr, _size, name))
    return {rel: _definition_symbols(rel, rows)
            for rel, rows in grouped.items()}


DISPOSITIONS = ("deadstrip", "deadstrip-duplicate", "deadstrip-data")

_SYM_SIZES = None
_MOD_IMAGES = {}


def _symbol_sizes():
    """{(module, addr): size} for every sized function symbol in config/.

    Built from the same ``symbols.txt`` files the delink reads, so the size that
    proves a duplicate body is the size the ROM home is actually carved at.
    """
    global _SYM_SIZES
    if _SYM_SIZES is None:
        import enroll as E
        out = {}
        for path, module in RL.module_universe():
            for line in path.read_text(encoding="utf-8", errors="ignore").splitlines():
                m = E.SYM_RE.match(line)
                if m:
                    key = (RL.normalize_module(module), int(m.group(4), 16))
                    out[key] = int(m.group(3), 16)
        _SYM_SIZES = out
    return _SYM_SIZES


def _rom_bytes(module, addr, size):
    """The cartridge's own bytes, or None when the module image is unavailable."""
    import modules as MOD
    key = RL.normalize_module(module)
    if key not in _MOD_IMAGES:
        hit = next((m for m in MOD.modules()
                    if RL.normalize_module(m["name"]) == key
                    or (key == "arm9" and m["name"] == "main")), None)
        _MOD_IMAGES[key] = (hit["bin"].read_bytes(), hit["base"]) if hit else None
    img = _MOD_IMAGES[key]
    if img is None:
        return None
    data, base = img
    off = addr - base
    return data[off:off + size] if 0 <= off else None


def _duplicate_body(symbol, homes_for):
    """The cartridge's own bytes for a vague-linkage symbol's single configured home.

    Returns ``(bytes, None)`` or ``(None, reason)``.  Several homes means the name is
    ambiguous and the evidence is refused rather than guessed at.
    """
    if len(homes_for) != 1:
        return None, (f"{symbol} has {len(homes_for)} configured homes "
                      f"{homes_for}; a duplicate body needs exactly one")
    module, addr = homes_for[0]
    size = _symbol_sizes().get((RL.normalize_module(module), addr))
    if not size:
        return None, f"{symbol}: no sized function symbol at {module}:0x{addr:08x}"
    body = _rom_bytes(module, addr, size)
    if body is None or len(body) != size:
        return None, f"{symbol}: could not read {size} ROM bytes at {module}:0x{addr:08x}"
    return body, None


def _claimed_range(entry, module, addr):
    """The entry's own declared range containing `addr`, or None.

    A promoted TU claims exact address ranges and nothing else.  Everything outside
    them is content dsd delinks straight from the cartridge no matter what this object
    emits, which is the whole reason a data body can be discarded at all.

    The caller has already refused an entry with no module of its own: without one
    every range comparison here would come back "not mine", which is the answer that
    licenses the discard.
    """
    if RL.normalize_module(str(entry.get("module", ""))) != RL.normalize_module(module):
        return None
    for sec in entry.get("sections") or []:
        try:
            start, end = int(str(sec.get("start")), 0), int(str(sec.get("end")), 0)
        except (TypeError, ValueError):
            continue
        if start <= addr < end:
            return f"{sec.get('name') or '?'} 0x{start:08x}-0x{end:08x}"
    return None


def _declared_home(row):
    """(module, addr) a policy row claims for itself, ``"bad"``, or None.

    These fields are written so a human reading the manifest sees the address the row
    leans on.  Left unvalidated they drift silently against the config that actually
    decides, so they are checked whenever they are present.
    """
    module, addr = row.get("canonical_module"), row.get("canonical_address")
    if module is None and addr is None:
        return None
    try:
        return RL.normalize_module(str(module)), int(str(addr), 0)
    except (TypeError, ValueError):
        return "bad"


def _duplicate_body_reasons(obj, rel, expect, homes):
    """Reasons a ``deadstrip-duplicate`` body is not the cartridge's own.

    `objisolate` compares the raw section against the cartridge, which can only speak
    for the words no relocation covers -- an addend is not a linked address, so every
    `bl` and every vptr store has to be masked out there.  Those are precisely the
    words that carry the wiring, so leaving them unchecked would license discarding a
    body whose instructions match and whose call targets do not.

    `linkcheck` already links a candidate body the way the linker would, for exactly
    this comparison; the homes come from symbols.txt, which is why this lives here and
    not in the surgery module.  Words it cannot resolve come back blind and are
    excluded rather than counted as differences -- the same rule
    :func:`_data_body_reasons` inherits from romdata_check.
    """
    if not expect:
        return []
    import linkcheck as LC  # noqa: PLC0415 - heavy, and only this path needs it
    from elftools.elf.elffile import ELFFile  # noqa: PLC0415
    raw, names, out = obj.read_bytes(), RDC.name_index(), []
    elf = ELFFile(io.BytesIO(raw))
    symtab = elf.get_section_by_name(".symtab")
    for name, want in sorted(expect.items()):
        home = (homes or {}).get(name)
        if home is None:
            continue
        module, addr = home
        sym = next((y for y in symtab.iter_symbols() if y.name == name
                    and y["st_shndx"] not in ("SHN_UNDEF", "SHN_ABS")), None)
        relocs = LC.func_relocs_typed(raw, name, names)
        if sym is None or relocs is None:
            out.append(f"{name} is not defined in this object")
            continue
        body = elf.get_section(sym["st_shndx"]).data()[
            sym["st_value"]:sym["st_value"] + len(want)]
        for rl in relocs:
            # mwcc's `_ZTV<C>` addresses the vtable object; symbols.txt's addresses the
            # slots, so the raw addend double-counts the preamble. Same correction
            # romdata_check applies to a vptr field embedded in a data record.
            if rl["sym"].startswith("_ZTV") and rl["add"] >= OI.VTABLE_PREAMBLE:
                rl["add"] -= OI.VTABLE_PREAMBLE
        linked, blind = LC.link_function(body, addr, relocs)
        differing = [off for off in range(0, len(linked) & ~3, 4)
                     if off not in blind and linked[off:off + 4] != want[off:off + 4]]
        if differing:
            out.append(f"{name} linked against {module}:0x{addr:08x} differs from the "
                       f"cartridge in {len(differing)} word(s), first at "
                       f"0x{differing[0]:x}")
    return sorted(out)


def _data_body_reasons(obj, rel, symbols):
    """Reasons a ``deadstrip-data`` symbol's body is not the cartridge's own.

    The disposition is licensed on an address argument -- the home lies outside every
    range this source claims, so discarding it cannot cost the image a byte.  That
    makes it sound; it does not make it right.  A vtable whose slots disagree with the
    cartridge means the class model is wrong, and quietly dropping it would bury that
    evidence in the very file that produced it.  romdata_check already resolves the
    relocations and compares word by word.  It is advisory everywhere else, and binding
    here because a policy row is an explicit, checked-in claim about these symbols.

    Only DIFFERS is a refusal.  PARTIAL is the normal verdict for a vtable -- the ROM
    extent is the distance to the next symbol, so a trailing alignment gap that belongs
    to nobody makes a fully-matching body come back short.
    """
    if not symbols:
        return []
    want, out = set(symbols), []
    for rec in RDC.check_object(obj, rel):
        if rec.get("symbol") in want and rec.get("verdict") == RDC.DIFFERS:
            out.append(f"{rec['symbol']} differs from the cartridge at "
                       f"{rec.get('module')}:0x{rec.get('addr', 0):08x} in "
                       f"{rec.get('differingBytes')} of {rec.get('bytes')} "
                       f"compared bytes")
    return sorted(out)


def _reloc_target_names(raw, name):
    """Defined-symbol names one data object's relocations point at, or None."""
    from elftools.elf.elffile import ELFFile  # noqa: PLC0415
    from elftools.elf.relocation import RelocationSection  # noqa: PLC0415
    elf = ELFFile(io.BytesIO(raw))
    symtab = elf.get_section_by_name(".symtab")
    if symtab is None:
        return None
    syms = list(symtab.iter_symbols())
    owners = [s for s in syms if s.name == name
              and s["st_shndx"] not in ("SHN_UNDEF", "SHN_ABS")]
    if len(owners) != 1 or not isinstance(owners[0]["st_shndx"], int):
        return None
    shndx = owners[0]["st_shndx"]
    found = set()
    for rel in elf.iter_sections():
        if isinstance(rel, RelocationSection) and rel["sh_info"] == shndx:
            for reloc in rel.iter_relocations():
                target = syms[reloc["r_info_sym"]]
                if target.name:
                    found.add(target.name)
    return found


def retargeted_data_reasons(raw, retarget, data_symbols):
    """Reasons a coined RTTI retarget is not the cartridge record it names.

    ``deadstrip-data`` compares an emitted symbol under its own spelling. A class
    the project spells differently from the cartridge's RTTI name emits ``_ZTI``
    and ``_ZTS`` records that spelling does not home, and the plain ``deadstrip``
    guard refuses to drop those unverified. Renaming the class is the ordinary
    fix. Where other enrolled translation units still define the destructor under
    the project spelling, the manifest instead names the cartridge symbol. This
    renames a proof copy, resolves every relocation, and refuses a blind or
    differing word. A coined ``_ZTS`` string is not the cartridge's text, so an
    ``import`` row is not byte-compared: some compared record must relocate to
    the cartridge string, and the coined section is discarded rather than linked.
    """
    rows = list(retarget or [])
    if not rows:
        return []
    mapping, imports = {}, set()
    for row in rows:
        old, new = row["symbol"], row["canonical_symbol"]
        mapping[old] = new
        if row.get("proof", "compare") == "import":
            imports.add(old)
    renamed, plan = OI.rename_defined_symbols(bytes(raw), mapping)
    if renamed is None:
        return [f"RTTI retarget refused: {plan.get('error')}"]
    emitted = {name: (shndx, value, size)
               for name, shndx, value, size in RDC.emitted_data_symbols(renamed)}
    names = RDC.name_index()
    reasons, proved, seen = [], [], set()

    def consider(name):
        if name in seen:
            return
        seen.add(name)
        if name not in emitted:
            reasons.append(f"{name} is not defined after the RTTI retarget")
            return
        shndx, value, size = emitted[name]
        rec = RDC.verify_data_symbol(renamed, name, shndx, value, size, names)
        blind = rec.get("blindWords") or 0
        ok = (rec.get("verdict") == RDC.VERIFIED or (
            rec.get("verdict") == RDC.PARTIAL and not blind and rec.get("bytes")))
        if not ok:
            reasons.append(
                f"{name} retargeted against {rec.get('module')}:"
                f"0x{rec.get('addr', 0):08x} is {rec.get('verdict')} "
                f"({rec.get('differingBytes', 0)} differing, {blind} blind, "
                f"{rec.get('bytes', 0)} compared)")
        else:
            proved.append(name)

    for sym in data_symbols or []:
        if sym in imports:
            continue
        consider(mapping.get(sym, sym))
    for old, new in mapping.items():
        if old not in imports:
            consider(new)
    if reasons:
        return reasons
    referenced = set()
    for name in proved:
        targets = _reloc_target_names(renamed, name)
        if targets is None:
            return [f"{name}: could not read relocations after the RTTI retarget"]
        referenced.update(targets)
    for old in sorted(imports):
        new = mapping[old]
        if new not in referenced:
            reasons.append(f"{old} is discarded as an import of {new}, but no "
                           f"compared record relocates to it")
    return reasons


def compiler_only_policies(enrolled=None, manifest=None, homes=None):
    """Exact dead-strip allow-lists for promoted multi-function sources.

    The manifest is evidence, not a wildcard: every row must name one unlicensed
    function and explicitly request a disposition with a reason.  Object surgery
    remains objisolate's job; this preflight only proves the checked-in policy cannot
    hide a function that has a retail address.

    Three dispositions, and the difference between them is the whole safety argument:

    ``deadstrip``
        The symbol is *homeless* -- mwcc emitted a body (a D2 variant, an inline
        helper, a typeinfo record for a class the ROM never names) that the retail link
        discarded and no configured symbol names.  Refused the moment it acquires a
        ROM home.

    ``deadstrip-duplicate``
        The function *must* have a ROM home, and the row must name it.  This is the
        vague-linkage case: ``_ZN7Vector3D1Ev`` and friends are re-emitted by every TU
        that destroys the type, while the cartridge keeps one copy and one enrolled
        source owns it.  Licensing it here is sound only because the caller hands
        objisolate the cartridge's bytes for that home and objisolate refuses unless
        this object's copy is byte-identical vague-linkage output.  Discarding a
        duplicate cannot lose the address: the owning source still supplies it, and if
        it did not the link would fail on an undefined symbol rather than quietly
        producing a hole.  This is what let a reconstructed TU be promoted at all --
        before it, every TU holding a ``Vector3`` was stuck at text-verified.

    ``deadstrip-data``
        The same shape one level up, for ``_ZTV``/``_ZTI``/``_ZTS`` rather than code.
        A TU that names its key function emits its class's vtable, and an intact
        multi-symbol object refuses any surviving non-``.text`` content -- so promotion
        used to mean deleting the out-of-line destructor and losing the vtable with it.
        The duplicate proof cannot be reused here: a vtable's words are relocation
        addends in this object and linked addresses in the cartridge.  The argument is
        an address one instead.  A promoted entry claims exact ranges; a data home
        *outside* every one of them is content dsd delinks from the cartridge whatever
        this object does, so discarding the copy cannot cost the image a byte, and a
        home *inside* a claimed range is refused because that is a range the source
        undertook to build.  The bodies are then proved word-by-word at isolation time,
        with the relocations applied -- see :func:`_data_body_reasons`.

        A coined ``_ZTI``/``_ZTS`` has no home under the spelling mwcc emits. The
        plain ``deadstrip`` guard still refuses that row. Naming ``canonical_symbol``
        on the ``deadstrip-data`` row retargets a proof copy onto the cartridge
        record first; ``proof: import`` is the type-name string, which is discarded
        rather than compared because its bytes are the project spelling. See
        :func:`retargeted_data_reasons`.
    """
    data = TUM.load() if manifest is None else manifest
    active = None if enrolled is None else {
        str(rel).replace("\\", "/") for rel in enrolled
    }
    homes = RL.load_symbol_homes() if homes is None else homes
    out, errors = {}, []
    for entry in data.get("entries", []):
        rows = entry.get("compiler_only_output") or []
        if not rows:
            continue
        # A promoted entry is enrolled under promoted_source; keying on the
        # src_tu path would let `active` filter the policy out and the build
        # would then refuse the very object the policy was written for.
        source = str(entry.get("promoted_source")
                     or entry.get("source", "")).replace("\\", "/")
        if not source:
            errors.append(f"{entry.get('id', '<unknown>')}: compiler-only policy has no source")
            continue
        if active is not None and source not in active:
            continue
        if source in out:
            errors.append(f"{source}: compiler-only policy is declared by multiple entries")
            continue
        import tubuild as TB  # only policy preflight; both build paths share guards
        canonical, canonical_errors = TB.canonical_duplicate_policies(entry, homes)
        if canonical_errors:
            errors.extend(f"{source}: {error}" for error in canonical_errors)
            continue
        canonical_by_name = {row["symbol"]: row for row in canonical}
        licensed = {row.get("symbol") for row in entry.get("functions", [])}
        wanted, expect, data, dup_homes, retarget = [], {}, [], {}, []
        for i, row in enumerate(rows):
            if not isinstance(row, dict):
                errors.append(f"{source}: compiler_only_output[{i}] is not an object")
                continue
            symbol = row.get("symbol")
            if not symbol:
                errors.append(f"{source}: compiler_only_output[{i}] has no symbol")
                continue
            disposition = row.get("disposition")
            if disposition not in DISPOSITIONS:
                errors.append(f"{source}: {symbol} disposition must be one of "
                              f"{list(DISPOSITIONS)}")
            if not str(row.get("reason", "")).strip():
                errors.append(f"{source}: {symbol} needs a non-empty reason")
            if symbol in licensed:
                errors.append(f"{source}: {symbol} is licensed by the manifest")
            if symbol in wanted:
                errors.append(f"{source}: duplicate compiler-only symbol {symbol}")
            declared = _declared_home(row)
            if declared == "bad":
                errors.append(f"{source}: {symbol} canonical_module/canonical_address "
                              f"must name a module and an integer address")
            elif declared is not None:
                actual = {(RL.normalize_module(m), a)
                          for m, a in homes.get(row.get("canonical_symbol", symbol)) or []}
                if declared not in actual:
                    errors.append(f"{source}: {symbol} names canonical home "
                                  f"{declared[0]}:0x{declared[1]:08x}, which is not one "
                                  f"of its configured ROM home(s) {sorted(actual)}")
            if disposition == "deadstrip-duplicate":
                if symbol in canonical_by_name:
                    resolved = canonical_by_name[symbol]
                    expect[symbol] = resolved["body"]
                    dup_homes[symbol] = (resolved["module"], resolved["address"])
                elif not homes.get(symbol):
                    errors.append(f"{source}: {symbol} is declared a duplicate but has "
                                  f"no configured ROM home")
                else:
                    body, why = _duplicate_body(symbol, homes[symbol])
                    if why:
                        errors.append(f"{source}: {why}")
                    else:
                        expect[symbol] = body
                        # The link address for the resolved comparison; _duplicate_body
                        # has already refused anything but a single unambiguous home.
                        dup_homes[symbol] = (RL.normalize_module(homes[symbol][0][0]),
                                             homes[symbol][0][1])
            elif disposition == "deadstrip-data" and row.get("canonical_symbol") \
                    and row.get("canonical_symbol") != symbol:
                # Coined spelling, cartridge home. The emitted name has no
                # symbols.txt row; ``retargeted_data_reasons`` renames a proof
                # copy onto ``canonical_symbol`` and refuses a blind or differing
                # word before the section is discarded. An ``import`` proof is
                # only a type-name string, whose bytes are the project spelling
                # and therefore cannot be the cartridge's text.
                coined = row.get("canonical_symbol")
                proof = row.get("proof", "compare")
                homes_for = homes.get(coined) or []
                ok = True
                if proof not in ("compare", "import"):
                    errors.append(f"{source}: {symbol} proof must be compare or import")
                    ok = False
                elif proof == "import" and not (symbol.startswith("_ZTS")
                                                and str(coined).startswith("_ZTS")):
                    errors.append(f"{source}: {symbol} proof \"import\" is only valid "
                                  f"for a coined _ZTS record retargeted onto a "
                                  f"cartridge _ZTS; a _ZTI/_ZTV record has to be compared")
                    ok = False
                elif homes.get(symbol):
                    errors.append(f"{source}: {symbol} already has a configured ROM "
                                  f"home; retarget a coined name, or declare "
                                  f"deadstrip-data on the homed spelling")
                    ok = False
                elif len(homes_for) != 1:
                    errors.append(f"{source}: {symbol} retargets to {coined}, which "
                                  f"needs exactly one configured ROM home")
                    ok = False
                elif not str(entry.get("module") or ""):
                    errors.append(f"{source}: {symbol} is declared compiler-only data "
                                  f"but this entry declares no module, so its claimed "
                                  f"ranges cannot be compared against a ROM home")
                    ok = False
                elif declared is None:
                    errors.append(f"{source}: {symbol} retarget must name "
                                  f"canonical_module and canonical_address")
                    ok = False
                elif declared == "bad":
                    ok = False
                else:
                    module, addr = homes_for[0]
                    module = RL.normalize_module(module)
                    claimed = _claimed_range(entry, module, addr)
                    if claimed:
                        errors.append(f"{source}: {coined}'s ROM home {module}:0x{addr:08x} "
                                      f"falls inside this entry's own {claimed}; a range the "
                                      f"source claims must be built, not discarded")
                        ok = False
                if ok:
                    data.append(symbol)
                    retarget.append({"symbol": symbol, "canonical_symbol": coined,
                                     "proof": proof})
            elif disposition == "deadstrip-data":
                if not str(entry.get("module") or ""):
                    # Fail closed. The licence is that the home lies outside every
                    # range this entry claims -- an entry with no module of its own
                    # would clear that test vacuously, for every address in the ROM.
                    errors.append(f"{source}: {symbol} is declared compiler-only data "
                                  f"but this entry declares no module, so its claimed "
                                  f"ranges cannot be compared against a ROM home")
                elif not homes.get(symbol):
                    errors.append(f"{source}: {symbol} is declared compiler-only data "
                                  f"but has no configured ROM home; a homeless object "
                                  f"is a plain deadstrip")
                else:
                    inside = [(m, a, _claimed_range(entry, m, a))
                              for m, a in homes[symbol]]
                    inside = [(m, a, r) for m, a, r in inside if r]
                    if inside:
                        m, a, r = inside[0]
                        errors.append(f"{source}: {symbol}'s ROM home {m}:0x{a:08x} "
                                      f"falls inside this entry's own {r}; a range the "
                                      f"source claims must be built, not discarded")
                    else:
                        data.append(symbol)
            elif (disposition == "deadstrip"
                  and symbol[:4] in ("_ZTI", "_ZTS", "_ZTV")):
                # A plain ``deadstrip`` is the ONE disposition never compared
                # against the cartridge: ``deadstrip-data`` reaches pol["data"]
                # and ``deadstrip-duplicate`` reaches ``expect``; this reaches
                # neither, and OI.derive_deadstrip simply zeroes the words.
                #
                # The guard below only fires when a home is configured, and a
                # COINED class name has none.  ``homes`` is keyed on the
                # spelling in symbols.txt, while an _ZTI/_ZTS record is a
                # LENGTH-PREFIXED mangled string, so a coined name misses on
                # both the prefix and the body.  That miss reads as "the ROM
                # has no such record" -- false for every coined class -- and
                # romdata_check.verify_data_symbol then returns UNNAMED/0
                # bytes, so the romData ratchet does not move either.  Silent
                # coverage loss, which is why every gate stays green.
                errors.append(f"{source}: {symbol} is an RTTI/vtable record "
                              f"banked as a plain deadstrip, which is never "
                              f"compared against the cartridge. If the class "
                              f"carries a coined name, rename it to the "
                              f"cartridge's RTTI spelling so the row resolves "
                              f"as deadstrip-data; if the ROM genuinely has no "
                              f"such record, drop the row. Do not reword the "
                              f"reason -- the reason is not what is checked")
            elif disposition == "deadstrip" and homes.get(symbol):
                errors.append(f"{source}: {symbol} has configured ROM home(s) "
                              f"{homes[symbol]}; declare it deadstrip-duplicate (a "
                              f"function) or deadstrip-data (an object) and prove the "
                              f"body, or drop the policy")
            wanted.append(symbol)
        out[source] = {"deadstrip": wanted, "expect": expect, "data": data,
                       "homes": dup_homes}
        if canonical:
            out[source]["canonical"] = canonical
        if retarget:
            out[source]["retarget"] = retarget
    if errors:
        raise BuildError("compiler-only policy", 1, "\n".join(errors))
    return out


def intact_tu_policies(enrolled=None, manifest=None):
    """Manifest entries admitted to the normal build as one intact compiler object.

    This is deliberately opt-in.  A non-text manifest is not enough: the entry must
    be promoted, request ``production_mode: intact-object``, and carry a successful
    ordinary scratch link proving every claimed range, all modules, and the full ROM.
    The compile path re-runs the exact object/data/relocation checks on every raw object;
    this admission record prevents an unverified research manifest from selecting the
    policy in the first place.
    """
    data = TUM.load() if manifest is None else manifest
    active_counts = None if enrolled is None else collections.Counter(
        str(rel).replace("\\", "/") for rel in enrolled)
    out, errors = {}, []
    for entry in data.get("entries", []):
        if entry.get("production_mode") != "intact-object":
            continue
        source = str(entry.get("promoted_source")
                     or entry.get("source", "")).replace("\\", "/")
        label = entry.get("id", source or "<unknown>")
        if active_counts is not None and active_counts[source] != 1:
            if entry.get("status") == "promoted":
                errors.append(f"{label}: promoted intact-object source {source!r} is "
                              f"enrolled {active_counts[source]} time(s), expected exactly 1")
            continue
        if not source.startswith("src/"):
            errors.append(f"{label}: intact-object policy has no production src/ path")
            continue
        if source in out:
            errors.append(f"{source}: intact-object policy is declared by multiple entries")
            continue
        if entry.get("status") != "promoted":
            errors.append(f"{label}: enrolled intact-object entry is not promoted")
        section_rows = entry.get("sections", [])
        if not isinstance(section_rows, list):
            errors.append(f"{label}: intact-object section claims must be a list")
            section_rows = []
        try:
            IB.prefix_policies(entry)
            for row in section_rows:
                if isinstance(row, dict):
                    IB.terminal_policy(row)
        except (KeyError, TypeError, ValueError) as exc:
            errors.append(f"{label}: invalid initialized boundary policy: {exc}")
        section_names = {row.get("name") for row in section_rows
                         if isinstance(row, dict) and isinstance(row.get("name"), str)}
        if ".text" not in section_names or not (section_names - {".text"}):
            errors.append(f"{label}: intact-object policy needs .text and non-text claims")
        mapped_sections = [
            f"{row.get('name')} -> {row.get('module_section')}"
            for row in section_rows if isinstance(row, dict)
            and row.get("module_section", row.get("name")) != row.get("name")]
        if mapped_sections:
            errors.append(f"{label}: intact-object input-section retargeting is not "
                          f"implemented: {', '.join(mapped_sections)}")
        # The manifest field names of tubuild._SECTION_SYMBOL_FIELDS, same reason.
        owned_fields = ("rodata", "init", "ctor", "data", "bss",
                        "exception", "exceptix")
        if any(isinstance(entry.get(field), list)
               and any(isinstance(row, dict) and row.get("storage_alias")
                       for row in entry[field])
               for field in owned_fields):
            errors.append(f"{label}: automatic intact-object storage aliases are not "
                          "supported until baseline bootstrapping is non-circular")
        linkcheck = (entry.get("verification") or {}).get("linkcheck") or {}
        phases = linkcheck.get("phases") or {}
        # `data-verified` is the same ordinary link with nothing to rewrite: the raw
        # object already owned exactly its manifest ranges, so tubuild's classifier
        # had no scratch rewrite to name. The ROM and range checks below still apply.
        if linkcheck.get("result") not in ("scratch-data-verified", "data-verified"):
            errors.append(f"{label}: intact-object policy needs scratch-data-verified "
                          "or data-verified ordinary link evidence")
        for phase in ("delink", "lcf", "compile", "link", "checkModules", "rom"):
            if phases.get(phase) is not True:
                errors.append(f"{label}: intact-object proof phase {phase} is not green")
        if linkcheck.get("symbolCheckNewVsBaseline") != []:
            errors.append(f"{label}: intact-object proof has new or unknown symbol errors")
        recorded_errors = linkcheck.get("symbolCheckErrors")
        baseline_errors = linkcheck.get("symbolCheckBaselineErrors")
        if not isinstance(recorded_errors, list):
            errors.append(f"{label}: intact-object proof has no symbol-error inventory")
        if not isinstance(baseline_errors, list):
            errors.append(f"{label}: intact-object proof has no baseline symbol-error "
                          "inventory")
        if (isinstance(recorded_errors, list) and isinstance(baseline_errors, list)
                and sorted(set(recorded_errors)) != sorted(set(baseline_errors))):
            errors.append(f"{label}: intact-object proof's symbol errors differ from its "
                          "baseline inventory")
        ranges = linkcheck.get("tuRanges") or []
        expected_ranges = []
        seen_sections = set()
        named_routes, routing_errors = DSR.routes(entry)
        errors.extend(f"{label}: {error}" for error in routing_errors)
        route_names = {row["name"] for row in named_routes}
        for row in section_rows:
            try:
                name = row["name"]
                start, end = int(row["start"], 16), int(row["end"], 16)
            except (KeyError, TypeError, ValueError):
                errors.append(f"{label}: intact-object manifest has an invalid section claim")
                continue
            # Duplicated from tubuild._TU_SECTION_NAMES on purpose: tubuild imports
            # this module, so the dependency cannot run the other way. Widen both.
            if not isinstance(name, str):
                errors.append(f"{label}: intact-object manifest has an invalid section name")
                continue
            if (name not in (".text", ".rodata", ".init", ".ctor", ".data", ".bss",
                             ".exception", ".exceptix") and name not in route_names) \
                    or start >= end:
                errors.append(f"{label}: intact-object manifest has unsupported/invalid "
                              f"section claim {name!r}")
            if name in seen_sections:
                errors.append(f"{label}: intact-object manifest repeats section {name}")
            seen_sections.add(name)
            expected_ranges.append((name, start, end))
        ordered_ranges = sorted(expected_ranges, key=lambda row: (row[1], row[2]))
        if any(left[2] > right[1]
               for left, right in zip(ordered_ranges, ordered_ranges[1:])):
            errors.append(f"{label}: intact-object manifest section claims overlap")
        proved_ranges = []
        ranges_exact = bool(ranges)
        for row in ranges:
            try:
                key = (row["section"], int(row["start"], 16), int(row["end"], 16))
            except (KeyError, TypeError, ValueError):
                ranges_exact = False
                continue
            proved_ranges.append(key)
            if key[0] == ".bss":
                ranges_exact = ranges_exact and row.get("comparison") == \
                    "NOBITS -- symbol/module gates"
            else:
                ranges_exact = ranges_exact and row.get("differingBytes") == 0
        if (not ranges_exact or sorted(proved_ranges) != sorted(expected_ranges)
                or len(proved_ranges) != len(expected_ranges)):
            errors.append(f"{label}: intact-object proof does not show every current "
                          "manifest range exact")
        rom = linkcheck.get("rom") or {}
        sha = rom.get("sha256")
        if not isinstance(sha, str) or not re.fullmatch(r"[0-9a-fA-F]{64}", sha):
            errors.append(f"{label}: intact-object proof has no full-ROM SHA-256")
        if rom.get("matchesStockRom") is not True:
            errors.append(f"{label}: intact-object proof does not show the full ROM "
                          "identical to stock")
        out[source] = entry
    proof_shas = {
        (((entry.get("verification") or {}).get("linkcheck") or {}).get("rom") or {})
        .get("sha256") for entry in out.values()
    }
    if len(proof_shas) > 1:
        errors.append("promoted intact-object entries disagree on the stock ROM SHA-256")
    symbol_inventories = {
        tuple(((entry.get("verification") or {}).get("linkcheck") or {})
              .get("symbolCheckErrors") or []) for entry in out.values()
    }
    if len(symbol_inventories) > 1:
        errors.append("promoted intact-object entries disagree on the allowed symbol-error "
                      "inventory")
    if errors:
        raise BuildError("intact TU policy", 1, "\n".join(errors))
    return out


def _definition_symbols(rel, rows):
    """Collapse owned records only for one exact legacy outer-owner alias shape.

    Some ROM functions contain independently named entry points.  The concrete case
    is ``src/unnamed/arm9/01ff/func_01ff97d8.c``: one 0xb6c outer function owns the complete range while
    four nonzero function records partition its interior.  Those records are useful
    address/ownership aliases, but mwcc emits only the outer definition.  Treating the
    five records as a consolidated TU would make the exact object fail with four
    invented missing-definition errors.

    There is exactly one safe exception to "every nonzero record needs a definition":
    the legacy source's filename stem names one candidate whose interval fully contains
    every other candidate interval.  That is direct evidence that the file's declared
    outer function owns nested address aliases, so only the outer definition is asked
    of the object.

    No widest-range or overlap heuristic is used.  A promoted TU filename does not name
    a function, and a stem owner beside any disjoint member is not the legacy alias-owner
    shape; both return every ROM-ordered record so ``isolate_many`` fails closed if the
    object does not define them.
    """
    return SP.definition_symbols(rel, rows)


def retarget_text_section(obj, section=".init"):
    """Rename an object's `.text` section header to `section`, in place.

    Only the section-header string is touched. `.text` and `.init` are both five
    bytes, so the entry is overwritten where it sits and nothing in the file moves.
    That matters: rewriting the ELF would risk perturbing the very bytes this build
    exists to compare against the ROM.

    Safe because mwccarm's .shstrtab stores `.text` as its own entry rather than as a
    suffix of `.rela.text` -- they sit at distinct offsets -- so the overwrite cannot
    corrupt the relocation section's name. `.rela.text` keeps its own name and finds
    its target through sh_info, a section index, which is unaffected.

    Idempotent: an object already carrying `section` is left alone, so a cache entry
    written before this existed gets corrected rather than served stale.
    """
    import io
    from elftools.elf.elffile import ELFFile

    raw = bytearray(obj.read_bytes())
    elf = ELFFile(io.BytesIO(bytes(raw)))
    names = [s.name for s in elf.iter_sections()]
    if section in names:
        return False                          # already retargeted
    # Renaming the FIRST .text and returning is only correct while there is exactly
    # one. A multi-.text object -- any C++ destructor -- would get an arbitrary one
    # renamed, and dsd's `File.o(.init)` selector would then place whichever section
    # that happened to be. No .init candidate compiles to more than one .text today;
    # this fails loudly on the day one does rather than mislinking it.
    if len([n for n in names if n == ".text"]) > 1:
        raise RuntimeError(f"{obj}: {names.count('.text')} .text sections; "
                           f"cannot retarget to {section} unambiguously")
    base = elf.get_section(elf["e_shstrndx"]).header["sh_offset"]
    want = b".text\x00"
    for s in elf.iter_sections():
        if s.name != ".text":
            continue
        off = base + s.header["sh_name"]
        if bytes(raw[off:off + len(want)]) != want:
            raise RuntimeError(f"{obj}: .shstrtab entry at {off} is not '.text'")
        raw[off:off + len(section)] = section.encode()
        obj.write_bytes(bytes(raw))
        return True
    return False


def _empty_table(rel, obj):
    """Refuse a resource-table object that is too small to hold its bytes.

    The tracked source is a placeholder. A compile that linked that placeholder
    produces an object of a few hundred bytes and an undefined symbol at the
    stock link. The real objects start at about 1.6KB.
    """
    import cartridge_resources as CART
    if str(rel).replace("\\", "/") not in CART.BY_REL:
        return None
    try:
        size = pathlib.Path(obj).stat().st_size
    except OSError:
        return f"{rel}: missing object"
    if size < 1000:
        return f"{rel}: object is {size} bytes"
    return None


def compile_one(rel, vers=None, cache=None, init_srcs=None, syms=None, build_root=None,
                data_sink=None, prebuilt=None, compiler_only=None, intact_tus=None):
    """Compile one enrolled source file to the object path dsd's objects.txt names.

    Returns (rel, error-or-None, outcome), where outcome is how the object was
    obtained: "hit" straight from the cache, "miss" compiled and stored,
    "uncacheable" compiled but not storable, "tu-derived" copied from the
    manifest-backed partitioned-TU preparation, or "error" failed to compile.
    See rombuild_cache for why a hit reproduces the compile exactly.

    `build_root` must match the config's `build_path`, because that is what dsd's
    generated objects.txt names -- it defaults to this repository's `build/`, the
    only value the production build ever uses.
    """
    src = REPO / rel
    norm = str(rel).replace("\\", "/")
    import cartridge_resources as CART
    # The tracked file is a placeholder. Fill every table before this compile
    # reads it; the process restores the placeholders at exit.
    if norm in CART.BY_REL:
        CART.install()
    obj = (pathlib.Path(build_root) if build_root else BUILD) / pathlib.Path(rel).with_suffix(".o")
    obj.parent.mkdir(parents=True, exist_ok=True)
    if prebuilt is not None:
        source = pathlib.Path(prebuilt)
        if not source.is_file():
            return rel, f"prepared TU object is missing: {source}", "error"
        obj.write_bytes(source.read_bytes())
        return rel, None, "tu-derived"
    version = (vers or {}).get(pathlib.Path(rel).stem, VERSION)
    flags = CFLAGS
    # .cpp is C++. A .c file is C++ only when its first line is //cpp.
    try:
        if source_is_cpp(src, src.read_text(encoding="utf-8")):
            flags = flags.replace("-lang c99", "-lang c++")
    except OSError:
        pass

    exe = MW / version / "mwccarm.exe"
    key = (cache.source_key(rel, version, flags, exe, source_path=src)
           if cache and cache.enabled else None)
    if key is not None:
        deps = cache.manifest(key)
        if deps is not None and cache.fetch(cache.object_key(key, deps), obj):
            err = _retarget(obj, rel, init_srcs)
            if err:
                return rel, f"retarget: {err}", "error"
            err = _isolate(obj, rel, syms, data_sink, compiler_only, intact_tus)
            if err:
                return rel, f"isolate: {err}", "error"
            err = _empty_table(rel, obj)
            if err:
                return rel, err, "error"
            return rel, None, "hit"

    # -MD makes mwccarm write out the headers it actually read, which is what lets the
    # next build rebuild only the files a changed header reaches. It writes that .d
    # into the working directory under the source's name, so misses run in a scratch
    # directory rather than littering (and racing in) the repository root. Neither the
    # flag nor the working directory perturbs the object bytes -- both were verified
    # byte-identical against a plain cwd=REPO compile for C and C++ sources.
    scratch = None
    if key is not None:
        try:
            scratch = tempfile.mkdtemp(dir=str(cache.scratch))
        except OSError:
            key = None  # cache directory went away; compile as if it were disabled
    cmd = [*launcher(), str(exe), *flags.split()]
    if key is not None:
        cmd.append("-MD")
    cmd += ["-i", str(INCLUDE), "-c", str(src), "-o", str(obj)]
    try:
        r = subprocess.run(cmd, capture_output=True, text=True,
                           env=dict(os.environ, LM_LICENSE_FILE=str(LICENSE)),
                           cwd=scratch or REPO)
        if r.returncode != 0 or not obj.is_file():
            detail = "\n".join(s for s in (r.stdout.strip(), r.stderr.strip()) if s)
            return rel, detail[:400], "error"
        # Before caching, so the stored object already carries the right section name
        # and a later hit needs no fixup.
        err = _retarget(obj, rel, init_srcs)
        if err:
            return rel, f"retarget: {err}", "error"
        if key is None:
            err = _isolate(obj, rel, syms, data_sink, compiler_only, intact_tus)
            if err:
                return rel, f"isolate: {err}", "error"
            err = _empty_table(rel, obj)
            return (rel, err, "error") if err else (rel, None, "miss")
        deps = cache.deps_from(scratch)
        if deps is None:
            err = _isolate(obj, rel, syms, data_sink, compiler_only, intact_tus)
            if err:
                return rel, f"isolate: {err}", "error"
            err = _empty_table(rel, obj)
            return (rel, err, "error") if err else (rel, None, "uncacheable")
        # Cache the RAW object, then isolate the working copy. Storing the reduced
        # form instead would bake this transformation into every entry, so any later
        # fix to it would be masked by isolate()'s own idempotence -- which is exactly
        # how the STB_LOPROC bug survived a rebuild and forced SCHEMA 2.
        err = _empty_table(rel, obj)
        if err:
            return rel, err, "error"
        cache.put(key, deps, obj)
        err = _isolate(obj, rel, syms, data_sink, compiler_only, intact_tus)
        return (rel, f"isolate: {err}", "error") if err else (rel, None, "miss")
    finally:
        if scratch:
            shutil.rmtree(scratch, ignore_errors=True)


# The compile phase runs in worker processes, not threads. A warm build is nearly all
# cache hits, and a hit is not a compile: it is _retarget and _isolate rewriting the
# ELF in pure Python, ~90 ms a file across ~2,600 files. Threads serialise all of that
# on the GIL -- the validator measured one busy core out of a three-CPU quota while
# -j6 threads took turns -- so -j bought nothing on exactly the build it runs most.
#
# Each worker gets the read-only inputs once, through the initializer, rather than
# with every file. The ObjectCache is rebuilt per worker instead of shipped: it holds
# a lock, and its writes were already safe across processes (temp file + os.replace).
# Data-check rows come back with each result instead of landing in a shared list, and
# the parent appends them in source order, so romdata output no longer depends on
# which thread happened to finish first.
_WORKER = None


def _worker_init(cache_args, inputs):
    global _WORKER
    _WORKER = (RBK.ObjectCache(*cache_args) if cache_args else None, inputs)


def _worker_compile(job):
    rel, prebuilt = job
    cache, kw = _WORKER
    sink = [] if kw["data_check"] else None
    rel, err, outcome = compile_one(rel, kw["vers"], cache, kw["init_srcs"], kw["syms"],
                                    data_sink=sink, prebuilt=prebuilt,
                                    compiler_only=kw["compiler_only"],
                                    intact_tus=kw["intact_tus"])
    return rel, err, outcome, sink


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("-j", "--jobs", type=int, default=default_jobs())
    ap.add_argument("--profile", choices=RP.PROFILES, default="stock",
                    help="stock (default, verified src only) or mods (intentional divergences)")
    ap.add_argument("--rom-out", default=None,
                    help="output ROM (default build/sm64ds.nds or build/sm64ds-mod.nds)")
    ap.add_argument("--report-json",
                    help="structured report (default follows the selected profile)")
    ap.add_argument("--no-rom", action="store_true", help="stop after linking")
    ap.add_argument("--no-layout-check", action="store_true",
                    help="skip the src/ layout invariant gate (see tools/layout_check.py)")
    ap.add_argument("--no-check", action="store_true",
                    help="skip module/source fidelity analysis; report status is unchecked")
    ap.add_argument("--data-json", help="dump every ROM-data verdict record as JSON")
    ap.add_argument("--data-provenance-requests", metavar="JSON",
                    help="verify requested source data providers and final bytes/layout; "
                         "JSON rows contain module, symbol, source, size (stock profile only)")
    ap.add_argument("--no-data-check", action="store_true",
                    help="skip comparing emitted vtable/RTTI data against the ROM "
                         "(see tools/romdata_check.py); never affects the link")
    ap.add_argument("--arm7-bios", help="passed to dsd rom build if your dump needs it")
    ap.add_argument("--no-cache", action="store_true",
                    help="compile every enrolled file, ignoring the object cache")
    ap.add_argument("--cache-dir", default=os.environ.get("ROMBUILD_CACHE"),
                    help="object cache location (default build/objcache)")
    ap.add_argument("--cache-max-mb", type=int, default=1024,
                    help="prune the object cache back under this size after a build")
    ap.add_argument("--partitioned-tu", action="append", default=[], metavar="TU_ID",
                    help="production-build one partitioned-link-verified manifest TU: "
                         "compile it once, substitute its exact derived text objects, "
                         "and link its licensed reduced non-text object (repeatable)")
    args = ap.parse_args()
    if args.partitioned_tu and args.profile != "stock":
        ap.error("--partitioned-tu currently supports only the stock profile")
    if args.partitioned_tu and args.no_check:
        ap.error("--partitioned-tu cannot be combined with --no-check")
    if args.data_provenance_requests and (args.profile != "stock" or args.no_check):
        ap.error("--data-provenance-requests requires the checked stock profile")

    report_path = pathlib.Path(args.report_json or
                               BUILD / ("rombuild-report.json" if args.profile == "stock"
                                        else "rombuild-mod-report.json"))
    rom_out = args.rom_out or str(BUILD / ("sm64ds.nds" if args.profile == "stock"
                                          else "sm64ds-mod.nds"))
    report = {"schemaVersion": 1, "profile": args.profile, "status": "running",
              "romOut": rom_out, "phases": []}

    def save_report():
        report_path.parent.mkdir(parents=True, exist_ok=True)
        report_path.write_text(json.dumps(report, indent=2) + "\n",
                               encoding="utf-8", newline="\n")

    try:
        try:
            report["dsdTool"] = DSP.check(DSD)
        except DSP.DsdPinError as exc:
            raise BuildError("preflight", 1, str(exc)) from exc
        for tool in (DSD, MW / VERSION / "mwccarm.exe", MW / LD_VERSION / "mwldarm.exe"):
            if not tool.is_file():
                raise BuildError("preflight", 1,
                                 f"missing {tool} - see notes/setup-mwccarm.md")
        if not (REPO / "extracted" / "dsd" / "config.yaml").is_file():
            raise BuildError("preflight", 1,
                             "no extracted ROM - run tools/unpack.py on your own dump first")

        data_provenance_plan = None
        if args.data_provenance_requests:
            import data_provenance_build as DPB
            try:
                data_provenance_plan = DPB.prepare(
                    REPO, BUILD, args.data_provenance_requests,
                    [DSD, MW / LD_VERSION / "mwldarm.exe", *MW.rglob("mwccarm.exe")])
            except (ValueError, OSError) as exc:
                raise BuildError("data provenance preparation", 1, str(exc)) from exc
            report["dataProvenance"] = {
                "status": "not-run", "requests": data_provenance_plan["requests"]}

        # Layout gate, before the compile rather than after: a delinks.txt naming a path
        # with no file there does NOT fail this build. dsd fills that range with retail
        # ROM bytes, so the result is still byte-identical and every check below stays
        # green -- the only trace is the source-built function count quietly dropping.
        # That is the one class of breakage this pipeline cannot self-detect, so it is
        # checked up front where it costs a second instead of a full link.
        if not args.no_layout_check:
            layout = LAY.check()
            report["layout"] = {k: len(v) for k, v in layout.items()}
            if any(layout[c] for c in LAY.ERRORS):
                LAY.print_report(layout, quiet=True)
                raise BuildError("layout", 1,
                                 "src/ layout invariants violated - see tools/layout_check.py. "
                                 "Re-run tools/enroll.py if files moved; add a documented "
                                 "waiver to config/layout-known-issues.txt only if the "
                                 "violation is genuinely pre-existing.")

        import cartridge_resources as CART
        try:
            CART.install()
        except OSError as exc:
            raise BuildError("cartridge resources", 1, str(exc)) from exc

        profile = RP.prepare_profile(args.profile)
        config_root = profile["configRoot"]
        config_yaml = profile["configYaml"]
        tu_prepared = None
        tu_overrides = {}
        if args.partitioned_tu:
            import tu_production as TP
            try:
                tu_prepared = TP.prepare(
                    args.partitioned_tu, config_root,
                    BUILD / "tu-production", jobs=args.jobs)
            except TP.ProductionTuError as exc:
                raise BuildError("partitioned TU preparation", 1, str(exc)) from exc
            tu_overrides = {
                rel.replace("\\", "/"): path
                for rel, path in tu_prepared["overrides"].items()
            }
            report["partitionedTus"] = TP.report_view(tu_prepared)
        report["profileConfig"] = str(config_root.relative_to(REPO))
        report["modReplacements"] = profile["modReplacements"]
        report["modGapFallbacks"] = profile["modGapFallbacks"]
        if data_provenance_plan:
            try:
                DPB.bind_generated_config(data_provenance_plan, config_root)
            except (ValueError, OSError) as exc:
                raise BuildError("data provenance configuration", 1, str(exc)) from exc

        # Gap objects first: delinks.txt drives which ranges dsd carves out for us.
        print(f"profile: {args.profile} ({len(profile['modReplacements'])} mod source replacement(s), "
              f"{len(profile['modGapFallbacks'])} mod-entry gap fallback(s))")
        print("[1/6] dsd delink")
        run([str(DSD), "delink", "-c", str(config_yaml)], "dsd delink",
            quiet_patterns=("No module for relocation",))
        report["phases"].append("dsd delink")

        print("[2/6] dsd lcf")
        run([str(DSD), "lcf", "-c", str(config_yaml)], "dsd lcf")
        report["phases"].append("dsd lcf")
        try:
            report["linkerAlignment"] = LA.verify_lcf(BUILD / "arm9.lcf")
        except ValueError as error:
            raise BuildError("linker alignment policy", 1, str(error)) from error

        # A partitioned TU's delinks name its src_tu/ merged file; widen the allowed
        # source roots so it enrolls like any other complete entry.
        extra_roots = ("src_tu",) if tu_prepared else ()
        srcs = enrolled(config_root, extra_roots=extra_roots)
        vers = versions()
        # Before the first compile: a pin that no longer names a real file has quietly
        # stopped applying, and the only symptom downstream is a few wrong bytes in one
        # module that no per-file check can see.
        pins_applied, pins_inert = audit_version_pins(vers, srcs)
        n_alt = len(pins_applied)
        report["enrolledFiles"] = len(srcs)
        report["alternateToolchainFiles"] = n_alt
        # Named, not just counted. When a module compare disagrees with a per-file
        # check, the first question is which pins actually ran, and a count cannot
        # answer it -- see tools/validate_merge.py:_module_fidelity_detail.
        report["alternateToolchain"] = {
            "applied": {k: vers[k] for k in pins_applied},
            "inertNotEnrolled": {k: vers[k] for k in pins_inert}}
        cache = RBK.ObjectCache(args.cache_dir or (BUILD / "objcache"), REPO,
                                enabled=not args.no_cache)
        init_srcs = init_section_sources()
        syms = enrolled_symbols()
        compiler_only = compiler_only_policies(srcs)
        intact_tus = intact_tu_policies(srcs)
        report["intactTus"] = sorted(entry.get("id", source)
                                     for source, entry in intact_tus.items())
        intact_link_verification = None
        if intact_tus and args.profile == "stock":
            import tu_production as ITP
            try:
                intact_link_verification = ITP.prepare_intact_link_verification(
                    intact_tus, jobs=args.jobs)
            except ITP.ProductionTuError as exc:
                raise BuildError("intact TU link control", 1, str(exc)) from exc
        elif intact_tus:
            # `mods` deliberately permits module/ROM differences. The stock admission
            # proof still governs how each intact source object is prepared, while its
            # final fidelity is judged by rombuild_check's profile-aware allowances.
            # Running retail-exact final gates here would make the documented mods
            # profile impossible as soon as the first intact TU is promoted.
            report["intactTuStockVerification"] = {
                "status": "not-applicable",
                "reason": f"{args.profile} profile permits intentional divergences",
            }
        # Collected during the compile because that is the only point at which the
        # objects still carry the data mwcc emitted -- see _isolate. None switches the
        # measurement off entirely; it never affects what gets linked either way.
        data_sink = None if args.no_data_check else []
        print(f"[3/6] mwccarm: {len(srcs)} enrolled source file(s), -j{args.jobs}"
              + (f" ({n_alt} on an alternate toolchain version)" if n_alt else ""))
        for stem in pins_applied:
            print(f"      pinned {vers[stem]:<12} {stem}")
        for stem in pins_inert:
            print(f"      pinned {vers[stem]:<12} {stem}  (not enrolled - pin inert)")
        failures = []
        outcomes = {}
        if srcs:
            inputs = {"vers": vers, "init_srcs": init_srcs, "syms": syms,
                      "compiler_only": compiler_only, "intact_tus": intact_tus,
                      "data_check": data_sink is not None}
            jobs = [(s, tu_overrides.get(s.replace("\\", "/"))) for s in srcs]
            with concurrent.futures.ProcessPoolExecutor(
                    max_workers=min(args.jobs, len(jobs)), initializer=_worker_init,
                    initargs=((cache.root, cache.repo, cache.enabled), inputs)) as ex:
                for rel, err, outcome, rows in ex.map(_worker_compile, jobs,
                                                      chunksize=8):
                    outcomes[outcome] = outcomes.get(outcome, 0) + 1
                    if rows:
                        data_sink.extend(rows)
                    if err:
                        failures.append((rel, err))
        if failures:
            detail = "\n".join(f"{rel}: {err}" for rel, err in failures[:10])
            raise BuildError("mwccarm", 1, detail)
        report["objectCache"] = cache.summary(outcomes)
        report["objectCache"]["tuDerived"] = outcomes.get("tu-derived", 0)
        if cache.enabled:
            print(f"      {outcomes.get('hit', 0)} reused from cache, "
                  f"{report['objectCache']['compiled']} compiled"
                  + (f", {outcomes.get('tu-derived', 0)} prepared from merged TU(s)"
                     if outcomes.get("tu-derived") else ""))
            if outcomes.get("miss") or outcomes.get("uncacheable"):
                cache.prune(args.cache_max_mb * 1024 * 1024)
        report["phases"].append("mwccarm")

        try:
            boundaries = IB.link_plan(list(intact_tus.values()), BUILD / "objects.txt",
                                      BUILD / "arm9.lcf", config_root)
            report["initializedBoundaries"] = boundaries
            defined_interior = LI.patch(BUILD / "arm9.lcf", BUILD / "objects.txt", config_root,
                                        initialized_prefixes=boundaries["prefixes"])
        except (OSError, KeyError, TypeError, ValueError) as exc:
            raise BuildError("initialized boundary proof", 1, str(exc)) from exc
        if defined_interior:
            print(f"      lcf: defined {len(defined_interior)} interior row(s) at their ROM "
                  f"address ({', '.join(n for n, _a in defined_interior)})")
        data_provenance_snapshot = None
        if data_provenance_plan:
            try:
                data_provenance_snapshot = DPB.before_link(data_provenance_plan)
            except (ValueError, OSError) as exc:
                raise BuildError("data provenance inputs", 1, str(exc)) from exc
        try:
            import halfword_text as HT
            report["halfwordText"] = HT.apply(
                BUILD / "arm9.lcf", BUILD / "objects.txt", config_root)
        except (OSError, ValueError) as exc:
            raise BuildError("halfword text placement", 1, str(exc)) from exc
        if report["halfwordText"]["patchedObjects"]:
            print(f"      halfword: {report['halfwordText']['patchedObjects']} "
                  f"contribution(s) extended to a word boundary")
        print("[4/6] mwldarm")
        run([*launcher(), str(MW / LD_VERSION / "mwldarm.exe"), *LDFLAGS.split(),
             f"@{BUILD / 'objects.txt'}", str(BUILD / "arm9.lcf"),
             "-o", str(BUILD / "final_link.o")], "mwldarm")
        report["phases"].append("mwldarm")
        if data_provenance_plan:
            try:
                proof = DPB.after_link(data_provenance_plan, data_provenance_snapshot)
            except (ValueError, OSError) as exc:
                raise BuildError("data provenance verification", 1, str(exc)) from exc
            report["dataProvenance"] = proof
            if not proof["ok"]:
                raise BuildError("data provenance verification", 1,
                                 json.dumps({"errors": proof.get("errors", []),
                                             "objects": proof["objects"]}, indent=2))
            print(f"      data provenance: {len(proof['objects'])} requested range(s) verified")

        if tu_prepared:
            verification = TP.verify_link(config_yaml, BUILD / "final_link.o", tu_prepared)
            report["partitionedTuLinkVerification"] = verification
            if not verification["ok"]:
                detail = []
                if not verification["modulesOk"]:
                    detail.append("dsd check modules --fail did not pass")
                    detail.extend(_bad_module_lines(verification))
                detail.extend(f"new symbol error: {line}"
                              for line in verification["newSymbolErrors"])
                detail.extend(verification["storageAliasErrors"])
                raise BuildError("partitioned TU link verification", 1,
                                 "\n".join(detail) or "unknown verification failure")
            print("      partitioned TU gates: dsd modules PASS, zero new symbol "
                  "errors, storage aliases exact")
        if intact_link_verification:
            verification = ITP.verify_link(
                config_yaml, BUILD / "final_link.o", intact_link_verification)
            report["intactTuLinkVerification"] = verification
            if not verification["ok"]:
                detail = []
                if not verification["modulesOk"]:
                    replay = verification.get("moduleChecksumReplay") or []
                    detail.append(
                        "dsd check modules --fail did not pass "
                        f"[replay-diag-1: {', '.join(replay) if replay else 'all module hashes replay-match the committed config'}]")
                    detail.extend(_bad_module_lines(verification))
                detail.extend(f"new symbol error: {line}"
                              for line in verification["newSymbolErrors"])
                detail.extend(verification["storageAliasErrors"])
                raise BuildError("intact TU link verification", 1,
                                 "\n".join(detail) or "unknown verification failure")
            print("      intact TU gates: dsd modules PASS, zero new symbol errors, "
                  "storage aliases exact")

        # Fixed-address modules dsd cannot model (multi-region runtime layouts)
        # are built and byte-verified by tools/staticmod.py against the same
        # config/** layout the arm9 modules use. The arm7 binary is the first
        # such module: the verify here is the gate, and because it passes the
        # retail arm7 bytes the ROM packaging carries are exactly the bytes
        # this source builds.
        staticmod_reports = []
        if (REPO / "config" / "arm7" / "config.yaml").is_file():
            import staticmod as SM
            print("      staticmod: arm7")
            try:
                sm_report = SM.build("arm7", jobs=args.jobs)
            except SM.StaticmodError as exc:
                raise BuildError("staticmod arm7", 1, str(exc)) from exc
            staticmod_reports.append(sm_report)
            print("      arm7: 0x%X of 0x%X bytes from source, sha1 verified" %
                  (sm_report["sourceBytes"], sm_report["imageBytes"]))
        report["staticModules"] = staticmod_reports
        report["phases"].append("staticmod")

        if args.no_rom:
            print("[5/6] skipped (--no-rom)")
        else:
            print("[5/6] dsd rom config + rom build")
            run([str(DSD), "rom", "config", "--elf", str(BUILD / "final_link.o"),
                 "--config", str(config_yaml)], "dsd rom config")
            cmd = [str(DSD), "rom", "build", "--config",
                   str(BUILD / "build" / "rom_config.yaml"), "--rom", rom_out]
            if args.arm7_bios:
                cmd += ["--arm7-bios", args.arm7_bios]
            run(cmd, "dsd rom build", quiet_patterns=("Compressing arm9 overlay",))
            print(f"      -> {rom_out}")
            report["phases"].append("dsd rom build")
            rom_path = pathlib.Path(rom_out)
            if not rom_path.is_absolute():
                rom_path = REPO / rom_path
            if rom_path.is_file():
                rom_sha256 = hashlib.sha256(rom_path.read_bytes()).hexdigest()
                report["romArtifact"] = {
                    "path": str(rom_path),
                    "bytes": rom_path.stat().st_size,
                    "sha256": rom_sha256,
                }
                if intact_link_verification:
                    comparison = intact_rom_comparison(
                        rom_sha256, intact_link_verification)
                    report["intactTuRom"] = comparison
                    if not comparison["identical"]:
                        raise BuildError(
                            "intact TU ROM comparison", 1,
                            f"built ROM sha256 {rom_sha256} differs from same-worker "
                            f"independent control {comparison['expectedSha256']}")
                if tu_prepared:
                    expected = tu_prepared["baseline"]["romSha256"]
                    report["partitionedTuRom"] = {
                        "expectedSha256": expected,
                        "actualSha256": rom_sha256,
                        "identical": rom_sha256 == expected,
                    }
                    if rom_sha256 != expected:
                        raise BuildError(
                            "partitioned TU ROM comparison", 1,
                            f"built ROM sha256 {rom_sha256} differs from strict stock "
                            f"control {expected}")

        if args.no_check:
            print("[6/6] skipped (--no-check)")
            report["status"] = "unchecked"
            save_report()
            return 0
        print("[6/6] analyze module and source fidelity")
        analysis = RBC.analyze(config_root, args.profile)
        if data_sink is not None:
            # Folded in before printing, so the composition line can say how much of the
            # data it just called unreachable is nonetheless proven. Reported, never
            # gated: most of the tree fails this today for known modelling reasons, and
            # validate_merge ratchets the verified count instead.
            romdata = RDC.summarize(data_sink)
            report["romData"] = romdata
            if args.data_json:
                # The only way to tell a real data regression from a consolidation
                # collapsing duplicate records -- see RDC.summarize.
                pathlib.Path(args.data_json).write_text(
                    json.dumps(data_sink, indent=1), encoding="utf-8")
            analysis["moduleComposition"]["dataBytesVerified"] = romdata["verifiedBytes"]
        RBC.print_report(analysis)
        if data_sink is not None:
            rd = report["romData"]
            print(f"ROM data from source: {rd['verified']:,} symbol(s) verified, "
                  f"{rd['partial']:,} partial, {rd['differs']:,} differ, "
                  f"{rd['unnamed']:,} unnamed by config"
                  + (f" (from {rd['totalRecords']:,} object records)"
                     if rd.get("totalRecords") else ""))
        report["analysis"] = analysis
        report["status"] = "passed" if analysis["passed"] else "failed"
        save_report()
        return 0 if analysis["passed"] else 1
    except (BuildError, RP.ProfileError) as exc:
        phase = exc.phase if isinstance(exc, BuildError) else "profile"
        output = exc.output if isinstance(exc, BuildError) else str(exc)
        code = exc.returncode if isinstance(exc, BuildError) else 1
        print(f"!! {phase} failed (exit {code})")
        print(output[:4000])
        report["status"] = "error"
        report["failure"] = {"phase": phase, "returncode": code, "output": output[:4000]}
        save_report()
        return 1
    finally:
        import cartridge_resources as CART
        CART.restore()


if __name__ == "__main__":
    sys.exit(main())
