//cpp
#include "dCamera_c.h"
#include "daPly_c.h"

/* Main of the state GoBehindPlayer enters (data_0209b0e8): frame the target
 * player's position and ground height in the current mode (UpdateFollowLookAt,
 * with its mFlags 0x20000 argument), then pull the eye to distance 0x80000
 * (ApproachDist). */
int dCamera_c::GoBehindPlayerState_Main() {
    daPly_c *player = (daPly_c *)this->mTargetPlayer;
    this->UpdateFollowLookAt(&player->mPos, player->mGroundY, (char *)this->mMode, 0x20000);
    this->ApproachDist(0x80000);
    return 1;
}
