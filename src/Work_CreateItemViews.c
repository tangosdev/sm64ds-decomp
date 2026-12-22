#include "Ov007Work.h"

extern struct Ov007ItemView *ItemView_Create(int i);

/* Builds the 0x18 item views. */
void Work_CreateItemViews(void) {
    int i;
    for (i = 0; i < 24; i++) {
        gMenuWork->itemViews[i] = ItemView_Create(i);
    }
}
