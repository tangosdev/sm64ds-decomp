#include "types.h"
#include "Ov007Model.h"
#include "math/MtxStack.h"
extern void Matrix4x3_RotateZYX(void *mat, int a, int b, int c);

/* Builds the model's matrix: rotation, then pos as the translation, then
 * combined with `other` through MTX_Concat43. */
void Model_UpdateMatrix(Ov007Model *m, void *other) {
    MTX_Identity43_(&m->matrix);
    Matrix4x3_RotateZYX(&m->matrix, m->rotX, m->rotY, m->rotZ);
    m->matrix.t.x = m->pos.x;
    m->matrix.t.y = m->pos.y;
    m->matrix.t.z = m->pos.z;
    MTX_Concat43(&m->matrix, other, &m->matrix);
}
