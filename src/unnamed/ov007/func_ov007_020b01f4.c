#include "Ov007MenuState.h"
#include "Ov007Work.h"

extern void FileSelect_ResetChoice(void);

/* On the first tick of states[1]'s state: FileSelect_ResetChoice, then
 * states[2] to state 8. func_ov007_020b01a4 is the same with state 9. */
void func_ov007_020b01f4(void) {
    if (gMenuWork->states[1]->stateTicks != 0)
        return;
    FileSelect_ResetChoice();
    gMenuWork->states[2]->requestedState = 8;
}
