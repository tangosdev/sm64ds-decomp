#include "Ov007BgLayer.h"
#include "Ov007MenuMem.h"

extern void BgList_Clear(Ov007BgList *list);

/* Builds an empty BG layer list for `engines` and `mask`. */
Ov007BgList *BgList_Create(int engines, int mask) {
    Ov007BgList *list = func_ov007_020c3df4(0, sizeof(Ov007BgList));
    BgList_Clear(list);
    list->engines = engines;
    list->mask = mask;
    return list;
}
