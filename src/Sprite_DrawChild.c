#include "Ov007Sprite.h"
#include "nitro/fx/fx_vec.h"

/* Draws sprite `child` relative to sprite `parent`: child takes parent's
 * scale, colour and alpha, is offset by parent's screen position and depth
 * for the screen -> world pass through the camera, drawn with its world
 * position relative to parent's, and then has its own screen position and
 * depth restored. */
void Sprite_DrawChild(Ov007Sprite *parent, Ov007Sprite *child, struct Ov007Camera *camera) {
    int savedDepth, savedX, savedY;

    child->scaleX = parent->scaleX;
    child->scaleY = parent->scaleY;
    child->color = parent->color;
    child->alpha = parent->alpha;

    savedDepth = child->depth;
    savedX = child->screenX;
    savedY = child->screenY;

    child->screenX += parent->screenX;
    child->screenY += parent->screenY;
    child->depth += parent->depth;

    Sprite_UpdateWorldPos(child, camera);
    VEC_Subtract(&child->pos, &parent->pos, &child->pos);
    Sprite_Draw(child);

    child->screenX = savedX;
    child->screenY = savedY;
    child->depth = savedDepth;
}
