#include "Ov007Work.h"

extern void *func_ov007_020b3f20(int n);
extern void *Texture_CreateFromBmd(void *a, int b);

/* Builds the 11 textures of the BMD that func_ov007_020b3f20 loads as file
 * 0x16. */
void Work_CreateTextures(void) {
    int i;
    void *n = func_ov007_020b3f20(0x16);
    for (i = 0; i < 11; i++) {
        gMenuWork->textures[i] = Texture_CreateFromBmd(n, i);
    }
}
