#include "Ov007StrokePath.h"

extern void StrokePath_UpdateSegment(Ov007StrokePath *path, int n);

/* The alternate representation stores one Vector3 per point. */

/* Removes point idx from the path, shifting every later point (and its
 * segment length and progress threshold) down one; a planar path then
 * recomputes the segment that now ends at idx. */
void StrokePath_RemovePoint(Ov007StrokePath *path, int idx) {
    int *lengths;
    int *xs;
    int *ys;
    unsigned short *angles;
    int i;

    if (path->pointCount == 0)
        return;
    if (idx >= path->pointCount)
        return;
    path->pointCount--;
    if (idx == path->pointCount)
        return;

    /* The cast is load-bearing: it gives i its own register apart from idx,
     * which the plain copy `i = idx;` and a for loop do not (two words each).
     * It does NOT need the trip through long long the shard used -- (int) on
     * its own, on an int, reproduces the cartridge.
 * Kept (#821 r81): `int i = idx;` at the declaration and
 * `for (i = idx; ...)` both stay 0x12c with different bytes. */
    i = (int)idx;
    while (i < path->pointCount) {
        switch (path->representation) {
        case OV007_PATH_PLANAR:
            xs = path->xCoords;
            xs[i] = xs[i + 1];
            ys = path->yCoords;
            ys[i] = ys[i + 1];
            angles = path->segmentAngles;
            angles[i] = angles[i + 1];
            break;
        case 1:
            ((Vector3 *)path->pointStorage)[i] = ((Vector3 *)path->pointStorage)[i + 1];
            break;
        }
        lengths = path->segmentLengths;
        lengths[i] = lengths[i + 1];
        if (path->flags & OV007_PATH_HAS_PROGRESS)
            path->progressThresholds[i] = path->progressThresholds[i + 1];
        i++;
    }

    switch (path->representation) {
    case OV007_PATH_PLANAR:
        StrokePath_UpdateSegment(path, idx);
        break;
    case 1:
        break;
    }
}
