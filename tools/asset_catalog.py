"""Build a local NitroFS asset catalog and find source references to it.

The ROM and generated outputs are intentionally local-only.  By default they land
under build/, which is gitignored:

    python tools/asset_catalog.py generate sm64.nds
    python tools/asset_catalog.py references
    python tools/asset_catalog.py resolve 0x622 0x9c0c kb1_ball

Game file ids below 0x8000 are runtime handles into the overlay 0 table
(handles.tsv); ids from 0x8000 up name members of the thirteen ARCHIVE/*.narc
files (archived.tsv), resolved through each NARC's own name table.

The generated C headers are deliberately not wired into matched source yet.  They
are stable naming aids and a review surface; adopting constants belongs in a
separately verified source/layout change.
"""
from __future__ import annotations

import argparse
import collections
import csv
import pathlib
import re
import struct
import sys
from dataclasses import dataclass


REPO = pathlib.Path(__file__).resolve().parent.parent
DEFAULT_MANIFEST = REPO / "build" / "assets" / "files.tsv"
DEFAULT_HANDLES = REPO / "build" / "assets" / "handles.tsv"
DEFAULT_ARCHIVED = REPO / "build" / "assets" / "archived.tsv"
# extracted/ (gitignored) carries the same archives the ROM does; resolve falls
# back to it when generate has not written archived.tsv yet.
DEFAULT_ARCHIVE_DIR = REPO / "extracted" / "dsd" / "files" / "ARCHIVE"
DEFAULT_NITROFS_DIR = REPO / "build" / "assets"
DEFAULT_FILE_HEADER = REPO / "build" / "generated" / "NitroFileId.h"
DEFAULT_HANDLE_HEADER = REPO / "build" / "generated" / "AssetHandle.h"
DEFAULT_REFERENCES = REPO / "build" / "assets" / "references.tsv"
DEFAULT_CANDIDATES = REPO / "build" / "assets" / "rename-candidates.tsv"
DEFAULT_LAYOUT_CANDIDATES = REPO / "build" / "assets" / "layout-candidates.tsv"

# These two facts are independently visible in the target image and its matched
# initializer, InitializeAssetHandleTable.  The path/pointer validation below turns a
# wrong-version ROM into a hard failure instead of a plausible-looking catalog.
OV000_HANDLE_TABLE_ADDRESS = 0x020BD4B8
OV000_HANDLE_COUNT = 0x80A


KIND_BY_SUFFIX = {
    ".bca": "animation",
    ".bmd": "model",
    ".btp": "texture-sequence",
    ".kcl": "collision",
    ".narc": "archive",
    ".sdat": "sound-archive",
    ".bin": "data",
}

PAYLOAD_TYPE_BY_SUFFIX = {
    ".bca": "BCA_File",
    ".bmd": "BMD_File",
    ".btp": "BTP_File",
    ".kcl": "KCL_File",
    ".narc": "NARC_File",
    ".sdat": "SDAT_File",
    ".bin": "binary data",
}

ANONYMOUS_DATA_RE = re.compile(r"data(?:_ov[0-9]+)?_[0-9a-fA-F]{8}")
FIELD_OWNER_RE = re.compile(
    r"(?P<base>[A-Za-z_][A-Za-z0-9_]*)\s*\+\s*"
    r"(?P<offset>0[xX][0-9a-fA-F]+|[0-9]+)"
)

# The SharedFilePtr handle constructors, each taking (this, file ID).  First by
# their mangled names, the way a C file calls them, then by their spellings
# before they became real classes (SharedFilePtr::func_02017acc and friends,
# the extern "C" veneer SharedFilePtr_Construct_TexSeq), which older checkouts
# and branches still carry.  The recovered prototypes of the old veneers
# sometimes omit the file ID, but retail forwards it to
# _ZN13SharedFilePtr4InitEj (func_02017e0c before its rename).
HANDLE_CONSTRUCTOR_CALLS = (
    "_ZN8ClsnFileC1Ej",
    "_ZN9ModelFileC1Ej",
    "_ZN9ModelFileC2Ej",
    "_ZN10ModelFileAC1Ej",
    "_ZN10ModelFileBC1Ej",
    "_ZN8AnimFileC1Ej",
    "_ZN10TexSeqFileC1Ej",
    "_ZN13SharedFilePtrC2Ej",
    "_ZN13SharedFilePtr9ConstructEj",
    "SharedFilePtr_Construct_TexSeq",
    "func_020178cc",
    "func_02017a24",
    "func_02017ae4",
    "func_02017acc",
    "func_02017b4c",
    "func_02017e48",
)

REFERENCE_CALLS = {
    "LoadFile": 0,
    "LoadFileAt": 0,
    "LoadCompressedFileAt": 0,
    "_ZN17dExtSimpleModel_c14LoadAndSetFileEtii": 1,
    **{name: 1 for name in HANDLE_CONSTRUCTOR_CALLS},
    "_ZN13SharedFilePtr4InitEj": 1,
    "func_02017e0c": 1,  # its name before the rename
}

# The handle classes (include/SharedFilePtr.h).  A file-scope handle is defined
# with its file ID as the constructor argument, `TexSeqFile data_x(0x8021);`,
# and the compiler's static initializer makes the constructor call.  Coined
# per-TU wrappers that derive from SharedFilePtr are not listed: they are
# counted once they are converted to these classes.
HANDLE_CLASSES = (
    "SharedFilePtr", "ClsnFile", "ModelFile", "ModelFileA", "ModelFileB",
    "AnimFile", "TexSeqFile",
)
HANDLE_DEFINITION_RE = re.compile(
    r"^[ \t]*(?:static[ \t]+)?(?P<cls>" + "|".join(HANDLE_CLASSES) + r")[ \t]+"
    r"(?P<name>[A-Za-z_]\w*)[ \t]*\((?P<args>[^()]*)\)[ \t]*;",
    re.M,
)


def handle_definitions(text: str):
    """Yield (class, object name, offset, raw argument) per handle definition."""
    for match in HANDLE_DEFINITION_RE.finditer(text):
        yield (match.group("cls"), match.group("name"), match.start("cls"),
               match.group("args"))


