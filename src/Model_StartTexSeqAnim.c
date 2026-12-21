#include "Ov007Model.h"
#include "private/BTP_File.h"

/* Unprototyped, as in Model_StartBoneAnim. */
extern void AnimPlayer_Start();

/* Starts texture-pattern animation i at startFrame, wrapping, at one frame
 * per tick; does nothing when the table has no file for i. */
void Model_StartTexSeqAnim(Ov007Model *m, int i, int startFrame) {
    struct BTP_File *btp = m->texSeqAnims[i];
    if (btp == 0)
        return;
    AnimPlayer_Start(m->texSeqAnim, i, 1, btp->numFrames, startFrame, 0x1000);
}
