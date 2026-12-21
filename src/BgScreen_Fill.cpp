//cpp
#include "nitro/mi/memory.h"

extern "C" {
/* Fills rows 32-entry rows of a BG screen with tile (rows << 6 bytes). */
void BgScreen_Fill(void *screen, int rows, unsigned short tile) {
    MI_CpuFill16(screen, tile, rows << 6);
}
}
