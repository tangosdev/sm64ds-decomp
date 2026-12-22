#include "Ov007MenuState.h"
#include "Ov007Work.h"

extern void InputLock_Clear(int i);

/* The screen-fade callback func_ov007_020b10dc installs: sends states[1] to
 * state 1. */
void func_ov007_020b16f0(void) {
    gMenuWork->states[1]->requestedState = 1;
    InputLock_Clear(0);
}
