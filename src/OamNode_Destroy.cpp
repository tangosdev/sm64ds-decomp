//cpp
#include "Ov007OamNode.h"
#include "Ov007MenuMem.h"

extern "C" {

/* Frees an OAM node and, when it has any, its animation table. */
void OamNode_Destroy(Ov007OamNode *node) {
    if (node->animCount) {
        MenuMem_Free(node->anims);
    }
    MenuMem_Free(node);
}
}
