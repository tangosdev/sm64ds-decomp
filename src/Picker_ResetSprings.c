#include "Ov007Picker.h"

extern void Picker_SaveRestPose(Ov007Picker *c);
extern void Picker_LinkGroupEnds(Ov007Picker *c);

/* Rebuilds the picker's links from its rest points (Picker_SaveRestPose,
 * Picker_LinkGroupEnds, Picker_MeasureAllGroupLinks, Picker_MeasureAllStrokeLinks), then
 * stops every point and clears posOffset. */
void Picker_ResetSprings(Ov007Picker *c) {
    int i, j;
    Picker_SaveRestPose(c);
    Picker_LinkGroupEnds(c);
    Picker_MeasureAllGroupLinks(c, 0);
    Picker_MeasureAllStrokeLinks(c, 1);
    for (i = 0; i < c->groupCount; i++) {
        Ov007PointList *in = c->pointLists[i];
        for (j = 0; j < in->count; j++) {
            Ov007Follower *o = in->items[j];
            o->force.z = 0;
            o->force.y = o->force.z;
            o->force.x = o->force.y;
            o->velocity.z = o->force.x;
            o->velocity.y = o->velocity.z;
            o->velocity.x = o->velocity.y;
        }
    }
    c->posOffset.z = 0;
    c->posOffset.y = c->posOffset.z;
    c->posOffset.x = c->posOffset.y;
}
