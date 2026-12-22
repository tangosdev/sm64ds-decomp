#include "Ov007StrokePath.h"

extern void StrokePath_UpdateSegment(Ov007StrokePath *path, int n);

/* Recomputes every segment of a planar path (StrokePath_UpdateSegment). */
void StrokePath_UpdateSegments(Ov007StrokePath *path) {
    int i;
    switch (path->representation) {
    case OV007_PATH_PLANAR:
        for (i = 0; i < path->pointCount; i++)
            StrokePath_UpdateSegment(path, i);
        break;
    case 1:
        break;
    }
}
