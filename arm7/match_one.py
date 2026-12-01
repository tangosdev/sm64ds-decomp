"""Compile, link and byte-compare one enrolled ARM7 source against retail arm7.bin."""
import argparse
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

# This is arm7/build.py; the script directory is sys.path[0] when run normally.
import build as arm7_build

HERE = Path(__file__).resolve().parent
REPO = HERE.parent
REGIONS = arm7_build.REGIONS
CFLAGS = arm7_build.CFLAGS

MAP_ROW_RE = re.compile(r"^\s*([0-9A-Fa-f]{8})\s+([0-9A-Fa-f]{8})\s+\.(?:text|rodata|data)\s+(\S+)\s+\(")


def run(cmd, cwd):
    launcher = os.environ.get("MWCCARM_LAUNCHER") or ("" if os.name == "nt" else "wine")
    if launcher and str(cmd[0]).lower().endswith(".exe"):
        cmd = launcher.split() + [str(x) for x in cmd]
    r = subprocess.run([str(x) for x in cmd], cwd=str(cwd), text=True,
                       stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    if r.returncode:
        sys.stdout.write(r.stdout)
        raise SystemExit("command failed (%s): %s" % (r.returncode, " ".join(map(str, cmd))))
    return r.stdout


def rows(path=None):
    return arm7_build.load_swap(path)


def runtime(storage, region):
    off, _length, base, origin = REGIONS[region]
    return origin + storage - base


def load_syms(exclude):
    syms = {}
    for line in (HERE / "syms.txt").read_text().splitlines():
        line = line.split("#", 1)[0].strip().rstrip(";")
        if not line:
            continue
        name, value = [x.strip() for x in line.split("=")]
        if name not in exclude:
            syms[name] = int(value, 0)
    return syms


def tools():
    env = os.environ.get("ARM7_MW")
    root = Path(env) if env else REPO / "tools" / "mwccarm"
    return root, root / "2004" / "b56" / "mwccarm.exe", root / "1.2" / "sp2p3" / "mwasmarm.exe", root / "1.2" / "sp2p3" / "mwldarm.exe"


def row_matches(row, key):
    hexkeys = {format(row["storage"], "x"), "0x" + format(row["storage"], "x"),
               format(row["storage"], "08x"), "0x" + format(row["storage"], "08x")}
    source_text = row["source_text"].replace("\\", "/").lower()
    return key in hexkeys or key in {row["symbol"].lower(), Path(source_text).name.lower(), source_text}


def select_units(units, key):
    key = key.lower()
    if key.startswith("tu="):
        key = key[3:]
    matches = []
    for unit in units:
        keys = {unit["object"].lower()}
        if unit["tu"]:
            keys.add(unit["tu"].lower())
        if key in keys or any(row_matches(row, key) for row in unit["rows"]):
            matches.append(unit)
    return matches


def synthetic_unit(storage, size, symbol, source_text, region):
    row = {"storage": storage, "size": size, "symbol": symbol,
           "source": HERE / source_text, "source_text": source_text,
           "region": region, "tu": None, "line": 0}
    return arm7_build.make_unit([row])


def elf_symbols(path):
    """Return ELF32 little-endian symbol binding information for a mwcc object."""
    data = path.read_bytes()
    if len(data) < 52 or data[:4] != b"\x7fELF" or data[4] != 1 or data[5] != 1:
        return {}
    shoff = struct.unpack_from("<I", data, 0x20)[0]
    shentsize = struct.unpack_from("<H", data, 0x2E)[0]
    shnum = struct.unpack_from("<H", data, 0x30)[0]
    if not shoff or not shentsize:
        return {}
    sections = []
    for index in range(shnum):
        at = shoff + index * shentsize
        if at + 40 > len(data):
            return {}
        sections.append(struct.unpack_from("<IIIIIIIIII", data, at))

    result = {}
    for section in sections:
        _name, sh_type, _flags, _addr, offset, size, link, _info, _align, entsize = section
        if sh_type != 2 or not entsize or link >= len(sections):
            continue
        string_section = sections[link]
        strings = data[string_section[4]:string_section[4] + string_section[5]]
        for index in range(size // entsize):
            at = offset + index * entsize
            if at + 16 > len(data):
                break
            st_name, st_value, st_size, st_info, _st_other, st_shndx = struct.unpack_from("<IIIBBH", data, at)
            if st_name >= len(strings):
                continue
            end = strings.find(b"\0", st_name)
            if end < 0:
                continue
            name = strings[st_name:end].decode("utf-8", errors="replace")
            if name:
                result[name] = {"bind": st_info >> 4, "type": st_info & 0xF,
                                "size": st_size, "value": st_value, "section": st_shndx}
    return result


def parse_map(path):
    symbols = {}
    if not path.is_file():
        return symbols
    for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
        match = MAP_ROW_RE.match(line)
        if match:
            address, _size, symbol = match.groups()
            symbols.setdefault(symbol, int(address, 16))
    return symbols


def choose_entry(unit, object_path):
    symbols = elf_symbols(object_path)
    for row in unit["rows"]:
        if symbols.get(row["symbol"], {}).get("bind") in (1, 2):
            return row["symbol"]
    return ""


def verify_unit(unit, all_rows, blob, keep):
    storage, size, region = unit["storage"], unit["size"], unit["region"]
    target = blob[storage - 0x02380000:storage - 0x02380000 + size]
    mw, cc, masm, ld = tools()
    os.environ["LM_LICENSE_FILE"] = str(mw / "license.dat")
    os.environ.setdefault("MWCIncludes", str(REPO / "include"))
    tmp = Path(tempfile.mkdtemp(prefix="arm7match-"))
    try:
        obj = tmp / (unit["object"] + ".o")
        src = unit["source"]
        if src.suffix == ".s":
            run([masm, "-proc", "arm4t", "-o", obj, src], HERE)
        else:
            run([cc, *CFLAGS, "-c", "-o", obj, src], HERE)

        selected = {row["symbol"] for row in unit["rows"]}
        syms = load_syms(selected)
        # In the full link these symbols come from the other enrolled objects.
        # Reconstruct the same absolute destinations for a one-object link. Symbols
        # defined by a grouped object are excluded as a set, so same-TU calls are
        # resolved inside that object rather than redirected to absolute aliases.
        for row in all_rows:
            if row["symbol"] not in selected and row["symbol"] not in syms:
                syms[row["symbol"]] = runtime(row["storage"], row["region"])

        origin = runtime(storage, region)
        entry = choose_entry(unit, obj)
        if unit.get("kind") == "data":
            variables = sorted({row.get("var") or row["symbol"] for row in unit["rows"]})
            if any(row.get("owner") for row in unit["rows"]):
                renamed = arm7_build.rename_variable_sections(obj, variables)
                section_lines = "".join("        %s(%s)\n        . = ALIGN(4);\n" % (obj.name, renamed[var]) for var in variables)
            else:
                section_lines = "        %s(.rodata)\n        %s(.data)\n        . = ALIGN(4);\n" % (obj.name, obj.name)
        else:
            section_lines = "        %s(.text)\n        . = ALIGN(4);\n" % obj.name
        lcf = tmp / "one.lcf"
        lcf.write_text("MEMORY {\n    one : ORIGIN = 0x%08X, LENGTH = 0x10000 > one.bin\n}\n\nSECTIONS {\n%s\n\n    .one : {\n%s    } > one\n}\n" % (
            origin, "".join("    %s = 0x%08X;\n" % kv for kv in sorted(syms.items())), section_lines), encoding="utf-8", newline="\n")
        run([ld, "-proc", "v4t", "-nostdlib", "-interworking", "-m", entry, "-nodead", "-map",
             "-msgstyle", "gcc", "-o", "one.elf", "one.lcf", obj.name], tmp)
        got = (tmp / "one.bin").read_bytes()
        map_symbols = parse_map(tmp / "one.elf.xMAP")

        n = min(len(got), len(target))
        diffs = [i for i in range(n) if got[i] != target[i]]
        label = arm7_build.unit_label(unit)
        print("%s target 0x%X linked 0x%X common-diff-bytes %d" % (label, len(target), len(got), len(diffs)))
        if len(got) != len(target):
            print("length differs by %+d bytes" % (len(got) - len(target)))
        if diffs:
            print("first diffs:", " ".join("0x%X:%02X/%02X" % (i, got[i], target[i]) for i in diffs[:32]))

        placements = []
        placements_ok = True
        for row in unit["rows"]:
            expected = runtime(row["storage"], row["region"])
            actual = map_symbols.get(row["symbol"])
            ok = actual == expected
            placements_ok = placements_ok and ok
            placements.append((row, expected, actual, ok))

        if unit["tu"] or len(unit["rows"]) > 1:
            print("grouped TU %s: %d rows, storage span 0x%08X..0x%08X" %
                  (unit["tu"], len(unit["rows"]), storage, storage + size))
            for row, expected, actual, ok in placements:
                row_off = row["storage"] - storage
                row_end = row_off + row["size"]
                row_got = got[row_off:row_end]
                row_target = target[row_off:row_end]
                row_n = min(len(row_got), len(row_target))
                row_diffs = sum(1 for i in range(row_n) if row_got[i] != row_target[i])
                row_diffs += abs(len(row_got) - len(row_target))
                where = "0x%08X" % actual if actual is not None else "missing"
                print("  %-16s bytes %-5s row-diff-bytes %-4d placed %s expected 0x%08X%s" %
                      (row["symbol"], "0x%X" % row["size"], row_diffs, where, expected,
                       "" if ok else "  ORDER/PLACEMENT"))
        else:
            for row, expected, actual, ok in placements:
                if not ok:
                    where = "0x%08X" % actual if actual is not None else "missing"
                    print("placement %s, expected 0x%08X" % (where, expected))

        matched = len(diffs) == 0 and len(got) == len(target) and placements_ok
        if keep:
            print("kept", tmp)
            tmp = None
        if matched:
            print("MATCH")
            return 0
        return 1
    finally:
        if tmp is not None:
            shutil.rmtree(tmp, ignore_errors=True)


def fallback_unenrolled(key):
    # Unenrolled near-miss drafts still carry their exact target in nearmiss/db.jsonl.
    try:
        storage = int(key, 16)
    except ValueError:
        storage = 0
    for candidate in (HERE / "src").glob("*.c"):
        if key.lower() in {candidate.name.lower(), candidate.stem.lower()}:
            storage = int(candidate.stem, 16)
            break
    if not storage:
        return None

    symbol = "fn_%08X" % storage
    source = "src/%08X.c" % storage
    want = None
    db = REPO / "nearmiss" / "db.jsonl"
    if db.is_file():
        import json
        for line in db.read_text(errors="ignore").splitlines():
            try:
                rec = json.loads(line)
            except ValueError:
                continue
            if rec.get("module") == "arm7" and rec.get("name") == symbol:
                want = int(rec["size"])
                break
    if want is None:
        raise SystemExit("no enrolled row or nearmiss size for %r" % key)
    for region, (_off, length, base, _origin) in REGIONS.items():
        if base <= storage < base + length:
            return synthetic_unit(storage, want, symbol, source, region)
    return None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("key", help="storage hex, symbol, source basename, or grouped tu=name")
    ap.add_argument("--base")
    ap.add_argument("--keep", action="store_true")
    ap.add_argument("--swap-file", type=Path,
                    help="read enrollment rows from this file instead of arm7/swap.txt; "
                         "source paths stay relative to arm7/")
    args = ap.parse_args()

    all_rows = rows(args.swap_file)
    units = arm7_build.compile_units(all_rows)
    matches = select_units(units, args.key)
    if len(matches) == 0:
        unit = fallback_unenrolled(args.key)
        if unit is not None:
            matches = [unit]
    if len(matches) != 1:
        raise SystemExit("expected one row or grouped TU for %r, got %d" % (args.key, len(matches)))
    unit = matches[0]

    candidates = [Path(args.base)] if args.base else []
    candidates += [REPO / "extracted" / "dsd" / "arm7" / "arm7.bin", REPO / "extracted" / "arm7.bin"]
    for candidate in candidates:
        if candidate.is_file():
            blob = candidate.read_bytes()
            break
    else:
        raise SystemExit("retail arm7.bin not found; pass --base or provide extracted/")
    return verify_unit(unit, all_rows, blob, args.keep)


if __name__ == "__main__":
    sys.exit(main())
