//cpp
#include "Ov007SpriteGroup.h"
#include "Ov007MenuMem.h"

extern "C" void OamNode_Destroy(Ov007OamNode *node);

/* Frees a func_ov007_020c40d4 record and its node. */
void func_ov007_020c40b4(Ov007SpriteItem *item) {
    OamNode_Destroy(item->node);
    func_ov007_020c3d1c(item);
}
