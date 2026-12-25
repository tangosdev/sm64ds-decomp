#include "Ov007Display.h"
#include "Ov007MenuMem.h"

/* Sizes the BG layer table (Work_CreateDisplay asks for 8), zeroed. */
void Display_AllocBgLayers(Ov007Display *d, int n) {
    d->bgLayerCount = n;
    d->bgLayers = MenuMem_AllocClear(0, n * sizeof(Ov007BgLayer *));
}
