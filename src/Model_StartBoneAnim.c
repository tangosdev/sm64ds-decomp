#include "Ov007Model.h"
#include "BCA_File.h"

/* The byte at +4 of the BCA header selects AnimPlayer_Start's loop mode
 * below: zero plays once, nonzero wraps. */

/* Unprototyped, as the tree has it: a prototype with the definition's short
 * parameters adds sign-extensions the ROM does not have. */
extern void AnimPlayer_Start();

/* AnimPlayer_Start's loopMode values used here (see AnimPlayer_Update). */
enum Ov007LoopMode { LOOP_ONCE, LOOP_WRAP };

/* Starts bone animation i at startFrame, at one frame per tick; does nothing
 * when the table has no file for i. */
void Model_StartBoneAnim(Ov007Model *m, int i, int startFrame) {
    struct BCA_File *bca = m->boneAnims[i];
    enum Ov007LoopMode loopMode;
    if (bca == 0)
        return;
    loopMode = (bca->looping == 0) ? LOOP_ONCE : LOOP_WRAP;
    AnimPlayer_Start(m->boneAnim, i, loopMode, bca->numFrames, startFrame, 0x1000);
}
