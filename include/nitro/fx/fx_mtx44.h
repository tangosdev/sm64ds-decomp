#ifndef NITRO_FX_FX_MTX44_H
#define NITRO_FX_FX_MTX44_H

/*
 * NitroSDK's 4x4 matrix library (nitro/fx/fx_mtx44.h, libraries/fx/src/
 * fx_mtx44.c), under the SDK's own signatures. Only the routines some caller
 * names are declared, each here and nowhere else (issue #5894).
 *
 * Parameters are unnamed on purpose: each named parameter in a declaration
 * costs every C++ file that includes this header a compiler @NNN number.
 */

#include "nitro/fx/fx.h"

#ifdef __cplusplus
extern "C" {
#endif

/* m = identity. */
void MTX_Identity44_(MtxFx44 *);

#ifdef __cplusplus
}
#endif

#endif /* NITRO_FX_FX_MTX44_H */
