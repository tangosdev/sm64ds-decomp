"""Build the ARM7 binary from arm7/src and check it against arm7/arm7.sha1.

    python arm7/build.py [--base path/to/arm7.bin]

Every row of arm7/swap.txt is a function built from source and linked at its storage
address: .c files with mwccarm 2004/b56, .s files with mwasmarm 1.2/sp2p3. Bytes not
covered by a row (unenrolled NONMATCHING drafts, padding) are copied from the retail
arm7.bin extracted by dsd, the same way the ROM build fills gaps from retail bytes. The
retail image is read from extracted/ and never written into the tree.

A row may carry a trailing ``tu=name`` field. Rows with the same name are members of
one multi-function translation unit: they must name one source, one region and a
contiguous byte range, and the source is compiled and linked exactly once. Rows
without the field keep the original one-function-one-object behavior. Grouped sources
must account for mwccarm's .text input-section order (observed as reverse source
order); arm7/match_one.py reports the linked placement of every member row.

A row may instead carry the bare flag ``data``. The canonical form is now an
owner-placed row such as ``owner=wl_nic var=crc16_table``: no orphan data source is
compiled; the variable must be defined in the owner's genuine code translation unit.
mwccarm emits one ELF input section per variable but reuses the names .rodata/.data,
so after compiling the owner this script rewrites only the target variable's section
header string in place to a compact unique .rNNN/.dNNN name. This is linker-placement
metadata only: instructions, data payloads, relocations, alignments and symbols are
unchanged. The linker script then selects that one variable section at the row while
still selecting the owner object's .text at its code rows. A data row's size covers the
table plus trailing padding; ``. = ALIGN(4)`` after each input reproduces retail
padding. Legacy unowned data rows remain supported as one-table-per-file fallback.

A row may carry the bare flag ``bss`` with the same owner/var metadata. Its first
field is then a runtime address, not image storage: BSS occupies no bytes in the ARM7
image. mwccarm likewise emits one zero-fill input section per variable under the
duplicate name .bss; those sections are renamed in place to compact .bNN names and
selected in a ``>> region`` bss-only output section at exact runtime positions. The
bss rows validate code relocations by their linked addresses but emit no image bytes.
"""
import argparse
import hashlib
import os
import re
import shutil
import subprocess
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO = HERE.parent
BUILD = REPO / "build" / "arm7"

# name: (file offset, length, storage base, link origin)
REGIONS = {
    "crt0": (0x0, 0x168, 0x02380000, 0x02380000),
    "wram": (0x168, 0xDF20, 0x02380168, 0x037F8000),
    "main": (0xE088, 0x16A84, 0x0238E088, 0x027C0000),
    "tail": (0x24B0C, 0x18, 0x023A4B0C, 0x023A4B0C),
}
IMAGE_LEN = 0x24B24

CFLAGS = [
    "-O4,s", "-proc", "arm7tdmi", "-interworking", "-fp", "soft",
    "-enum", "int", "-lang", "c99", "-char", "signed",
]

TU_NAME_RE = re.compile(r"[A-Za-z0-9_]+\Z")


def tools_root():
    env = os.environ.get("ARM7_MW")
    candidates = [Path(env)] if env else []
    candidates.append(REPO / "tools" / "mwccarm")
    for path in candidates:
        if (path / "license.dat").is_file():
            return path
    raise SystemExit("mwccarm tree not found; put it in tools/mwccarm or set ARM7_MW")


def base_image(arg):
    candidates = [Path(arg)] if arg else []
    candidates += [REPO / "extracted" / "dsd" / "arm7" / "arm7.bin", REPO / "extracted" / "arm7.bin"]
    for path in candidates:
        if path.is_file():
            blob = path.read_bytes()
            if len(blob) != IMAGE_LEN:
                raise SystemExit("%s is 0x%X bytes, expected 0x%X" % (path, len(blob), IMAGE_LEN))
            return blob
    raise SystemExit("retail arm7.bin not found; run the dsd extract first or pass --base")


