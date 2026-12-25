//cpp
#include "Ov007Picker.h"
#include "Ov007MenuMem.h"

extern "C" {
extern void PointList_Destroy(Ov007PointList *list);
/* A long-branch veneer to MenuMem_Free, the free hook. */
extern void Link_Destroy(void *p);
extern void StrokePath_Destroy(void *path);
}

/* Frees committed group idx, if there is one: its point list, its points
 * and their rest copies, its links, its stroke, its head and tail links. */
extern "C" void Picker_FreeGroup(Ov007Picker *c, int idx) {
    if (c->groups[idx] == 0)
        return;
    PointList_Destroy(c->pointLists[idx]);
    MenuMem_Free(c->groupPoints[idx]);
    MenuMem_Free(c->groupPointCopies[idx]);
    {
        int i;
        for (i = 0; i < c->groups[idx]->pointCount; i++)
            Link_Destroy(c->groupLinks[idx][i]);
    }
    StrokePath_Destroy(c->groups[idx]);
    MenuMem_Free(c->groupLinks[idx]);
    Link_Destroy(c->headLinks[idx]);
    Link_Destroy(c->tailLinks[idx]);
    c->groups[idx] = 0;
}
