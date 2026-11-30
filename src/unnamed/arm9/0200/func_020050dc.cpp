//cpp
#include "dCamera_c.h"

/* GoBehindPlayerState_Init: entry handler of the record GoBehindPlayer enters
 * (data_0209b0e8): SetMode(0x1e), lookAt and pos placed from it (func_0200cce4), mFlags
 * 0x100
 */
/* Camera state init: switch to mode record 0x1e, place lookAt and pos from
 * it (func_0200cce4), and set mFlags 0x100. */
int dCamera_c::GoBehindPlayerState_Init() {
    this->SetMode(0x1e);
    this->func_0200cce4();
    this->mFlags |= 0x100;
    return 1;
}
