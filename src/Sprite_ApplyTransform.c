#include "Ov007Sprite.h"
#include "math/Matrix.h"
#include "nitro/fx/fx_mtx33.h"
#include "nitro/gx/g3imm.h"
#include "nitro/gx/g3imm_cmd.h"

extern void Matrix3x3_RotateXYZ(Matrix3x3 *out, int ax, int ay, int az);

/* Loads the sprite's transform: translate to pos + posOffset, rotate by
 * rotX/rotY/rotZ, then scale by scaleX/scaleY (z stays 1.0). */
void Sprite_ApplyTransform(Ov007Sprite *sprite) {
    VecFx32 trans;
    Matrix3x3 mtx;
    trans.x = sprite->pos.x + sprite->posOffset.x;
    trans.y = sprite->pos.y + sprite->posOffset.y;
    trans.z = sprite->pos.z + sprite->posOffset.z;
    MTX_Identity33_(&mtx);
    Matrix3x3_RotateXYZ(&mtx, sprite->rotX, sprite->rotY, sprite->rotZ);
    G3_MultTransMtx33(&mtx, &trans);
    G3_Scale(sprite->scaleX, sprite->scaleY, 0x1000);
}
