//cpp
#include "Ov007Sprite.h"
#include "Ov007MenuMem.h"

/* Frees a sprite Sprite_Create built: its frames array, then the
 * sprite. */
void Sprite_Destroy(Ov007Sprite *sprite) {
    MenuMem_Free(sprite->frames);
    MenuMem_Free(sprite);
}
