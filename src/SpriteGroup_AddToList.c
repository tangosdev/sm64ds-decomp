#include "Ov007SpriteGroup.h"

extern void OamList_Append(Ov007OamList *list, Ov007OamNode *node);

/* Appends the group's root node (and so every item under it) to OAM node
 * list `list`. */
void SpriteGroup_AddToList(Ov007SpriteGroup *grp, Ov007OamList *list) {
    OamList_Append(list, grp->root);
}
