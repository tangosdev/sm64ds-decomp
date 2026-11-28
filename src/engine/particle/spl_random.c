/* libspl spl_random.c: random unit vectors. mwccarm emits reverse source order. */
#include "nitro/fx/fx.h"
#include "nitro/fx/fx_cp.h"
#include "nitro/fx/fx_vec.h"
#include "private/spl_particle_views.h"
#include "types.h"

extern u32 gSPLRandomState;

/* A random unit vector: three draws from the SPL LCG, each shifted down 8,
 * for x, y and z, then normalized. The name is pret's SPL's
 * (its spl_random.c, pret-coined). */
void SPLRandom_VecFx32(VecFx32 *out) {
    s32 x = gSPLRandomState * 0x5eedf715u + 0x1b0cb173u;
    gSPLRandomState = x;
    out->x = x >> 8;
    s32 y = gSPLRandomState * 0x5eedf715u + 0x1b0cb173u;
    gSPLRandomState = y;
    out->y = y >> 8;
    s32 z = gSPLRandomState * 0x5eedf715u + 0x1b0cb173u;
    gSPLRandomState = z;
    out->z = z >> 8;
    VEC_Normalize(out, out);
}

/* A random unit vector in the XY plane: two draws from the SPL LCG, each
 * shifted down 8, for x and y, z = 0, then normalized. The name is pret's
 * SPL's (its spl_random.c, pret-coined); pret's file defines
 * SPLRandom_VecFx32 first, and mwccarm emits in reverse source order. */
void SPLRandom_VecFx32_XY(VecFx32 *out) {
    s32 x = gSPLRandomState * 0x5eedf715u + 0x1b0cb173u;
    gSPLRandomState = x;
    out->x = x >> 8;
    s32 y = gSPLRandomState * 0x5eedf715u + 0x1b0cb173u;
    gSPLRandomState = y;
    out->y = y >> 8;
    out->z = 0;
    VEC_Normalize(out, out);
}
