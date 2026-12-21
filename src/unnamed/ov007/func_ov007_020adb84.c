#include "Ov007Work.h"
#include "Ov007BgLayer.h"
#include "Ov007LayerSlot.h"

extern void BgScreen_Fill(void *screen, int rows, unsigned short tile);
extern void InputLock_Clear(int i);

/* Blanks layer slot 5's screen to tile 0x300 (0x18 rows) and marks it for
 * upload. */
void func_ov007_020adb84(void) {
    Ov007LayerSlot *slot = gMenuWork->layerSlots[5];
    BgScreen_Fill(slot->layer->screen, 24, 0x300);
    slot->layer->dirty = 1;
    InputLock_Clear(0);
}
