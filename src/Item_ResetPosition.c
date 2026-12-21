#include "Ov007Item.h"

/* Puts the item at its layout row's home position. */
void Item_ResetPosition(Ov007Item *item) {
    item->posX = item->layout->homeX << 12;
    item->posY = item->layout->homeY << 12;
}
