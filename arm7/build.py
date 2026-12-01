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

A row may instead carry the bare flag ``data``: the source is a C data table rather
than a function, and the linker script places its .rodata/.data input sections instead
of .text. mwccarm emits one section per variable with natural alignment, so data
sources are one table per file and carry __attribute__((aligned(4))) where the natural
alignment is smaller; mwldarm then inserts exactly the zero padding the retail layout
carries (every retail table starts at a multiple of 4). A data row's size covers the
table plus its trailing padding, so rows stay contiguous and gap objects stay a
multiple of 4 bytes. ``. = ALIGN(4)`` at each output section's end emits the padding
after a trailing sub-4 table (Pri2QBit at the end of main).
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
                if field != "data":
                    swap_error(path, line_no, "metadata field %r is neither key=value nor 'data'" % field)
                if "kind" in extra:
                    swap_error(path, line_no, "metadata flag 'data' is repeated")
                extra["kind"] = "data"
                continue
            key, value = field.split("=", 1)
            if key != "tu":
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
        if extra.get("kind") == "data":
            if size_value % 4:
                swap_error(path, line_no, "data row size must be a multiple of 4 (include trailing padding)")
            if storage_value % 4:
                swap_error(path, line_no, "data row storage must be a multiple of 4")
            if extra.get("tu"):
                swap_error(path, line_no, "data rows do not group into translation units")
        rows.append({"storage": storage_value, "size": size_value, "symbol": symbol,
                     "source": HERE / source, "source_text": source, "region": region,
                     "tu": extra.get("tu"), "kind": extra.get("kind", "text"), "line": line_no})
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
    """Validate rows and coalesce grouped rows into one compile/link unit each."""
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
    objects, lcf_objs = [], {name: [] for name in REGIONS}
    object_kind = {}
    for region, (off, length, base, _origin) in REGIONS.items():
        data = blob[off:off + length]
        parts = region_parts(data, base, [u for u in units if u["region"] == region])
        for index, (kind, payload) in enumerate(parts):
            if kind == "gap":
                name = "%s_gap_%d" % (region, index)
                label = "_start" if region == "crt0" and index == 0 else None
                write_words(build_dir / (name + ".s"), payload, label)
                run([asm, "-proc", "arm4t", "-o", build_dir / (name + ".o"), build_dir / (name + ".s")], HERE)
            else:
                name = payload["object"]
                src = payload["source"]
                if src.suffix == ".s":
                    run([asm, "-proc", "arm4t", "-o", build_dir / (name + ".o"), src], HERE)
                else:
                    run([cc, *CFLAGS, "-c", "-o", build_dir / (name + ".o"), src], HERE)
                object_kind[name + ".o"] = payload["kind"]
            objects.append(name + ".o")
            lcf_objs[region].append(name + ".o")

    defined = {r["symbol"] for r in rows if r["source"].suffix == ".c"}
    lines = ["MEMORY {"]
    for region, (_off, length, _base, origin) in REGIONS.items():
        lines.append("    %s : ORIGIN = 0x%08X, LENGTH = 0x%X > %s.bin" % (region, origin, length, region))
    lines += ["}", "", "SECTIONS {"]
    lines += ["    %s = 0x%08X;" % kv for kv in load_syms(defined).items()]
    lines.append("")
    for region in REGIONS:
        lines.append("    .%s : {" % region)
        for name in lcf_objs[region]:
            if object_kind.get(name) == "data":
                lines.append("        %s(.rodata)" % name)
                lines.append("        %s(.data)" % name)
            else:
                lines.append("        %s(.text)" % name)
        lines.append("        . = ALIGN(4);")
        lines += ["    } > %s" % region, ""]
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
    built = sum(r["size"] for r in rows)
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
