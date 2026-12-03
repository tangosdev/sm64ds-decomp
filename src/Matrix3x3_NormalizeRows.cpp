//cpp
#include "types.h"
#include "math/MtxStack.h"
#include "nitro/fx/fx_vec.h"

/* Normalize each row of src into the same row of dst. */
extern "C" void Matrix3x3_NormalizeRows(const Matrix3x3 *src, Matrix3x3 *dst) {
    VEC_Normalize(&src->row[0], &dst->row[0]);
    VEC_Normalize(&src->row[1], &dst->row[1]);
    VEC_Normalize(&src->row[2], &dst->row[2]);
}
