//cpp
#include "types.h"
#include "nitro/fx/fx_vec.h"

/* A 3x3 matrix seen as its three row vectors. */
struct Matrix3x3_Vecs {
    Vector3 v0;
    Vector3 v1;
    Vector3 v2;
};

/* Normalize each row of src into the same row of dst. */
extern "C" void Matrix3x3_NormalizeRows(const Matrix3x3_Vecs *src, Matrix3x3_Vecs *dst) {
    VEC_Normalize(&src->v0, &dst->v0);
    VEC_Normalize(&src->v1, &dst->v1);
    VEC_Normalize(&src->v2, &dst->v2);
}
