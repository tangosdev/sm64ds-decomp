#ifndef SM64DS_MATH_MATRIX_H
#define SM64DS_MATH_MATRIX_H

#include "types.h"
#include "nitro/fx/fx.h"

/*
 * Fixed-point matrix ABI used by the game's C and C++ interfaces.
 *
 * The type names come from the game's mangled symbols. The element counts and
 * Matrix4x3 translation offsets are corroborated by the matched matrix
 * constructors and vector-transform routines.
 */
/* A 3x3 matrix, row by row: m[i] is the X, Y or Z axis row, m[i][j] its
 * element j, and row[i] the same row as a VecFx32, for code that works on
 * whole rows (Matrix3x3_NormalizeRows). It is NitroSDK's MtxFx33 (nitro/fx/fx.h
 * typedefs that name to this type), so it goes to MTX_MultVec33 as it is. A
 * union, as the SDK's MtxFx33 and the game's Matrix4x3 are. */
typedef union Matrix3x3 {
    fx32 m[3][3];
    VecFx32 row[3];
} Matrix3x3;

/* A 4x3 matrix, row by row: the X, Y and Z axis rows (r, words 0-8) and then
 * the translation (t, words 9-11). It is NitroSDK's MtxFx43 (nitro/fx/fx.h
 * typedefs that name to this type), so the SDK's MTX_ and G3_ routines take
 * it as it is (issue #5894). It keeps the SDK's spellings beside the game's:
 * a[] is the twelve words flat, for code that works on them all at once, and
 * m[row][column] is an element by row, row 3 the translation. row[i] is row
 * i as a VecFx32, for code that normalizes or rebuilds whole rows
 * (ModelComponents::RenderBillboardGroup, dBgW_KcMbg::SetFile). A single element
 * otherwise reads as r.m[row][column] or t.x, t.y, t.z.
 *
 * A union, the way the SDK's own MtxFx43 is one (named elements overlaid on
 * the arrays), because that is what the cartridge shows:
 *  - Every whole-matrix copy is one twelve-word block (three ldm/stm of four).
 *    mwccarm copies a union as one block, but splits a struct copy at member
 *    boundaries, so a plain struct of a 3x3 and a vector copies nine words and
 *    then three.
 *  - The type is trivially destructible. daPiano_c's and daObjCvNewsLift_c's
 *    destructors leave their Matrix4x3 arrays alone, and
 *    __sinit_d_mg3d_esp_anim_set.cpp registers no destructor for its static
 *    one; a destructor would add a __cxa_vec_cleanup and 0x18 bytes to each
 *    of the first two and a registration to the third. So t is the SDK's POD
 *    VecFx32: the game's Vector3 declares a destructor, and a union cannot
 *    hold it. */
typedef union Matrix4x3 {
    fx32 a[12];
    fx32 m[4][3];
    VecFx32 row[4];
    struct {
        Matrix3x3 r;
        VecFx32 t;
    };
} Matrix4x3;

typedef char Matrix3x3_size_must_be_0x24[
    sizeof(Matrix3x3) == 0x24 ? 1 : -1
];
typedef char Matrix4x3_size_must_be_0x30[
    sizeof(Matrix4x3) == 0x30 ? 1 : -1
];

/* The 4x3 identity: 0x1000 down the diagonal, no translation. Callers copy it
 * whole into a matrix to reset it. */
extern const Matrix4x3 IDENTITY_MATRIX4X3;

#endif /* SM64DS_MATH_MATRIX_H */
