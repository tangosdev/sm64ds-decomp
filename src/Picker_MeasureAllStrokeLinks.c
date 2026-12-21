#include "Ov007Picker.h"

/* Re-measures every group's links (Picker_MeasureStrokeLinks with b). */
void Picker_MeasureAllStrokeLinks(Ov007Picker *self, int b) {
    int i = 0;
    if (self->groupCount <= 0)
        return;
    do {
        Picker_MeasureStrokeLinks(self, i, b);
        i++;
    } while (i < self->groupCount);
}
