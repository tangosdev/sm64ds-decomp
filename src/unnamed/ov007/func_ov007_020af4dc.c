#include "Ov007MenuState.h"
#include "Ov007Work.h"

extern void InputLock_Set(int i);
extern void RequestScreenFade(int kind, int flags, void (*onEnd)(void));
extern void func_ov007_020b0520(void);
extern void func_ov007_020af580(void);

/* On entering states[1]'s current state it calls InputLock_Set(0);
 * 0x1e ticks in, it fades out to func_ov007_020b0520 (no choice pending)
 * or func_ov007_020af580, and passes 0x13 to the manager's callback. */
void func_ov007_020af4dc(void) {
    Ov007Work *g = gMenuWork;
    if (g->states[1]->stateTicks == 0) {
        InputLock_Set(0);
    }
    g = gMenuWork;
    if (g->states[1]->stateTicks != 30)
        return;
    if (g->pendingChoice == 0) {
        RequestScreenFade(2, 1, func_ov007_020b0520);
    } else {
        RequestScreenFade(1, 0, func_ov007_020af580);
    }
    gMenuWork->callback(0x13);
}
