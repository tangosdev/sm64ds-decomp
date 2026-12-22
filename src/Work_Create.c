#include "types.h"
#include "Ov007Work.h"
#include "Ov007MenuMem.h"

/* "global data": the heap name MenuMem_Alloc is handed (and does not
 * forward) */
char data_ov007_02102dc4[12] = "global data";

extern void func_ov007_020b6a84(void);
extern void Work_CreateTextures(void);
extern void Work_CreatePalettes(void);
extern void Work_CreateItemViews(void);
extern void Work_CreateDisplay(void);

/* Allocates the work block and builds its parts: the settings, textures,
 * palettes, item views and item nodes. */
void Work_Create(void) {
    gMenuWork = MenuMem_Alloc(data_ov007_02102dc4, sizeof(Ov007Work));
    func_ov007_020b6a84();
    Work_CreateTextures();
    Work_CreatePalettes();
    Work_CreateItemViews();
    Work_CreateDisplay();
    gMenuWork->pad_184 = 0;
}
