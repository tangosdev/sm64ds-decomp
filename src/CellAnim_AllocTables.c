#include "Ov007SpriteBank.h"
#include "Ov007MenuMem.h"

/* Allocates a cell animation's frame and duration tables for `frameCount`
 * frames. */
void CellAnim_AllocTables(Ov007CellAnim *anim, int frameCount, u16 offsetX, u16 offsetY) {
    anim->frames = MenuMem_Alloc(0, frameCount * 4);
    anim->durations = MenuMem_Alloc(0, frameCount * 2);
    anim->frameCount = frameCount;
    anim->offsetX = offsetX;
    anim->offsetY = offsetY;
}
