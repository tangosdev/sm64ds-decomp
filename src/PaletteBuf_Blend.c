#include "types.h"
#include "Ov007PaletteBuf.h"

extern unsigned short BlendColor(int t, int a, int b);

/* Blends all 32 colours: out = from at t = 0, to at t = 0x1000 (Q12). */
void PaletteBuf_Blend(int t, Ov007PaletteBuf *from, Ov007PaletteBuf *to, Ov007PaletteBuf *out) {
    int i = 0;
    u16 *fromColors = from->colors;
    u16 *toColors = to->colors;
    do {
        out->colors[i] = BlendColor(t, fromColors[i], toColors[i]);
        i++;
    } while (i < 32);
}
