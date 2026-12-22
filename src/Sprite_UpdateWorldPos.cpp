//cpp
#include "Ov007Sprite.h"

extern "C" {

void Camera_Unproject(Ov007Camera *camera, int x, int y, int z, VecFx32 *out);

/* Places a sprite in the world: unprojects its screen position at its depth
 * through the camera into pos. */
void Sprite_UpdateWorldPos(Ov007Sprite *sprite, Ov007Camera *camera) {
    Camera_Unproject(camera, sprite->screenX, sprite->screenY, sprite->depth, &sprite->pos);
}
}
