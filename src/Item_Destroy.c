#include "Ov007Item.h"
#include "Ov007MenuMem.h"

extern void MenuState_Destroy(void *state);

/* Frees an item: its menu state, then the record. */
void Item_Destroy(Ov007Item *item) {
    MenuState_Destroy(item->state);
    func_ov007_020c3d1c(item);
}
