#include "Ov007StrokePath.h"
#include "nitro/mi/memory.h"

extern Ov007StrokePath *StrokePath_Create(int a, int b, int cc);
extern void StrokePath_UpdateSegments(Ov007StrokePath *path);
extern void StrokePath_UpdateExtrema(Ov007StrokePath *path);

/* Copies points start .. end of src into a new path of the same
 * representation and flags (StrokePath_Create), then recomputes its
 * segments and extrema. */
Ov007StrokePath *StrokePath_CopyRange(Ov007StrokePath *src, int start, int end) {
    Ov007StrokePath *d;
    int n;
    n = end - start + 1;
    d = StrokePath_Create(src->representation, n, src->flags);
    d->pointCount = n;
    switch (src->representation) {
    case OV007_PATH_PLANAR:
        MI_CpuCopy32(src->xCoords + start, d->xCoords, n << 2);
        MI_CpuCopy32(src->yCoords + start, d->yCoords, n << 2);
        break;
    case 1:
        MI_CpuCopy32((char *)src->pointStorage + start * 0xc, d->pointStorage, n * 0xc);
        break;
    }
    if (src->flags & OV007_PATH_HAS_PROGRESS) {
        MI_CpuCopy32(src->progressThresholds + start, d->progressThresholds, n << 2);
    }
    StrokePath_UpdateSegments(d);
    StrokePath_UpdateExtrema(d);
    return d;
}
