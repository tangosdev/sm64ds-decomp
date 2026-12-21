#include "Ov007StrokePath.h"
#include "nitro/fx/fx.h"

extern int StrokePath_CanAddPoint(Ov007StrokePath *path, const VecFx32 *a, const VecFx32 *b,
                                  int minLen, int maxLen);
extern void StrokePath_UpdateSegment(Ov007StrokePath *path, int n);
extern int StrokePath_IsStraightAt(Ov007StrokePath *path, int idx, int angle);
extern void StrokePath_RemovePoint(Ov007StrokePath *path, int idx);

/* Appends point (x, y) to a planar path when StrokePath_CanAddPoint accepts its
 * distance from the last point, and computes its segment. If the path
 * then turns by less than minTurn degrees at the previous point
 * (StrokePath_IsStraightAt), that point is dropped. Returns whether the point
 * was added. */
int StrokePath_AddPoint(Ov007StrokePath *path, int x, int y, int minLen, int maxLen, int minTurn) {
    int ok = 1;
    if (path->pointCount != 0) {
        VecFx32 point, last;
        point.x = x;
        point.y = y;
        last.x = path->xCoords[path->pointCount - 1];
        last.y = path->yCoords[path->pointCount - 1];
        last.z = 0;
        point.z = 0;
        ok = StrokePath_CanAddPoint(path, &point, &last, minLen, maxLen);
    }
    if (ok != 0) {
        path->xCoords[path->pointCount] = x;
        path->yCoords[path->pointCount] = y;
        StrokePath_UpdateSegment(path, path->pointCount);
        path->pointCount++;
        if (StrokePath_IsStraightAt(path, path->pointCount - 1, minTurn) != 0)
            StrokePath_RemovePoint(path, path->pointCount - 2);
        return 1;
    }
    return 0;
}
