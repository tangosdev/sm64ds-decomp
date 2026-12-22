#include "Ov007Picker.h"
#include "nitro/fx/fx_vec.h"

/* Re-measures every group's rest links (Picker_MeasureGroupLinks with `b`); in
 * link mode also drops the anchor onto pos and re-measures `link`. */
void Picker_MeasureAllGroupLinks(Ov007Picker *self, int b) {
    Ov007Link *link;
    int i;
    for (i = 0; i < self->groupCount; i++) {
        Picker_MeasureGroupLinks(self, i, b);
    }
    if (self->mode != 2)
        return;
    self->anchorPos = self->pos;
    link = self->link;
    VEC_Subtract(link->from->target, link->to->target, &link->dir);
    link->length = VEC_Mag(&link->dir);
}
