#include "Ov007Model.h"
#include "private/BTA_File.h"

/* Unprototyped, as in Model_StartBoneAnim. */
extern void AnimPlayer_Start();

/* Starts texture-SRT animation i at startFrame, wrapping, at one frame per
 * tick; does nothing when the table has no file for i. */
void Model_StartTexSrtAnim(Ov007Model *m, int i, int startFrame) {
    struct BTA_File *bta = m->texSrtAnims[i];
    if (bta == 0)
        return;
    AnimPlayer_Start(m->texSrtAnim, i, 1, bta->numFrames, startFrame, 0x1000);
}
