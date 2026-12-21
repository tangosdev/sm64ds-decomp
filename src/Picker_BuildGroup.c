#include "common.h"
#include "nitro/fx/fx.h"
#include "Ov007Picker.h"
#include "Ov007Camera.h"
#include "nitro/fx/fx_cp.h"
#include "Ov007MenuMem.h"

/* Builds group `idx`'s spring chain: a point list over the stroke's points
 * (PointList_Create), each point's position (the stroke point
 * unprojected through the camera) and a copy of it, a link per point from
 * posPoint, and the head and tail links.
 *
 * The list's flags are 1 (own points), plus 2 (closed) when the path's
 * length (StrokePath_GetLength) times params->closeFactor is at least the
 * distance from the first point to the last. The scaled length has to be
 * computed BEFORE the dx/dz differences: with the multiply after them the
 * compiler colours the two pointer loads the other way round and the whole
 * block moves. The per-point addresses stay int base + byte offset: char *
 * bases lengthen the function by 12 bytes. */

extern int StrokePath_GetLength(Ov007StrokePath *path);
extern Ov007Link *Link_Create(void);
extern void Link_Bind(Ov007Link *link, Ov007Follower *from, Ov007Follower *to);
extern void func_ov007_020bfe4c(Ov007Camera *cam, int a, int b, int c, VecFx32 *out);

extern Ov007PointList *PointList_Create(int springMode, int count, int pointMass, int flags);
extern void PointList_BindLinks(Ov007PointList *list);

void Picker_BuildGroup(Ov007Picker *self, int idx) {
    Ov007StrokePath *grp;
    Ov007PickerParams *fp;
    int flag;
    int count;
    int i;
    Ov007PointList *sb;
    int scale;
    int *px, *pz;
    int last;
    int dx, dz, proj, lensq;
    Ov007PickerParams *owner;

    grp = self->groups[idx];
    fp = self->params;
    count = grp->pointCount;
    flag = 1;
    scale = StrokePath_GetLength(grp);

    owner = self->params;
    px = grp->xCoords;
    pz = grp->yCoords;
    last = count - 1;
    proj = FX_MUL(scale, owner->closeFactor);
    dx = px[0] - px[last];
    dz = pz[0] - pz[last];
    lensq = FX_MUL(dx, dx) + FX_MUL(dz, dz);
    if (FX_Sqrt(lensq) <= proj)
        flag |= 2;

    {
        Ov007PointList *node = PointList_Create(2, grp->pointCount, fp->pointMass, flag);
        flag = count * 0xc;
        self->pointLists[idx] = node;
    }
    sb = self->pointLists[idx];

    self->groupPoints[idx] = func_ov007_020c3df4(0, flag);
    self->groupPointCopies[idx] = func_ov007_020c3df4(0, flag);
    self->groupLinks[idx] = func_ov007_020c3df4(0, count << 2);

    i = 0;
    if (count > 0) {
        flag = 0;
        do {
            Ov007Link *p = Link_Create();
            self->groupLinks[idx][i] = p;
            Link_Bind(p, self->posPoint, sb->items[i]);
            {
                int base = (int)self->groupPoints[idx];
                sb->items[i]->target = (VecFx32 *)(base + flag);
            }
            {
                Ov007Camera *a8 = self->camera;
                int base = (int)self->groupPoints[idx];
                VecFx32 *out = (VecFx32 *)(base + flag);
                func_ov007_020bfe4c(a8, grp->xCoords[i], grp->yCoords[i], -a8->distance, out);
            }
            {
                int base_d = (int)self->groupPointCopies[idx];
                int base_s = (int)self->groupPoints[idx];
                VecFx32 *d = (VecFx32 *)(base_d + flag);
                VecFx32 *s = (VecFx32 *)(base_s + flag);
                flag += 0xc;
                i++;
                *d = *s;
            }
        } while (i < count);
    }

    self->headLinks[idx] = Link_Create();
    self->tailLinks[idx] = Link_Create();
    PointList_BindLinks(sb);
}
