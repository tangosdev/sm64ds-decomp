#ifndef NITRO_FX_FX_MTX33_H
#define NITRO_FX_FX_MTX33_H

/*
 * NitroSDK's 3x3 matrix library (nitro/fx/fx_mtx33.h, libraries/fx/src/
 * fx_mtx33.c), arm9 .text 0x020524f0..0x020527c0, under the SDK's own
 * signatures. Only the routines some caller names are declared, each here
 * and nowhere else (issue #5894).
 *
 * These take the SDK's VecFx32 and MtxFx33. The game's Vector3 is a VecFx32
 * with constructors, and its Matrix3x3 is the same type as MtxFx33
 * (nitro/fx/fx.h), so callers pass them with no cast (issues #5207, #5894).
 *
 * Parameters are unnamed on purpose: each named parameter in a declaration
 * costs every C++ file that includes this header a compiler @NNN number.
 */

#include "nitro/fx/fx.h"

#ifdef __cplusplus
extern "C" {
#endif

/* dst = vec * m, the rotation alone; dst may alias vec. */
void MTX_MultVec33(const VecFx32 *, const MtxFx33 *, VecFx32 *);

/* ab = a * b; ab may alias a or b. */
void MTX_Concat33(const MtxFx33 *, const MtxFx33 *, MtxFx33 *);

/* m = identity. */
void MTX_Identity33_(MtxFx33 *);

/* m = rotation about one axis, from its sine and cosine. */
void MTX_RotX33_(MtxFx33 *, fx32, fx32);
void MTX_RotY33_(MtxFx33 *, fx32, fx32);
void MTX_RotZ33_(MtxFx33 *, fx32, fx32);

/* dst = src in its upper-left 3x3, the rest of the identity around it. */
void MTX_Copy33To44_(const MtxFx33 *, MtxFx44 *);

#ifdef __cplusplus
}
#endif

#endif /* NITRO_FX_FX_MTX33_H */
