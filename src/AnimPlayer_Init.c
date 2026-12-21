#include "Ov007Model.h"
#include "Ov007MenuMem.h"

extern void AnimPlayer_Init(Ov007AnimPlayer *p);

void *AnimPlayer_Create(void) {
    void *c = func_ov007_020c3df4(0, 0x1c);
    AnimPlayer_Init(c);
    return c;
}

/* Long-branch veneer: long_calls emits the pooled `ldr ip,[pc]; bx ip`
 * absolute tail-call; bracketed because the pragma is positional. */
#pragma long_calls on
void AnimPlayer_Destroy(void *p) {
    func_ov007_020c3d1c(p);
}
#pragma long_calls off

/* The 0x1c-byte animation player AnimPlayer_Create allocates and this
 * function resets. state, anim, frame and frameCount are named as in
 * func_ov007_020bc02c; the rest from AnimPlayer_Start (which starts an
 * animation) and AnimPlayer_Update (which ticks one). */
/* Resets a player: stopped (state 2), one-shot, no animation, at frame 0.
 */
void AnimPlayer_Init(Ov007AnimPlayer *p) {
    p->state = 2;
    p->loopMode = 0;
    p->flags = 1;
    p->anim = -1;
    p->prevAnim = -1;
    p->frame = 0;
    p->frameCount = 0;
    p->framePos = 0;
    p->speed = 0;
}