@dataclass(frozen=True)
class Asset:
    file_id: int
    path: str
    size: int

    @property
    def suffix(self) -> str:
        return pathlib.PurePosixPath(self.path).suffix.lower()

    @property
    def kind(self) -> str:
        return KIND_BY_SUFFIX.get(self.suffix, "file")


@dataclass(frozen=True)
class AssetHandle:
    handle: int
    file_id: int
    path: str
    size: int

    @property
    def suffix(self) -> str:
        return pathlib.PurePosixPath(self.path).suffix.lower()

    @property
    def kind(self) -> str:
        return KIND_BY_SUFFIX.get(self.suffix, "file")


def constant_base(path: str, prefix: str = "FILE_ID") -> str:
    """Return a deterministic C identifier retaining the full path and suffix."""
    value = re.sub(r"[^A-Za-z0-9]+", "_", path).strip("_").upper()
    if not value or value[0].isdigit():
        value = "FILE_" + value
    return prefix + "_" + value


def constants_for(entries, value_attr: str = "file_id",
                  prefix: str = "FILE_ID") -> dict[int, str]:
    """Assign stable names, suffixing only actual sanitizer collisions."""
    bases = {}
    for entry in entries:
        bases.setdefault(constant_base(entry.path, prefix), []).append(entry)
    result = {}
    for base, group in bases.items():
        for entry in group:
            value = getattr(entry, value_attr)
            result[value] = (
                base if len(group) == 1 else f"{base}_ID_{value:04X}"
            )
    return result


def handles_from_overlay(overlay, assets: list[Asset], *,
                         table_address: int = OV000_HANDLE_TABLE_ADDRESS,
                         count: int = OV000_HANDLE_COUNT) -> list[AssetHandle]:
    """Read the game's handle -> path pointer table from decompressed overlay 0."""
    by_path = {asset.path: asset for asset in assets}
    table_offset = table_address - overlay.ramAddress
    table_size = count * 4
    if table_offset < 0 or table_offset + table_size > len(overlay.data):
        raise ValueError("overlay 0 does not contain the expected asset-handle table")

    handles = []
    for handle in range(count):
        entry_offset = table_offset + handle * 4
        pointer = int.from_bytes(overlay.data[entry_offset:entry_offset + 4], "little")
        string_offset = pointer - overlay.ramAddress
        if string_offset < 0 or string_offset >= len(overlay.data):
            raise ValueError(f"asset handle 0x{handle:04x} has an invalid path pointer")
        end = overlay.data.find(0, string_offset)
        if end < 0:
            raise ValueError(f"asset handle 0x{handle:04x} has an unterminated path")
        try:
            asset_path = bytes(overlay.data[string_offset:end]).decode("ascii")
        except UnicodeDecodeError as exc:
            raise ValueError(f"asset handle 0x{handle:04x} has a non-ASCII path") from exc
        asset = by_path.get(asset_path)
        if asset is None:
            raise ValueError(
                f"asset handle 0x{handle:04x} names a missing NitroFS file: {asset_path}"
            )
        handles.append(AssetHandle(handle, asset.file_id, asset.path, asset.size))
    return handles


# The game's thirteen NARC archives, in gArchiveTable order
# (include/private/arm9_archive_table.h): the short name the game mounts each
# under, its file in the ROM's /ARCHIVE directory, and the first game file id
# that lands in it.  An id from 0x8000 up never goes through the overlay 0
# handle table; FileLoader.cpp's func_020185c0 finds the entry whose
# [firstFileId, firstFileId + member count) range holds it and opens member
# (id - firstFileId) of that archive.  The first ids step by 0x400; that is the
# spacing of the ranges, not their size, but an archive with more members than
# the spacing would put ids inside the next archive's range, so it is refused.
ARCHIVE_ID_BASE = 0x8000
ARCHIVE_ID_SPACING = 0x400
ARCHIVES = (
    ("ar0", "arc0.narc", 0x8000), ("en1", "en1.narc", 0x8400),
    ("vs1", "vs1.narc", 0x8800), ("vs2", "vs2.narc", 0x8c00),
    ("vs3", "vs3.narc", 0x9000), ("vs4", "vs4.narc", 0x9400),
    ("c2d", "c2d.narc", 0x9800), ("ar1", "ar1.narc", 0x9c00),
    ("cee", "cee.narc", 0xa000), ("cef", "cef.narc", 0xa400),
    ("ceg", "ceg.narc", 0xa800), ("cei", "cei.narc", 0xac00),
    ("ces", "ces.narc", 0xb000),
)
ARCHIVE_FIRST_ID = {name: first for name, _, first in ARCHIVES}


@dataclass(frozen=True)
class ArchivedAsset:
    """One NARC member, under the game file id (0x8000 and up) that opens it."""
    file_id: int
    archive: str
    path: str
    size: int

    @property
    def suffix(self) -> str:
        return pathlib.PurePosixPath(self.path).suffix.lower()

    @property
    def kind(self) -> str:
        return KIND_BY_SUFFIX.get(self.suffix, "file")


