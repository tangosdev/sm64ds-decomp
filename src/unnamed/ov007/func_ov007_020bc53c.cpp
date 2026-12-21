//cpp
#include "Ov007Model.h"
#include "Ov007MenuMem.h"

extern "C" void AnimPlayer_Destroy(void *p);

/* Frees a model record: the four animation players go back through
   AnimPlayer_Destroy, the buffers and the record through
   func_ov007_020c3d1c. */
void func_ov007_020bc53c(Ov007Model *m) {
    if (m->boneAnim) {
        AnimPlayer_Destroy(m->boneAnim);
        m->boneAnim = 0;
    }
    if (m->texSrtAnim) {
        AnimPlayer_Destroy(m->texSrtAnim);
        m->texSrtAnim = 0;
    }
    if (m->texSeqAnim) {
        AnimPlayer_Destroy(m->texSeqAnim);
        m->texSeqAnim = 0;
    }
    if (m->blendAnim) {
        AnimPlayer_Destroy(m->blendAnim);
        m->blendAnim = 0;
    }
    if (m->blendBuffer) {
        func_ov007_020c3d1c(m->blendBuffer);
        m->blendBuffer = 0;
    }
    if (m->nextTransforms) {
        func_ov007_020c3d1c(m->nextTransforms);
        m->nextTransforms = 0;
    }
    func_ov007_020c3d1c(m->materialTexParams);
    func_ov007_020c3d1c(m->transforms);
    func_ov007_020c3d1c(m->model);
    func_ov007_020c3d1c(m);
}
