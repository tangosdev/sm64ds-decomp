#include "dExtModel_c.h"
#include "Ov007Model.h"

extern void *AnimPlayer_Create(void);
extern void PrepareTexPatAnim(struct BMD_File *model, struct BTP_File *file);

/* Binds the model's texture-sequence animations: n BTP files, a fresh
 * AnimPlayer_Create player, and each nonzero file prepared against the
 * model's BMD file. */
void Model_BindTexSeqAnims(Ov007Model *m, struct BTP_File **files, int n) {
    int i;

    m->numTexSeqAnims = n;
    m->texSeqAnims = files;
    m->texSeqAnim = AnimPlayer_Create();
    for (i = 0; i < n; i++) {
        if (m->texSeqAnims[i])
            PrepareTexPatAnim(m->model->modelFile, m->texSeqAnims[i]);
    }
}
