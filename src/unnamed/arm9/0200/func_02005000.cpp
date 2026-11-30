//cpp
#include "dCamera_c.h"
#include "math/CalcLib.h"

extern struct CamMode data_020874cc;
extern struct CamMode data_020874f4;

/* GrabBowserTailState_Main: main handler of the record SetGrabBowserTailState enters
 * (data_0209b128): eases mBaseAngleOffset back to 0, then moves to mode data_020874f4 and
 * runs UpdateDefaultCamera
 */
/* Camera state main: while the mode is data_020874cc, ease mBaseAngleOffset
 * (seeded by GrabBowserTailState_Init) back to 0, and switch to data_020874f4 once it is
 * there. Then run the shared camera behaviour, UpdateDefaultCamera. */
void dCamera_c::GrabBowserTailState_Main() {
    if (this->mMode == &data_020874cc) {
        if (!ApproachAngle(&this->mBaseAngleOffset, 0, 8, 0x2000, 0x400))
            this->mMode = &data_020874f4;
    }
    this->UpdateDefaultCamera();
}
