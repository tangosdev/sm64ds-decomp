//cpp
#include "Ov007SpriteBank.h"
#include "Ov007MenuMem.h"

extern "C" {

/* Frees a cell animation's two tables. */
void CellAnim_FreeTables(Ov007CellAnim *anim) {
    func_ov007_020c3d1c(anim->frames);
    func_ov007_020c3d1c(anim->durations);
}
}
