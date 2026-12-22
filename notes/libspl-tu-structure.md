# libspl and nearby TU structure

This note records the TU-boundary evidence used by the fold/all-shards particle and SDK splits.

## libspl mapping

`pret/pokeplatinum` `lib/spl/meson.build` orders the library objects:

1. `spl_manager.c`
2. `spl_emitter.c`
3. `spl_draw.c`
4. `spl_emit.c`
5. `spl_anim.c`
6. `spl_behavior.c`
7. `spl_list.c`
8. `spl_random.c`

mwccarm emits deferred C bodies in reverse definition order. The SM64DS ROM order is the same object order, with the present subset of each file in the same relative order. The production mapping is therefore:

| TU | functions in ROM order |
| --- | --- |
| `spl_emitter.c` | `SPLEmitter_Emit`, `SPLManager_DoDraw`, `SPLEmitter_Update`, `SPLEmitter_Init`, `SPLUtil_SetTexture_Stub`, `SPLUtil_SetTexture` |
| `spl_draw.c` | `SPLDraw_Child_Polygon`, `SPLDraw_Polygon`, `SPLDraw_Child_DirectionalBillboard`, `SPLDraw_DirectionalBillboard`, `SPLDraw_Child_Billboard`, `SPLDraw_Billboard`, `SPLUtil_RotateY`, `SPLUtil_RotateXYZ`, `SPLUtil_DrawXZPlane`, `SPLUtil_DrawXYPlane` |
| `spl_emit.c` | `SPLEmitter_EmitChildren`, `SPLEmitter_EmitParticles`, `SPLUtil_TiltCoordinates`, `SPLEmitter_ComputeOrthogonalAxes` |
| `spl_anim.c` | `SPLAnim_ChildAlpha`, `SPLAnim_ChildScale`, `SPLAnim_Texture`, `SPLAnim_Alpha`, `SPLAnim_Color`, `SPLAnim_Scale` |
| `Particle_Behavior.cpp` | `SPLBehavior_ApplyConvergence`, `SPLBehavior_ApplyCollisionPlane`, `SPLBehavior_ApplySpin`, `SPLBehavior_ApplyMagnet`, `SPLBehavior_ApplyRandom`, `SPLBehavior_ApplyGravity` |
| `spl_list.c` | `SPLList_Erase`, `SPLList_PopFront`, `SPLList_PushFront` |
| `spl_random.c` | `SPLRandom_VecFx32_XY`, `SPLRandom_VecFx32` |
| `Particle_Tracker.c` | `ParticleTrack_UpdateAll`, `ParticleTrack_Clear`, `DefaultTrackProjection` |

`SPLUtil_SetTexture` and its stub are deliberately in `spl_emitter.c`, not `spl_draw.c`: current pokeplatinum places them in `spl_emitter.c`, and SM64DS adjacency agrees (they precede the first `SPLDraw_*` body). The directional-polygon draw routines, list back operations, and other newer APIs are absent from this image.

The tracker triple is not in pokeplatinum libspl. It is separated as game code because `ParticleTrack_Clear` and `ParticleTrack_UpdateAll` share the 0xc-byte tracking-record layout and `DefaultTrackProjection` is the default projection callback. That is positive internal-cohesion evidence, but the original file name is unknown; `Particle_Tracker.c` is a coined home.

## `spl_manager.c` residual question

The range now left in `Particle_Manager.cpp` (`0x02049d60..0x0204a5bc`) has exact analogues for pokeplatinum's `SPLManager_Emit`, `DeleteEmitter`, `CreateEmitter`, `Draw`, `Update`, `UploadPalettesEx`, `UploadTexturesEx`, `LoadResources` and `New`, in the same order. That is strong evidence that most or all of the range was really `spl_manager.c`. It is not split here because four entries are currently reconstructed as game `Particle::Manager` API, including the C++ `AddSystem` method; moving them into a C libspl TU requires first resolving that semantic API reconstruction and renaming call sites/symbols, which is a separate change from the byte-preserving granularity fix.

## DGT `hmac.c`

`DGT_Hash2CalcHmac` is split out of `DGT_Hash2.c`, leaving the RFC 3174 SHA-1
core and `DGT_SetOverlayTableMode` behind. This follows the three-file DGT
layout (`hash1.c`, `hash2.c`, `hmac.c`) and the fact that the HMAC helper is a
self-contained consumer of the SHA-1 public functions. The file is
`src/engine/dgt/DGT_Hash2CalcHmac.c`, not `hmac.c`: it enrols exactly one
symbol, and this tree names a one-symbol source after its symbol (the srcpath
filename fallback), so the SDK spelling survives as the provenance hypothesis
in the file's header comment.

The evidence is version-dependent rather than decisive. Current ntrtwl/NitroSDK
`libraries/dgt/src/hmac.c` contains the later generic `HmacCalc`, while current
`hash2.c` also carries a `DGT_Hash2CalcHmac` wrapper using the optimized hash2
implementation. SM64DS is older and different: it has no `HmacCalc` symbol and
its HMAC helper directly drives the RFC 3174 `SHA1Reset`/`SHA1Input`/`SHA1Result`
implementation. The split is therefore the best old-SDK reconstruction, not a
claim that the modern file contents are identical.

## FileLoader.cpp and Display.cpp

No split was made.

`FileLoader.cpp` does have a plausible conceptual division into overlay slots, file/heap loaders, archive mounting and asset-handle translation. Against a split, the archive/file half shares the same statics (`data_0209d3b4`, `data_0209d3b8`, `data_0209d3c0`, `gLastUsedFileID`, and archive state through `data_0208eb54`), while the overlay half is small and shares only external FS overlay helpers. The statics do not provide a clean positive seam: several loader layers call both archive-mounting and asset-handle translation helpers, and the byte order is equally consistent with one game file-management TU. Without a reference or an ownership seam, splitting would be speculation.

`Display.cpp` likewise has no positive seam. The BG offset setters write the same shadow state committed by `CommitDisplayState`; the power-switch helpers share `data_0208ee00`/`gSwapBuffersRequested` with the display commit path; and the bringup/callback functions share `gGraphCallback` and the fader pointers. `SetSoundMode`/`GetSoundMode` share only the terminal sound-mode byte and are the weakest part of the fold, but two small functions at the end are not enough evidence to posit a separate original TU. They are documented rather than split.

## `fx_cp.c`

The historical `src/cstd.cpp` was the NitroSDK `libraries/fx/src/fx_cp.c` run. It has been renamed to `src/engine/fx/FX_cp.c` and converted back to C. No `__sinit_cstd.cpp` or `.p__sinit_cstd.cpp` symbol exists, so the file-name-sensitive initializer cascade does not apply. References updated were the arm9 delinks row, the TU manifest (`arm9/FX_cp`), and the nitro/fx/fx_cp.h provenance comment.
