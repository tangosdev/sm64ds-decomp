#include "Ov007SpriteBank.h"
#include "Ov007MenuMem.h"

/* Frees a sprite-bank cell's OAM attribute list (SpriteBank_Destroy's
 * per-cell free). */
void Cell_FreeEntries(Ov007Cell *cell) {
    func_ov007_020c3d1c(cell->oam);
}
