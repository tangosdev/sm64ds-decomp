//cpp
/* Restart an OamAnimation at frame 0 (SetOamAnimationFrame).
 * sOamRestartInit exists so this file emits the empty initializer at
 * 0x02074e80 (bx lr, no relocations), between the RNG initializer and
 * d_s_stage_methods.cpp. The object is deadstripped: the initializer never
 * references it, and a .bss byte after Timer.cpp would shift every later symbol.
 */
#include "OamAnimation.h"

extern "C" int SetOamAnimationFrame(OamAnimation *anim, int idx);

extern "C" int RestartOamAnimation(OamAnimation *anim) {
    return SetOamAnimationFrame(anim, 0);
}

struct OamRestartInit {
    OamRestartInit() {}
};
static OamRestartInit sOamRestartInit;
