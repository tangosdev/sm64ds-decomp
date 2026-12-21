#ifndef OV007_STROKE_PATH_H
#define OV007_STROKE_PATH_H

#include "types.h"

/* Reconstructed names and layout, not an original class identity. */
typedef struct Ov007StrokePath {
    int representation;
    int flags;
    u16 pointCount;
    u16 capacity;
    /* X/Y extrema store point indices, not coordinates. The third slots are
     * only known to be cleared. Unsigned: both clear chains reload each slot
     * with ldrh. */
    u16 minPointIndices[3];
    u16 maxPointIndices[3];
    int *segmentLengths;
    u16 *segmentAngles;
    int *progressThresholds;
    int *xCoords; /* Q12 coordinates in planar representation */
    int *yCoords;
    void *pointStorage; /* alternate representation: 12 bytes per point */
} Ov007StrokePath;

typedef char Ov007StrokePath_size_must_be_48[sizeof(Ov007StrokePath) == 0x30 ? 1 : -1];

enum { OV007_PATH_PLANAR = 0, OV007_PATH_HAS_PROGRESS = 1 };

/* The builders: an empty planar path (StrokePath_CreatePlanar), then one filled
 * from int or byte coordinate tables. */
#ifdef __cplusplus
extern "C" {
#endif

Ov007StrokePath *StrokePath_CreateFromBytes(int pointCount, const unsigned char *xCoords,
                                            const unsigned char *yCoords,
                                            const int *progressThresholds);
Ov007StrokePath *StrokePath_CreateFromFx32(int pointCount, const int *xCoords, const int *yCoords,
                                           const int *progressThresholds);
Ov007StrokePath *StrokePath_CreatePlanar(int pointCount, const int *progressThresholds);

#ifdef __cplusplus
}
#endif

#endif
