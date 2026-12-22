//cpp
#include "Ov007StrokePath.h"
#include "nitro/fx/fx_cp.h"

extern "C" {

extern int StrokePath_IsStraightAt(Ov007StrokePath *path, int idx, int v);
extern void StrokePath_RemovePoint(Ov007StrokePath *path, int idx);

/* Straightens a planar path: walks its points and drops each one where the
 * path turns by less than minTurn degrees (StrokePath_IsStraightAt). The
 * FX_DivS32 result is unused; the call stays because the ROM makes it. */
void StrokePath_Simplify(Ov007StrokePath *path, int minTurn) {
    int i;
    if (path->pointCount < 3)
        return;
    FX_DivS32(minTurn << 16, 360);
    switch (path->representation) {
    case OV007_PATH_PLANAR:
        for (i = 2; i < path->pointCount; i++) {
            if (StrokePath_IsStraightAt(path, i, minTurn) != 0) {
                StrokePath_RemovePoint(path, i - 1);
            }
        }
        break;
    case 1:
        break;
    }
}
}
