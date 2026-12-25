#include "types.h"
#include "dExtModel_c.h"
#include "Ov007Model.h"
#include "Ov007MenuMem.h"
extern int GetModelBufferSize(void *p);
extern int GetBlendBufferSize(void *p);
extern void *AnimPlayer_Create(void);
extern void Model_Init(Ov007Model *self);

/* Allocates a model record for the BMD file: its ModelComponents, one
 * texture word per material, the pose buffers the flags ask for, and no
 * animations bound yet; then Model_Init sets it up. */
Ov007Model *Model_Create(struct BMD_File *file, int flags) {
    Ov007Model *m;
    struct ModelComponents *mc;
    int n;

    m = MenuMem_Alloc(0, sizeof(Ov007Model));
    m->model = MenuMem_Alloc(0, sizeof(struct ModelComponents));
    mc = m->model;
    m->materialTexParams = MenuMem_Alloc(0, file->numMaterials << 2);
    m->flags = flags;
    m->numBoneAnims = 0;
    m->boneAnims = 0;
    m->boneAnim = 0;
    m->numTexSrtAnims = 0;
    m->texSrtAnims = 0;
    m->texSrtAnim = 0;
    m->numTexSeqAnims = 0;
    m->texSeqAnims = 0;
    m->texSeqAnim = 0;
    n = GetModelBufferSize(file);
    m->transforms = MenuMem_Alloc(0, n);
    if (m->flags & 2)
        m->nextTransforms = MenuMem_Alloc(0, n);
    else
        m->nextTransforms = 0;
    if (m->flags & 4) {
        m->blendBuffer = MenuMem_Alloc(0, GetBlendBufferSize(file));
        m->blendAnim = AnimPlayer_Create();
    } else {
        m->blendBuffer = 0;
        m->blendAnim = 0;
    }
    mc->modelFile = file;
    Model_Init(m);
    return m;
}
