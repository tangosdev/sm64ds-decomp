#include "Ov007Spring.h"
#include "Ov007MenuMem.h"

/* Follower_Destroy and Link_Destroy are long-branch veneers to
 * func_ov007_020c3d1c, the free hook. */
extern void Follower_Destroy(void *p);
extern void Link_Destroy(void *p);

/* Frees a point list: its own followers (flags bit 0) and the items array,
 * then its links and the links array, then the list itself. */
void PointList_Destroy(Ov007PointList *c) {
    int i;
    if (c->flags & 1) {
        for (i = 0; i < c->count; i++)
            Follower_Destroy(c->items[i]);
    }
    func_ov007_020c3d1c(c->items);
    if (c->count > 1) {
        int m;
        if (c->count <= 1)
            m = 0;
        else
            m = c->count - ((c->flags & 2) ? 0 : 1);
        for (i = 0; i < m; i++)
            Link_Destroy(c->links[i]);
        func_ov007_020c3d1c(c->links);
    }
    func_ov007_020c3d1c(c);
}