def run(cmd, cwd):
    launcher = os.environ.get("MWCCARM_LAUNCHER") or ("" if os.name == "nt" else "wine")
    if launcher and str(cmd[0]).lower().endswith(".exe"):
        cmd = launcher.split() + list(cmd)
    result = subprocess.run([str(c) for c in cmd], cwd=str(cwd), text=True,
                            stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    if result.returncode != 0:
        print(result.stdout)
        raise SystemExit("command failed (%s): %s" % (result.returncode, " ".join(str(c) for c in cmd)))


def write_words(path, data, label=None):
    if len(data) % 4:
        raise SystemExit("%s length 0x%X is not a multiple of 4" % (path, len(data)))
    lines = [".section .text"]
    if label:
        lines += [".global %s" % label, "%s:" % label]
    for i in range(0, len(data), 4):
        lines.append("\t.word 0x%08X" % int.from_bytes(data[i:i + 4], "little"))
    path.write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")


def swap_error(path, line_no, message):
    raise SystemExit("%s:%d: %s" % (path, line_no, message))


def load_swap(path=None):
    """Read swap rows.

    The first five whitespace-separated fields are the original format:
    storage, size, symbol, source, region. Later fields are key=value metadata
    (the only key currently defined is ``tu``) or the bare flag ``data``, which
    marks the row as a data table: the linker script places the object's
    .rodata/.data sections rather than .text.
    """
    path = Path(path) if path is not None else HERE / "swap.txt"
    rows = []
    for line_no, raw_line in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
        line = raw_line.split("#", 1)[0].strip()
        if not line:
            continue
        fields = line.split()
        if len(fields) < 5:
            swap_error(path, line_no, "expected storage size symbol source region")
        storage, size, symbol, source, region = fields[:5]
        extra = {}
        for field in fields[5:]:
            if "=" not in field:
                if field not in ("data", "bss"):
                    swap_error(path, line_no, "metadata field %r is neither key=value nor 'data'/'bss'" % field)
                if "kind" in extra:
                    swap_error(path, line_no, "metadata flag 'data'/'bss' is repeated")
                extra["kind"] = field
                continue
            key, value = field.split("=", 1)
            if key not in ("tu", "owner", "var"):
                swap_error(path, line_no, "unknown metadata key %r" % key)
            if key in extra:
                swap_error(path, line_no, "metadata key %r is repeated" % key)
            if not value or not TU_NAME_RE.fullmatch(value):
                swap_error(path, line_no, "bad tu name %r" % value)
            extra[key] = value
        if region not in REGIONS:
            swap_error(path, line_no, "unknown region %r" % region)
        try:
            storage_value = int(storage, 16)
            size_value = int(size, 16)
        except ValueError:
            swap_error(path, line_no, "storage and size must be hexadecimal")
        if extra.get("kind") in ("data", "bss"):
            if size_value % 4:
                swap_error(path, line_no, "data/bss row size must be a multiple of 4 (include trailing padding)")
            if storage_value % 4:
                swap_error(path, line_no, "data/bss row address must be a multiple of 4")
            if extra.get("tu"):
                swap_error(path, line_no, "data/bss rows do not group into translation units")
            if extra.get("kind") == "bss" and not extra.get("owner"):
                swap_error(path, line_no, "bss rows require owner=<tu-or-object>")
        rows.append({"storage": storage_value, "size": size_value, "symbol": symbol,
                     "source": HERE / source, "source_text": source, "region": region,
                     "tu": extra.get("tu"), "kind": extra.get("kind", "text"), "line": line_no,
                     "owner": extra.get("owner"), "var": extra.get("var")})
    return rows


def unit_label(unit):
    if unit["tu"]:
        return "tu %s (%s)" % (unit["tu"], unit["rows"][0]["symbol"])
    return unit["rows"][0]["symbol"]


def make_unit(members, tu=None):
    members = sorted(members, key=lambda row: row["storage"])
    first = members[0]
    storage = first["storage"]
    end = members[-1]["storage"] + members[-1]["size"]
    if tu:
        object_name = "tu_" + tu
    else:
        object_name = first["symbol"]
    return {"storage": storage, "size": end - storage, "source": first["source"],
            "source_text": first["source_text"], "region": first["region"],
            "rows": members, "tu": tu, "object": object_name, "kind": first.get("kind", "text")}


def compile_units(rows):
    """Validate rows and coalesce grouped rows into one compile/link unit each.

    Data rows carrying ``owner=`` do not compile a file of their own.  They are
    placement rows for variables in the owner's object and become small
    pseudo-units here, so region_parts still accounts for their exact bytes.
    """
    owned_data = [row for row in rows if row.get("kind") == "data" and row.get("owner")]
    owned_bss = [row for row in rows if row.get("kind") == "bss" and row.get("owner")]
    owned_placements = owned_data + owned_bss

    by_symbol = {}
    for row in rows:
        by_symbol.setdefault(row["symbol"], []).append(row)
    for symbol, members in sorted(by_symbol.items()):
        if len(members) != 1:
            raise SystemExit("symbol %s is named by more than one row (%s)" %
                             (symbol, ", ".join("0x%08X" % row["storage"] for row in members)))

    by_tu = {}
    for row in rows:
        if row["tu"]:
            by_tu.setdefault(row["tu"], []).append(row)

    for tu, members in sorted(by_tu.items()):
        sources = {str(row["source"].resolve()) for row in members}
        regions = {row["region"] for row in members}
        if len(sources) != 1:
            raise SystemExit("tu %s names more than one source: %s" %
                             (tu, ", ".join(row["source_text"] for row in members)))
        if len(regions) != 1:
            raise SystemExit("tu %s spans more than one region: %s" %
                             (tu, ", ".join(sorted(regions))))
        ordered = sorted(members, key=lambda row: row["storage"])
        for left, right in zip(ordered, ordered[1:]):
            left_end = left["storage"] + left["size"]
            if left_end != right["storage"]:
                relation = "overlaps" if left_end > right["storage"] else "has a gap before"
                raise SystemExit("tu %s %s %s at 0x%08X; grouped rows must be contiguous" %
                                 (tu, relation, right["symbol"], right["storage"]))

    by_source = {}
    for row in rows:
        if row in owned_placements:
            continue
        by_source.setdefault(str(row["source"].resolve()), []).append(row)
    for members in sorted(by_source.values(), key=lambda part: part[0]["source_text"]):
        if len(members) == 1:
            continue
        tus = {row["tu"] for row in members}
        if len(tus) != 1 or None in tus:
            raise SystemExit("%s is named by %d rows without one shared tu= field; "
                             "compiling it once per row would duplicate symbols" %
                             (members[0]["source_text"], len(members)))

    units = []
    emitted_tus = set()
    object_names = set()
    for row in rows:
        if row in owned_placements:
            continue
        tu = row["tu"]
        if tu:
            if tu in emitted_tus:
                continue
            emitted_tus.add(tu)
            unit = make_unit(by_tu[tu], tu)
        else:
            unit = make_unit([row])
        if unit["object"] in object_names:
            raise SystemExit("object name %s is used by more than one compile unit" % unit["object"])
        object_names.add(unit["object"])
        units.append(unit)

    owners = {}
    for unit in units:
        owners[unit["object"]] = unit
        if unit["tu"]:
            owners[unit["tu"]] = unit
    for row in owned_placements:
        owner = owners.get(row["owner"])
        if owner is None:
            raise SystemExit("%s row %s names unknown owner %s" % (row["kind"], row["symbol"], row["owner"]))
        if str(owner["source"].resolve()) != str(row["source"].resolve()):
            raise SystemExit("%s row %s owner %s compiles %s, not %s" %
                             (row["kind"], row["symbol"], row["owner"], owner["source_text"], row["source_text"]))
        units.append({"storage": row["storage"], "size": row["size"], "source": row["source"],
                      "source_text": row["source_text"], "region": row["region"], "rows": [row],
                      "tu": None, "object": owner["object"], "kind": row["kind"],
                      "owner": row["owner"], "var": row.get("var") or row["symbol"]})
    return units


def load_syms(defined):
    """Absolute symbols, one `name = 0xADDR` per line; duplicates must agree."""
    syms = {}
    for line in (HERE / "syms.txt").read_text(encoding="utf-8").splitlines():
        line = line.split("#", 1)[0].strip().rstrip(";")
        if not line:
            continue
        name, value = [x.strip() for x in line.split("=")]
        value = int(value, 0)
        if syms.get(name, value) != value:
            raise SystemExit("symbol %s defined twice with different values" % name)
        syms[name] = value
    return {k: v for k, v in sorted(syms.items()) if k not in defined}


def region_parts(data, base, units):
    cuts = sorted((unit["storage"] - base, unit) for unit in units)
    parts, cursor = [], 0
    for off, unit in cuts:
        if off < cursor or off + unit["size"] > len(data):
            raise SystemExit("overlap or out of range at %s" % unit_label(unit))
        parts.append(("gap", data[cursor:off]))
        parts.append(("src", unit))
        cursor = off + unit["size"]
    parts.append(("gap", data[cursor:]))
    return [p for p in parts if not (p[0] == "gap" and len(p[1]) == 0)]


def rename_variable_sections(object_path, variables):
    """Give selected per-variable data sections linker-visible unique names.

    mwccarm already emits one ELF section per variable, but reuses the names
    .rodata/.data for all of them. Rename only the target sections' header
    strings in the object. This is placement metadata: no instruction, data
    payload, relocation, alignment, or symbol byte changes. Compact .rNNN/.dNNN
    names fit in the section-name storage already occupied by .rodata/.data.
    Returns {variable: section-name}.
    """
    import struct

    data = bytearray(object_path.read_bytes())
    if len(data) < 52 or data[:4] != b"\x7fELF" or data[4] != 1 or data[5] != 1:
        raise SystemExit("%s is not a 32-bit little-endian ELF object" % object_path)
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
            if st_name >= len(strs):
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
    for variable in variables:
        secindex = symbols.get(variable)
        if secindex is None:
            # Function-local statics are emitted as name$N by this compiler.
            local_matches = [shndx for name, shndx in symbols.items() if name.startswith(variable + "$")]
            if len(local_matches) == 1:
                secindex = local_matches[0]
        if secindex is None or secindex >= len(sections):
            raise SystemExit("%s does not contain a section for variable %s" % (object_path, variable))
        sec = sections[secindex]
        if sec[0] in used_name_offsets and used_name_offsets[sec[0]] != secindex:
            raise SystemExit("%s section-name storage is shared between input sections" % object_path)
        used_name_offsets[sec[0]] = secindex

        name_at = shstr[4] + sec[0]
        string_end = data.find(0, name_at, shstr[4] + shstr[5])
        if string_end < 0:
            raise SystemExit("%s has a corrupt section-string table" % object_path)
        old = bytes(data[name_at:string_end]).decode("ascii", errors="replace")
        if old not in (".rodata", ".data", ".bss"):
            raise SystemExit("%s variable %s is in unexpected section %s" % (object_path, variable, old))
        serial = counters[old]
        counters[old] += 1
        if old == ".bss":
            if serial > 99:
                raise SystemExit("too many %s sections in %s" % (old, object_path))
            stem = ".b"
            width = 2
        else:
            if serial > 999:
                raise SystemExit("too many %s sections in %s" % (old, object_path))
            stem = ".r" if old == ".rodata" else ".d"
            width = 3
        new = (stem + ("%0*d" % (width, serial))).encode("ascii")
        capacity = string_end - name_at
        if len(new) > capacity:
            raise SystemExit("cannot rename %s to %s in place" % (old, new.decode()))
        data[name_at:string_end] = new + b"\0" * (capacity - len(new))
        result[variable] = new.decode("ascii")
        result_sizes[variable] = sec[5]

    object_path.write_bytes(bytes(data))
    return result, result_sizes


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--base", metavar="ARM7_BIN")
    parser.add_argument("--swap", action="store_true", help="accepted for compatibility; always on")
    parser.add_argument("--swap-file", type=Path,
                        help="read enrollment rows from this file instead of arm7/swap.txt; "
                             "source paths stay relative to arm7/")
    parser.add_argument("--build-dir", type=Path,
                        help="write objects and the image here instead of build/arm7")
    args = parser.parse_args()

    blob = base_image(args.base)
    expect = (HERE / "arm7.sha1").read_text(encoding="utf-8").strip()
    if hashlib.sha1(blob).hexdigest() != expect:
        raise SystemExit("retail arm7.bin does not hash to arm7/arm7.sha1")

    mw = tools_root()
    os.environ["LM_LICENSE_FILE"] = str(mw / "license.dat")
    os.environ.setdefault("MWCIncludes", str(REPO / "include"))
    cc = mw / "2004" / "b56" / "mwccarm.exe"
    asm = mw / "1.2" / "sp2p3" / "mwasmarm.exe"
    ld = mw / "1.2" / "sp2p3" / "mwldarm.exe"
    for tool in (cc, asm, ld):
        if not tool.is_file():
            raise SystemExit("missing " + str(tool))

    build_dir = args.build_dir.resolve() if args.build_dir is not None else BUILD
    if build_dir.exists():
        shutil.rmtree(build_dir)
    build_dir.mkdir(parents=True)

    rows = load_swap(args.swap_file)
    units = compile_units(rows)
    object_data_vars = {}
    for unit in units:
        if unit["kind"] in ("data", "bss") and unit.get("owner"):
            object_data_vars.setdefault(unit["object"] + ".o", []).append(unit["var"])

    objects, lcf_objs = [], {name: [] for name in REGIONS}
    compiled_objects = set()
    object_section_maps = {}
    object_section_sizes = {}
    for region, (off, length, base, _origin) in REGIONS.items():
        data = blob[off:off + length]
        parts = region_parts(data, base, [u for u in units if u["region"] == region and u["kind"] != "bss"])
        for index, (kind, payload) in enumerate(parts):
            if kind == "gap":
                name = "%s_gap_%d" % (region, index)
                label = "_start" if region == "crt0" and index == 0 else None
                write_words(build_dir / (name + ".s"), payload, label)
                run([asm, "-proc", "arm4t", "-o", build_dir / (name + ".o"), build_dir / (name + ".s")], HERE)
                objects.append(name + ".o")
            else:
                name = payload["object"]
                objname = name + ".o"
                src = payload["source"]
                if objname not in compiled_objects:
                    if src.suffix == ".s":
                        run([asm, "-proc", "arm4t", "-o", build_dir / objname, src], HERE)
                    else:
                        run([cc, *CFLAGS, "-c", "-o", build_dir / objname, src], HERE)
                    if objname in object_data_vars:
                        object_section_maps[objname], object_section_sizes[objname] = rename_variable_sections(
                            build_dir / objname, object_data_vars[objname])
                    compiled_objects.add(objname)
                    objects.append(objname)
            entry = {"name": name + ".o", "kind": "text" if kind == "gap" else payload["kind"]}
            if entry["kind"] in ("data", "bss") and kind == "src" and payload.get("owner"):
                entry["section"] = object_section_maps.get(name + ".o", {}).get(payload["var"])
                if entry["section"] is None:
                    raise SystemExit("internal error: no patched variable section for " + payload["var"])
            if entry["kind"] != "bss":
                lcf_objs[region].append(entry)

    defined = {r["symbol"] for r in rows if r["source"].suffix == ".c"}
    defined.update((r.get("var") or r["symbol"]) for r in rows
                   if r.get("kind") in ("data", "bss") and r["source"].suffix == ".c")
    lines = ["MEMORY {"]
    bss_lengths = {"wram": 0x39E4, "main": 0x165C}
    for region, (_off, length, _base, origin) in REGIONS.items():
        mem_length = length + bss_lengths.get(region, 0)
        lines.append("    %s : ORIGIN = 0x%08X, LENGTH = 0x%X > %s.bin" % (region, origin, mem_length, region))
    lines += ["}", "", "SECTIONS {"]
    lines += ["    %s = 0x%08X;" % kv for kv in load_syms(defined).items()]
    lines.append("")
    for region in REGIONS:
        lines.append("    .%s : {" % region)
        for entry in lcf_objs[region]:
            name = entry["name"]
            if entry["kind"] == "data":
                if entry.get("section"):
                    lines.append("        %s(%s)" % (name, entry["section"]))
                else:
                    lines.append("        %s(.rodata)" % name)
                    lines.append("        %s(.data)" % name)
                lines.append("        . = ALIGN(4);")
            else:
                lines.append("        %s(.text)" % name)
        lines.append("        . = ALIGN(4);")
        lines += ["    } > %s" % region, ""]
        bss_units = sorted((u for u in units if u["kind"] == "bss" and u["region"] == region),
                           key=lambda unit: unit["storage"])
        if bss_units:
            lines.append("    .%s.bss : {" % region)
            bss_cursor = REGIONS[region][3] + REGIONS[region][1]
            fill_index = 0
            for unit in bss_units:
                section = object_section_maps.get(unit["object"] + ".o", {}).get(unit["var"])
                if section is None:
                    raise SystemExit("internal error: no patched bss section for " + unit["var"])
                if unit["storage"] < bss_cursor:
                    raise SystemExit("bss row %s at 0x%08X overlaps previous row ending 0x%08X" %
                                     (unit["var"], unit["storage"], bss_cursor))
                if unit["storage"] > bss_cursor:
                    # Gaps must be filled with NOBITS content, not location-counter
                    # skips: a `. = . + N` hole zero-fills, the output section turns
                    # PROGBITS and mwldarm writes those bytes into the region .bin.
                    hole = unit["storage"] - bss_cursor
                    fill_name = "bssfill_%s_%d" % (region, fill_index)
                    fill_index += 1
                    fill_src = build_dir / (fill_name + ".c")
                    fill_src.write_text(
                        "unsigned char %s[0x%X];\n" % (fill_name, hole), encoding="utf-8")
                    run([cc, *CFLAGS, "-c", "-o", build_dir / (fill_name + ".o"), fill_src], HERE)
                    objects.append(fill_name + ".o")
                    lines.append("        %s(.bss)" % (fill_name + ".o"))
                lines.append("        %s(%s)" % (unit["object"] + ".o", section))
                # Row slots are sized to the retail tiling, which is often wider than
                # the variable itself (e.g. a u16 in a 4-byte slot): mwldarm packs
                # input sections contiguously, so without an explicit tail pad every
                # later row would land early by the accumulated slack.
                actual = object_section_sizes.get(unit["object"] + ".o", {}).get(unit["var"], unit["size"])
                if actual > unit["size"]:
                    raise SystemExit("bss variable %s is 0x%X bytes but its row allows only 0x%X" %
                                     (unit["var"], actual, unit["size"]))
                if actual < unit["size"]:
                    tail = unit["size"] - actual
                    fill_name = "bssfill_%s_%d" % (region, fill_index)
                    fill_index += 1
                    fill_src = build_dir / (fill_name + ".c")
                    fill_src.write_text(
                        "unsigned char %s[0x%X];\n" % (fill_name, tail), encoding="utf-8")
                    run([cc, *CFLAGS, "-c", "-o", build_dir / (fill_name + ".o"), fill_src], HERE)
                    objects.append(fill_name + ".o")
                    lines.append("        %s(.bss)" % (fill_name + ".o"))
                bss_cursor = unit["storage"] + unit["size"]
            lines += ["    } >> %s" % region, ""]
    lines.append("}")
    (build_dir / "arm7.lcf").write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")

    run([ld, "-proc", "v4t", "-nostdlib", "-interworking", "-m", "_start", "-nodead",
         "-msgstyle", "gcc", "-o", "arm7.elf", "arm7.lcf", *objects], build_dir)

    image = b""
    for region, (_off, length, _base, _origin) in REGIONS.items():
        part = (build_dir / (region + ".bin")).read_bytes()
        if len(part) != length:
            raise SystemExit("%s.bin is 0x%X, expected 0x%X" % (region, len(part), length))
        image += part
    (build_dir / "arm7.bin").write_bytes(image)
    digest = hashlib.sha1(image).hexdigest()
    built = sum(r["size"] for r in rows if r.get("kind") != "bss")
    if len(units) != len(rows):
        print("rows %d linked as %d objects, 0x%X of 0x%X bytes from source" %
              (len(rows), len(units), built, IMAGE_LEN))
    else:
        print("rows %d, 0x%X of 0x%X bytes from source" % (len(rows), built, IMAGE_LEN))
    print("sha1", digest)
    if digest != expect:
        raise SystemExit("SHA-1 mismatch: got %s expected %s" % (digest, expect))
    print("SHA-1 matches", expect)


if __name__ == "__main__":
    main()
