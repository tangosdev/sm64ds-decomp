#include "Ov007Sprite.h"

/* Sizes sprite s for the camera (Sprite_UpdateWorldSize) as if it sat base's
 * depth further away, then restores its own depth. NumberSprite_Create
 * passes an item view's sprite as base. */
void Sprite_UpdateChildWorldSize(Ov007Sprite *base, Ov007Sprite *s, struct Ov007Camera *camera) {
    int *slot = &s->depth;
    int addend = base->depth;
    int value = *slot;
    int old = s->depth;

    *slot = value + addend;
    Sprite_UpdateWorldSize(s, camera);
    s->depth = old;
}
