# System-class field provenance

Evidence tables for the classes that are *not* actors: the particle engine's
tracker, the minimap, the level scene, and the BMD model file. An actor is
documented by its own `InitResources` / `Behavior` / `Render`; these four are
driven from call sites scattered across the whole tree, so each row below cites
the file that proves it rather than a single owning source.

Every name here is byte-neutral: it renames a field, it does not change a type
that the compiler can see a width for. Where the evidence proves only a *kind*
and not a *role*, the field keeps its offset in the name (`mFlamethrowerBlueACallback`) so
the name does not overclaim.

---

## dPa_c (was `Particle::SysTracker`) — `include/dPa_c.h`

> The tree called this class `Particle::SysTracker` (header
> `Particle__SysTracker.h` (since folded into `include/dPa_c.h`), and before that a flat C `struct Particle`
> in `Particle.h`). Neither name was the ROM's: the mangled names were coined
> here. It is `dPa_c` because it owns the `dPa_c::level_c` at +0x8 and the bank
> of `level_c` callbacks at +0x750, and its methods share one translation unit
> with them; see `notes/particle-dpa-naming.md`. Every field below keeps its
> name and offset.

There is one current instance and its address lives in the global
`gParticleControl` (0x0209ee74, was `data_0209ee74`; named after TP's
`dPa_control_c`): `_ZN5dPa_cC1Ev` writes it, `_ZN5dPa_cD1Ev` clears it, and
every particle helper reaches the object through it. The evidence is spread
over eleven files, none of which is a method of the class.

### The head of the object

| Offset | Name | Evidence |
| --- | --- | --- |
| 0x000 | `mResourceFile` | `_ZN5dPa_c10InitialiseEv` stores either `data_02075f14` (the file, used in place) or a heap buffer it fills with `DecompressLZ16`, then hands it to the manager via `SPLManager_LoadResources`. `_ZN5dPa_cD1Ev` frees it through `Memory::Deallocate` *only* when it is not `data_02075f14` — i.e. only when the tracker owns the decompressed copy. Was `pad_000[0x4]`. |
| 0x004 | `mManager` | The `Particle::Manager`. `Initialise` allocates it with `SPLManager_New(...)` and pokes `0x8000` into its `+0x30`; `_ZN8Particle9RenderAllEv` and `_ZN5dPa_c6UpdateEv` pass it straight to the render/update entry points; `_ZN8Particle6System9NewSimpleEj5Fix12IiES2_S2_` and `src/engine/particle/Particle_SysTracker_Contents.cpp` (`dPa_c::level_c::emitter_c::entry`) call `Particle::Manager::AddSystem` on it. Was `unk_004` typed `s32`, now `void *`. |
| 0x008 | `mLevel` | `dPa_c::level_c`, the level-emitter registry. `System::FromUniqueID` calls `level_c::get(this + 8, uniqueID)`; the constructor and destructor run `level_c::level_c` (0x02021c90) / `level_c::cleanup` (0x02021b98) on the same address, and `dPa_c::Update` runs `level_c::execute` (0x02021bec). Was `mContents` of a coined `Particle::SysTracker::Contents`: that mangled name was ours, not the ROM's. The ROM proves `dPa_c::level_c` (the callback RTTI is nested in it and every slot stores a `level_c::callback_c`), and the routines are Twilight Princess's real `dPa_control_c::level_c` algorithm, whose method names the class now uses (include/dPa_c.h). |

### The callback bank, 0x750 upward

`Particle::System::New(uniqueID, effectID, x, y, z, dir, callback)` is called
throughout the tree in one shape:

```c
*(u32*)(base + N) = System::New(*(u32*)(base + N), effect, x, y, z, dir, base + N + 4);
```

so slot `N` is a *last system unique ID* and `N + 4` is a
`dPa_c::level_c::callback_c` subobject. Three call sites give both halves a role:

| ID slot | Callback | Effect | Proving file |
| --- | --- | --- | --- |
| 0x750 `mRunningSlidingDustSystemID` | 0x754 `mRunningSlidingDustCallback` | 0xda | `src/engine/particle/Particle.cpp` |
| 0x768 `mBigSplashSystemID` | 0x76c `mBigSplashCallback` | 0xdd | `src/engine/particle/Particle.cpp` |
| 0x78c `mRippleSystemID` | 0x790 `mRippleCallback` | 0x109 | `src/engine/particle/Particle.cpp` |

