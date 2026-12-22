#include "Ov007PaletteBuf.h"

#include "nitro/gx/g3x.h"

/* Hands the buffer's colours to G3X_SetToonTable. */
void PaletteBuf_SetToonTable(Ov007PaletteBuf *buf) {
    G3X_SetToonTable(buf->colors);
}
