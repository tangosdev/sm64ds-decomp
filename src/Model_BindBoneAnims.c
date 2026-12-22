#include "Ov007Model.h"

extern void *AnimPlayer_Create(void);

/* Binds the model's bone animations: n BCA files and a fresh
 * AnimPlayer_Create player. */
void Model_BindBoneAnims(Ov007Model *m, struct BCA_File **files, int n) {
    m->numBoneAnims = n;
    m->boneAnims = files;
    m->boneAnim = AnimPlayer_Create();
}