Two more callbacks are named without an ID slot, because their `New*` wrapper
takes the unique ID from the caller instead:

| Offset | Name | Evidence |
| --- | --- | --- |
| 0x810 | `mWeatherCallback` | `_ZN8Particle6System10NewWeatherEjj5Fix12IiES2_S2_PK11Vector3_16fj` builds `gParticleControl + 0x810` and passes it as the callback. |
| 0x814 | `mWeatherCallbackCount` | The same function writes its `numWeatherEffectsNow` argument to `callback + 4`, which is this byte; the constructor seeds it `1`. It is a member of the 0x810 object, not an independent field. |
| 0x818 | `mCleanParticleCallback` | `System::NewCleanParticle` (was `NewUnkCallback818`) passes it. Nothing names the effect; the member and the wrapper take the name of the ROM-RTTI class constructed there, `cleanParticleCallback_c`. |

The remaining slots are named only as far as the evidence goes. Two structural
facts carry them:

* **The constructor zeroes exactly ten `s32`s in the tail** — 0x750, 0x75c,
  0x768, 0x774, 0x780, 0x78c, 0x798, 0x7a4, 0x7b0, 0x7c0 — and no others. That
  is precisely the set of words sitting four bytes below a callback subobject,
  and it includes all three ID slots proven above. `0x7fc` and `0x804` are
  *not* in that set: the constructor seeds them `0x3000` and (finally)
  `0x4b000`, Fix12 3.0 and 75.0. They are `fitWaterCallback_c::waterOffset`
  of the callbacks at 0x7f8 and 0x800.
* **Every callback subobject is constructed by storing the base
  `dPa_c::level_c::callback_c` vtable at 0x0208f3b4 and then overwriting it with a
  derived vtable**, which is exactly what the real
  `dPa_c::level_c::simpleCallback_c` C1/C2 pair does. That is the "this is a Callback"
  evidence for the `mCallback_*` fields. The derived vtables also pair objects
  up: 0x76c and 0x778 both take `data_0208f3e4`, and 0x7f8 and 0x800 both take
  `data_0208f454`, so each pair is two instances of one callback class — which
  is why 0x7fc and 0x804 (their `+4` parameters) exist in the same shape.

Constructed by helper, so the class is known but not the role:
`_ZN5dPa_c7level_c16simpleCallback_cC1Ev` builds the complete objects at
0x754, 0x760, 0x79c, 0x7a8; its C2 sibling at 0x020226a4 builds the base
subobjects at 0x76c, 0x778, 0x784, 0x790, 0x808; the RTTI-backed
`dPa_c::level_c::scaleCallback_c` C1 builds 0x7b4, 0x7c4, 0x7d4, 0x7e4.

Every slot is now named by the one `Particle.cpp` wrapper that passes it:
the id/callback pairs for the effect the wrapper hard-wires, the shared
callbacks (no id slot) for their ROM-RTTI class.

| Slot | Members | Wrapper (was) | Effect |
| --- | --- | --- | --- |
| 0x75c/0x760 | `mMegaRunningSlidingDust{SystemID,Callback}` | `Particle::MegaRunningSlidingDustAt` (`func_02022b04`) | 0x61 |
| 0x774/0x778 | `mSplash{SystemID,Callback}` | `System::NewSplash` (`func_02022a4c`) | 0xdf |
| 0x780/0x784 | `mBubble{SystemID,Callback}` | `System::NewBubble` (`func_020229f0`) | 0xc4 |
| 0x798/0x79c | `mRedFlame{SystemID,Callback}` | `System::NewRedFlame` (`func_0202293c`) | 0x118 |
| 0x7a4/0x7a8 | `mBlueFlame{SystemID,Callback}` | `System::NewBlueFlame` (`func_020228dc`) | 0x117 |
| 0x7b0/0x7b4 | `mFlamethrowerRedA{SystemID,Callback}` | `System::NewFlamethrowerRedA` (`func_02022864`) | 0x51 |
| 0x7c0/0x7c4 | `mFlamethrowerRedB{SystemID,Callback}` | `System::NewFlamethrowerRedB` (`func_020227ec`) | 0x52 |
| 0x7d0/0x7d4 | `mFlamethrowerBlueA{SystemID,Callback}` | `System::NewFlamethrowerBlueA` (`func_02022774`) | 0x4f |
| 0x7e0/0x7e4 | `mFlamethrowerBlueB{SystemID,Callback}` | `System::NewFlamethrowerBlueB` (`func_020226fc`) | 0x50 |
| 0x7f0 | `mCheckWaterCallback` | `System::NewCheckWater` (`func_02022d44`) | caller's |
| 0x7f4 | `mCheckWaterRippleCallback` | `System::NewCheckWaterRipple` (`func_02022d00`) | caller's |
| 0x7f8 | `mFitWaterCallback` | `System::NewFitWater` (`func_02022cbc`) | caller's |
| 0x800 | `mFitWaterRaisedCallback` | `System::NewFitWaterRaised` (`func_02022c80`) | caller's |
| 0x808 | `mCheckYoganCallback` | `System::NewCheckYogan` (`func_02022c3c`) | caller's |

