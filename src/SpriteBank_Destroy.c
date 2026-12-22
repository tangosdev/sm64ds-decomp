#include "Ov007SpriteBank.h"
#include "Ov007MenuMem.h"

extern void Cell_FreeEntries(Ov007Cell *cell);
extern void CellAnim_FreeTables(Ov007CellAnim *anim);

/* Frees a sprite bank: each cell's OAM list (Cell_FreeEntries), each
 * animation's tables (CellAnim_FreeTables), both tables and the bank. */
void SpriteBank_Destroy(Ov007SpriteBank *bank) {
    int i;
    int j;
    for (i = 0; i < bank->cellCount; i++) {
        Cell_FreeEntries(&bank->cells[i]);
    }
    func_ov007_020c3d1c(bank->cells);
    for (j = 0; j < bank->animCount; j++) {
        CellAnim_FreeTables(&bank->anims[j]);
    }
    func_ov007_020c3d1c(bank->anims);
    func_ov007_020c3d1c(bank);
}
