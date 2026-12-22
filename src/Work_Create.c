#include "types.h"
#include "Ov007Work.h"
#include "Ov007MenuMem.h"

/* "global data": the heap name func_ov007_020c3df4 is handed (and does not
 * forward) */
char data_ov007_02102dc4[12] = "global data";

extern void func_ov007_020b6a84(void);
extern void Work_CreateTextures(void);
extern void Work_CreatePalettes(void);
extern void Work_CreateItemViews(void);
extern void func_ov007_020b6d40(void);

/* Allocates the work block and builds its parts: the settings, textures,
 * palettes, item views and item nodes. */
void Work_Create(void) {
    gMenuWork = func_ov007_020c3df4(data_ov007_02102dc4, sizeof(Ov007Work));
    func_ov007_020b6a84();
    Work_CreateTextures();
    Work_CreatePalettes();
    Work_CreateItemViews();
    func_ov007_020b6d40();
    gMenuWork->pad_184 = 0;
}
