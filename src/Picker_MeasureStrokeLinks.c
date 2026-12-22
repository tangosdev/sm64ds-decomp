#include "Ov007Picker.h"
#include "nitro/fx/fx_vec.h"

extern void PointList_MeasureLinksFrom(Ov007PointList *list, VecFx32 *rest);
extern void PointList_MeasureLinks(Ov007PointList *list);

/* Re-measures group idx's own links and, with more than one group, its head
 * and tail links. With flag set it measures from the rest copies
 * (groupPointCopies): the head link from the group's first point to the
 * point headLinkGroups/headLinkPoints names, the tail link from its last
 * point. Without it, every link is measured between its followers. */
void Picker_MeasureStrokeLinks(Ov007Picker *t, int idx, int flag) {
    Ov007Link *e;
    if (flag) {
        PointList_MeasureLinksFrom(t->pointLists[idx], t->groupPointCopies[idx]);
        if (t->groupCount <= 1)
            return;
        e = t->headLinks[idx];
        VEC_Subtract(t->groupPointCopies[idx],
                     &t->groupPointCopies[t->headLinkGroups[idx]][t->headLinkPoints[idx]], &e->dir);
        e->length = VEC_Mag(&e->dir);
        e = t->tailLinks[idx];
        VEC_Subtract(&t->groupPointCopies[idx][t->groups[idx]->pointCount - 1],
                     &t->groupPointCopies[t->tailLinkGroups[idx]][t->tailLinkPoints[idx]], &e->dir);
        e->length = VEC_Mag(&e->dir);
    } else {
        PointList_MeasureLinks(t->pointLists[idx]);
        if (t->groupCount <= 1)
            return;
        e = t->headLinks[idx];
        VEC_Subtract(e->from->target, e->to->target, &e->dir);
        e->length = VEC_Mag(&e->dir);
        e = t->tailLinks[idx];
        VEC_Subtract(e->from->target, e->to->target, &e->dir);
        e->length = VEC_Mag(&e->dir);
    }
}
