//cpp
#include "Ov007SpriteGroup.h"
#include "Ov007MenuMem.h"

extern "C" void OamNode_Destroy(Ov007OamNode *node);

/* Frees a SpriteItem_Create record and its node. */
void SpriteItem_Destroy(Ov007SpriteItem *item) {
    OamNode_Destroy(item->node);
    func_ov007_020c3d1c(item);
}
