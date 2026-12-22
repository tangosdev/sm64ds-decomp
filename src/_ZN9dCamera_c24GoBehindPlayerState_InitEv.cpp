//cpp
#include "dCamera_c.h"

/* Entry of the state GoBehindPlayer enters (sCameraGoBehindPlayerState): switch to mode
 * record 0x1e, place lookAt and pos from it (PlaceBehindTargetPlayer), and
 * set mFlags 0x100. */
int dCamera_c::GoBehindPlayerState_Init() {
    this->SetMode(0x1e);
    this->PlaceBehindTargetPlayer();
    this->mFlags |= 0x100;
    return 1;
}
