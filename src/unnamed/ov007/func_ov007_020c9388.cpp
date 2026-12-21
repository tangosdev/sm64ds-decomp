//cpp
#include "Ov007MenuState.h"
#include "Ov007MenuMem.h"

extern void MenuState_Init(Ov007MenuState *state, int initialState);

extern "C" void *func_ov007_020c9388(int initialState) {
    Ov007MenuState *state = (Ov007MenuState *)func_ov007_020c3df4(0, sizeof(Ov007MenuState));
    MenuState_Init(state, initialState);
    return state;
}
