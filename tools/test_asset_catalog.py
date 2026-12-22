import pathlib
import sys
import tempfile
import unittest
from types import SimpleNamespace

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import asset_catalog as AC  # noqa: E402


class AssetCatalogTests(unittest.TestCase):
    def test_constant_keeps_path_and_extension(self):
        self.assertEqual(
            AC.constant_base("data/enemy/piano/piano.bmd"),
            "FILE_ID_DATA_ENEMY_PIANO_PIANO_BMD",
        )

    def test_sanitizer_collisions_get_stable_id_suffixes(self):
        assets = [AC.Asset(7, "a-b.bin", 1), AC.Asset(9, "a_b.bin", 2)]
        self.assertEqual(AC.constants_for(assets), {
            7: "FILE_ID_A_B_BIN_ID_0007",
            9: "FILE_ID_A_B_BIN_ID_0009",
        })

    def test_runtime_handle_table_is_separate_from_nitrofs_ids(self):
        base = 0x1000
        data = bytearray(0x80)
        table = 0x1010
        paths = ((0x1040, b"data/a.bmd\0"), (0x1050, b"data/b.kcl\0"))
        for index, (pointer, payload) in enumerate(paths):
            data[table - base + index * 4:table - base + index * 4 + 4] = \
                pointer.to_bytes(4, "little")
            data[pointer - base:pointer - base + len(payload)] = payload
        overlay = SimpleNamespace(ramAddress=base, data=data)
        handles = AC.handles_from_overlay(overlay, [
            AC.Asset(0x123, "data/a.bmd", 10),
            AC.Asset(0x456, "data/b.kcl", 20),
        ], table_address=table, count=2)
        self.assertEqual([(h.handle, h.file_id) for h in handles],
                         [(0, 0x123), (1, 0x456)])

    def test_reference_scan_resolves_only_literal_direct_ids(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = pathlib.Path(tmp)
            (root / "sample.c").write_text(
                "void f(void) {\n"
                "  LoadFile(0x25c);\n"
                "  LoadFile(variable);\n"
                "  LoadCompressedFileAt(0x9807, dst);\n"
                "}\n",
                encoding="utf-8",
            )
            old_repo = AC.REPO
            try:
                AC.REPO = root
                rows = AC.scan_references(root, [
                    AC.AssetHandle(0x25C, 0x123, "data/enemy/piano/piano.bmd", 100),
                ])
            finally:
                AC.REPO = old_repo
        self.assertEqual(len(rows), 2)
        self.assertEqual(rows[0]["status"], "runtime-handle")
        self.assertEqual(rows[0]["path"], "data/enemy/piano/piano.bmd")
        self.assertEqual(rows[1]["status"], "encoded-or-unresolved")

    def test_reference_scan_reads_handle_class_definitions(self):
        # A real-class handle is defined with its file ID as the constructor
        # argument; the compiler's static initializer makes the call.  The
        # definition owns itself, and a named constant is not a literal.
        with tempfile.TemporaryDirectory() as tmp:
            root = pathlib.Path(tmp)
            (root / "sample.cpp").write_text(
                "TexSeqFile data_ov002_0210e538(0x8021);\n"
                "static ModelFileA data_ov006_02121234(0x25c);\n"
                "AnimFile gNamedAnimationFile(ASSET_NAMED_BCA);\n"
                "ModelFile MakeModelFile(unsigned int id);\n"
                "struct Holder { ModelFileB mFile; };\n"
                "void f(void) {\n"
                "  _ZN8ClsnFileC1Ej(&data_ov002_0210e540, 0x25c);\n"
                "}\n",
                encoding="utf-8",
            )
            old_repo = AC.REPO
            try:
                AC.REPO = root
                rows = AC.scan_references(root, [
                    AC.AssetHandle(0x25C, 0x123, "data/enemy/piano/piano.bmd", 100),
                ])
            finally:
                AC.REPO = old_repo
        self.assertEqual(
            [(row["line"], row["callee"], row["raw_id"], row["owner"], row["status"])
             for row in rows],
            [
                ("1", "TexSeqFile::TexSeqFile", "0x8021", "data_ov002_0210e538",
                 "encoded-or-unresolved"),
                ("2", "ModelFileA::ModelFileA", "0x025c", "data_ov006_02121234",
                 "runtime-handle"),
                ("7", "_ZN8ClsnFileC1Ej", "0x025c", "&data_ov002_0210e540",
                 "runtime-handle"),
            ],
        )

    def test_candidates_include_global_field_and_actor_layout_evidence(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = pathlib.Path(tmp)
            src = root / "src"
            init = src / "unnamed" / "ov063" / "__sinit_ov063_test.c"
            actor = src / "game" / "actors" / "daPiano_c" / "InitResources.cpp"
            init.parent.mkdir(parents=True)
            actor.parent.mkdir(parents=True)
            init.write_text(
                "void init(void) {\n"
                "  func_02017acc(data_ov063_0211ef80, 0x40a);\n"
                "  func_02017acc(t + 0x20, 0x40c);\n"
                "}\n",
                encoding="utf-8",
            )
            actor.write_text(
                "extern int data_ov063_0211ef80[];\n"
                "void use(void) { Model_Load(data_ov063_0211ef80); }\n",
                encoding="utf-8",
            )
            handles = [
                AC.AssetHandle(0x40A, 0x25C, "data/enemy/piano/piano.bmd", 100),
                AC.AssetHandle(0x40C, 0x25E,
                               "data/enemy/piano/piano_attack.bca", 80),
            ]
            old_repo = AC.REPO
            try:
                AC.REPO = root
                rows = AC.scan_references(src, handles)
                candidates = AC.build_rename_candidates(rows, src)
                layouts = AC.build_layout_candidates(rows, candidates)
            finally:
                AC.REPO = old_repo

        global_row = next(row for row in candidates
                          if row["candidate_kind"] == "global")
        self.assertEqual(global_row["current_name"], "data_ov063_0211ef80")
        self.assertEqual(global_row["suggested_name"], "gPianoModelFile")
        self.assertEqual(global_row["confidence"], "high")
        self.assertEqual(global_row["payload_type"], "BMD_File")
        self.assertIn("src/game/actors/daPiano_c/InitResources.cpp",
                      global_row["consumer_sources"])

        field_row = next(row for row in candidates
                         if row["candidate_kind"] == "field")
        self.assertEqual(field_row["current_name"], "t+0x20")
        self.assertEqual(field_row["suggested_name"], "mPianoAttackAnimationFile")
        self.assertEqual(field_row["confidence"], "medium")

        self.assertEqual(len(layouts), 1)
        self.assertEqual(layouts[0]["confidence"], "high")
        self.assertEqual(
            layouts[0]["suggested_path"],
            "src/game/actors/daPiano_c/__sinit_ov063_test.c",
        )

    def test_candidate_blocks_one_owner_with_multiple_assets(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = pathlib.Path(tmp)
            src = root / "src"
            src.mkdir()
            (src / "sample.c").write_text(
                "void f(void) {\n"
                "  func_02017acc(data_ov047_02112658, 1);\n"
                "  func_02017b4c(data_ov047_02112658, 2);\n"
                "}\n",
                encoding="utf-8",
            )
            old_repo = AC.REPO
            try:
                AC.REPO = root
                rows = AC.scan_references(src, [
                    AC.AssetHandle(1, 10, "data/stage/a.bmd", 10),
                    AC.AssetHandle(2, 11, "data/stage/b.kcl", 20),
                ])
                candidates = AC.build_rename_candidates(rows, src)
            finally:
                AC.REPO = old_repo

        self.assertEqual(len(candidates), 1)
        self.assertEqual(candidates[0]["confidence"], "blocked")
        self.assertEqual(candidates[0]["suggested_name"], "")
        self.assertIn("multiple asset paths", candidates[0]["blocker"])

    def test_mangled_resource_method_supplies_medium_confidence_layout_owner(self):
        self.assertEqual(
            AC.resource_owner_from_source(
                "src/_ZN14QuestionSwitch13InitResourcesEv.cpp"
            ),
            ("QuestionSwitch", "mangled-resource-method"),
        )
        self.assertIsNone(
            AC.resource_owner_from_source("src/_ZN7Message11DisplayTextEt.cpp")
        )

    def test_resolve_reads_literals_as_handles_not_file_ids(self):
        handles = [
            AC.AssetHandle(1, 0x123, "data/a.bmd", 10),
            AC.AssetHandle(2, 0x001, "data/b.kcl", 20),
        ]
        # 1 is a handle, so it must name a.bmd and never the file_id 1 asset.
        self.assertEqual(
            [h.path for _, m in AC.resolve_queries(["1", "0x2"], handles, []) for h in m],
            ["data/a.bmd", "data/b.kcl"],
        )

    def test_resolve_matches_path_fragments_and_owner_symbols(self):
        handles = [AC.AssetHandle(5, 0x9, "data/special_obj/kb1_ball/kb1_ball.bmd", 7)]
        references = [{
            "raw_id": "0x0005", "status": "runtime-handle",
            "owner": "data_ov044_02111680",
        }]
        by_fragment = AC.resolve_queries(["kb1_ball"], handles, references)
        self.assertEqual([h.handle for h in by_fragment[0][1]], [5])
        by_owner = AC.resolve_queries(["data_ov044_02111680"], handles, references)
        self.assertEqual([h.handle for h in by_owner[0][1]], [5])

    def test_resolve_reports_no_match_for_encoded_values(self):
        handles = [AC.AssetHandle(1, 0x123, "data/a.bmd", 10)]
        self.assertEqual(AC.resolve_queries(["0x9807"], handles, []), [("0x9807", [])])

    @staticmethod
    def _fake_rom(directory, fnt=(0x100, 0x10), fat=(0x120, 0x20), size=0x200,
                  ovt9=(0x140, 0x20), ovt7=(0, 0)):
        """A blob shaped like a cartridge as far as the NitroFS words go.

        Only the header offsets matter here: 0x40 fnt_offset, 0x44 fnt_size,
        0x48 fat_offset, 0x4c fat_size, and the overlay half at 0x50 arm9 and
        0x58 arm7. The spans are filled with distinct byte patterns so a copy
        that reads the wrong offset cannot pass. The arm7 pair defaults to
        0 + 0, which is what SM64DS's own cartridge carries.
        """
        import struct
        blob = bytearray(size)
        struct.pack_into("<IIII", blob, AC.ROM_HEADER_FNT,
                         fnt[0], fnt[1], fat[0], fat[1])
        struct.pack_into("<IIII", blob, AC.ROM_HEADER_OVT,
                         ovt9[0], ovt9[1], ovt7[0], ovt7[1])
        for off, length, first in ((fnt[0], fnt[1], 0x10),
                                   (fat[0], fat[1], 0x80),
                                   (ovt9[0], ovt9[1], 0x40)):
            # only fill what fits; a slice assignment that ran off the end
            # would GROW the bytearray and quietly repair the very truncation
            # the refusal test is about
            fits = max(0, min(length, size - off))
            blob[off:off + fits] = bytes(range(first, first + fits))
        path = pathlib.Path(directory) / "fake.nds"
        path.write_bytes(bytes(blob))
        return path

    def test_nitrofs_tables_are_copied_verbatim_at_the_header_offsets(self):
        with tempfile.TemporaryDirectory() as tmp:
            rom = self._fake_rom(tmp)
            out = pathlib.Path(tmp) / "assets"
            meta = AC.write_nitrofs_tables(out, rom)
            self.assertEqual(meta, {"fnt_offset": 0x100, "fnt_size": 0x10,
                                    "fat_offset": 0x120, "fat_size": 0x20,
                                    "ovt9_offset": 0x140, "ovt9_size": 0x20,
                                    "ovt7_offset": 0, "ovt7_size": 0})
            self.assertEqual((out / "nitrofs_fnt.bin").read_bytes(),
                             bytes(range(0x10, 0x20)))
            self.assertEqual((out / "nitrofs_fat.bin").read_bytes(),
                             bytes(range(0x80, 0xa0)))
            self.assertEqual((out / "nitrofs_ovt9.bin").read_bytes(),
                             bytes(range(0x40, 0x60)))
            # An empty arm7 pair writes no file at all -- an empty blob would
            # read as a table that exists and happens to be zero long.
            self.assertFalse((out / "nitrofs_ovt7.bin").exists())
            rows = (out / "nitrofs.tsv").read_text(encoding="utf-8").splitlines()
            self.assertEqual(rows[0], "key\tvalue")
            self.assertIn("fat_offset\t288", rows)
            self.assertIn("ovt9_offset\t320", rows)
            self.assertIn("ovt7_size\t0", rows)

    def test_nitrofs_span_outside_the_image_is_refused(self):
        # A span that runs off the end is a wrong-version or truncated ROM.
        # Copying it short would produce a name table the walker reads past.
        with tempfile.TemporaryDirectory() as tmp:
            rom = self._fake_rom(tmp, fat=(0x1f0, 0x40))
            with self.assertRaises(ValueError) as caught:
                AC.write_nitrofs_tables(pathlib.Path(tmp) / "assets", rom)
            self.assertIn("fat", str(caught.exception))

    def test_overlay_table_span_outside_the_image_is_refused(self):
        # A zero pair is legal (that processor has no overlays); a non-empty
        # pair that runs off the end is a truncated or wrong-version ROM, and
        # a short copy would hand the ROM's own overlay reader a record it
        # would then copy code from.
        with tempfile.TemporaryDirectory() as tmp:
            rom = self._fake_rom(tmp, ovt9=(0x1f0, 0x40))
            with self.assertRaises(ValueError) as caught:
                AC.write_nitrofs_tables(pathlib.Path(tmp) / "assets", rom)
            self.assertIn("arm9 overlay table", str(caught.exception))

    def test_overlay_table_size_must_be_whole_records(self):
        # 32 bytes per OverlayInfo. A size that is not a multiple of it means
        # the header was read at the wrong offset, and every record after the
        # first would be shifted.
        with tempfile.TemporaryDirectory() as tmp:
            rom = self._fake_rom(tmp, ovt9=(0x140, 0x21))
            with self.assertRaises(ValueError) as caught:
                AC.write_nitrofs_tables(pathlib.Path(tmp) / "assets", rom)
            self.assertIn("32-byte OverlayInfo", str(caught.exception))

    @staticmethod
    def _narc(members, names=b"", sub_dirs=()):
        """A NARC with `members` (byte strings) in FAT order.

        `names` is the root directory's BTNF sub-table; `sub_dirs` gives
        (first file id, sub-table) for directories 0xF001.. in order.
        """
        import struct
        fat = struct.pack("<HH", len(members), 0)
        image = b""
        for payload in members:
            fat += struct.pack("<II", len(image), len(image) + len(payload))
            image += payload
        dirs = [(0, names)] + list(sub_dirs)
        main = b""
        tables = b""
        for index, (first, table) in enumerate(dirs):
            offset = len(dirs) * 8 + len(tables)
            main += struct.pack("<IHH", offset, first,
                                len(dirs) if index == 0 else 0xf000)
            tables += table + b"\0"
        fnt = main + tables
        blocks = b""
        for tag, body in ((b"BTAF", fat), (b"BTNF", fnt), (b"GMIF", image)):
            body += b"\0" * (-len(body) % 4)
            blocks += tag + struct.pack("<I", len(body) + 8) + body
        return (b"NARC" + struct.pack("<HHIHH", 0xfffe, 0x0100,
                                      0x10 + len(blocks), 0x10, 3) + blocks)

    def test_narc_members_walk_the_archive_name_table(self):
        # Root: a.bmd (id 0), then subdirectory "sub" (0xF001) holding
        # b.kcl and c.bca (ids 1, 2). Sizes come from the FAT, in id order.
        root = b"\x05a.bmd" + b"\x83sub" + (0xf001).to_bytes(2, "little")
        sub = b"\x05b.kcl\x05c.bca"
        data = self._narc([b"A" * 3, b"B" * 5, b"C" * 7], root, [(1, sub)])
        self.assertEqual(AC.narc_members(data),
                         [("a.bmd", 3), ("sub/b.kcl", 5), ("sub/c.bca", 7)])

    def test_archived_ids_are_first_id_plus_member_index(self):
        data = self._narc([b"x", b"yy"], b"\x05p.bmd\x05q.kcl")
        archives = {"arc0.narc": data, "ar1.narc": data}
        assets = AC.archived_assets(archives.get)
        self.assertEqual(
            [(a.file_id, a.archive, a.path, a.kind) for a in assets],
            [(0x8000, "ar0", "p.bmd", "model"), (0x8001, "ar0", "q.kcl", "collision"),
             (0x9c00, "ar1", "p.bmd", "model"), (0x9c01, "ar1", "q.kcl", "collision")])

    def test_archive_overflowing_its_id_range_is_refused(self):
        data = self._narc([b""] * (AC.ARCHIVE_ID_SPACING + 1))
        with self.assertRaises(ValueError):
            AC.archived_assets({"arc0.narc": data}.get)

    def test_archive_table_matches_the_arm9_header(self):
        # The first-id table is the ROM's (include/private/arm9_archive_table.h
        # documents it); a drifted copy here would put every archived file
        # under the wrong id.
        import re
        header = (pathlib.Path(__file__).resolve().parent.parent / "include" /
                  "private" / "arm9_archive_table.h").read_text(encoding="utf-8")
        documented = [(name, int(first, 16)) for name, first in
                      re.findall(r"\b([a-z0-9]{3}) (0x[0-9a-f]{4})\b", header)]
        self.assertEqual(documented,
                         [(name, first) for name, _, first in AC.ARCHIVES])

    def test_resolve_reads_high_literals_as_archived_ids(self):
        handles = [AC.AssetHandle(5, 0x9, "data/a.bmd", 7)]
        archived = [AC.ArchivedAsset(0x9c0c, "ar1", "data/obj_kokuten.bmd", 664)]
        results = AC.resolve_queries(["0x9c0c", "5", "kokuten", "0x9c0d"],
                                     handles, [], archived)
        self.assertEqual([[getattr(m, "path") for m in matches]
                          for _, matches in results],
                         [["data/obj_kokuten.bmd"], ["data/a.bmd"],
                          ["data/obj_kokuten.bmd"], []])

    @unittest.skipUnless((AC.DEFAULT_ARCHIVE_DIR / "arc0.narc").is_file() and
                         (AC.DEFAULT_ARCHIVE_DIR / "ar1.narc").is_file(),
                         "needs the extracted ROM's ARCHIVE directory")
    def test_known_archived_ids_resolve_in_the_extracted_rom(self):
        # Pinned against handles the matched source constructs by literal:
        # src/ov002_handles.cpp's coin models, the butterfly's iron ball and
        # the path-lift marker dot.
        by_id = {a.file_id: a.path
                 for a in AC.archived_assets_from_dir(AC.DEFAULT_ARCHIVE_DIR)}
        self.assertEqual(
            {i: by_id.get(i) for i in (0x8005, 0x8006, 0x9c06, 0x9c07, 0x9c00, 0x9c0c)},
            {0x8005: "data/normal_obj/coin/coin_poly32.bmd",
             0x8006: "data/normal_obj/coin/coin_poly4.bmd",
             0x9c06: "data/normal_obj/coin/coin_blue_poly32.bmd",
             0x9c07: "data/normal_obj/coin/coin_blue_poly4.bmd",
             0x9c00: "data/enemy/iron_ball/iron_ball.bmd",
             0x9c0c: "data/normal_obj/obj_kokuten/obj_kokuten.bmd"})


if __name__ == "__main__":
    unittest.main()
