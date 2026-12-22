#include "Ov007MenuState.h"
#include "Ov007Work.h"

extern void func_ov007_020c1d8c(int i);
extern void Display_ShowLayerSet(int i);
extern void Display_LoadScreenSet(int i);
extern void func_ov007_020b283c(void);
extern void MenuEffect_RemoveAllSystems(void);
extern void func_ov007_020bd1c0(int i);
extern Ov007MenuState *PickerScene_GetDisplayState(void);

typedef char Ov007Work_transitionMode_must_be_at_0x20[(int)&((Ov007Work *)0)->transitionMode == 0x20
                                                          ? 1
                                                          : -1];

void func_ov007_020b0358(void)
{
    Ov007Work *b = gMenuWork;
    Ov007MenuState *s2 = b->states[1];
    int state = s2->currentState;
    int r5 = s2->stateTicks;

    switch (state) {
    case 0:
        if (r5 == 0) {
            b->pendingCapture = 1;
            func_ov007_020c1d8c(0);
            return;
        }
        if (r5 != 1)
            return;
        b->pendingBgMode = 3;
        Display_ShowLayerSet(1);
        gMenuWork->states[1]->requestedState = 1;
        return;
    case 1:
        if (r5 == 0) {
            Display_LoadScreenSet(2);
            return;
        }
        if (r5 != 1)
            return;
        b->pendingBgMode = 4;
        Display_ShowLayerSet(2);
        gMenuWork->states[1]->requestedState = 2;
        return;
    case 2: {
        int hit = 0;
        int st2;
        if (r5 == 0) {
            func_ov007_020b283c();
            MenuEffect_RemoveAllSystems();
            func_ov007_020bd1c0(1);
        }
        if (r5 == 40) {
            gMenuWork->states[2]->requestedState = 7;
        }
        st2 = gMenuWork->transitionMode;
        switch (st2) {
        case 1:
            if (PickerScene_GetDisplayState()->currentState == 8) {
                gMenuWork->states[0]->requestedState = 2;
                hit = 1;
            }
            break;
        case 0:
            if (PickerScene_GetDisplayState()->currentState == 5) {
                gMenuWork->states[0]->requestedState = 3;
                hit = 1;
            }
            break;
        }
        if (hit) {
            gMenuWork->pendingBgMode = 5;
        }
        return;
    }
    }
}
