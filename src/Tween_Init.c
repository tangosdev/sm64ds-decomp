#include "Ov007Tween.h"

/* Resets a tween: idle, mode 0, no step, t at 0. Ov007VecTween shares these
 * fields, so VecTween_Create resets its vector tweens through this too. */
void Tween_Init(Ov007Tween *tw) {
    tw->state = 0;
    tw->mode = 0;
    tw->step = 0;
    tw->t = 0;
}
