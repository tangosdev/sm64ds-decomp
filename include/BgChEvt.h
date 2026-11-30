#ifndef BGCHEVT_H
#define BGCHEVT_H

#include "dActor_c.h"

class daPly_c;

/* The mover's mesh checker is the receiver. The methods are the
   checker pointer's own calls; the type has no fields and no virtuals. */
struct BgChEvt {
    int NotifyFloorGroundPounded(dActor_c *other);
    int NotifyWallAttacked1(dActor_c *other);
    int NotifyFrontAttacked2(dActor_c *mover);
    int NotifyFrontKicked(dActor_c *mover);
    int NotifyWallPushed(dActor_c *other);
    int NotifyWallHitByCannonBlastedChar(dActor_c *other);
    int NotifyHitByMegaChar(daPly_c *player);
    int NotifyCeilingHitFromUnderneath(dActor_c *other);
    int CheckHazardSurfaces(dActor_c *player);
};

#endif
