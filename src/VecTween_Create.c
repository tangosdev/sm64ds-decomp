#include "Ov007Tween.h"
#include "Ov007MenuMem.h"

extern void Tween_Init(void *p);
/* Allocates a vector tween bound to out, as Tween_Create does a scalar one. */
Ov007VecTween *VecTween_Create(VecFx32 *out) {
    Ov007VecTween *o = MenuMem_AllocClear(0, sizeof(Ov007VecTween));
    o->out = out;
    Tween_Init(o);
    return o;
}
