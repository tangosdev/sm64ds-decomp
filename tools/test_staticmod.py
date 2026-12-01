"""Unit tests for staticmod and arm7 module registration."""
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
