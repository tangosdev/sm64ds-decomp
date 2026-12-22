#include "Ov007Picker.h"
#include "Ov007MenuMem.h"

extern void Picker_Init(void *self);
extern Ov007Follower *Follower_Create(VecFx32 *p, int q);
extern Ov007Link *Link_Create(void);
extern void Link_Bind(Ov007Link *link, Ov007Follower *from, Ov007Follower *to);
extern Ov007StrokePath *StrokePath_Create(int a, int b, int c);

/* Allocates the 0xd0-byte picker and its per-group tables for maxGroups
 * strokes, resets it (Picker_Init), builds the pos and anchor
 * followers joined by `link`, and a stroke path of pathCapacity points;
 * Picker_ClearStrokes then clears the groups. */
Ov007Picker *Picker_Create(int maxGroups, int maxPoints, int pathCapacity,
                           struct Ov007Camera *camera, void *params, void *springConstants) {
    Ov007Picker *p = MenuMem_Alloc(0, 0xd0);
    int n4 = maxGroups << 2;
    int n2;
    int i;

    p->maxGroups = maxGroups;
    p->maxPoints = maxPoints;
    p->springConstants = springConstants;
    p->params = params;
    p->camera = camera;

    p->groupPoints = MenuMem_Alloc(0, n4);
    p->groupPointCopies = MenuMem_Alloc(0, n4);
    p->word30 = 0;
    p->groups = MenuMem_Alloc(0, n4);
    p->pointLists = MenuMem_Alloc(0, n4);

    n2 = maxGroups << 1;
    p->headLinkGroups = MenuMem_Alloc(0, n2);
    p->tailLinkGroups = MenuMem_Alloc(0, n2);
    p->headLinkPoints = MenuMem_Alloc(0, n2);
    p->tailLinkPoints = MenuMem_Alloc(0, n2);

    p->groupLinks = MenuMem_Alloc(0, n4);
    p->headLinks = MenuMem_Alloc(0, n4);
    p->tailLinks = MenuMem_Alloc(0, n4);

    Picker_Init(p);

    for (i = 0; i < maxGroups; i++) {
        p->groups[i] = 0;
        p->tailLinkGroups[i] = 0xffff;
        p->headLinkGroups[i] = p->tailLinkGroups[i];
        p->tailLinkPoints[i] = 0xffff;
        p->headLinkPoints[i] = p->tailLinkPoints[i];
    }

    p->posPoint = Follower_Create(&p->pos, 0xa000);
    p->anchorPoint = Follower_Create(&p->anchorPos, 0x1000);
    p->link = Link_Create();
    Link_Bind(p->link, p->anchorPoint, p->posPoint);

    p->path = StrokePath_Create(0, pathCapacity, 1);
    p->pathPoints = MenuMem_Alloc(0, pathCapacity * 0xc);

    Picker_ClearStrokes(p, 1);
    return p;
}
