#include "Ov007StrokePath.h"
#include "Ov007Picker.h"
#include "Ov007MenuMem.h"

extern int Picker_GetPointTotal(void *c);

/* Loads a whole drawing into the picker as count committed strokes: resets
 * it (Picker_ClearStrokes), builds stroke i from the coordinate tables
 * (mode 0 int coordinates, StrokePath_CreateFromFx32; mode 1 byte coordinates,
 * StrokePath_CreateFromBytes) and its spring chain (Picker_BuildGroup), then
 * sets groupCount and totalPoints. */
void Picker_LoadDrawing(Ov007Picker *self, int count, const int *pointCounts, const void *xCoords,
                        const void *yCoords, const int *const *progressThresholds, int mode) {
    int i;
    MenuMem_GetMaxAllocSize();
    Picker_ClearStrokes(self, 1);
    /* Each mode interprets the coordinate-pointer tables in its own format. */
    for (i = 0; i < count; i++) {
        switch (mode) {
        case 0:
            self->groups[i] =
                StrokePath_CreateFromFx32(pointCounts[i], ((const int *const *)xCoords)[i],
                                          ((const int *const *)yCoords)[i], progressThresholds[i]);
            break;
        case 1:
            self->groups[i] = StrokePath_CreateFromBytes(
                pointCounts[i], ((const unsigned char *const *)xCoords)[i],
                ((const unsigned char *const *)yCoords)[i], progressThresholds[i]);
            break;
        }
        Picker_BuildGroup(self, i);
    }
    self->groupCount = count;
    self->totalPoints = Picker_GetPointTotal(self);
    MenuMem_GetMaxAllocSize();
}