def narc_members(data: bytes) -> list[tuple[str | None, int]]:
    """(path, size) for each member of a NARC, in its FAT (BTAF) order.

    The path comes from the archive's own name table (BTNF), walked from the
    root directory 0xF000 the same way NitroFS walks a cartridge FNT: each
    directory's main-table entry gives its sub-table and the id of its first
    file, and the sub-table lists names in id order (a length byte, bit 7 set
    for a subdirectory followed by its id).  A member the name table does not
    reach keeps None.
    """
    import struct
    if data[:4] != b"NARC":
        raise ValueError("not a NARC archive")
    offset = struct.unpack_from("<H", data, 0x0c)[0]
    blocks = {}
    while offset + 8 <= len(data):
        tag = bytes(data[offset:offset + 4])
        size = struct.unpack_from("<I", data, offset + 4)[0]
        if size < 8:
            raise ValueError(f"NARC block {tag!r} has size {size:#x}")
        blocks[tag] = (offset, size)
        offset += size
    for tag in (b"BTAF", b"BTNF"):
        if tag not in blocks:
            raise ValueError(f"NARC has no {tag.decode()} block")
    fat = blocks[b"BTAF"][0] + 8
    count = struct.unpack_from("<H", data, fat)[0]
    sizes = []
    for index in range(count):
        start, end = struct.unpack_from("<II", data, fat + 4 + index * 8)
        sizes.append(end - start)

    fnt = blocks[b"BTNF"][0] + 8
    names: dict[int, str] = {}

    def walk(directory: int, prefix: str, depth: int) -> None:
        if depth > 64:
            raise ValueError("NARC name table nests too deeply")
        entry = fnt + (directory & 0x0fff) * 8
        sub, file_id = struct.unpack_from("<IH", data, entry)
        cursor = fnt + sub
        while True:
            length = data[cursor]
            cursor += 1
            if length in (0x00, 0x80):
                return
            name = bytes(data[cursor:cursor + (length & 0x7f)]).decode("ascii")
            cursor += length & 0x7f
            if length & 0x80:
                child = struct.unpack_from("<H", data, cursor)[0]
                cursor += 2
                walk(child, prefix + name + "/", depth + 1)
            else:
                names[file_id] = prefix + name
                file_id += 1

    walk(0xf000, "", 0)
    return [(names.get(index), size) for index, size in enumerate(sizes)]


def archived_assets(read_archive) -> list[ArchivedAsset]:
    """Every member of every archive in ARCHIVES, under its game file id.

    read_archive(file_name) returns the .narc's bytes, or None when it is
    absent (an archive that is missing contributes nothing).
    """
    assets = []
    for name, file_name, first in ARCHIVES:
        data = read_archive(file_name)
        if data is None:
            continue
        members = narc_members(data)
        if len(members) > ARCHIVE_ID_SPACING:
            raise ValueError(
                f"{file_name} has {len(members):,} members; its id range "
                f"{first:#06x}.. would run into the next archive's")
        for index, (path, size) in enumerate(members):
            assets.append(ArchivedAsset(first + index, name,
                                        path or f"<member {index}>", size))
    return assets


def archived_assets_from_dir(directory: pathlib.Path) -> list[ArchivedAsset]:
    """archived_assets over an extracted /ARCHIVE directory (extracted/dsd)."""
    def read(file_name):
        path = directory / file_name
        return path.read_bytes() if path.is_file() else None
    return archived_assets(read)


def write_archived(path: pathlib.Path, assets: list[ArchivedAsset]) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("w", encoding="utf-8", newline="") as f:
        writer = csv.writer(f, delimiter="\t", lineterminator="\n")
        writer.writerow(("file_id", "hex_id", "archive", "path", "kind", "size"))
        for asset in assets:
            writer.writerow((asset.file_id, f"0x{asset.file_id:04x}", asset.archive,
                             asset.path, asset.kind, asset.size))


def read_archived(path: pathlib.Path) -> list[ArchivedAsset]:
    with path.open(encoding="utf-8", newline="") as f:
        rows = csv.DictReader(f, delimiter="\t")
        return [ArchivedAsset(int(row["file_id"]), row["archive"], row["path"],
                              int(row["size"])) for row in rows]


def catalogs_from_rom(path: pathlib.Path) -> tuple[list[Asset], list[AssetHandle]]:
    try:
        import ndspy.rom
    except ImportError:
        sys.exit("ndspy not installed. Run: pip install ndspy")

    rom = ndspy.rom.NintendoDSRom.fromFile(str(path))
    assets = []
    for file_id, payload in enumerate(rom.files):
        name = rom.filenames.filenameOf(file_id)
        if name is not None:
            assets.append(Asset(file_id, name.replace("\\", "/"), len(payload)))
    try:
        overlay = rom.loadArm9Overlays()[0]
    except KeyError as exc:
        raise ValueError("ROM has no ARM9 overlay 0") from exc
    return assets, handles_from_overlay(overlay, assets)


def archived_assets_from_rom(path: pathlib.Path) -> list[ArchivedAsset]:
    """archived_assets over the ROM's own /ARCHIVE files."""
    try:
        import ndspy.rom
    except ImportError:
        sys.exit("ndspy not installed. Run: pip install ndspy")

    rom = ndspy.rom.NintendoDSRom.fromFile(str(path))

    def read(file_name):
        file_id = rom.filenames.idOf("ARCHIVE/" + file_name)
        return None if file_id is None else rom.files[file_id]
    return archived_assets(read)


# The DS cartridge header's four NitroFS words, at their fixed header offsets.
# See GBATEK "DS Cartridge Header": 0x40 fnt_offset, 0x44 fnt_size,
# 0x48 fat_offset, 0x4c fat_size.  The ROM mirrors the header into main RAM at
# 0x027FFE00 and the game's FSi_InitRom (0x0205d96c) reads the same four words as
# *(int*)0x027FFE40 / *(int*)0x027FFE48.
ROM_HEADER_FNT = 0x40
ROM_HEADER_FAT = 0x48
# And the overlay half of the same header, at 0x50 arm9_ovt_offset, 0x54
# arm9_ovt_size, 0x58 arm7_ovt_offset, 0x5c arm7_ovt_size.  The ROM mirrors
# these two pairs at 0x027FFE50 and 0x027FFE58, which is where
# src/unnamed/arm9/0201/func_02018c00.c, src/engine/fs/FS_Overlay.c and WFSi_LoadTables (src/engine/link/unit0203d7b8.cpp) read them
# when the overlay table has not been cached in RAM.  Unlike the FNT and FAT
# pair a ZERO PAIR IS LEGAL and means "this processor has no overlays": SM64DS
# has 103 ARM9 overlays and no ARM7 overlay at all, so 0x58 really does read
# 0 + 0 on the cartridge and the ROM's own reader returns 0 for proc 1.
ROM_HEADER_OVT = 0x50


