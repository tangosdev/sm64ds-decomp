#include "types.h"
#include "Ov007StrokePath.h"
#include "nitro/mi/memory.h"

/* Clears the path for reuse: no points, and every per-point table zeroed
 * for its capacity -- the planar coordinates or the 12-byte point storage,
 * the segment angles (planar only) and lengths, and the progress thresholds
 * when the path has them. */
void func_ov007_020c28ac(Ov007StrokePath *c) {
    c->pointCount = 0;
    switch (c->representation) {
    case OV007_PATH_PLANAR:
        MI_CpuClear32(c->xCoords, c->capacity << 2);
        MI_CpuClear32(c->yCoords, c->capacity << 2);
        break;
    case 1:
        MI_CpuClear32(c->pointStorage, c->capacity * 0xc);
        break;
    }
    switch (c->representation) {
    case OV007_PATH_PLANAR:
        MI_CpuClear16(c->segmentAngles, c->capacity << 1);
    case 1:
    default:
        MI_CpuClear32(c->segmentLengths, c->capacity << 2);
    }
    if (c->flags & OV007_PATH_HAS_PROGRESS) {
        MI_CpuClear32(c->progressThresholds, c->capacity << 2);
    }
}
