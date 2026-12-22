//cpp
#include "Ov007SpriteGroup.h"
#include "Ov007MenuMem.h"

extern void SpriteItem_Destroy(Ov007SpriteItem *item);
extern "C" void OamNode_Destroy(Ov007OamNode *node);

/* Frees a sprite group: each item record and their table, the root node,
 * the extra record and the group itself. */
void SpriteGroup_Destroy(Ov007SpriteGroup *grp) {
    int i;
    for (i = 0; i < *grp->layout; i++) {
        SpriteItem_Destroy(grp->items[i]);
    }
    func_ov007_020c3d1c(grp->items);
    OamNode_Destroy(grp->root);
    SpriteItem_Destroy(grp->extra);
    func_ov007_020c3d1c(grp);
}
