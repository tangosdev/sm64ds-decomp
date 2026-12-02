//cpp
#include "types.h"
#include "nitro/fx/fx_vec.h"

extern "C" {

/* out = a x b, through a local so out may alias either operand. */
void Vec3_Cross(Vector3 *out, Vector3 *a, Vector3 *b) {
    VecFx32 cross;
    VEC_CrossProduct(a, b, &cross);
    out->x = cross.x;
    out->y = cross.y;
    out->z = cross.z;
}

/* The same into the caller's cross, which is then copied to out. */
void func_0203cebc(Vector3 *out, Vector3 *cross, Vector3 *a, Vector3 *b) {
    VEC_CrossProduct(a, b, cross);
    out->x = cross->x;
    out->y = cross->y;
    out->z = cross->z;
}

/* Normalize *src in place, then copy it to *dst. */
void func_0203ce80(Vector3 *dst, Vector3 *src) {
    VEC_Normalize(src, src);
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}
}
