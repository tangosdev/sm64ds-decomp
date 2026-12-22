#include "Ov007MenuState.h"
#include "Ov007Work.h"
#include "Ov007Settings.h"
#include "nitro/os/system.h"

extern void InputLock_Clear(int i);
extern void FileSelect_ResetChoice(void);
extern void MessageWindow_Open(int kind);
extern void TwoWayChoice_Open(int kind);
extern int MessageWindow_IsActive(void);
extern int TwoWayChoice_GetAnswer(void);
extern void InputLock_Set(int i);
extern int MessageWindow_IsShown(void);
extern void Settings_CountStars(void);

/* states[1]'s erase states (FileSelect_Update): 9 waits for a slot to
 * be picked (an unused one opens message 3, a used one opens the two-way
 * choice with message 0xc, TwoWayChoice_Open; answer 2 goes on, 3
 * cancels), 10 erases it through the owner's command 8 + slot, re-sums the
 * star totals (Settings_CountStars) and shows the outcome. */
void FileSelect_UpdateErase(void) {
    Ov007Work *w = gMenuWork;
    Ov007MenuState *menu = w->states[1];
    int state = menu->currentState;
    int ticks = menu->stateTicks;
    unsigned char *fileUsed = w->settings->bootArgs->fileUsed;

    switch (state) {
    case 9:
        if (ticks == 0) {
            InputLock_Clear(0);
            FileSelect_ResetChoice();
            gMenuWork->states[2]->requestedState = 0xd;
        }
        switch (menu->stateWork) {
        case 0: {
            int idx = gMenuWork->selectedSlot;
            if (idx == -1)
                return;
            if (fileUsed[idx] == 0) {
                MessageWindow_Open(3);
                gMenuWork->selectedSlot = -1;
                menu->stateWork = 1;
            } else {
                TwoWayChoice_Open(0xc);
                menu->stateWork = 2;
            }
            return;
        }
        case 1:
            if (MessageWindow_IsActive() == 0)
                menu->stateWork = 0;
            return;
        case 2:
            if (TwoWayChoice_GetAnswer() == 2) {
                menu->requestedState = 0xa;
                InputLock_Set(0);
                return;
            }
            if (TwoWayChoice_GetAnswer() != 3)
                return;
            gMenuWork->selectedSlot = -1;
            menu->stateWork = 0;
            return;
        }
        return;

    case 10:
        if (ticks == 0) {
            MessageWindow_Open(0xa);
            InputLock_Set(0);
        }
        switch (menu->stateWork) {
        case 0: {
            int r;
            if (MessageWindow_IsShown() == 0)
                return;
            /* ids 8..10: the owner erases save file 0..2 (DSMT_MenuCallback) */
            r = gMenuWork->callback(gMenuWork->selectedSlot + 8);
            gMenuWork->selectedSlot = -1;
            switch (r) {
            case 0:
                Settings_CountStars();
                menu->stateWork = 1;
                return;
            case 1:
                menu->stateWork = 2;
                return;
            case 2:
                OS_Terminate();
                return;
            }
            return;
        }
        case 1:
        case 2:
            if (MessageWindow_IsActive() != 0)
                return;
            MessageWindow_Open(0xb);
            menu->stateWork = 3;
            return;
        case 3:
            if (MessageWindow_IsActive() == 0) {
                menu->requestedState = 0;
                menu->requestedState = 9;
            }
            return;
        }
        return;
    }
}
