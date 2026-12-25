#include "types.h"
#include "Ov007StrokePath.h"
#include "Ov007Picker.h"
#include "Ov007MenuMem.h"

void Follower_Destroy(void *p);
void Link_Destroy(void *p);
void StrokePath_Destroy(void *p);

/* Frees the picker Picker_Create built: its per-group tables, the two
 * points and the link between them, the stroke path, and the picker. */
void Picker_Destroy(Ov007Picker *p) {
    Picker_ClearStrokes(p, 1);
    MenuMem_Free(p->groupPoints);
    MenuMem_Free(p->groupPointCopies);
    MenuMem_Free(p->groups);
    MenuMem_Free(p->pointLists);
    MenuMem_Free(p->headLinkGroups);
    MenuMem_Free(p->tailLinkGroups);
    MenuMem_Free(p->headLinkPoints);
    MenuMem_Free(p->tailLinkPoints);
    MenuMem_Free(p->groupLinks);
    MenuMem_Free(p->headLinks);
    MenuMem_Free(p->tailLinks);
    Follower_Destroy(p->posPoint);
    Follower_Destroy(p->anchorPoint);
    Link_Destroy(p->link);
    StrokePath_Destroy(p->path);
    MenuMem_Free(p->pathPoints);
    MenuMem_Free(p);
}
