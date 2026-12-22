#ifndef DST_H
#define DST_H

#include "types.h"

struct Desc;
struct ElemA;
struct ElemB;

/* Runtime model built from a BMD file by func_020462d0 (Model4.cpp): the
   ModelComponents layout (dExtModel_c.h) under the names the function's
   mangled symbol carries. It lays the transforms, then the materials, then
   the bones out in the one buffer it is handed. */
struct RuntimeModel {
    Desc *modelFile;     /* 0x00 */
    ElemA *materials;    /* 0x04 */
    ElemB *bones;        /* 0x08 */
    ElemA *transforms;   /* 0x0c - 0x30-byte matrices, the same stride */
    int blendTransforms; /* 0x10 */

    void func_020462d0(Desc *h, ElemA *arr);
};

#endif
