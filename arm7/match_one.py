"""Compile, link and byte-compare one enrolled ARM7 source against retail arm7.bin."""
import argparse
import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO = HERE.parent
REGIONS = {
    "crt0": (0x0, 0x168, 0x02380000, 0x02380000),
    "wram": (0x168, 0xDF20, 0x02380168, 0x037F8000),
    "main": (0xE088, 0x16A84, 0x0238E088, 0x027C0000),
    "tail": (0x24B0C, 0x18, 0x023A4B0C, 0x023A4B0C),
}
CFLAGS = [
    "-O4,s", "-proc", "arm7tdmi", "-interworking", "-fp", "soft",
    "-enum", "int", "-lang", "c99", "-char", "signed",
]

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

def rows():
    out = []
    for line in (HERE / "swap.txt").read_text().splitlines():
        line = line.split("#", 1)[0].strip()
        if line:
            storage, size, symbol, source, region = line.split()[:5]
            out.append((int(storage, 16), int(size, 16), symbol, source, region))
    return out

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

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("key", help="storage hex, symbol, or source basename")
    ap.add_argument("--base")
    ap.add_argument("--keep", action="store_true")
    args = ap.parse_args()
    matches = []
    for row in rows():
        storage, size, symbol, source, region = row
        key = args.key.lower()
        hexkeys = {format(storage, "x"), "0x" + format(storage, "x"), format(storage, "08x"), "0x" + format(storage, "08x")}
        if key in hexkeys or key in {symbol.lower(), Path(source).name.lower(), source.lower()}:
            matches.append(row)
    if len(matches) == 0:
        # Unenrolled near-miss drafts still carry their exact target in nearmiss/db.jsonl.
        try:
            storage = int(args.key, 16)
        except ValueError:
            storage = 0
            for candidate in (HERE / "src").glob("*.c"):
                if args.key.lower() in {candidate.name.lower(), candidate.stem.lower()}:
                    storage = int(candidate.stem, 16)
                    break
        if storage:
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
                raise SystemExit("no enrolled row or nearmiss size for %r" % args.key)
            for region, (_off, length, base, _origin) in REGIONS.items():
                if base <= storage < base + length:
                    matches.append((storage, want, symbol, source, region))
                    break
    if len(matches) != 1:
        raise SystemExit("expected one row for %r, got %d" % (args.key, len(matches)))
    storage, size, symbol, source, region = matches[0]
    src = HERE / source
    candidates = [Path(args.base)] if args.base else []
    candidates += [REPO / "extracted" / "dsd" / "arm7" / "arm7.bin", REPO / "extracted" / "arm7.bin"]
    for candidate in candidates:
        if candidate.is_file():
            blob = candidate.read_bytes()
            break
    else:
        raise SystemExit("retail arm7.bin not found; pass --base or provide extracted/")
    target = blob[storage - 0x02380000:storage - 0x02380000 + size]
    mw, cc, masm, ld = tools()
    os.environ["LM_LICENSE_FILE"] = str(mw / "license.dat")
    os.environ.setdefault("MWCIncludes", str(REPO / "include"))
    tmp = Path(tempfile.mkdtemp(prefix="arm7match-"))
    try:
        obj = tmp / (symbol + ".o")
        if src.suffix == ".s":
            run([masm, "-proc", "arm4t", "-o", obj, src], HERE)
        else:
            run([cc, *CFLAGS, "-c", "-o", obj, src], HERE)
        syms = load_syms({symbol})
        # In the full link these symbols come from the other enrolled objects.
        # Reconstruct the same absolute destinations for a one-object link.
        for row_storage, _row_size, row_symbol, _row_source, row_region in rows():
            if row_symbol != symbol and row_symbol not in syms:
                syms[row_symbol] = runtime(row_storage, row_region)
        origin = runtime(storage, region)
        lcf = tmp / "one.lcf"
        lcf.write_text("MEMORY {\n    one : ORIGIN = 0x%08X, LENGTH = 0x10000 > one.bin\n}\n\nSECTIONS {\n%s\n\n    .one : {\n        %s(.text)\n    } > one\n}\n" % (
            origin, "".join("    %s = 0x%08X;\n" % kv for kv in sorted(syms.items())), obj.name), encoding="utf-8", newline="\n")
        run([ld, "-proc", "v4t", "-nostdlib", "-interworking", "-m", symbol, "-nodead",
             "-msgstyle", "gcc", "-o", "one.elf", "one.lcf", obj.name], tmp)
        got = (tmp / "one.bin").read_bytes()
        n = min(len(got), len(target))
        diffs = [i for i in range(n) if got[i] != target[i]]
        print("%s target 0x%X linked 0x%X common-diff-bytes %d" % (symbol, len(target), len(got), len(diffs)))
        if len(got) != len(target):
            print("length differs by %+d bytes" % (len(got) - len(target)))
        if diffs:
            print("first diffs:", " ".join("0x%X:%02X/%02X" % (i, got[i], target[i]) for i in diffs[:32]))
        if len(diffs) == 0 and len(got) == len(target):
            print("MATCH")
            return 0
        if args.keep:
            print("kept", tmp)
            tmp = None
        return 1
    finally:
        if tmp is not None:
            shutil.rmtree(tmp, ignore_errors=True)

if __name__ == "__main__":
    sys.exit(main())
