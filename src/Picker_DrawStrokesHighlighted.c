#include "Ov007StrokePath.h"
#include "Ov007Picker.h"

void SetStrokeStyle(int r0, int r1);
void DrawStrokeRibbon(int count, VecFx32 *pts, int half, int t);

/* Draws every committed stroke but group idx, and the stroke being drawn,
 * in full under the first style (SetStrokeStyle(a2, a3)); then group
 * idx on top under the second (a5, a6). */
void Picker_DrawStrokesHighlighted(Ov007Picker *self, int a1, int a2, int a3, int idx,
                                   unsigned short a5, int a6) {
    int i;
    VecFx32 **base;
    base = self->groupPoints;
    SetStrokeStyle(a2, a3);
    for (i = 0; i < self->groupCount; i++) {
        if (i == idx)
            continue;
        DrawStrokeRibbon(self->groups[i]->pointCount, base[i], a1, 0x1000);
    }
    DrawStrokeRibbon(self->path->pointCount, self->pathPoints, a1, 0x1000);
    SetStrokeStyle(a5, a6);
    DrawStrokeRibbon(self->groups[idx]->pointCount, base[idx], a1, 0x1000);
}
