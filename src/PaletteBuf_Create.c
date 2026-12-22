#include "types.h"
#include "Ov007PaletteBuf.h"
#include "Ov007MenuMem.h"

extern void PaletteBuf_Reload(Ov007PaletteBuf *buf);

/* Allocates a palette buffer on `source` and loads it. */
Ov007PaletteBuf *PaletteBuf_Create(const void *source) {
    Ov007PaletteBuf *buf = func_ov007_020c3df4(0, 0x44);
    buf->source = source;
    PaletteBuf_Reload(buf);
    return buf;
}
