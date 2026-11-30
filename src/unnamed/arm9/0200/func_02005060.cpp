//cpp
#include "dCamera_c.h"
#include "dActor_c.h"

extern struct CamMode data_020874cc;

/* GrabBowserTailState_Init: entry handler of the record SetGrabBowserTailState enters
 * (data_0209b128): mode data_020874cc with mBaseAngleOffset seeded from the yaw behind the
 * player
 */
/* Camera state init: enter mode data_020874cc with mBaseAngleOffset set to
 * the yaw behind the target player minus the current mAngleY, so the camera
 * starts where it is; GrabBowserTailState_Main then eases the offset back to 0. */
int dCamera_c::GrabBowserTailState_Init() {
    this->mMode = &data_020874cc;
    this->mBaseAngleOffset = (short)(this->mTargetPlayer->mAngle.y + 0x8000) - this->mAngleY;
    return 1;
}
