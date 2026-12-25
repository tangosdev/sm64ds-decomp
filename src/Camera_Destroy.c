#include "Ov007Camera.h"
#include "Ov007MenuMem.h"

/* The free veneers that sit just ahead of each tween's allocator; both
 * reach the free hook MenuMem_Free with the pointer still in r0. */
extern void VecTween_Destroy(void *p);
extern void Tween_Destroy(void *p);

/* Frees a camera and its three tweens. */
void Camera_Destroy(Ov007Camera *cam) {
    VecTween_Destroy(cam->eyeTween);
    VecTween_Destroy(cam->targetTween);
    Tween_Destroy(cam->distanceTween);
    MenuMem_Free(cam);
}
