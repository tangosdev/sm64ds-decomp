#include "Ov007BgLayer.h"

/* Empties a BG layer list. */
void BgList_Clear(Ov007BgList *list) {
    list->tail = 0;
    list->head = list->tail;
}
