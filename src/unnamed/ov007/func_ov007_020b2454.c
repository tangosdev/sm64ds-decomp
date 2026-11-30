#include "types.h"
#include "nitro/fx/fx.h"
#include "dExtModel_c.h"
#include "Ov007Work.h"
#include "Ov007Model.h"
#include "nitro/fx/fx_vec.h"

void func_ov007_020b2454(Vector3 *out, Vector3 *r1) {
    int w;
    struct Ov007Work *m;
    Matrix4x3 *in;
    VecFx32 *base;
    VecFx32 b;
    VecFx32 a;

    m = gMenuWork;
    /* bone 0's transform */
    in = m->model->model->transforms;
    a.z = 0;
    a.y = 0;
    a.x = 0;
    base = &in->t;
    /* figureIndex is only ever 0 or 1 here; the ROM has no default arm either, so
       any other value would read w uninitialised. */
    switch (m->figureIndex) {
    case 0:
        a.y = FX_MUL((-in->r.m[1][1]), 0x8543);
        w = 0xbb8;
        r1->x = r1->x - 0x5000;
        break;
    case 1:
        a.y = FX_MUL(in->r.m[0][1], 0x987b);
        w = 0x960;
        r1->x = r1->x - 0xa000;
        break;
    }
    VEC_Add(base, &a, &b);
    out->x = base->x;
    out->y = (((long long)(0x1000 - w) * b.y + (long long)w * base->y) >> 12);
}
