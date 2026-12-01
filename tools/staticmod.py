"""Build a fixed-address multi-region module from source, driven by config/<mod>/.

dsd's module model is one contiguous load image per module, delinked and lcf-generated
by the dsd binary itself. Some modules do not fit that model and never will: the ARM7
binary is one ROM blob whose pieces run at disjoint runtime addresses (its crt0 copies
the wram and main segments out to their execution addresses at boot), so cross-
references resolve to runtime addresses that no single contiguous link origin can
express. This tool is the general builder for that shape: a fixed-address module laid
out as an ordered list of regions, each with a file offset in the image, a storage
base and a runtime link origin.

It reads the same config formats as the arm9 pipeline:

  config/<mod>/config.yaml   region table, image metadata, toolchain pins
  config/<mod>/delinks.txt   enrollment: file entries with section ranges
  config/<mod>/symbols.txt   names for functions, data, bss and absolute aliases

and reproduces what dsd does for arm9, in-repo:

  carve   every image byte range not enrolled from source becomes a gap object
          carrying the retail bytes verbatim (the same role as dsd delink).
  compile every `complete` file entry's source exactly once, mwccarm for .c,
          mwasmarm for .s.
  place   generate one linker script: enrolled .text spans in address order
          interleaved with the gaps, owner-placed .rodata/.data variables at
          their exact rows, .bss variables in a NOBITS output section tiled at
          their exact runtime positions.
  link    mwldarm once, then concatenate the region binaries in file order and
          byte-compare the result against the retail image.

All addresses in delinks.txt and symbols.txt are RUNTIME addresses, the same
convention as config/arm9. The runtime<->storage translation is derived from the
region table in config.yaml, never duplicated anywhere else.

Owner-placed data and bss
-------------------------
A file entry may carry .rodata/.data/.bss rows beside its .text rows. Each such row
places exactly one variable -- the one whose symbols.txt row starts at the range
start (or the variable named by a trailing `var:name` key when the emitted name
differs, e.g. a static that collides across TUs) -- at that exact address. mwccarm
emits one ELF input section per variable but reuses the names .rodata/.data/.bss,
so after compiling, only the target sections' header strings are rewritten in place
to compact unique .rNNN/.dNNN/.bNN names. This is linker-placement metadata only:
instructions, data payloads, relocations, alignments and symbols are unchanged.

Variables the entry does NOT place stay inside the compiled object but are never
selected by the linker script; references to them resolve against the absolute
aliases in symbols.txt, which is how retail bytes and source-built bytes share one
link.

Usage:
    python tools/staticmod.py arm7                 # build + verify the arm7 static module
    python tools/staticmod.py arm7 --no-verify     # build, skip byte compare
    python tools/staticmod.py arm7 -j 16           # parallel compiles
"""
import argparse
import concurrent.futures
import hashlib
import os
import pathlib
import re
import shutil
import struct
import subprocess
import sys

REPO = pathlib.Path(__file__).resolve().parent.parent
MW = REPO / "tools" / "mwccarm"
LICENSE = MW / "license.dat"
INCLUDE = REPO / "include"

CC_VERSION = "2004/b56"
AS_VERSION = "1.2/sp2p3"
LD_VERSION = "1.2/sp2p3"


class StaticmodError(RuntimeError):
    pass


def fail(msg):
    raise StaticmodError(msg)


def load_config(modroot):
    """Parse config/<mod>/config.yaml without depending on key order."""
    import yaml
    path = modroot / "config.yaml"
    if not path.is_file():
        fail("missing %s" % path)
    with path.open(encoding="utf-8") as fh:
        cfg = yaml.safe_load(fh)
    for key in ("module", "image", "regions", "compile", "link"):
        if key not in cfg:
            fail("%s: missing key %r" % (path, key))
    regions = {}
    order = []
    for row in cfg["regions"]:
        name = row["name"]
        regions[name] = {
            "offset": int(str(row["offset"]), 0),
            "length": int(str(row["length"]), 0),
            "storage": int(str(row["storage"]), 0),
            "runtime": int(str(row["runtime"]), 0),
            "bss": int(str(row.get("bss", 0)), 0),
        }
        order.append(name)
    cfg["regions"] = regions
    cfg["region_order"] = order
    return cfg


