/* Clear the held and edge bytes of the touch record (gTouchInfo,
   PlayerInput.h) of each player present (GetPlayerCount). The
   soft reset (UpdateSoftReset in func_0202345c.cpp) runs it every frame
   while a reset is pending. */
#include "PlayerInput.h"
extern int GetPlayerCount(void);
void ClearTouchInfo(void) {
    TouchInfo *p = gTouchInfo;
    int i = 0;
    if (GetPlayerCount() <= 0)
        return;
    do {
        p->held = 0;
        p->edge = 0;
        i++;
        p++;
    } while (i < GetPlayerCount());
}

/* The calibrated touch point and the user calibration record the TP setup
   writes. One object; data_020a0de0 is an interior label. */
u8 data_020a0dd8[0x10];
