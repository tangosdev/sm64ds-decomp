//cpp
#include "types.h"
#include "msl/stdlib.h"

typedef struct {
    unsigned char b[3];
} B3;

struct B3c {
    unsigned char b[3];
};

/* One bone's BCA_BoneTrack (BCA_File.h): nine {shift, animated, index}
   channels, scale then rotation then translation. */
typedef struct {
    u8 scaleXShift, scaleXAnimated;
    u16 scaleXIndex; /* 0x00 */
    u8 scaleYShift, scaleYAnimated;
    u16 scaleYIndex; /* 0x04 */
    u8 scaleZShift, scaleZAnimated;
    u16 scaleZIndex; /* 0x08 */
    u8 rotXShift, rotXAnimated;
    u16 rotXIndex; /* 0x0c */
    u8 rotYShift, rotYAnimated;
    u16 rotYIndex; /* 0x10 */
    u8 rotZShift, rotZAnimated;
    u16 rotZIndex; /* 0x14 */
    u8 transXShift, transXAnimated;
    u16 transXIndex; /* 0x18 */
    u8 transYShift, transYAnimated;
    u16 transYIndex; /* 0x1c */
    u8 transZShift, transZAnimated;
    u16 transZIndex; /* 0x20 */
} Src;

/* The runtime bone it writes (ModelBone, dExtModel_c.h). */
typedef struct {
    int pad0, pad4, pad8;
    int scaleX, scaleY, scaleZ; /* 0x0c */
    u16 scaled;                 /* 0x18 */
    u16 rotX, rotY, rotZ;       /* 0x1a */
    int transX, transY, transZ; /* 0x20 */
} Dst;

/* The animation file (BCA_File, BCA_File.h). */
typedef struct {
    u8 pad0, pad1;
    u16 numFrames; /* 0x02 */
    u32 pad4;
    int *scaleValues;       /* 0x08 */
    short *rotationValues;  /* 0x0c */
    int *translationValues; /* 0x10 */
} Ctx;

extern B3 data_02099f80;
extern const struct B3c data_02099f84;

int SampleFx32Channel(int v, int idx, int shift, int flag, int *tbl) {
    B3 buf;
    int rem;
    int hi;
    int lo;
    int frac;
    int aligned;
    int base;
    int t;

    if (flag == 0)
        return tbl[0];

    if (shift == 0)
        return tbl[idx];

    base = ((v - 1) >> shift) << shift;
    t = idx >> shift;

    if (idx >= base)
        return tbl[t + (idx - base)];

    lo = tbl[t];
    hi = tbl[t + 1];
    aligned = t << shift;
    rem = idx - aligned;
    buf = data_02099f80;

    frac = buf.b[shift] - rem;

    if (rem != 0)
        return (lo * frac + hi * rem) >> shift;

    return lo;
}

unsigned short SampleAngleChannel(int a0, int a1, int shift, int a3, short *tbl) {
    int i, frac;
    short lo, hi, srange, sfrac;
    struct B3c buf;

    if (a3 == 0)
        return ((unsigned short *)tbl)[0];
    if (shift == 0)
        return ((unsigned short *)tbl)[a1];

    i = a1 >> shift;
    {
        int rounded = ((a0 - 1) >> shift) << shift;
        if (a1 >= rounded)
            return ((unsigned short *)tbl)[i + (a1 - rounded)];
    }

    frac = a1 - (i << shift);
    lo = tbl[i];
    hi = tbl[i + 1];

    buf = data_02099f84;

    sfrac = (short)frac;
    srange = (short)(buf.b[shift] - sfrac);

    if (sfrac == 0)
        return lo;

    if (abs(lo - hi) >= 0x800) {
        if (lo > hi)
            hi = (short)(hi + 0x1000);
        else
            lo = (short)(lo + 0x1000);
        return (unsigned short)((unsigned short)((hi * sfrac + lo * srange) >> shift) & 0xfff);
    }
    return (unsigned short)((lo * srange + hi * sfrac) >> shift);
}

void SampleBoneTrack(Ctx *ctx, Src *s, int a2, Dst *d) {
    u16 v = ctx->numFrames;

    d->scaled = 0;
    d->scaled |= s->scaleXIndex;
    d->scaled |= s->scaleYIndex;
    d->scaled |= s->scaleZIndex;
    d->scaled |= s->scaleXAnimated;
    d->scaled |= s->scaleYAnimated;
    d->scaled |= s->scaleZAnimated;

    if (d->scaled == 0) {
        d->scaleX = 0x1000;
        d->scaleY = 0x1000;
        d->scaleZ = 0x1000;
    } else {
        d->scaleX = SampleFx32Channel(v, a2, s->scaleXShift, s->scaleXAnimated,
                                      ctx->scaleValues + s->scaleXIndex);
        d->scaleY = SampleFx32Channel(v, a2, s->scaleYShift, s->scaleYAnimated,
                                      ctx->scaleValues + s->scaleYIndex);
        d->scaleZ = SampleFx32Channel(v, a2, s->scaleZShift, s->scaleZAnimated,
                                      ctx->scaleValues + s->scaleZIndex);
    }

    d->rotX =
        SampleAngleChannel(v, a2, s->rotXShift, s->rotXAnimated, ctx->rotationValues + s->rotXIndex)
        << 4;
    d->rotY =
        SampleAngleChannel(v, a2, s->rotYShift, s->rotYAnimated, ctx->rotationValues + s->rotYIndex)
        << 4;
    d->rotZ =
        SampleAngleChannel(v, a2, s->rotZShift, s->rotZAnimated, ctx->rotationValues + s->rotZIndex)
        << 4;

    d->transX = SampleFx32Channel(v, a2, s->transXShift, s->transXAnimated,
                                  ctx->translationValues + s->transXIndex);
    d->transY = SampleFx32Channel(v, a2, s->transYShift, s->transYAnimated,
                                  ctx->translationValues + s->transYIndex);
    d->transZ = SampleFx32Channel(v, a2, s->transZShift, s->transZAnimated,
                                  ctx->translationValues + s->transZIndex);
}