ENTRY_RE = re.compile(r"^(\S+):\s*$")
SEC_RE = re.compile(
    r"^\s+(\.\S+)\s+start:0x([0-9a-fA-F]+)\s+end:0x([0-9a-fA-F]+)(?:\s+var:(\S+))?\s*$")


def load_entries(modroot):
    """config/<mod>/delinks.txt file entries that carry `complete`.

    Returns [{source, rows:[{sec, start, end, var}]}] in file order. Rows of the
    module-level header (before the first entry) are ignored: placement truth is
    the region table in config.yaml, and the header rows are documentation.
    """
    path = modroot / "delinks.txt"
    entries = []
    cur, body = None, []
    def flush():
        nonlocal cur, body
        if cur is None:
            return
        rows = []
        complete = False
        for line in body:
            if line.strip() == "complete":
                complete = True
                continue
            m = SEC_RE.match(line)
            if m:
                rows.append({"sec": m.group(1), "start": int(m.group(2), 16),
                             "end": int(m.group(3), 16), "var": m.group(4)})
        if complete:
            entries.append({"source": cur, "rows": rows})
        cur, body = None, []
    for raw in path.read_text(encoding="utf-8").splitlines():
        if not raw.strip():
            continue
        if raw[0].isspace():
            if cur is not None:
                body.append(raw.rstrip())
            continue
        flush()
        m = ENTRY_RE.match(raw.strip())
        cur = m.group(1) if m else None
        body = []
    flush()
    return entries


SYM_RE = re.compile(r"^(\S+)\s+kind:(\S+)\s+addr:0x([0-9a-fA-F]+)")


def load_symbols(modroot):
    """{name: (kind, addr)} from config/<mod>/symbols.txt."""
    out = {}
    for line in (modroot / "symbols.txt").read_text(encoding="utf-8").splitlines():
        m = SYM_RE.match(line.strip())
        if m:
            out[m.group(1)] = (m.group(2), int(m.group(3), 16))
    return out


def region_of(cfg, addr, end=None):
    """The region whose runtime span contains [addr, end). bss tail included."""
    end = addr if end is None else end
    for name in cfg["region_order"]:
        r = cfg["regions"][name]
        if r["runtime"] <= addr and end <= r["runtime"] + r["length"] + r["bss"]:
            return name
    return None


def storage_offset(cfg, region, runtime_addr):
    """File offset in the image for a runtime address inside a region's image span."""
    r = cfg["regions"][region]
    return r["offset"] + (runtime_addr - r["runtime"])


def run(cmd, cwd, what):
    launcher = os.environ.get("MWCCARM_LAUNCHER", "").split()
    if launcher and str(cmd[0]).lower().endswith(".exe"):
        cmd = launcher + [str(c) for c in cmd]
    r = subprocess.run([str(c) for c in cmd], cwd=str(cwd), text=True,
                       stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                       env=dict(os.environ, LM_LICENSE_FILE=str(LICENSE), MWCIncludes=str(INCLUDE)))
    if r.returncode != 0:
        print(r.stdout)
        fail("%s failed (exit %s): %s" % (what, r.returncode, " ".join(str(c) for c in cmd)))


def compile_source(src, obj, flags, asproc, scratch, includes=()):
    """Compile or assemble one source to obj. Returns an error string or None."""
    cc = MW / CC_VERSION / "mwccarm.exe"
    masm = MW / AS_VERSION / "mwasmarm.exe"
    obj.parent.mkdir(parents=True, exist_ok=True)
    incs = []
    for inc in includes:
        incs += ["-i", str(REPO / inc)]
    try:
        if src.suffix == ".s":
            run([masm, "-proc", asproc, "-o", obj, src], scratch, "mwasmarm")
        else:
            run([cc, *flags.split(), *incs, "-c", "-o", obj, src], scratch, "mwccarm")
    except StaticmodError as exc:
        return str(exc)
    return None


