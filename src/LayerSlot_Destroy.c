#include "Ov007BgLayer.h"
#include "Ov007LayerSlot.h"
#include "Ov007MenuMem.h"

extern void MenuState_Destroy(void *state);

/* Frees a layer slot: kinds 1 and 5 own the 0x800-byte screen buffer
 * LayerSlot_Create allocated for them; then the state and the record. */
void LayerSlot_Destroy(Ov007LayerSlot *slot) {
    unsigned char kind = slot->kind;
    if (kind == 1 || kind == 5)
        MenuMem_Free(slot->layer->screen);
    MenuState_Destroy(slot->state);
    MenuMem_Free(slot);
}
