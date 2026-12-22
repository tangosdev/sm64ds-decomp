#include "dExtModel_c.h"
#include "Ov007Model.h"

extern void *AnimPlayer_Create(void);
extern void PrepareTexSRTAnim(void *modelFile, void *file);

/* Binds the model's texture-SRT animations: n BTA files, a fresh
 * AnimPlayer_Create player, and each nonzero file prepared against the
 * model's BMD file. */
void Model_BindTexSrtAnims(Ov007Model *m, struct BTA_File **files, int n) {
    int i;

    m->numTexSrtAnims = n;
    m->texSrtAnims = files;
    m->texSrtAnim = AnimPlayer_Create();
    for (i = 0; i < n; i++) {
        if (m->texSrtAnims[i])
            PrepareTexSRTAnim(m->model->modelFile, m->texSrtAnims[i]);
    }
}
