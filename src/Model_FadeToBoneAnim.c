#include "Ov007Model.h"

extern void Model_StartBoneAnim(Ov007Model *m, int i, int startFrame);

/* Starts bone animation i at startFrame: when one is already playing,
 * snapshots its player into blendAnim and cross-fades out of it over
 * fadeFrames frames. */
void Model_FadeToBoneAnim(Ov007Model *m, int i, int startFrame, int fadeFrames) {
    Ov007AnimPlayer *src = m->boneAnim;
    if (src->anim != -1) {
        *m->blendAnim = *src;
        m->blendFrames = (s16)fadeFrames;
        m->blendFrameCount = m->blendFrames;
    }
    Model_StartBoneAnim(m, i, startFrame);
}
