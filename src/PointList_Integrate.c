#include "Ov007Spring.h"

extern void Follower_Integrate(Ov007Follower *f, int damping, int shift);

/* Integrates every point of the list (Follower_Integrate). */
void PointList_Integrate(Ov007PointList *list, int damping, int shift) {
    int i;
    for (i = 0; i < list->count; i++) {
        Follower_Integrate(list->items[i], damping, shift);
    }
}
