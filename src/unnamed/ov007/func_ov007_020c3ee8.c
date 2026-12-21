#include "Ov007SpriteGroup.h"

extern void OamList_Append(Ov007OamList *list, Ov007OamNode *node);

/* Appends the group's root node (and so every item under it) to OAM node
 * list `list`. */
void func_ov007_020c3ee8(Ov007SpriteGroup *grp, Ov007OamList *list) {
    OamList_Append(list, grp->root);
}