def write_nitrofs_tables(directory: pathlib.Path, rom: pathlib.Path) -> dict:
    """Copy the ROM's own FNT and FAT out verbatim, with their ROM offsets.

    WHY THIS IS HERE AND NOT RECONSTRUCTED. The port's HAL runs the ROM's own
    NitroSDK archive registration, and the ROM's own FNT walker then resolves
    a path by reading these two tables through the archive's read function.
    The tables have to be the CARTRIDGE'S BYTES: a name table built back out
    of files.tsv would be a plausible-looking forgery, and the whole point of
    running the ROM's walker is that nothing between the name and the file id
    is this port's invention.

    The FAT is also what makes an absolute ROM offset resolvable at all.  Every
    read the walker asks for is an offset into the cartridge image, and the
    port does not ship the cartridge; the HAL turns an offset back into a file
    id by looking it up in this FAT, then serves the bytes from
    extracted/dsd/files via files.tsv.  Same table the ROM indexes, so the two
    directions cannot disagree.

    THE OVERLAY HALF is here for the mirror rather than for the walker.  The
    DS copies the whole cartridge header to 0x027FFE00, and the ROM's overlay
    reader (src/unnamed/arm9/0201/func_02018c00.c, src/engine/fs/FS_Overlay.c) reads the ARM9 pair at
    0x027FFE50 and the ARM7 pair at 0x027FFE58 whenever the overlay table has
    not been cached into RAM by WFSi_ReplaceRomArchive (src/engine/link/unit0203d7b8.cpp) -- which, in single-cart
    play, it never is.  The port's HAL writes those two pairs into the mirror
    from these four values, exactly the way it already writes the FNT and FAT
    pairs, so the ROM's own reader reads the cartridge's own words.

    Output is gitignored build/ like every other catalog product, and like
    them it needs a regenerate when the ROM changes.
    """
    blob = rom.read_bytes()
    fnt_off, fnt_size, fat_off, fat_size = struct.unpack_from(
        "<IIII", blob, ROM_HEADER_FNT)
    ovt9_off, ovt9_size, ovt7_off, ovt7_size = struct.unpack_from(
        "<IIII", blob, ROM_HEADER_OVT)
    for name, off, size in (("fnt", fnt_off, fnt_size),
                            ("fat", fat_off, fat_size)):
        if size == 0 or off == 0 or off + size > len(blob):
            raise ValueError(
                f"ROM header's {name} span ({off:#x}+{size:#x}) is outside the "
                f"{len(blob):#x}-byte image; this is not a NitroFS cartridge")
    # The overlay tables take the same bounds check with one difference: an
    # EMPTY pair is legal and is not a truncated ROM.  A non-empty pair that
    # runs off the end is, and reading it short would hand the ROM's own
    # overlay reader a record it would then copy code from.
    for name, off, size in (("arm9 overlay table", ovt9_off, ovt9_size),
                            ("arm7 overlay table", ovt7_off, ovt7_size)):
        if size == 0 and off == 0:
            continue
        if size == 0 or off == 0 or off + size > len(blob):
            raise ValueError(
                f"ROM header's {name} span ({off:#x}+{size:#x}) is outside the "
                f"{len(blob):#x}-byte image; this is not a NitroFS cartridge")
        if size % 32:
            raise ValueError(
                f"ROM header's {name} size {size:#x} is not a whole number of "
                "32-byte OverlayInfo records")
    directory.mkdir(parents=True, exist_ok=True)
    (directory / "nitrofs_fnt.bin").write_bytes(blob[fnt_off:fnt_off + fnt_size])
    (directory / "nitrofs_fat.bin").write_bytes(blob[fat_off:fat_off + fat_size])
    # The two overlay tables go out beside them, verbatim and for the same
    # reason: the day hal/fs_names.cpp's port_nitrofs_read serves the overlay
    # spans the way it already serves the FNT and the FAT, the ROM's own
    # src/unnamed/arm9/0201/func_02018c00.c reads its 32-byte OverlayInfo out of the cartridge's
    # own bytes rather than out of anything this port reconstructed.  An empty
    # pair writes no file: there is nothing to copy.
    for name, off, size in (("ovt9", ovt9_off, ovt9_size),
                            ("ovt7", ovt7_off, ovt7_size)):
        if size:
            (directory / f"nitrofs_{name}.bin").write_bytes(
                blob[off:off + size])
    meta = {"fnt_offset": fnt_off, "fnt_size": fnt_size,
            "fat_offset": fat_off, "fat_size": fat_size,
            "ovt9_offset": ovt9_off, "ovt9_size": ovt9_size,
            "ovt7_offset": ovt7_off, "ovt7_size": ovt7_size}
    with (directory / "nitrofs.tsv").open("w", encoding="utf-8",
                                          newline="") as f:
        writer = csv.writer(f, delimiter="\t", lineterminator="\n")
        writer.writerow(("key", "value"))
        for key, value in meta.items():
            writer.writerow((key, value))
    return meta


def write_manifest(path: pathlib.Path, assets: list[Asset]) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("w", encoding="utf-8", newline="") as f:
        writer = csv.writer(f, delimiter="\t", lineterminator="\n")
        writer.writerow(("file_id", "hex_id", "path", "kind", "size"))
        for asset in assets:
            writer.writerow(
                (asset.file_id, f"0x{asset.file_id:04x}", asset.path,
                 asset.kind, asset.size)
            )


def read_manifest(path: pathlib.Path) -> list[Asset]:
    with path.open(encoding="utf-8", newline="") as f:
        rows = csv.DictReader(f, delimiter="\t")
        return [Asset(int(row["file_id"]), row["path"], int(row["size"]))
                for row in rows]


def write_handles(path: pathlib.Path, handles: list[AssetHandle]) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("w", encoding="utf-8", newline="") as f:
        writer = csv.writer(f, delimiter="\t", lineterminator="\n")
        writer.writerow(("handle", "hex_handle", "file_id", "hex_file_id",
                         "path", "kind", "size"))
        for entry in handles:
            writer.writerow((entry.handle, f"0x{entry.handle:04x}", entry.file_id,
                             f"0x{entry.file_id:04x}", entry.path, entry.kind,
                             entry.size))


def read_handles(path: pathlib.Path) -> list[AssetHandle]:
    with path.open(encoding="utf-8", newline="") as f:
        rows = csv.DictReader(f, delimiter="\t")
        return [AssetHandle(int(row["handle"]), int(row["file_id"]),
                            row["path"], int(row["size"])) for row in rows]


