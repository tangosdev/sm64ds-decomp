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
    func_ov007_020c3d1c(p->groupPoints);
    func_ov007_020c3d1c(p->groupPointCopies);
    func_ov007_020c3d1c(p->groups);
    func_ov007_020c3d1c(p->pointLists);
    func_ov007_020c3d1c(p->headLinkGroups);
    func_ov007_020c3d1c(p->tailLinkGroups);
    func_ov007_020c3d1c(p->headLinkPoints);
    func_ov007_020c3d1c(p->tailLinkPoints);
    func_ov007_020c3d1c(p->groupLinks);
    func_ov007_020c3d1c(p->headLinks);
    func_ov007_020c3d1c(p->tailLinks);
    Follower_Destroy(p->posPoint);
    Follower_Destroy(p->anchorPoint);
    Link_Destroy(p->link);
    StrokePath_Destroy(p->path);
    func_ov007_020c3d1c(p->pathPoints);
    func_ov007_020c3d1c(p);
}
