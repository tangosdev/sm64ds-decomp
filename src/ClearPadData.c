/* Clear the four per-player key records (gButtonInputs, held and pressed,
   as UpdatePadData fills them). The soft reset (UpdateSoftReset in
   func_0202345c.cpp) runs it every frame while a reset is pending. */
#include "private/controller_input.h"

extern PadData gButtonInputs[];

void ClearPadData(void) {
    PadData *p = gButtonInputs;
    int i;
    for (i = 0; i < 4; i++) {
        p->held = 0;
        p->pressed = 0;
        p++;
    }
}
