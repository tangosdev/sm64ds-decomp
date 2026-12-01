# ov007 vector block copies after `Vector3 : VecFx32` (2026-11-30)

Question: now that C++ `Vector3` derives from the POD `VecFx32` (with an explicit
memberwise copy constructor), does Vector3-vs-VecFx32 typing explain any of ov007's
remaining fakematch devices? The pinned compiler gives an `ldm`/`stm` block move for
copy-INIT of a POD and memberwise `ldr`/`str` x3 for copy-init of a `Vector3`;
ASSIGNMENT is memberwise for both.

Answer: no. Nothing in ov007 can be retired by retyping. Every device that exists to get a
block move is on an ASSIGNMENT, memory to memory, and C++ assignment of a `VecFx32` is as
memberwise as assignment of a `Vector3`.

## Where the devices are

`tools/fakematch_inventory.py` on origin/main 02e1634242, restricted to ov007's delinks
files: 17 files with devices. The `volatile` ones (unit020b797c, unit020bd4e8, unit020c3ce4,
func_ov007_020c02d8, 020c0638, 020c12ac, 020c28ac, 020c78b0, 020c806c, 020c940c) are
fill-value and zero spills, an MMIO register (020c19cc) and a divider read (020c7d60). The
pragma pair in func_ov007_020cb7c0 and the `selfthis` in unit020b413c do not copy vectors.
The device sites that do copy vectors are below. unit020c9a84's `Vector3Bits` casts are
spelled `(Vector3Bits &)x`, a form the inventory's launder regex does not count.

| site | destination / source type | device |
|---|---|---|
| unit020be0dc.cpp `Ov007Figure::func_ov007_020beb80` | `Vector3 prevPos` / `VecFx32 *pos` | `*(Vec3Words *)&` |
| same, `sys->position = *pos` | `Vector3` / `VecFx32` | `*(Vec3Words *)&` |
| unit020b8f50.cpp `PickerScene_UpdateMoveAnim`, `a->pos = a->restPos` | `VecFx32` / `VecFx32` | `*(Vec3Words *)&` |
| func_ov007_020bd1c0.cpp, `lights[n]->source = data_ov007_020d7c..` (x2) | `VecFx32` / `VecFx32` | `*(Vector3Bits *)&` |
| unit020c9a84.cpp `Ov007SwingParams::func_ov007_020ca010`, `CopyVec3` and the side rows | `VecFx32` / `VecFx32` | `Vector3Bits`, `SwingSideRows` |

Three of the five already copy `VecFx32` to `VecFx32`, so the new base class cannot affect
them at all.

## Measured (function bytes against the ROM, pinned 2004/b56, rombuild flags)

| function (ROM size) | spelling | size | verdict | block moves |
|---|---|---|---|---|
| func_ov007_020beb80 (0x1e0) | as committed | 0x1e0 | MATCH | 4 |
| | `static_cast<VecFx32 &>(prevPos) = *pos` (= retyping prevPos to VecFx32) | 0x1f0 | no | 2 |
| | `VecFx32 t = *pos; ...prevPos = t;` (POD copy-init temp) | 0x1fc | no | 4 |
| | `Vector3 t = ...; prevPos = t;` | 0x1f0 | no | 2 |
| | `static_cast<VecFx32 &>(sys->position) = *pos` | 0x1ec | no | 2 |
| PickerScene_UpdateMoveAnim (0x37c) | as committed | 0x37c | MATCH | 2 |
| | `a->pos = a->restPos;` | 0x384 | no | 0 |
| | `VecFx32 t = a->restPos; a->pos = t;` | 0x3bc | no | 2 |
| func_ov007_020bd1c0 (0x2e0) | as committed | 0x2e0 | MATCH | 4 |
| | plain `source = data_...` (both sites) | 0x310 | no | 0 |
| func_ov007_020ca010 (0x1c4) | as committed | 0x1c4 | MATCH | 8 |
| | `CopyVec3` as `*dst = *src` | 0x1d4 | no | 6 |
| | side rows as `swing->xPointPos[j] = a` | 0x1d8 | no | 4 |

A POD copy-init does give a block move, but only into the new object. A temporary
copy-initialised and then assigned is a block move into the stack followed by a memberwise
store. The only way to copy-initialise an existing memory location is placement new,
`new (&dst) VecFx32(src)`. That does give the memory-to-memory `ldm`/`stm`, and is the same
size in three of the four functions, but it is still not a match: placement new tests the
pointer for null, so the copy becomes `adds` + `ldmne`/`stmne` (020beb80 +0x1a4..0x1b4,
UpdateMoveAnim +0x284..0x290). It would not be acceptable source anyway: it needs a
TU-local `operator new(size_t, void *)`, and no game code copies a vector that way.

## Conclusion

The existing "Kept (#821 r72/r76/r77)" comments at these sites are still accurate. The
ROM's block moves are what a C struct assignment, or the assignment of an aggregate
member, produces. Typing the vector as `Vector3` or `VecFx32` changes neither. A real
retirement still needs a language-mode or layout change, as r70 found
(`notes/mwccarm-codegen.md` 5.4): compile the file as C, where several of these files are
held in C++ only by member calls, or assign an enclosing POD whose member is the vector.
No source changes.

Trial harness: the four functions above, compiled from the committed file with a textual
substitution, compared word by word against the ROM with the relocation wildcards that
`tools/match.py` uses.
