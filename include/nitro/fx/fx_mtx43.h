#ifndef NITRO_FX_FX_MTX43_H
#define NITRO_FX_FX_MTX43_H

/*
 * NitroSDK's 4x3 matrix library (nitro/fx/fx_mtx43.h, libraries/fx/src/
 * fx_mtx43.c), arm9 .text 0x020527c0..0x02052ec8, under the SDK's own
 * signatures. Only the routines some caller names are declared so far; the
 * rest of the library (MTX_Concat43, MTX_Identity43_, ...) is declared in
 * include/math/MtxStack.h under the game's name for the same type.
 *
 * These take the SDK's VecFx32 and MtxFx43. The game's Vector3 is a VecFx32
 * with constructors, and its Matrix4x3 is the same type as MtxFx43
 * (nitro/fx/fx.h), so callers pass them with no cast (issues #5207, #5894).
 *
 * Parameters are unnamed on purpose: each named parameter in a declaration
 * costs every C++ file that includes this header a compiler @NNN number.
 */

#include "nitro/fx/fx.h"

#ifdef __cplusplus
extern "C" {
#endif

/* dst = vec * m, rotation then translation; dst may alias vec. */
void MTX_MultVec43(const VecFx32 *, const MtxFx43 *, VecFx32 *);

/* dst = inverse of src; -1 (dst untouched) when src is singular, else 0.
 * dst may alias src. */
int MTX_Inverse43(const MtxFx43 *, MtxFx43 *); /* s32 in the SDK */

#ifdef __cplusplus
}
#endif

#endif /* NITRO_FX_FX_MTX43_H */
