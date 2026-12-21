#include "Ov007StrokePath.h"
#include "Ov007Picker.h"

extern Ov007StrokePath *StrokePath_CopyRange(Ov007StrokePath *src, int start, int end);
extern void StrokePath_Simplify(Ov007StrokePath *path, int minTurn);
extern void StrokePath_UpdateSegments(Ov007StrokePath *path);
extern void StrokePath_UpdateExtrema(Ov007StrokePath *path);

/* Commits the stroke being drawn as group idx: frees what the slot held,
 * copies the path into it, and unless mergeAngle is negative straightens it
 * and recomputes its extrema before building the group's points
 * (func_ov007_020c6e68). */
void func_ov007_020c6d20(Ov007Picker *self, int idx) {
    Ov007StrokePath *src;
    Ov007StrokePath *d;
    int check;

    func_ov007_020c6d90(self, idx);

    src = self->path;
    self->groups[idx] = StrokePath_CopyRange(src, 0, src->pointCount - 1);

    d = self->groups[idx];
    check = self->params->mergeAngle;
    if (check >= 0) {
        StrokePath_Simplify(d, check);
        StrokePath_UpdateSegments(d);
        StrokePath_UpdateExtrema(d);
    }

    func_ov007_020c6e68(self, idx);
}
