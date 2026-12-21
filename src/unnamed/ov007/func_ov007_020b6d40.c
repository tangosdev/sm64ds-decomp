#include "types.h"
#include "Ov007Work.h"
#include "Ov007Display.h"
/* local extern: graphic files, no header declares them */
extern char data_ov007_020ea6ec[];
extern char data_ov007_020e2204[];
extern char data_ov007_020e6478[];
extern char data_ov007_020f295c[];
extern char data_ov007_020d9568[];
extern char data_ov007_020d8a8c[];
extern char data_ov007_020d8cb8[];
extern char data_ov007_020d8ee4[];
extern char data_ov007_020d9110[];
extern char data_ov007_020d933c[];
extern char data_ov007_020d9794[];
extern char data_ov007_020da744[];
extern char data_ov007_020db0ac[];
extern char data_ov007_020d9ec0[];
extern char data_ov007_020d87b8[];
extern char data_ov007_020d8914[];
extern char data_ov007_020e08f0[];
extern char data_ov007_020dd6c8[];
extern char data_ov007_020defdc[];
extern char data_ov007_020dbdbc[];
void *data_ov007_020d7e28[4] = {
    data_ov007_020ea6ec,
    data_ov007_020e2204,
    data_ov007_020e6478,
    data_ov007_020f295c,
};
void *data_ov007_020d7e38[6] = {
    data_ov007_020d9568, data_ov007_020d8a8c, data_ov007_020d8cb8,
    data_ov007_020d8ee4, data_ov007_020d9110, data_ov007_020d933c,
};
void *data_ov007_020d7e50[6] = {
    data_ov007_020d9794, data_ov007_020da744, data_ov007_020db0ac,
    data_ov007_020d9ec0, data_ov007_020d87b8, data_ov007_020d8914,
};
void *data_ov007_020d7ec8[8] = {
    0,
    data_ov007_020e08f0,
    data_ov007_020dd6c8,
    data_ov007_020defdc,
    data_ov007_020dbdbc,
    0,
    0,
    0,
};
const u8 data_ov007_020d7a24[8][2] = {
    {1, 1}, {3, 1}, {3, 0}, {2, 3}, {2, 2}, {0, 1}, {1, 1}, {1, 0},
};

extern Ov007Display *func_ov007_020b7594(int maskMain, int maskSub);
extern void Display_AllocCharsAndPalettes(Ov007Display *d, int a, int b);
extern Ov007CharRecord *CharRecord_CreateFromFile(void *x);
extern Ov007Palette *Palette_CreateFromFile(void *x);
extern void Display_AllocSpriteBanks(Ov007Display *d, int n);
extern Ov007SpriteBank *SpriteBank_CreateFromFile(void *arg);
extern struct Ov007ItemNode *func_ov007_020ade58(int index);
extern void Display_AllocBgLayers(Ov007Display *d, int n);
extern Ov007BgLayer *BgLayer_CreateFromFile(void *a, int b, int c);
extern struct Ov007LayerSlot *LayerSlot_Create(int type, Ov007BgLayer *layer);

void func_ov007_020b6d40(void) {
    Ov007Display *c;
    int i;

    gMenuWork->display = func_ov007_020b7594(0x1f, 0x1f);
    c = gMenuWork->display;
    Display_AllocCharsAndPalettes(c, 4, 6);

    for (i = 0; i < 4; i++) {
        c->characters[i] = CharRecord_CreateFromFile(data_ov007_020d7e28[i]);
    }

    for (i = 0; i < 6; i++) {
        c->palettes[i] = Palette_CreateFromFile(data_ov007_020d7e38[i]);
        if (i >= 2 && i <= 5) {
            c->palettes[i]->colorCount = 208;
        }
    }

    Display_AllocSpriteBanks(c, 6);

    for (i = 0; i < 6; i++) {
        c->spriteBanks[i] = SpriteBank_CreateFromFile(data_ov007_020d7e50[i]);
    }

    for (i = 0; i < 9; i++) {
        gMenuWork->itemNodes[i] = func_ov007_020ade58(i);
    }

    Display_AllocBgLayers(c, 8);

    for (i = 0; i < 8; i++) {
        c->bgLayers[i] = BgLayer_CreateFromFile(data_ov007_020d7ec8[i], data_ov007_020d7a24[i][0],
                                                data_ov007_020d7a24[i][1]);
        gMenuWork->layerSlots[i] = LayerSlot_Create(i, c->bgLayers[i]);
    }
}