def write_header(path: pathlib.Path, entries, *, value_attr: str, prefix: str,
                 enum_name: str, description: str) -> None:
    names = constants_for(entries, value_attr, prefix)
    path.parent.mkdir(parents=True, exist_ok=True)
    guard = "SM64DS_GENERATED_" + re.sub(r"[^A-Za-z0-9]", "_", enum_name).upper() + "_H"
    lines = [
        "/* Generated by tools/asset_catalog.py from a user-supplied ROM.",
        f" * {description}",
        " * Local build artifact: do not commit this file or ROM-derived data.",
        " */",
        f"#ifndef {guard}",
        f"#define {guard}",
        "",
        f"enum {enum_name} {{",
    ]
    for entry in entries:
        value = getattr(entry, value_attr)
        lines.append(f"    {names[value]} = 0x{value:04x},")
    lines.extend(("};", "", "#endif", ""))
    path.write_text("\n".join(lines), encoding="utf-8")


def _balanced_calls(text: str):
    names = "|".join(re.escape(name) for name in REFERENCE_CALLS)
    pattern = re.compile(rf"\b({names})\s*\(")
    for match in pattern.finditer(text):
        depth = 1
        i = match.end()
        in_string = None
        escaped = False
        while i < len(text) and depth:
            char = text[i]
            if in_string:
                if escaped:
                    escaped = False
                elif char == "\\":
                    escaped = True
                elif char == in_string:
                    in_string = None
            elif char in "\"'":
                in_string = char
            elif char == "(":
                depth += 1
            elif char == ")":
                depth -= 1
            i += 1
        if depth == 0:
            yield match.group(1), match.start(), text[match.end():i - 1]


def _split_args(args: str) -> list[str]:
    out = []
    start = 0
    depth = 0
    in_string = None
    escaped = False
    for i, char in enumerate(args):
        if in_string:
            if escaped:
                escaped = False
            elif char == "\\":
                escaped = True
            elif char == in_string:
                in_string = None
        elif char in "\"'":
            in_string = char
        elif char in "([{":
            depth += 1
        elif char in ")]}" and depth:
            depth -= 1
        elif char == "," and depth == 0:
            out.append(args[start:i].strip())
            start = i + 1
    out.append(args[start:].strip())
    return out


def _integer_literal(value: str) -> int | None:
    value = value.strip()
    match = re.fullmatch(r"(?:\([^)]+\)\s*)?(0[xX][0-9a-fA-F]+|[0-9]+)[uUlL]*", value)
    return int(match.group(1), 0) if match else None


def suggested_owner_name(owner: str, asset) -> str:
    """Return a review candidate, never an automatic rename."""
    if not re.fullmatch(r"&?(?:data|ov\w+)_?[A-Za-z0-9_]*", owner.strip()):
        return ""
    stem = pathlib.PurePosixPath(asset.path).stem
    words = [word for word in re.split(r"[^A-Za-z0-9]+", stem) if word]
    camel = "".join(word[:1].upper() + word[1:] for word in words)
    suffix = {
        "model": "ModelFile",
        "animation": "AnimationFile",
        "collision": "CollisionFile",
        "texture-sequence": "TextureSequenceFile",
        "archive": "ArchiveFile",
        "sound-archive": "SoundArchiveFile",
        "data": "DataFile",
    }.get(asset.kind, "File")
    return "g" + camel + suffix


def suggested_field_name(asset) -> str:
    global_name = suggested_owner_name("data_00000000", asset)
    return "m" + global_name[1:] if global_name else ""


def anonymous_owner_symbol(owner: str) -> str:
    """Extract a bare anonymous data symbol from a simple owner expression."""
    matches = ANONYMOUS_DATA_RE.findall(owner)
    if len(matches) != 1:
        return ""
    remainder = owner.replace(matches[0], "")
    # Permit address-of and C-style casts, but no indexing or pointer arithmetic.
    remainder = re.sub(r"\([^()]+\)", "", remainder)
    return matches[0] if not remainder.strip(" \t&*") else ""


def field_owner(owner: str) -> tuple[str, int] | None:
    """Recognize a simple recovered object-plus-offset SharedFilePtr field."""
    value = owner.strip()
    while True:
        stripped = re.sub(r"^\([^()]+\)\s*", "", value)
        if stripped == value:
            break
        value = stripped
    match = FIELD_OWNER_RE.fullmatch(value)
    if not match:
        return None
    return match.group("base"), int(match.group("offset"), 0)


def scan_references(src_root: pathlib.Path,
                    handles: list[AssetHandle]) -> list[dict[str, str]]:
    by_id = {asset.handle: asset for asset in handles}
    rows = []
    for path in sorted((*src_root.rglob("*.c"), *src_root.rglob("*.cpp"))):
        text = path.read_text(encoding="utf-8", errors="replace")
        # (callee, offset, file-ID argument, owner expression)
        references = []
        for callee, offset, raw_args in _balanced_calls(text):
            args = _split_args(raw_args)
            arg_index = REFERENCE_CALLS[callee]
            if arg_index < len(args):
                owner = args[0].strip() if arg_index > 0 else ""
                references.append((callee, offset, args[arg_index], owner))
        # A handle definition owns itself: its owner is the object's name.
        for cls, name, offset, raw_arg in handle_definitions(text):
            references.append((f"{cls}::{cls}", offset, raw_arg, name))
        references.sort(key=lambda reference: reference[1])
        for callee, offset, raw_arg, owner in references:
            raw_id = _integer_literal(raw_arg)
            if raw_id is None:
                continue
            asset = by_id.get(raw_id)
            line = text.count("\n", 0, offset) + 1
            rows.append({
                "source": path.relative_to(REPO).as_posix(),
                "line": str(line),
                "callee": callee,
                "raw_id": f"0x{raw_id:04x}",
                "status": "runtime-handle" if asset else "encoded-or-unresolved",
                "path": asset.path if asset else "",
                "owner": owner,
                "suggested_owner": suggested_owner_name(owner, asset) if asset else "",
            })
    return rows


