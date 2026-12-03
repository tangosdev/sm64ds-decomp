#ifndef NITRO_GX_G3_UTIL_H
#define NITRO_GX_G3_UTIL_H

#include "types.h"
#include "nitro/fx/fx.h"

/* gx_g3_util.c's matrix builders, under the SDK's names with C linkage
 * (ntrtwl/NitroSDK libraries/gx/src/g3_util.c). Parameters unnamed: a named
 * parameter here renumbers every includer's @NNN.
 *
 * LookAt_ takes the SDK's VecFx32 and MtxFx43, PerspectiveW_ and
 * LoadTexMtxEnv the SDK's MtxFx44 (issue #5894). The fx32 scalars keep the
 * SDK spelling. Both BOOL flags are int, as the SDK's BOOL is: with a bool
 * PerspectiveW_'s definition does not reproduce the ROM body. */

#ifdef __cplusplus
extern "C" {
#endif
void G3i_PerspectiveW_(fx32, fx32, fx32, fx32, fx32, fx32, int, MtxFx44 *);
void G3i_LookAt_(const VecFx32 *, const VecFx32 *, const VecFx32 *, int, MtxFx43 *);

/* Loads the environment-mapping texture matrix (ntrtwl/NitroSDK
 * nitro/gx/g3_util.h). */
void G3_LoadTexMtxEnv(const MtxFx44 *);
#ifdef __cplusplus
}
#endif

#endif