`NewSplash` passes `&mBigSplashCallback` (0x76c), not 0x778, so
`mSplashCallback` is constructed but never handed to `New`; the byte match
pins the offset.

Outside `dPa_c`, ROM RTTI and the vtable slots identify the constructor at
0x02022298 as `dPa_c::level_c::edStarKiraCallback_c` C1. Its 64 tracking
records begin at 0x8: compiling byte-aligned storage instead places them in the
base class's 0x6 tail padding, so the ROM's address proves the original record
type had at least four-byte alignment. The record initializer remains unnamed
until separate evidence supports its historical type name.

### Shadow structs collapsed onto the header

`gParticleControl` (then `data_0209ee74`) was declared six different ways across the tree — `char*`,
`void*`, and three private one-off structs (`ParticleSysTracker` twice, with
different fields, and `SomeGlobal`). All but one now declare it
`struct Particle *` and reach members by name; every one was re-verified
byte-identical. The one-time exception was the simple callback's
`SpawnParticles`, which opened `namespace Particle { ... }` — including
`Particle.h` there made the struct name and the namespace name collide, so it
kept a local shadow. That no longer holds: the function is now
`src/engine/particle/d_pa.cpp`,
a real `dPa_c::level_c::simpleCallback_c` method that opens no namespace,
includes `Particle__System.h`, and reaches `gParticleControl->mManager` by name.

The old hand-written constructor was typed `struct Particle *self`
and reached the callback's own `s16` as `&self->unk_004`. That was never a
`SysTracker`: ROM RTTI names it `dPa_c::level_c::simpleCallback_c`, and the two
objects only agreed because both start with a pointer-sized word. Its two ROM
constructor variants are now generated from the real nested C++ class.

### The third shadow — collapsed onto the real names

`Particle__SysTracker.h` is a *third* declaration of this class, and it
is what `src/engine/particle/Particle.cpp` and
`src/engine/particle/Particle.cpp` include. A later pass that owned the
file finished it: its three fields now read `mResourceFile` / `mManager` /
`mContents`, with the same types `Particle.h` carried, so all three
declarations of the class spell the head identically.

Only the head is declared there, and that is deliberate — the two including
functions touch 0x000, 0x004 and 0x008 and nothing else, so a 0x747-byte tail
would be a claim neither of them backs.

