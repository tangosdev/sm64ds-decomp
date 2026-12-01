# ARM7

The ARM7 binary (`arm7.bin`, 0x24B24 bytes) is built from source by the same
config-driven pipeline as the arm9 modules. The ARM7 is a fixed-address
multi-region module — one ROM blob whose crt0 copies the wram and main segments
out to their execution addresses at boot — which dsd's one-region-per-module
model cannot express, so the link is generated in-repo by `tools/staticmod.py`:

    python tools/staticmod.py arm7

or as part of the full ROM build (`tools/rombuild.py`), which byte-verifies the
image against retail as a build gate. Enrollment, symbols and the region table
live in the standard config layout:

- `config/arm7/config.yaml` — region table with the runtime<->storage translation,
  image length and retail SHA-1, toolchain flags.
- `config/arm7/delinks.txt` — file entries carving runtime-address ranges, same
  format as arm9. `.rodata`/`.data`/`.bss` rows are owner-placed variables: the
  variable whose symbols.txt row starts at the range start is compiled inside
  the entry's source and linked exactly there (a trailing `var:name` key covers
  statics whose emitted name collides across translation units).
- `config/arm7/symbols.txt` — enrolled functions/data/bss plus absolute aliases
  for content still carried as retail bytes. All addresses are runtime addresses.

Sources stay in `arm7/src/` rather than `src/`: the src/ layout invariants
(`tools/layout_check.py`) encode arm9 module conventions, and moving the tree
is matching work of its own. `renames.tsv` is the rename evidence ledger for
the arm7 address space.

## Kinds of file

- Real C, no asm of any kind: enrolled, counts as matched.
- `// NONMATCHING (ASM-PRIMITIVE)` + `// HAND-ASM PRIMITIVE`: the original was assembly
  (MRS/MSR, SWP, SWI, divide runtime, BX veneers, crt0). Enrolled, counts as matched.
- `// NONMATCHING (ASM-STANDIN)`: a function that was C but has no matching C yet, kept as
  byte-exact whole-function asm so the full binary builds from source. Enrolled here,
  NOT counted as matched (upstream tools read it as a plain `NONMATCHING` draft).
- `// NONMATCHING` C: the closest C attempt, not enrolled (the build keeps retail bytes),
  banked in `nearmiss/db.jsonl`.
