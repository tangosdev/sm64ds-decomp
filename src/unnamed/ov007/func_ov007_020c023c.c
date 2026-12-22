#include "Ov007Camera.h"
#include "Ov007MenuMem.h"

extern Ov007VecTween *VecTween_Create(VecFx32 *out);
extern Ov007Tween *Tween_Create(s32 *out);
extern void func_ov007_020c0128(Ov007Camera *cam);

/* Allocates a camera, binds each of its three tweens to the field it drives
 * and resets it (func_ov007_020c0128). */
Ov007Camera *func_ov007_020c023c(void) {
    Ov007Camera *cam = func_ov007_020c3df4(0, sizeof(Ov007Camera));
    cam->eyeTween = VecTween_Create(&cam->eye);
    cam->targetTween = VecTween_Create(&cam->target);
    cam->distanceTween = Tween_Create(&cam->distance);
    func_ov007_020c0128(cam);
    return cam;
}
