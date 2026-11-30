//cpp
#include "types.h"

extern "C" {

void Vec3_Add(VecFx32 *out, const VecFx32 *a, const VecFx32 *b) {
    int ax = a->x, bx = b->x;
    int az = a->z, bz = b->z;
    int ay = a->y, by = b->y;
    out->x = ax + bx;
    out->y = ay + by;
    out->z = az + bz;
}

}
