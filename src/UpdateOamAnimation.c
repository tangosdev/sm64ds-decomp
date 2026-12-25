#include "OamAnimation.h"

extern int SetOamAnimationFrame(struct OamAnimation *anim, int idx);
extern int RestartOamAnimation(struct OamAnimation *anim);

extern int gFrameStep;

/* Advance an enabled animation by gFrameStep ticks: once elapsed reaches
 * frameDuration, step to the next frame (SetOamAnimationFrame); past the last one,
 * restart (RestartOamAnimation) -- forever with loops 0, otherwise until loops
 * counts down to 1, where it stops. */
void UpdateOamAnimation(struct OamAnimation *anim) {
    if (anim->enabled == 0)
        return;

    anim->elapsed += gFrameStep;

    if (anim->elapsed < anim->frameDuration)
        return;

    anim->elapsed = 0;

    if (SetOamAnimationFrame(anim, anim->frame + 1) != 0)
        return;

    if (anim->loops == 0) {
        RestartOamAnimation(anim);
        return;
    }

    if (anim->loops <= 1) {
        anim->enabled = 0;
        return;
    }

    anim->loops -= 1;
    RestartOamAnimation(anim);
}