def rename_variable_sections(object_path, variables):
    """Give selected per-variable data sections linker-visible unique names.

    mwccarm already emits one ELF section per variable, but reuses the names
    .rodata/.data/.bss for all of them. Rename only the target sections' header
    strings in the object. This is placement metadata: no instruction, data
    payload, relocation, alignment, or symbol byte changes. Compact
    .rNNN/.dNNN/.bNN names fit in the section-name storage already occupied by
    .rodata/.data/.bss. Returns ({variable: section-name}, {variable: size}).
    """
    data = bytearray(object_path.read_bytes())
    if len(data) < 52 or data[:4] != b"\x7fELF" or data[4] != 1 or data[5] != 1:
        fail("%s is not a 32-bit little-endian ELF object" % object_path)
    shoff = struct.unpack_from("<I", data, 0x20)[0]
    shentsize = struct.unpack_from("<H", data, 0x2E)[0]
    shnum = struct.unpack_from("<H", data, 0x30)[0]
    shstrndx = struct.unpack_from("<H", data, 0x32)[0]
    sections = [struct.unpack_from("<IIIIIIIIII", data, shoff + i * shentsize) for i in range(shnum)]
    shstr = sections[shstrndx]

    symbols = {}
    for sec in sections:
        if sec[1] != 2 or not sec[9] or sec[6] >= len(sections):
            continue
        strsec = sections[sec[6]]
        strs = data[strsec[4]:strsec[4] + strsec[5]]
        for index in range(sec[5] // sec[9]):
            at = sec[4] + index * sec[9]
            st_name, _value, _size, _info, _other, st_shndx = struct.unpack_from("<IIIBBH", data, at)
            if st_shndx == 0 or st_shndx >= 0xFF00 or st_name >= len(strs):
                continue
            end = strs.find(b"\0", st_name)
            if end >= 0:
                name = strs[st_name:end].decode("utf-8", errors="replace")
                if name:
                    symbols[name] = st_shndx

    result = {}
    result_sizes = {}
    counters = {".rodata": 0, ".data": 0, ".bss": 0}
    used_name_offsets = {}
    if len(set(variables)) != len(variables):
        fail("%s: duplicate owner-placed variable(s) requested" % object_path)
    for variable in variables:
        secindex = symbols.get(variable)
        if secindex is None:
            # Function-local statics are emitted as name$N by this compiler.
            local_matches = [shndx for name, shndx in symbols.items() if name.startswith(variable + "$")]
            if len(local_matches) == 1:
                secindex = local_matches[0]
        if secindex is None or secindex >= len(sections):
            fail("%s does not contain a section for variable %s" % (object_path, variable))
        sec = sections[secindex]
        if sec[0] in used_name_offsets and used_name_offsets[sec[0]] != secindex:
            fail("%s section-name storage is shared between input sections" % object_path)
        used_name_offsets[sec[0]] = secindex

        name_at = shstr[4] + sec[0]
        string_end = data.find(0, name_at, shstr[4] + shstr[5])
        if string_end < 0:
            fail("%s has a corrupt section-string table" % object_path)
        old = bytes(data[name_at:string_end]).decode("ascii", errors="replace")
        if old not in (".rodata", ".data", ".bss"):
            fail("%s variable %s is in unexpected section %s" % (object_path, variable, old))
        serial = counters[old]
        counters[old] += 1
        if old == ".bss":
            if serial > 99:
                fail("too many %s sections in %s" % (old, object_path))
            stem = ".b"
            width = 2
        else:
            if serial > 999:
                fail("too many %s sections in %s" % (old, object_path))
            stem = ".r" if old == ".rodata" else ".d"
            width = 3
        new = (stem + ("%0*d" % (width, serial))).encode("ascii")
        capacity = string_end - name_at
        if len(new) > capacity:
            fail("cannot rename %s to %s in place" % (old, new.decode()))
        data[name_at:string_end] = new + b"\0" * (capacity - len(new))
        result[variable] = new.decode("ascii")
        result_sizes[variable] = sec[5]

    object_path.write_bytes(bytes(data))
    return result, result_sizes


def write_words(path, data, label=None):
    if len(data) % 4:
        fail("%s length 0x%X is not a multiple of 4" % (path, len(data)))
    lines = [".section .text"]
    if label:
        lines += [".global %s" % label, "%s:" % label]
    for i in range(0, len(data), 4):
        lines.append("\t.word 0x%08X" % int.from_bytes(data[i:i + 4], "little"))
    path.write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")


def build(mod, build_dir=None, jobs=8, verify=True, blob_override=None):
    """Build config/<mod> into build/<mod>/ and byte-verify against the retail image.

    Returns a report dict; raises StaticmodError on any failure.
    """
    modroot = REPO / "config" / mod
    cfg = load_config(modroot)
    build_dir = pathlib.Path(build_dir) if build_dir else REPO / "build" / mod
    image = cfg["image"]
    blob = blob_override
    if blob is None:
        retail = REPO / image["retail"]
        if not retail.is_file():
            fail("retail image %s not found" % retail)
        blob = retail.read_bytes()
    want_len = int(str(image["length"]), 0)
    if len(blob) != want_len:
        fail("retail image is 0x%X bytes, expected 0x%X" % (len(blob), want_len))
    expect_sha1 = str(image.get("sha1", "")).strip()
    if expect_sha1 and hashlib.sha1(blob).hexdigest() != expect_sha1:
        fail("retail image does not hash to the config.yaml sha1")

    entries = load_entries(modroot)
    symbols = load_symbols(modroot)
    if not entries:
        fail("%s enrolls no complete sources" % (modroot / "delinks.txt"))

    flags = str(cfg["compile"]["flags"])
    asproc = str(cfg["compile"].get("asproc", "arm4t"))
    entry = str(cfg["link"].get("entry", "_start"))
    ldproc = str(cfg["link"].get("proc", "v4t"))

    if build_dir.exists():
        shutil.rmtree(build_dir)
    build_dir.mkdir(parents=True)

    # ---- normalize rows: assign every row to its region, validate containment ----
    # units: one per file entry. rows carry sec/start/end/var/region.
    units = []
    for ent in entries:
        source = ent["source"]
        src = REPO / source
        if not src.is_file():
            fail("%s enrolled by %s does not exist" % (source, modroot / "delinks.txt"))
        rows = []
        for row in ent["rows"]:
            sec = row["sec"]
            kind = {".text": "text", ".rodata": "data", ".data": "data",
                    ".bss": "bss"}.get(sec)
            if kind is None:
                fail("%s: unsupported section %r in static module enrollment" % (source, sec))
            if row["end"] <= row["start"]:
                fail("%s: empty or inverted row %s 0x%08x-0x%08x" %
                     (source, sec, row["start"], row["end"]))
            region = region_of(cfg, row["start"], row["end"])
            if region is None:
                fail("%s: row %s 0x%08x-0x%08x is inside no region" %
                     (source, sec, row["start"], row["end"]))
            if kind != "bss" and row["end"] > cfg["regions"][region]["runtime"] + cfg["regions"][region]["length"]:
                fail("%s: row escapes its region's image span" % source)
            rows.append(dict(row, kind=kind, region=region))
        text_rows = [r for r in rows if r["kind"] == "text"]
        if len(text_rows) > 1:
            fail("%s: has %d .text rows; a compile unit's .text can only be placed once" %
                 (source, len(text_rows)))
        units.append({"source": source, "src": src, "rows": rows,
                      "object": pathlib.Path(source).stem + ".o"})

    names = [u["object"] for u in units]
    if len(set(names)) != len(names):
        dupes = sorted(n for n in set(names) if names.count(n) > 1)
        fail("object name(s) used by more than one compile unit: %s" % ", ".join(dupes))

    # variable binding: row -> variable name. Default is the symbols.txt row whose
    # address equals the range start; var: overrides it for colliding statics.
    by_addr = {}
    for name, (kind, addr) in symbols.items():
        by_addr.setdefault(addr, []).append((kind, name))
    for unit in units:
        for row in unit["rows"]:
            if row["kind"] not in ("data", "bss"):
                continue
            if row["var"]:
                continue
            cands = [nm for kind, nm in by_addr.get(row["start"], [])
                     if kind.startswith("data") or kind == "bss"]
            if len(cands) != 1:
                fail("%s row 0x%08x: symbols.txt names %d data/bss symbols at the "
                     "range start, need exactly one (or a var: key)" %
                     (unit["source"], row["start"], len(cands)))
            row["var"] = cands[0]

    # ---- compile every unit once (parallel; subprocesses release the GIL) ----
    errors = []
    includes = [str(x) for x in cfg["compile"].get("include", [])]
    def job(unit):
        obj = build_dir / unit["object"]
        return unit, compile_source(unit["src"], obj, flags, asproc, build_dir, includes)
    with concurrent.futures.ThreadPoolExecutor(max_workers=max(1, jobs)) as ex:
        for unit, err in ex.map(job, units):
            if err:
                errors.append("%s: %s" % (unit["source"], err))
    if errors:
        fail("compile failed:\n" + "\n".join(errors[:10]))

    # ---- owner-placed sections: rename per-variable input sections in the objects ----
    object_vars = {}
    for unit in units:
        variables = [row["var"] for row in unit["rows"] if row["kind"] in ("data", "bss")]
        if variables:
            object_vars[unit["object"]] = variables
    object_section_maps = {}
    object_section_sizes = {}
    for objname, variables in object_vars.items():
        object_section_maps[objname], object_section_sizes[objname] = \
            rename_variable_sections(build_dir / objname, variables)

    # ---- carve the gaps and lay out each region ----
    objects = []          # every object handed to the linker, in creation order
    lcf_objs = {name: [] for name in cfg["region_order"]}
    masm = MW / AS_VERSION / "mwasmarm.exe"
    cc = MW / CC_VERSION / "mwccarm.exe"
    unit_objects = {u["object"]: u for u in units}

    for region in cfg["region_order"]:
        r = cfg["regions"][region]
        data = blob[r["offset"]:r["offset"] + r["length"]]
        # enrolled image rows in this region, sorted by runtime position
        placed = []
        for unit in units:
            for row in unit["rows"]:
                if row["region"] == region and row["kind"] in ("text", "data"):
                    placed.append((row["start"], row["end"], unit, row))
        placed.sort(key=lambda t: t[0])
        # validate non-overlap and translate to file offsets
        cuts = []
        cursor_rt = r["runtime"]
        for start, end, unit, row in placed:
            if start < cursor_rt:
                fail("%s: rows overlap at 0x%08x in region %s" % (unit["source"], start, region))
            cursor_rt = end
            off = start - r["runtime"]
            cuts.append((off, end - start, unit, row))
        # walk the region emitting gaps and source parts in order
        parts = []
        cursor = 0
        for off, length, unit, row in cuts:
            if off + length > len(data):
                fail("%s: row 0x%08x escapes region %s image" % (unit["source"], row["start"], region))
            if off > cursor:
                parts.append(("gap", data[cursor:off]))
            parts.append(("src", (unit, row, length)))
            cursor = off + length
        if cursor < len(data):
            parts.append(("gap", data[cursor:]))

        # a compile unit's .text is placed once per unit, not once per row: validate
        # that the rows referencing one object never ask for two positions of the
        # same input sections. text rows of one unit must be disjoint from its data rows.
        for index, (kind, payload) in enumerate(parts):
            if kind == "gap":
                name = "%s_gap_%d" % (region, index)
                label = "_start" if region == cfg["region_order"][0] and index == 0 else None
                write_words(build_dir / (name + ".s"), payload, label)
                run([masm, "-proc", asproc, "-o", build_dir / (name + ".o"),
                     build_dir / (name + ".s")], build_dir, "mwasmarm")
                objects.append(name + ".o")
                lcf_objs[region].append({"name": name + ".o", "kind": "text"})
            else:
                unit, row, length = payload
                objname = unit["object"]
                if row["kind"] == "text":
                    lcf_objs[region].append({"name": objname, "kind": "text"})
                else:
                    section = object_section_maps.get(objname, {}).get(row["var"])
                    if section is None:
                        fail("internal error: no patched variable section for " + row["var"])
                    lcf_objs[region].append({"name": objname, "kind": "data", "section": section})
                if objname not in objects:
                    objects.append(objname)

    # ---- absolute aliases: symbols.txt rows no enrolled object defines ----
    defined = set()
    for unit in units:
        for row in unit["rows"]:
            if row["kind"] in ("data", "bss"):
                defined.add(row["var"])
            else:
                # every function symbol inside the enrolled text span is defined
                # by the unit's object (multi-function spans own their interior).
                for name, (kind, addr) in symbols.items():
                    if kind.startswith("function") and row["start"] <= addr < row["end"]:
                        defined.add(name)
    absolutes = sorted((name, addr) for name, (kind, addr) in symbols.items()
                       if name not in defined)

    # ---- generate the linker script ----
    lines = ["MEMORY {"]
    for region in cfg["region_order"]:
        r = cfg["regions"][region]
        lines.append("    %s : ORIGIN = 0x%08X, LENGTH = 0x%X > %s.bin" %
                     (region, r["runtime"], r["length"] + r["bss"], region))
    lines += ["}", "", "SECTIONS {"]
    lines += ["    %s = 0x%08X;" % kv for kv in absolutes]
    lines.append("")
    bss_fill = [0]  # single counter, appended objects must be unique
    for region in cfg["region_order"]:
        lines.append("    .%s : {" % region)
        for ent in lcf_objs[region]:
            if ent["kind"] == "data":
                lines.append("        %s(%s)" % (ent["name"], ent["section"]))
                lines.append("        . = ALIGN(4);")
            else:
                lines.append("        %s(.text)" % ent["name"])
        lines.append("        . = ALIGN(4);")
        lines += ["    } > %s" % region, ""]

        # bss rows of the region, tiled at exact runtime positions in a NOBITS
        # output section. bss occupies no image bytes; it exists so that code
        # relocations against zero-fill variables resolve to the right addresses.
        bss_rows = []
        for unit in units:
            for row in unit["rows"]:
                if row["kind"] == "bss" and row["region"] == region:
                    bss_rows.append((row["start"], row["end"], unit, row))
        bss_rows.sort(key=lambda t: t[0])
        if bss_rows:
            lines.append("    .%s.bss : {" % region)
            r = cfg["regions"][region]
            bss_cursor = r["runtime"] + r["length"]
            for start, end, unit, row in bss_rows:
                section = object_section_maps.get(unit["object"], {}).get(row["var"])
                if section is None:
                    fail("internal error: no patched bss section for " + row["var"])
                if start < bss_cursor:
                    fail("bss row %s at 0x%08X overlaps previous row ending 0x%08X" %
                         (row["var"], start, bss_cursor))
                if start > bss_cursor:
                    # Gaps must be filled with NOBITS content, not location-counter
                    # skips: a `. = . + N` hole zero-fills, the output section turns
                    # PROGBITS and mwldarm writes those bytes into the region .bin.
                    hole = start - bss_cursor
                    fill_name = "bssfill_%d" % bss_fill[0]
                    bss_fill[0] += 1
                    fill_src = build_dir / (fill_name + ".c")
                    fill_src.write_text("unsigned char %s[0x%X];\n" % (fill_name, hole),
                                        encoding="utf-8")
                    run([cc, *flags.split(), "-c", "-o", build_dir / (fill_name + ".o"),
                         fill_src], build_dir, "mwccarm")
                    objects.append(fill_name + ".o")
                    lines.append("        %s(.bss)" % (fill_name + ".o"))
                lines.append("        %s(%s)" % (unit["object"], section))
                # Row slots are sized to the retail tiling, which is often wider
                # than the variable itself (a u16 in a 4-byte slot): mwldarm packs
                # input sections contiguously, so without an explicit tail pad
                # every later row would land early by the accumulated slack.
                actual = object_section_sizes.get(unit["object"], {}).get(row["var"],
                                                                          end - start)
                if actual > end - start:
                    fail("bss variable %s is 0x%X bytes but its row allows only 0x%X" %
                         (row["var"], actual, end - start))
                if actual < end - start:
                    tail = end - start - actual
                    fill_name = "bssfill_%d" % bss_fill[0]
                    bss_fill[0] += 1
                    fill_src = build_dir / (fill_name + ".c")
                    fill_src.write_text("unsigned char %s[0x%X];\n" % (fill_name, tail),
                                        encoding="utf-8")
                    run([cc, *flags.split(), "-c", "-o", build_dir / (fill_name + ".o"),
                         fill_src], build_dir, "mwccarm")
                    objects.append(fill_name + ".o")
                    lines.append("        %s(.bss)" % (fill_name + ".o"))
                bss_cursor = end
            lines += ["    } >> %s" % region, ""]
    lines.append("}")
    (build_dir / (mod + ".lcf")).write_text("\n".join(lines) + "\n",
                                            encoding="utf-8", newline="\n")

    # ---- link ----
    ld = MW / LD_VERSION / "mwldarm.exe"
    run([ld, "-proc", ldproc, "-nostdlib", "-interworking", "-m", entry, "-nodead",
         "-msgstyle", "gcc", "-o", mod + ".elf", mod + ".lcf", *objects], build_dir, "mwldarm")

    # ---- concatenate the region binaries in file order, verify ----
    image_out = b""
    for region in cfg["region_order"]:
        r = cfg["regions"][region]
        part = (build_dir / (region + ".bin")).read_bytes()
        if len(part) != r["length"]:
            fail("%s.bin is 0x%X, expected 0x%X" % (region, len(part), r["length"]))
        image_out += part
    (build_dir / (mod + ".bin")).write_bytes(image_out)
    digest = hashlib.sha1(image_out).hexdigest()

    enrolled_bytes = 0
    for unit in units:
        for row in unit["rows"]:
            if row["kind"] in ("text", "data"):
                enrolled_bytes += row["end"] - row["start"]
    report = {
        "module": mod,
        "imageBytes": len(image_out),
        "sourceBytes": enrolled_bytes,
        "sha1": digest,
        "expectedSha1": expect_sha1,
        "units": len(units),
    }
    if verify:
        diffs = sum(1 for a, b in zip(image_out, blob) if a != b)
        diffs += abs(len(image_out) - len(blob))
        report["differingBytes"] = diffs
        report["verified"] = diffs == 0
        if expect_sha1 and digest != expect_sha1:
            report["verified"] = False
        if not report["verified"]:
            first = next((i for i, (a, b) in enumerate(zip(image_out, blob)) if a != b), None)
            fail("static module %s does not reproduce the retail image: %d differing "
                 "byte(s), first at file offset 0x%X (sha1 %s, expected %s)" %
                 (mod, diffs, first or 0, digest, expect_sha1))
    else:
        report["verified"] = None
    return report


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("module", help="config/<module> to build")
    ap.add_argument("-j", "--jobs", type=int, default=min(16, os.cpu_count() or 8))
    ap.add_argument("--no-verify", action="store_true", help="skip the byte compare")
    ap.add_argument("--build-dir", type=pathlib.Path)
    args = ap.parse_args()
    try:
        report = build(args.module, build_dir=args.build_dir, jobs=args.jobs,
                       verify=not args.no_verify)
    except StaticmodError as exc:
        print("!! staticmod: %s" % exc, file=sys.stderr)
        return 1
    print("staticmod %(module)s: %(units)d units, 0x%(sourceBytes)X of 0x%(imageBytes)X "
          "bytes from source" % report)
    print("sha1", report["sha1"])
    if report.get("verified"):
        print("SHA-1 matches", report["expectedSha1"])
    return 0


if __name__ == "__main__":
    sys.exit(main())
