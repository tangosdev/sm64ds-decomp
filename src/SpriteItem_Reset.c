#include "Ov007SpriteGroup.h"

/* Resets a sprite item and hides its node. */
void SpriteItem_Reset(Ov007SpriteItem *item) {
    item->half8 = -1;
    item->half6 = 0;
    item->half4 = item->half6;
    item->node->visible = 0;
}