def write_references(path: pathlib.Path, rows: list[dict[str, str]]) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    fields = ("source", "line", "callee", "raw_id", "status", "path",
              "owner", "suggested_owner")
    with path.open("w", encoding="utf-8", newline="") as f:
        writer = csv.DictWriter(f, delimiter="\t", fieldnames=fields,
                                lineterminator="\n")
        writer.writeheader()
        writer.writerows(rows)


def _source_files(src_root: pathlib.Path) -> list[pathlib.Path]:
    return sorted((*src_root.rglob("*.c"), *src_root.rglob("*.cpp")))


def symbol_consumers(src_root: pathlib.Path, symbols: set[str]) -> dict[str, set[str]]:
    """Find source consumers for candidate symbols in one linear source scan."""
    consumers = {symbol: set() for symbol in symbols}
    if not symbols:
        return consumers
    for path in _source_files(src_root):
        text = path.read_text(encoding="utf-8", errors="replace")
        found = set(ANONYMOUS_DATA_RE.findall(text)) & symbols
        if not found:
            continue
        source = path.relative_to(REPO).as_posix()
        for symbol in found:
            consumers[symbol].add(source)
    return consumers


def build_rename_candidates(rows: list[dict[str, str]], src_root: pathlib.Path) -> list[dict[str, str]]:
    """Aggregate references into review-only global and struct-field candidates."""
    resolved = [row for row in rows if row["status"] == "runtime-handle" and row["path"]]
    global_groups: dict[str, list[dict[str, str]]] = collections.defaultdict(list)
    field_rows = []
    for row in resolved:
        symbol = anonymous_owner_symbol(row["owner"])
        if symbol:
            global_groups[symbol].append(row)
        elif field_owner(row["owner"]):
            field_rows.append(row)

    consumers = symbol_consumers(src_root, set(global_groups))
    provisional = []
    for symbol, group in sorted(global_groups.items()):
        paths = sorted({row["path"] for row in group})
        handles = sorted({row["raw_id"] for row in group})
        sources = sorted({row["source"] for row in group})
        assets = [AssetHandle(int(row["raw_id"], 0), 0, row["path"], 0) for row in group]
        asset = assets[0]
        suggested = suggested_owner_name(symbol, asset) if len(paths) == 1 else ""
        blocker = "" if len(paths) == 1 else "owner maps to multiple asset paths"
        provisional.append({
            "candidate_kind": "global",
            "current_name": symbol,
            "suggested_name": suggested,
            "confidence": "high" if suggested else "blocked",
            "container_type": "SharedFilePtr",
            "payload_type": PAYLOAD_TYPE_BY_SUFFIX.get(asset.suffix, "unknown"),
            "asset_kind": asset.kind if len(paths) == 1 else "mixed",
            "asset_paths": "; ".join(paths),
            "runtime_handles": "; ".join(handles),
            "references": str(len(group)),
            "initializer_sources": "; ".join(sources),
            "consumer_sources": "; ".join(sorted(consumers[symbol])),
            "evidence": (
                "literal runtime handle resolves to one asset and initializes this owner"
                if len(paths) == 1 else
                "the same owner is initialized with different resolved assets"
            ),
            "blocker": blocker,
        })

    name_counts = collections.Counter(
        row["suggested_name"] for row in provisional if row["suggested_name"]
    )
    for row in provisional:
        if row["suggested_name"] and name_counts[row["suggested_name"]] > 1:
            row["confidence"] = "medium"
            row["blocker"] = (
                f"suggested name is shared by {name_counts[row['suggested_name']]} owners"
            )

    fields = []
    for row in sorted(field_rows, key=lambda item: (item["source"], int(item["line"]))):
        base, offset = field_owner(row["owner"])
        asset = AssetHandle(int(row["raw_id"], 0), 0, row["path"], 0)
        fields.append({
            "candidate_kind": "field",
            "current_name": f"{base}+0x{offset:x}",
            "suggested_name": suggested_field_name(asset),
            "confidence": "medium",
            "container_type": "SharedFilePtr",
            "payload_type": PAYLOAD_TYPE_BY_SUFFIX.get(asset.suffix, "unknown"),
            "asset_kind": asset.kind,
            "asset_paths": asset.path,
            "runtime_handles": row["raw_id"],
            "references": "1",
            "initializer_sources": f"{row['source']}:{row['line']}",
            "consumer_sources": "",
            "evidence": "object-plus-offset field is initialized from a resolved runtime handle",
            "blocker": "confirm the recovered base object's class and field layout",
        })
    return provisional + fields


def write_rename_candidates(path: pathlib.Path, rows: list[dict[str, str]]) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    fields = (
        "candidate_kind", "current_name", "suggested_name", "confidence",
        "container_type", "payload_type", "asset_kind", "asset_paths",
        "runtime_handles", "references", "initializer_sources",
        "consumer_sources", "evidence", "blocker",
    )
    with path.open("w", encoding="utf-8", newline="") as f:
        writer = csv.DictWriter(f, delimiter="\t", fieldnames=fields,
                                lineterminator="\n")
        writer.writeheader()
        writer.writerows(rows)


def resource_owner_from_source(source: str) -> tuple[str, str] | None:
    """Return (owner, evidence kind) for a named resource consumer source."""
    actor_match = re.match(r"src/(?:game/)?actors/([^/]+)/", source)
    if actor_match:
        return actor_match.group(1), "actor-directory"

    stem = pathlib.PurePosixPath(source).stem
    mangled = re.match(r"_ZN([0-9]+)", stem)
    if not mangled:
        return None
    length = int(mangled.group(1))
    start = mangled.end()
    owner = stem[start:start + length]
    remainder = stem[start + length:]
    if len(owner) != length:
        return None
    if not (remainder.startswith("13InitResourcesE") or
            remainder.startswith("16CleanupResourcesE")):
        return None
    return owner, "mangled-resource-method"