The same change collapsed the raw pokes in both bodies. `Initialise` reached
the manager eleven times as `*(char**)((char*)&self->unk_004)` and the resource
file seven times as `*(char**)((char*)self)`; both are now plain
`self->mManager` / `self->mResourceFile`, and `Update`'s two accesses likewise.
Both functions still reproduce byte-exact under 2004/b56 (checked per function
with `build_pin`'s `verify`, from `tools/build_pin.py`).

What is still NOT merged is the three *declarations* into one. `include/dScStage_c.h`
must keep its own copy because `dScStage_c` embeds the object by value and needs the
declared-never-defined destructor. The second reason has since lapsed: the
simple callback's `SpawnParticles` no longer opens `namespace Particle`, so a
header declaring a struct of that name no longer collides there and the
function takes the shared declaration from `include/Particle__System.h`. Only
the `dScStage_c.h` copy is still held apart; the names converged.
`include/dScStage_c.h`'s own header comment still describes the third
shadow as spelling `unk_`, which is now out of date — that file was frozen for
the pass that made this change.

### Deliberately left alone

* Seven of the ten `mSystemID_*` slots and eleven of the `mCallback_*`
  subobjects keep their offset in the name. The evidence proves what they
  *are*; nothing surviving in the tree says which effect each one drives.

---

## dMap_c — `include/dMap_c.h`

`dMap_c` derives from `dBase_c` and there is one of it. Its own six methods
are the evidence here, but the class is still a system class in the sense that
matters: the fields it computes are consumed by hardware registers and by
`OAM::Render`, not by anything that looks like actor behaviour, and its two
biggest readers carried private shadows of the class rather than including the
header.

### Two 2x2 affine matrices

Both blocks are four consecutive `s32` filled in the same shape — `A` and `B`
from the sine/cosine table `data_02082214` indexed by `angle >> 4` and scaled,
then `C = -B` and `D = A`. That is a rotate-and-scale matrix, and
`OAM::Render`'s overload taking a `Matrix2x2 *` (`_ZN3OAM6RenderEbP7OamAttriiiiP9Matrix2x2`)
names the type in its own mangled signature.

| Offset | Name | Evidence |
| --- | --- | --- |
| 0x050-0x05c | `mBgMatrixA` … `mBgMatrixD` | `dMap_c::Behavior` fills them from `data_02082214` scaled by `mInvScale`, sets `C = -B` and `D = A`, and passes `&mBgMatrixA` to `UpdateMinimap` as a four-word block. `dMap_c::InitResources` seeds 0x1000, 0, 0, 0x1000 — the Fix12 identity. 0x05c was called `mPosX`; `mPosX = mBgMatrixA` in `Behavior` is what makes that name untenable. |
| 0x200-0x20c | `mArrowMatrixA` … `mArrowMatrixD` | `dMap_c::Render` fills them from the same table scaled by `mArrowScale` (0x210), in both the VS and single-player branches, immediately before drawing `OAM::MM_ARROW`. Seeded to the same Fix12 identity. |

### Where the map is centred

| Offset | Name | Evidence |
| --- | --- | --- |
| 0x1e0-0x1e8 | `mMapOriginX/Y/Z` | A per-level constant world position. `InitResources` writes 0x258000/0/0x64000 for one level group, -0x2bc000/0/-0x2bc000 for another and zero otherwise; nothing else assigns it. |
| 0x1f4-0x1fc | `mMapCenterWorldX/Y/Z` | The centre actually used this frame. `Behavior` copies `mMapOrigin*` into it, projects the player through `dMap_c::GetPosOnMinimap`, clamps the icon to the visible window, unprojects with `dMap_c::GetPosFromMinimapPos` and adds the difference back — so the map scrolls only as far as it must to keep the player on screen. Every icon on the map is projected relative to it, and `mMapCenterX/Y` are recomputed from its x and z. |

### Two fields the header did not reach

| Offset | Name | Evidence |
| --- | --- | --- |
| 0x22e | `mStarIconAnimFrame[12]` | Was `pad_22e[0xc]`. `dMap_c::Render` advances entry `i` by `data_0208ee44`, wraps it at 12, and uses `% 12 > 4` to choose between the two frames of a star marker; it resets the entry to 0 for any star not on the current map. |
| 0x256 | `mStarKeyBlinkTimer` | Was past the end of the declared struct entirely. `Render` increments it, wraps it at 5, and draws the first of the two `OAM::MM_STAR_KEYS` frames while it is below 2. The size assert is unchanged: 0x257 still rounds to 0x258. |

### Shadow structs collapsed onto the header

`dMap_c::Render` carried a 33-field private redeclaration of the class and
`dMap_c::UpdateLevelSpecific` a one-method stub; both now include
`include/dMap_c.h`, which needed `int Render();` and
`static void UpdateLevelSpecific();` added to it. `build/eligible-names.txt` is
byte-identical across that header change.

Collapsing `Render` onto the real header cost one thing: the shadow spelled
0x21c `s16` and the header spells it `u16` (`Behavior` casts every read to
`(u16)`, which is why). `Render` reads it *without* a cast, so the ROM does an
`ldrsh` there and the two call sites now say `(s16)this->mAngle`. Without that
the function is two words off — the only two words in this whole pass that a
rename could have silently changed.

Two raw pokes also collapsed onto members and stayed byte-identical:
`*(u8*)((int)((char*)this + i) + 0x22e) += …` is `mStarIconAnimFrame[i] += …`,
and `*(u8*)((int)this + 0x256) += 1` is `mStarKeyBlinkTimer += 1`.

### Deliberately left `unk_`

0x090, 0x094, 0x098, 0x09c and 0x1ec are each written once, to zero, by
`InitResources`, and no matched function reads any of them. 0x090 sits between
the player-icon arrays and the star-icon arrays and 0x1ec between the two
Vector3s, so a shape can be guessed for both — but a guess is what it would be.

---

## BMD_File — `include/BMD_File.h`

A file-format header, so the evidence is a different shape: nothing has methods
or state, and a field is named by what a loader *reads at a fixed offset and
then does with the result*. Two behaviours carry almost everything here.

**A count that bounds a loop.** `dExtSimpleModel_c::UpdateFileOffsets` walks the header
with `for (i = 0; i < file.X; i++)` over `file.Y + i`, which is what pins each
count/array pair — `numBones`/`bones`, `numTextures`/`textures`,
`numPalettes`/`palettes`, `numMaterials`/`materials`, and now
`numDisplayListGroups`/`displayListGroups`. It also fixes the stride, because
`file.Y + i` is pointer arithmetic on a struct the ROM's own indexing sizes.

**An offset added to a base pointer.** Every field the same function rewrites
as `field += (int)&file` is a file-relative offset, i.e. a pointer, and every
field it leaves alone is not. That is the entire "is a pointer" evidence in
this header, including for the slots still named `unk_*`.

### The display-list chain, 0x0c/0x10

`UpdateFileOffsets` walks it three levels deep, and the shape falls straight
out of the walk: a count at 0x0c, a table at 0x10 of 8-byte records
`{count, pointer}`, and under each of those a run of 0x10-byte records whose
`+0x04` and `+0x0c` are both rebased. Those are now two real types,
`BMD_DisplayListGroup` and `BMD_DisplayList`, and the function reaches them by
name instead of with `*(int *)(m + 4)`-style pokes. Byte-identical.

`+0x08` of the 0x10-byte record is a byte size and `+0x0c` is the bytes handed
to the geometry engine, which is why they are `size` and `data`. `+0x00` and
`+0x04` are `numTransforms` and `transformIds` (2026-12-20):
`ModelComponents::RenderDisplayListGroup` reads the record as a count and a byte list,
maps each byte through `BMD_File::transformBoneMap` and stores the transform
into matrix-stack slot `j` with `G3_StoreMtx(j)`.

### Three names that are not from matched ARM

`BMD_Material::name` / `textureId` / `paletteId`, and the matching
`BMD_Texture::name` and `BMD_Palette::name`, are *empirical*, and the
distinction is worth keeping straight. No matched function in the tree reads
any of them — the BMD parse itself is still `GetModelBufferSize` / `func_020462d0`.
What matched code proves is only that the word at `+0x00` of each record is a
file-relative pointer, because `UpdateFileOffsets` rebases it.

The names are empirical. Parsing the cartridge bytes reads `+0x00` as a name string and gets
`mat_bm_body` / `mat_bm_eye` / `mat_bm_head` / `mat_bm_head_c`, and indexes
`textures` with `+0x04` and `palettes` with `+0x08` to get `mario_body` /
`mario_eye_1` / `mario_head`. Rendering the right pixels out of the real
cartridge data is good evidence, but it is a different kind of evidence from
reading the ROM's instructions, and a later reader should know which one they
have. `textureId` and `paletteId` were flat `pad_04[0x20]` before.

`flags` at 0x24 stays as it is. `dExtSimpleModel_c::HideMaterial` ORs bit 31 in and
`ShowMaterial` clears it, so the field is at least partly a flag word; the same
word is also the DS specular/emission material colour. Both can be
true of one register-shaped word, and neither reading is complete, so the
conservative name stands.

### Deliberately left `unk_`

| Field | What is actually known |
| --- | --- |
| `BMD_File::unk_2c` | Rebased unconditionally. A pointer, to nothing named. |
| `BMD_File::unk_30` | Guards the block below: `if (file.unk_30 == 0) return;`. A count or a flag; the code never distinguishes. |
| `BMD_File::unk_34` | Rebased, and then its first four words are each rebased. A block of exactly four pointers — nothing says to what. |
| `BMD_Texture::unk_0c` | Not rebased, not read. |

(Most of the rows this table had are named now; see the header.) `BMD_Bone::id`
and `name` (2026-12-20, formerly `unk_00`/`unk_04`) are empirical in the same
way as the material names above: in all 1073 file bones across the cartridge's
455 BMDs, `+0x00` equals the bone's index and `+0x04` points at a printable name
(`mario_all_root`, `skl_root`, `leg_l1`, ...). The bone-tree walks in
`ModelComponents.cpp` read `+0x08/+0x0a/+0x0c` as parent, first-child and
next-sibling offsets; rebuilding each tree from the child and sibling links
reproduces every `+0x08` parent offset in the same 1073 bones.
Those three are `BMD_Bone::parentOffset` / `childOffset` / `siblingOffset` now,
with the rest-pose `scaleX..Z` at 0x10 and `rotX..Z` at 0x1c that
`func_020462d0` copies into the `ModelBone` (2026-12-21). `id` is an `s16`
because all three walks load it with `ldrsh`.

---

## dScStage_c — `include/dScStage_c.h`

`dScStage_c` is the playable level scene, and it had no `unk_` fields of its own:
the thirty this pass was pointed at all belonged to the `Particle::SysTracker`
embedded at 0x50, which is `Particle::SysTracker` (`Particle__SysTracker.h`) and is
covered by the table at the top of this file. The two copies are kept identical
by hand. (`Particle__SysTracker.h` is a third copy; it spelled `unk_`
until a later pass that owned it collapsed its three fields onto these same
names -- see "The third shadow" above.)

What was left here was *padding* rather than `unk_`, and two runs of it turned
out to be real structure.

### 0x8bc — the eight area records

Was `pad_8bc[0x60]`, and four functions were walking it by hand with a 0xc
stride. It is an array of eight `StageArea` (first named `StageTexAnimSlot`),
one per entry of the level record's table (`data_0209f340`), and the member is
`mAreas`. Slot i is area i: `HideArea`/`ShowArea`/`IsAreaShowing` index it by
area id, `GetMinimapID` by an actor's `mAreaId`:

| Offset | Name | Evidence |
| --- | --- | --- |
| 0x00 | `mTransformer` | `dScStage_c::LoadTextureTransformers` news a 0x14-byte `dExtAnmTexSRT_c`, constructs it, stores it here and calls `SetFile` on it; `dScStage_c::RenderModel` passes it to `dExtAnmTexSRT_c::Update`; `dScStage_c::CleanupResources` destroys it through its vtable. |
| 0x04 | `mShowing` (was `mActive`) | The area's showing flag: `HideArea` clears it, `ShowArea` sets it, `IsAreaShowing` returns it. A blinded melonDS run (EU, 10/10) confirmed it: clearing it hid the area's room and every actor bound to the area. It gates the slot in three places: `dScStage_c::Render` only advances the animation when it is set, and `dScStage_c::RenderModel` and `dScStage_c::RenderModelTransparent` both use it to decide whether that part's materials get the transparent bit or lose it. |
| 0x08 | `mBlockList` | `dScStage_c::CleanupResources` walks it as a singly linked list, freeing each block and following the next pointer at the block's `+0x0c` — which is inside the *block*, not the slot; the slot's own stride is 0xc. |

Three private redeclarations of this record existed —
`struct Slot` in `dScStage_c::RenderModel`, `struct AnimSlot` in `dScStage_c::Render`,
and raw `char *` arithmetic in `dScStage_c::CleanupResources`,
`dScStage_c::RenderModelTransparent` and `dScStage_c::LoadTextureTransformers`. All but
`dScStage_c::Render`'s (which carries its own full shadow of `dScStage_c` and is a larger
change) now use the header type. Every one re-verified byte-identical.

### 0x9c4 — the two-phase load latch

Was inside `pad_9c0[0x8]`, reached as `*(s32*)((char*)thiz + 0x9c4)`.
`dScStage_c::InitResources` runs its entire first block only while it is zero, sets
it to 1 at the end of that block when `data_0209fc68` says a wait is needed,
and then — on this call and every later one — returns -1 while
`func_020308a8()` reports the load unfinished. That is a "call me again" latch,
so the field is `mWaitingForLoad`. `dScStage_c::InitResources` itself carries a
local shadow of the class and still spells it as a raw poke; the header now
names the field for anything that includes it.

`skyboxModel` became `mSkyboxModel`, for the `m`-prefix convention the rest of
the class already follows.

### A side effect worth recording

`build/eligible-names.txt` gained one entry across this pass and lost none:
`_ZN17dExtSimpleModel_c17UpdateFileOffsetsER8BMD_File` became eligible once the raw
`*(int *)(m + 4)` pokes in it were replaced by the `BMD_DisplayList` /
`BMD_DisplayListGroup` field accesses. Collapsing a shadow onto a real type is
not only a readability change; it can move a file across the eligibility gate.
