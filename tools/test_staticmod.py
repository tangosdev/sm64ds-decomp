"""Unit tests for staticmod and arm7 module registration."""
import hashlib
import pathlib
import sys
import tempfile
import unittest
from unittest import mock

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import enroll as EN
import modules as MOD
import relocs as RL
import staticmod as SM


SAMPLE_CONFIG_YAML = """\
module: arm7
image:
  retail: extracted/dsd/arm7/arm7.bin
  length: 0x200
  sha1: 0000000000000000000000000000000000000000
compile:
  include:
    - arm7
  flags: -O4,s -proc arm7tdmi
  asproc: arm4t
link:
  entry: _start
  proc: v4t
regions:
  - name: crt0
    offset: 0x0
    length: 0x40
    storage: 0x02380000
    runtime: 0x02380000
  - name: wram
    offset: 0x40
    length: 0x1C0
    storage: 0x02380040
    runtime: 0x037F8000
    bss: 0x80
"""


class StaticmodConfigTests(unittest.TestCase):
    def test_load_config_and_region_mapping(self):
        with tempfile.TemporaryDirectory() as td:
            modroot = pathlib.Path(td)
            (modroot / "config.yaml").write_text(SAMPLE_CONFIG_YAML, encoding="utf-8")
            cfg = SM.load_config(modroot)
            self.assertEqual(cfg["region_order"], ["crt0", "wram"])
            self.assertEqual(SM.region_of(cfg, 0x02380000, 0x02380040), "crt0")
            self.assertEqual(SM.region_of(cfg, 0x037F8010, 0x037F8050), "wram")
            # bss tail sits immediately after wram's image length
            self.assertEqual(SM.region_of(cfg, 0x037F81C0, 0x037F8200), "wram")
            self.assertIsNone(SM.region_of(cfg, 0x037F8200, 0x037F8250))
            self.assertEqual(SM.storage_offset(cfg, "wram", 0x037F8010), 0x50)

    def test_load_entries_parses_complete_and_var_key(self):
        with tempfile.TemporaryDirectory() as td:
            modroot = pathlib.Path(td)
            (modroot / "delinks.txt").write_text(
                "    .text       start:0x02380000 end:0x02380040\n\n"
                "arm7/src/foo.c:\n"
                "    complete\n"
                "    .text       start:0x037F8000 end:0x037F8040\n"
                "    .rodata     start:0x037F8040 end:0x037F8060 var:crc16_table\n\n"
                "arm7/src/draft.c:\n"
                "    .text       start:0x037F8060 end:0x037F8080\n",
                encoding="utf-8",
            )
            entries = SM.load_entries(modroot)
            self.assertEqual(len(entries), 1)
            self.assertEqual(entries[0]["source"], "arm7/src/foo.c")
            self.assertEqual(entries[0]["rows"][0]["sec"], ".text")
            self.assertIsNone(entries[0]["rows"][0]["var"])
            self.assertEqual(entries[0]["rows"][1]["sec"], ".rodata")
            self.assertEqual(entries[0]["rows"][1]["var"], "crc16_table")

    def test_load_symbols(self):
        with tempfile.TemporaryDirectory() as td:
            modroot = pathlib.Path(td)
            (modroot / "symbols.txt").write_text(
                "OS_EnableInterrupts kind:function(arm,0x14) addr:0x037f8000\n"
                "crc16_table_wl kind:data(0x20) addr:0x037f8040\n",
                encoding="utf-8",
            )
            syms = SM.load_symbols(modroot)
            self.assertEqual(syms["OS_EnableInterrupts"], ("function(arm,0x14)", 0x037F8000))
            self.assertEqual(syms["crc16_table_wl"], ("data(0x20)", 0x037F8040))

    def test_build_rejects_multiple_text_rows_in_one_unit(self):
        with tempfile.TemporaryDirectory() as td:
            root = pathlib.Path(td)
            modroot = root / "config" / "arm7"
            modroot.mkdir(parents=True)
            (root / "arm7" / "src").mkdir(parents=True)
            (root / "arm7" / "src" / "foo.c").write_text("int foo(void) { return 0; }\n", encoding="utf-8")
            blob = b"\0" * 0x200
            cfg_yaml = SAMPLE_CONFIG_YAML.replace(
                "0000000000000000000000000000000000000000",
                hashlib.sha1(blob).hexdigest(),
            )
            (modroot / "config.yaml").write_text(cfg_yaml, encoding="utf-8")
            (modroot / "symbols.txt").write_text("", encoding="utf-8")
            (modroot / "delinks.txt").write_text(
                "arm7/src/foo.c:\n"
                "    complete\n"
                "    .text       start:0x037F8000 end:0x037F8010\n"
                "    .text       start:0x037F8010 end:0x037F8020\n",
                encoding="utf-8",
            )
            with mock.patch.object(SM, "REPO", root):
                with self.assertRaisesRegex(SM.StaticmodError, r"2 \.text rows"):
                    SM.build("arm7", build_dir=root / "build", blob_override=blob)

    def test_build_rejects_empty_or_inverted_row(self):
        with tempfile.TemporaryDirectory() as td:
            root = pathlib.Path(td)
            modroot = root / "config" / "arm7"
            modroot.mkdir(parents=True)
            (root / "arm7" / "src").mkdir(parents=True)
            (root / "arm7" / "src" / "foo.c").write_text("int foo(void) { return 0; }\n", encoding="utf-8")
            blob = b"\0" * 0x200
            cfg_yaml = SAMPLE_CONFIG_YAML.replace(
                "0000000000000000000000000000000000000000",
                hashlib.sha1(blob).hexdigest(),
            )
            (modroot / "config.yaml").write_text(cfg_yaml, encoding="utf-8")
            (modroot / "symbols.txt").write_text("", encoding="utf-8")
            (modroot / "delinks.txt").write_text(
                "arm7/src/foo.c:\n"
                "    complete\n"
                "    .text       start:0x037F8010 end:0x037F8010\n",
                encoding="utf-8",
            )
            with mock.patch.object(SM, "REPO", root):
                with self.assertRaisesRegex(SM.StaticmodError, r"empty or inverted row"):
                    SM.build("arm7", build_dir=root / "build", blob_override=blob)

    def test_build_rejects_image_row_spilling_into_bss_tail(self):
        with tempfile.TemporaryDirectory() as td:
            root = pathlib.Path(td)
            modroot = root / "config" / "arm7"
            modroot.mkdir(parents=True)
            (root / "arm7" / "src").mkdir(parents=True)
            (root / "arm7" / "src" / "foo.c").write_text("int foo(void) { return 0; }\n", encoding="utf-8")
            blob = b"\0" * 0x200
            cfg_yaml = SAMPLE_CONFIG_YAML.replace(
                "0000000000000000000000000000000000000000",
                hashlib.sha1(blob).hexdigest(),
            )
            (modroot / "config.yaml").write_text(cfg_yaml, encoding="utf-8")
            (modroot / "symbols.txt").write_text("", encoding="utf-8")
            # wram image span is 0x037F8000..0x037F81C0, bss tail is 0x037F81C0..0x037F8240
            (modroot / "delinks.txt").write_text(
                "arm7/src/foo.c:\n"
                "    complete\n"
                "    .data       start:0x037F81B0 end:0x037F81D0 var:foo\n",
                encoding="utf-8",
            )
            with mock.patch.object(SM, "REPO", root):
                with self.assertRaisesRegex(SM.StaticmodError, r"escapes its region's image span"):
                    SM.build("arm7", build_dir=root / "build", blob_override=blob)

    def test_resolve_variable_symbols_is_readonly_ignores_undef_and_resolves_locals(self):
        import struct

        # Build a minimal 32-bit LE ELF object with:
        # 0: NULL, 1: .data (4 bytes), 2: .bss (8 bytes), 3: .shstrtab, 4: .strtab, 5: .symtab
        shstrtab = b"\0.data\0.bss\0.shstrtab\0.strtab\0.symtab\0"
        strtab = b"\0my_var\0loc_buf$7\0"
        # Sym 0: NULL
        # Sym 1: defined my_var in .data (sec 1)
        # Sym 2: UNDEF my_var (st_shndx=0) — must not clobber Sym 1
        # Sym 3: function-local static loc_buf$7 in .bss (sec 2)
        symtab = (
            struct.pack("<IIIBBH", 0, 0, 0, 0, 0, 0)
            + struct.pack("<IIIBBH", 1, 0, 4, 0x11, 0, 1)
            + struct.pack("<IIIBBH", 1, 0, 0, 0x10, 0, 0)
            + struct.pack("<IIIBBH", 8, 0, 8, 0x01, 0, 2)
        )
        data_sec = b"\x01\x02\x03\x04"

        off_data = 52
        off_shstr = off_data + len(data_sec)
        off_str = off_shstr + len(shstrtab)
        off_sym = off_str + len(strtab)
        off_shdr = off_sym + len(symtab)

        ehdr = (
            b"\x7fELF\x01\x01\x01" + b"\0" * 9
            + struct.pack("<HHIIIIIHHHHHH", 1, 40, 1, 0, 0, off_shdr, 0, 52, 0, 0, 40, 6, 3)
        )
        shdrs = (
            struct.pack("<IIIIIIIIII", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
            + struct.pack("<IIIIIIIIII", 1, 1, 3, 0, off_data, len(data_sec), 0, 0, 4, 0)
            + struct.pack("<IIIIIIIIII", 7, 8, 3, 0, off_shstr, 8, 0, 0, 4, 0)
            + struct.pack("<IIIIIIIIII", 12, 3, 0, 0, off_shstr, len(shstrtab), 0, 0, 1, 0)
            + struct.pack("<IIIIIIIIII", 22, 3, 0, 0, off_str, len(strtab), 0, 0, 1, 0)
            + struct.pack("<IIIIIIIIII", 30, 2, 0, 0, off_sym, len(symtab), 4, 1, 4, 16)
        )
        elf = ehdr + data_sec + shstrtab + strtab + symtab + shdrs

        with tempfile.TemporaryDirectory() as td:
            obj = pathlib.Path(td) / "a.o"
            obj.write_bytes(elf)
            with self.assertRaisesRegex(SM.StaticmodError, r"duplicate owner-placed"):
                SM.resolve_variable_symbols(obj, ["my_var", "my_var"])
            resolved, sizes = SM.resolve_variable_symbols(obj, ["my_var", "loc_buf"])
            self.assertEqual(resolved, {"my_var": "my_var", "loc_buf": "loc_buf$7"})
            self.assertEqual(sizes, {"my_var": 4, "loc_buf": 8})
            # Verify the .o file was never modified on disk.
            self.assertEqual(obj.read_bytes(), elf)


class Arm7ModuleRegistrationTests(unittest.TestCase):
    def test_iter_symbol_files_skips_absent_arm7_and_covers_present_arm7(self):
        with tempfile.TemporaryDirectory() as td:
            root = pathlib.Path(td)
            arm9 = root / "config" / "arm9"
            arm9.mkdir(parents=True)
            (arm9 / "symbols.txt").write_text("", encoding="utf-8")

            # Without an arm7 symbols.txt, iter_symbol_files does not yield a missing path.
            labels = [m for m, _p in RL.iter_symbol_files(repo=root)]
            self.assertNotIn("arm7", labels)
            self.assertEqual([m for _p, m in RL.module_universe(repo=root)], ["arm9"])

            # Once arm7 symbols.txt exists, both iter_symbol_files and module_universe include it.
            arm7 = root / "config" / "arm7"
            arm7.mkdir(parents=True)
            (arm7 / "symbols.txt").write_text("", encoding="utf-8")
            labels = [m for m, _p in RL.iter_symbol_files(repo=root)]
            self.assertIn("arm7", labels)
            self.assertEqual([m for _p, m in RL.module_universe(repo=root)], ["arm7", "arm9"])

    def test_modules_read_bytes_segmented_translation(self):
        with tempfile.TemporaryDirectory() as td:
            blob = pathlib.Path(td) / "arm7.bin"
            blob.write_bytes(bytes(range(0x100)))
            mod = {
                "name": "arm7",
                "bin": blob,
                "base": 0,
                "segments": [
                    (0x02380000, 0x02380040, 0x0),
                    (0x037F8000, 0x037F80C0, 0x40),
                ],
            }
            self.assertEqual(MOD.read_bytes(mod, 0x02380010, 4), bytes([0x10, 0x11, 0x12, 0x13]))
            self.assertEqual(MOD.read_bytes(mod, 0x037F8010, 4), bytes([0x50, 0x51, 0x52, 0x53]))
            # Outside image segments (e.g. bss tail) returns empty bytes.
            self.assertEqual(MOD.read_bytes(mod, 0x037F80C0, 4), b"")

    def test_enroll_candidates_ignores_arm7_duplicate_sdk_names(self):
        with tempfile.TemporaryDirectory() as td:
            root = pathlib.Path(td)
            arm9 = root / "config" / "arm9"
            arm7 = root / "config" / "arm7"
            src = root / "src"
            arm9.mkdir(parents=True)
            arm7.mkdir(parents=True)
            src.mkdir(parents=True)
            (src / "OS_EnableInterrupts.c").write_text("int OS_EnableInterrupts(void) { return 0; }\n", encoding="utf-8")
            (arm9 / "delinks.txt").write_text(
                "    .text       start:0x02050000 end:0x02050100 kind:code\n",
                encoding="utf-8",
            )
            (arm9 / "symbols.txt").write_text(
                "OS_EnableInterrupts kind:function(arm,size=0x14) addr:0x02050000\n",
                encoding="utf-8",
            )
            (arm7 / "symbols.txt").write_text(
                "OS_EnableInterrupts kind:function(arm,size=0x14) addr:0x037f8000\n",
                encoding="utf-8",
            )
            with mock.patch.object(EN, "CONFIG", root / "config"), \
                 mock.patch.object(EN, "REPO", root), \
                 mock.patch.object(EN, "MODS", root / "mods"), \
                 mock.patch.object(EN, "excluded", return_value=set()), \
                 mock.patch.object(EN.SP, "set_root"):
                with mock.patch.object(EN.SP, "path_for", return_value=src / "OS_EnableInterrupts.c"):
                    cands, skipped = EN.candidates()
            self.assertEqual(len(cands), 1)
            self.assertEqual(cands[0][1], "OS_EnableInterrupts")
            self.assertEqual(dict(skipped), {})


if __name__ == "__main__":
    unittest.main()