def build_layout_candidates(rows: list[dict[str, str]],
                            rename_rows: list[dict[str, str]]) -> list[dict[str, str]]:
    """Use resource-global consumers to suggest homes for static initializers."""
    consumers = {
        row["current_name"]: row["consumer_sources"].split("; ")
        for row in rename_rows if row["candidate_kind"] == "global"
    }
    by_source: dict[str, list[dict[str, str]]] = collections.defaultdict(list)
    for row in rows:
        if (row["status"] == "runtime-handle" and row["path"] and
                pathlib.PurePosixPath(row["source"]).name.startswith("__sinit_")):
            by_source[row["source"]].append(row)

    output = []
    for source, group in sorted(by_source.items()):
        if source.startswith("src/game/actors/"):
            continue
        owner_symbols = sorted(filter(None, {
            anonymous_owner_symbol(row["owner"]) for row in group
        }))
        consumer_sources = sorted({
            consumer
            for symbol in owner_symbols
            for consumer in consumers.get(symbol, [])
            if consumer != source
        })
        owner_evidence = [
            evidence for consumer in consumer_sources
            if (evidence := resource_owner_from_source(consumer))
        ]
        actors = sorted({owner for owner, _kind in owner_evidence})
        evidence_kinds = {kind for _owner, kind in owner_evidence}
        asset_dirs = sorted({
            str(pathlib.PurePosixPath(row["path"]).parent) for row in group
        })
        filename = pathlib.PurePosixPath(source).name
        suggested = (
            f"src/game/actors/{actors[0]}/{filename}"
            if len(actors) == 1 else ""
        )
        if len(actors) == 1:
            confidence = (
                "high" if "actor-directory" in evidence_kinds else "medium"
            )
            blocker = ""
            evidence = (
                "resource globals are consumed from one existing actor directory"
                if confidence == "high" else
                "resource globals are consumed by one mangled InitResources/CleanupResources class"
            )
        elif actors:
            confidence = "blocked"
            blocker = "resource globals are shared by multiple actor directories"
            evidence = "consumer locations disagree on one actor owner"
        else:
            confidence = "review"
            blocker = "no named actor consumer found"
            evidence = "asset directories identify a subsystem but not a C++ owner"
        output.append({
            "current_path": source,
            "suggested_path": suggested,
            "confidence": confidence,
            "actor": "; ".join(actors),
            "asset_directories": "; ".join(asset_dirs),
            "owners": "; ".join(owner_symbols),
            "consumer_sources": "; ".join(consumer_sources),
            "evidence": evidence,
            "blocker": blocker,
        })
    return output


def write_layout_candidates(path: pathlib.Path, rows: list[dict[str, str]]) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    fields = (
        "current_path", "suggested_path", "confidence", "actor",
        "asset_directories", "owners", "consumer_sources", "evidence", "blocker",
    )
    with path.open("w", encoding="utf-8", newline="") as f:
        writer = csv.DictWriter(f, delimiter="\t", fieldnames=fields,
                                lineterminator="\n")
        writer.writeheader()
        writer.writerows(rows)


def cmd_generate(args) -> None:
    rom = pathlib.Path(args.rom)
    if not rom.is_file():
        sys.exit(f"ROM not found: {rom}")
    try:
        assets, handles = catalogs_from_rom(rom)
    except ValueError as exc:
        sys.exit(f"error: {exc}")
    try:
        archived = archived_assets_from_rom(rom)
    except ValueError as exc:
        sys.exit(f"error: {exc}")
    write_manifest(args.manifest, assets)
    write_handles(args.handles, handles)
    write_archived(args.archived, archived)
    try:
        nitrofs = write_nitrofs_tables(args.nitrofs, rom)
    except ValueError as exc:
        sys.exit(f"error: {exc}")
    write_header(args.file_header, assets, value_attr="file_id",
                 prefix="NITRO_FILE_ID", enum_name="NitroFileId",
                 description="Raw NitroFS IDs; these are not game-code asset handles.")
    write_header(args.handle_header, handles, value_attr="handle",
                 prefix="ASSET_HANDLE", enum_name="AssetHandle",
                 description="Game-code handles translated through overlay 0 at runtime.")
    print(f"Cataloged {len(assets):,} named NitroFS files, {len(handles):,} runtime handles "
          f"and {len(archived):,} archived files")
    kinds = collections.Counter(asset.kind for asset in assets)
    print("  kinds    : " + ", ".join(
        f"{kind}={count:,}" for kind, count in sorted(kinds.items())
    ))
    print(f"  manifest: {args.manifest}")
    print(f"  handles : {args.handles}")
    print(f"  archived: {args.archived}")
    print(f"  headers : {args.file_header}, {args.handle_header}")
    print(f"  nitrofs : {args.nitrofs} "
          f"(fnt {nitrofs['fnt_size']:,} bytes at {nitrofs['fnt_offset']:#x}, "
          f"fat {nitrofs['fat_size']:,} bytes at {nitrofs['fat_offset']:#x})")


def resolve_queries(queries: list[str], handles: list[AssetHandle],
                    references: list[dict[str, str]],
                    archived: list[ArchivedAsset] = ()) -> list[tuple[str, list]]:
    """Answer handle numbers, path fragments, and owner symbols from the catalog.

    An integer literal is always a game file id as the code passes it, never a
    NitroFS file ID; the two number spaces disagree and guessing between them
    invents asset names.  Below 0x8000 it is a runtime handle; from 0x8000 up it
    is an archived file, answered only from `archived`.
    """
    by_handle = {entry.handle: entry for entry in handles}
    by_archived_id = {entry.file_id: entry for entry in archived}
    results = []
    for query in queries:
        value = _integer_literal(query)
        if value is not None:
            if value >= ARCHIVE_ID_BASE:
                entry = by_archived_id.get(value)
            else:
                entry = by_handle.get(value)
            results.append((query, [entry] if entry else []))
            continue
        needle = query.lower()
        matches = [entry for entry in handles if needle in entry.path.lower()]
        matches += [entry for entry in archived if needle in entry.path.lower()]
        if not matches:
            owners = {row["raw_id"] for row in references
                      if needle in row["owner"].lower() and row["owner"]}
            matches = [by_handle[handle] for handle in
                       sorted(_integer_literal(raw) or -1 for raw in owners)
                       if handle in by_handle]
        results.append((query, matches))
    return results


