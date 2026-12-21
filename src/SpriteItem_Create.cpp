//cpp
#include "Ov007SpriteGroup.h"
#include "Ov007MenuMem.h"

extern "C" {

Ov007OamNode *OamNode_Create(int n);
void SpriteItem_Reset(Ov007SpriteItem *item);

/* Allocates a sprite item around a fresh OAM node with room for animCount
 * animations, then resets it (SpriteItem_Reset). */
Ov007SpriteItem *SpriteItem_Create(int animCount) {
    Ov007SpriteItem *item = (Ov007SpriteItem *)func_ov007_020c3df4(0, sizeof(Ov007SpriteItem));
    item->node = OamNode_Create(animCount);
    item->half6 = 0;
    item->half4 = item->half6;
    item->margin = 0;
    SpriteItem_Reset(item);
    return item;
}
}
