//cpp
#include "Ov007Model.h"
#include "Ov007MenuMem.h"

extern "C" void AnimPlayer_Destroy(void *p);

/* Frees a model record: the four animation players go back through
   AnimPlayer_Destroy, the buffers and the record through
   MenuMem_Free. */
void Model_Destroy(Ov007Model *m) {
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
        MenuMem_Free(m->blendBuffer);
        m->blendBuffer = 0;
    }
    if (m->nextTransforms) {
        MenuMem_Free(m->nextTransforms);
        m->nextTransforms = 0;
    }
    MenuMem_Free(m->materialTexParams);
    MenuMem_Free(m->transforms);
    MenuMem_Free(m->model);
    MenuMem_Free(m);
}