def cmd_resolve(args) -> None:
    if not args.handles.is_file():
        sys.exit(f"Handle catalog not found: {args.handles}\nRun the generate command first.")
    handles = read_handles(args.handles)
    if args.archived.is_file():
        archived = read_archived(args.archived)
    elif args.archive_dir.is_dir():
        archived = archived_assets_from_dir(args.archive_dir)
    else:
        archived = []
    references = []
    if args.references.is_file():
        with args.references.open(encoding="utf-8", newline="") as f:
            references = list(csv.DictReader(f, delimiter="\t"))
    names = constants_for(handles, value_attr="handle", prefix="ASSET_HANDLE")
    by_handle_refs = collections.defaultdict(list)
    for row in references:
        if row["status"] == "runtime-handle":
            by_handle_refs[_integer_literal(row["raw_id"])].append(row)

    unresolved = 0
    for query, matches in resolve_queries(args.query, handles, references, archived):
        if not matches:
            value = _integer_literal(query)
            if value is not None and value >= ARCHIVE_ID_BASE and not archived:
                print(f"{query}: an archived file id, but no archive catalog: run "
                      f"generate, or extract the ROM to {DEFAULT_ARCHIVE_DIR}")
            else:
                print(f"{query}: no match")
            unresolved += 1
            continue
        for entry in matches[:args.limit]:
            if isinstance(entry, ArchivedAsset):
                index = entry.file_id - ARCHIVE_FIRST_ID[entry.archive]
                print(f"0x{entry.file_id:04x}  {entry.archive}:{entry.path}")
                print(f"    kind={entry.kind} size={entry.size:,} "
                      f"archived: member {index} of {entry.archive}, "
                      f"not an overlay 0 handle")
                continue
            print(f"{entry.handle} (0x{entry.handle:04x})  {entry.path}")
            print(f"    kind={entry.kind} size={entry.size:,} "
                  f"nitro_file_id={entry.file_id} (0x{entry.file_id:04x})")
            print(f"    {names[entry.handle]}")
            for row in by_handle_refs.get(entry.handle, [])[:args.limit]:
                owner = row["owner"] or "-"
                suggested = row["suggested_owner"]
                label = f"{owner} -> {suggested}" if suggested else owner
                print(f"    used by {row['source']}:{row['line']} "
                      f"{row['callee']}  {label}")
        if len(matches) > args.limit:
            print(f"    ... {len(matches) - args.limit:,} more matches "
                  f"(raise --limit to see them)")
    if unresolved:
        sys.exit(1)


def cmd_references(args) -> None:
    if not args.handles.is_file():
        sys.exit(f"Handle catalog not found: {args.handles}\nRun the generate command first.")
    handles = read_handles(args.handles)
    rows = scan_references(args.src, handles)
    write_references(args.output, rows)
    candidates = build_rename_candidates(rows, args.src)
    write_rename_candidates(args.candidates, candidates)
    layouts = build_layout_candidates(rows, candidates)
    write_layout_candidates(args.layouts, layouts)
    direct = sum(row["status"] == "runtime-handle" for row in rows)
    high = sum(row["confidence"] == "high" for row in candidates)
    medium = sum(row["confidence"] == "medium" for row in candidates)
    blocked = sum(row["confidence"] == "blocked" for row in candidates)
    layout_high = sum(row["confidence"] == "high" for row in layouts)
    layout_medium = sum(row["confidence"] == "medium" for row in layouts)
    print(f"Found {len(rows):,} literal loader references ({direct:,} runtime handles)")
    print(f"  report: {args.output}")
    print(f"  names : {args.candidates} ({high:,} high, {medium:,} medium, {blocked:,} blocked)")
    print(f"  layout: {args.layouts} ({layout_high:,} high, {layout_medium:,} medium)")


def main(argv=None) -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="command", required=True)

    generate = commands.add_parser("generate", help="write the local manifest and C header")
    generate.add_argument("rom", help="user-supplied .nds ROM")
    generate.add_argument("--manifest", type=pathlib.Path, default=DEFAULT_MANIFEST)
    generate.add_argument("--handles", type=pathlib.Path, default=DEFAULT_HANDLES)
    generate.add_argument("--archived", type=pathlib.Path, default=DEFAULT_ARCHIVED)
    generate.add_argument("--file-header", type=pathlib.Path, default=DEFAULT_FILE_HEADER)
    generate.add_argument("--handle-header", type=pathlib.Path, default=DEFAULT_HANDLE_HEADER)
    generate.add_argument("--nitrofs", type=pathlib.Path, default=DEFAULT_NITROFS_DIR,
                          help="directory for the ROM's own FNT/FAT copies")
    generate.set_defaults(func=cmd_generate)

    references = commands.add_parser("references", help="resolve literal asset IDs in src/")
    references.add_argument("--handles", type=pathlib.Path, default=DEFAULT_HANDLES)
    references.add_argument("--src", type=pathlib.Path, default=REPO / "src")
    references.add_argument("--output", type=pathlib.Path, default=DEFAULT_REFERENCES)
    references.add_argument("--candidates", type=pathlib.Path, default=DEFAULT_CANDIDATES)
    references.add_argument("--layouts", type=pathlib.Path,
                            default=DEFAULT_LAYOUT_CANDIDATES)
    references.set_defaults(func=cmd_references)

    resolve = commands.add_parser(
        "resolve",
        help="look up runtime handles and archived files by number, path fragment, "
             "or owner symbol")
    resolve.add_argument("query", nargs="+",
                         help="a game file id (1570, 0x622; 0x9c0c is archived), a path "
                              "fragment (kb1_ball), or an owner symbol (data_ov044_02111680)")
    resolve.add_argument("--handles", type=pathlib.Path, default=DEFAULT_HANDLES)
    resolve.add_argument("--archived", type=pathlib.Path, default=DEFAULT_ARCHIVED)
    resolve.add_argument("--archive-dir", type=pathlib.Path, default=DEFAULT_ARCHIVE_DIR,
                         help="extracted ARCHIVE directory, used when --archived is absent")
    resolve.add_argument("--references", type=pathlib.Path, default=DEFAULT_REFERENCES)
    resolve.add_argument("--limit", type=int, default=10,
                         help="maximum matches printed per query (default 10)")
    resolve.set_defaults(func=cmd_resolve)

    args = parser.parse_args(argv)
    args.func(args)


if __name__ == "__main__":
    main()
