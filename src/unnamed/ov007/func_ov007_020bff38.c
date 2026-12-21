#include "Ov007Camera.h"

extern int VecTween_Update(Ov007VecTween *o);
extern int Tween_Update(Ov007Tween *tw);

/* Steps each of the camera's tweens whose `tweening` bit is set, and clears
 * the bit once the tween reports it has arrived. Each clear re-reads the
 * flags through a const view: with `&=` mwccarm keeps the value read before
 * the call in a register and the function grows by 0xc bytes. */
void func_ov007_020bff38(Ov007Camera *cam) {
    if (cam->tweening & 1) {
        if (VecTween_Update(cam->eyeTween))
            cam->tweening = ((const Ov007Camera *)cam)->tweening & ~1u;
    }
    if (cam->tweening & 2) {
        if (VecTween_Update(cam->targetTween))
            cam->tweening = ((const Ov007Camera *)cam)->tweening & ~2u;
    }
    if (cam->tweening & 4) {
        if (Tween_Update(cam->distanceTween))
            cam->tweening = ((const Ov007Camera *)cam)->tweening & ~4u;
    }
}
