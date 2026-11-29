/* libspl spl_anim.c: particle animation callbacks. mwccarm emits reverse source order. */
#include "private/spl_internal.h"

/* The particle definition's scale animation (SPL's SPLScaleAnim): the scale
 * ramps start -> mid over life rates [0, in), holds mid until out, then ramps
 * mid -> end over [out, 255]. */
struct ScaleAnim {
    short start;       /* 0x0 */
    short mid;         /* 0x2 */
    short end;         /* 0x4 */
    unsigned char in;  /* 0x6 */
    unsigned char out; /* 0x7 */
};

/* The scale animation callback. The name is pret's SPL coinage, not a ROM
 * or SDK symbol. lifeRate is the particle's animation time, 0..255. */
void SPLAnim_Scale(ParticleElement *ptcl, PtclDef *def, int lifeRate) {
    struct ScaleAnim *anim = def->scaleAnim;
    unsigned char in = anim->in;
    unsigned char out = anim->out;
    if (lifeRate < in) {
        short start = anim->start;
        ptcl->animScale = start + lifeRate * (anim->mid - start) / in;
        return;
    }
    if (lifeRate < out) {
        ptcl->animScale = anim->mid;
        return;
    }
    {
        short end = anim->end;
        ptcl->animScale = end + (lifeRate - 255) * (end - anim->mid) / (255 - out);
    }
}

/* Three-stop RGB555 colour ramp entry (SPL's SPLColorAnim). */
struct ColorRamp {
    u16 startColor;
    u16 endColor;
    u8 stop1;
    u8 stop2;
    u8 stop3;
    u8 pad7;
    u16 flags;
};

/* The colour animation callback: the start colour, then a ramp to the
 * definition's base colour and on to the end colour, stepped or interpolated
 * by flags bit 2. The name is pret's SPL coinage, not a ROM or SDK symbol.
 * age is the particle's animation time, 0..255 (SPLEmitter_Update passes its life
 * rate, or its loop time when the ramp loops). */
void SPLAnim_Color(ParticleElement *ptcl, PtclDef *data, int age) {
    PtclData *header = data->data;
    struct ColorRamp *ramp = data->colorAnim;
    u8 stop1 = ramp->stop1;
    u8 stop2 = ramp->stop2;
    u8 stop3 = ramp->stop3;

    if (age < stop1) {
        ptcl->color = ramp->startColor;
        return;
    }
    if (age < stop2) {
        u16 hiColor = header->color;
        u16 loColor = ramp->startColor;
        u16 flags = ramp->flags;
        int redHi = hiColor & 0x1f;
        int redLo = loColor & 0x1f;
        int greenHiRaw = hiColor >> 5;
        int greenHi = greenHiRaw & 0x1f;
        int greenLoRaw = loColor >> 5;
        int greenLo = greenLoRaw & 0x1f;
        int blueHiRaw = hiColor >> 10;
        int blueHi = blueHiRaw & 0x1f;
        int blueLoRaw = loColor >> 10;
        int blueLo = blueLoRaw & 0x1f;
        int lerp = (((unsigned int)(flags << 29)) >> 31);
        int num = age - stop1;
        int denom = stop2 - stop1;
        if (lerp == 0)
            num = denom;
        int blueDiff = blueHi - blueLo;
        int blueMul = num * blueDiff;
        int blueStep = blueMul / denom;
        int redDiff = redHi - redLo;
        int redMul = num * redDiff;
        int redStep = redMul / denom;
        int greenDiff = greenHi - greenLo;
        int greenMul = num * greenDiff;
        int greenStep = greenMul / denom;
        int green = greenLo + greenStep;
        int red = redLo + redStep;
        int blue = blueLo + blueStep;
        ptcl->color = (red | (green << 5) | (blue << 10));
        return;
    }
    if (age < stop3) {
        u16 loColor = header->color;
        u16 hiColor = ramp->endColor;
        u16 flags = ramp->flags;
        int redLo = loColor & 0x1f;
        int redHi = hiColor & 0x1f;
        int greenLoRaw = loColor >> 5;
        int greenLo = greenLoRaw & 0x1f;
        int greenHiRaw = hiColor >> 5;
        int greenHi = greenHiRaw & 0x1f;
        int blueLoRaw = loColor >> 10;
        int blueLo = blueLoRaw & 0x1f;
        int blueHiRaw = hiColor >> 10;
        int blueHi = blueHiRaw & 0x1f;
        int lerp = (((unsigned int)(flags << 29)) >> 31);
        int num = age - stop2;
        int denom = stop3 - stop2;
        if (lerp == 0)
            num = denom;
        int blueDiff = blueHi - blueLo;
        int blueMul = num * blueDiff;
        int blueStep = blueMul / denom;
        int redDiff = redHi - redLo;
        int redMul = num * redDiff;
        int redStep = redMul / denom;
        int greenDiff = greenHi - greenLo;
        int greenMul = num * greenDiff;
        int greenStep = greenMul / denom;
        int green = greenLo + greenStep;
        int red = redLo + redStep;
        int blue = blueLo + blueStep;
        ptcl->color = (red | (green << 5) | (blue << 10));
        return;
    }
    ptcl->color = ramp->endColor;
}

/* The particle's 0x40 halfword (SPL's visibility): the base alpha in bits 0-4,
 * the animated alpha in bits 5-9. This
 * callback rewrites the halfword whole, so it uses the local visibility view
 * above rather than spl_particle_views.h's bitfield spelling. */

/* Three 5-bit alpha stops in one halfword. */
struct AlphaStops {
    u16 start : 5;
    u16 mid : 5;
    u16 end : 5;
    u16 pad : 1;
};

/* The particle definition's alpha animation (SPL's SPLAlphaAnim): the alpha
 * ramps start -> mid over life rates [0, in), holds mid until out, then ramps
 * mid -> end, and each step is scaled down by up to randomRange / 256. */
struct AlphaAnim {
    struct AlphaStops alpha; /* 0x0 */
    u8 randomRange;          /* 0x2 */
    u8 flags;                /* 0x3 */
    u8 in;                   /* 0x4 */
    u8 out;                  /* 0x5 */
};

/* The alpha animation callback. The name is pret's SPL coinage, not a ROM
 * or SDK symbol. gSPLRandomState is the particle code's random seed (the same
 * LCG as SPLEmitter_EmitParticles). */
void SPLAnim_Alpha(struct ParticleAlphaView *ptcl, PtclDef *def, int lifeRate) {
    struct AlphaAnim *anim = def->alphaAnim;
    int in = anim->in;
    int out = anim->out;
    int value;
    if (lifeRate < in) {
        int start = anim->alpha.start;
        int mid = anim->alpha.mid;
        int diff = mid - start;
        int step = lifeRate * diff / in;
        value = step + start;
    } else if (lifeRate < out) {
        value = anim->alpha.mid;
    } else {
        int mid = anim->alpha.mid;
        int end = anim->alpha.end;
        int diff = end - mid;
        int step = (lifeRate - 255) * diff / (255 - out);
        value = step + end;
    }
    u16 *visibility = &ptcl->visibility;
    u32 s = gSPLRandomState * 0x5eedf715u + 0x1b0cb173u;
    gSPLRandomState = s;
    int range = anim->randomRange;
    u16 old = *visibility;
    *visibility =
        ((old & ~0x3e0) |
         ((((u32)((value * (255 - ((range * (int)(s >> 0x18)) >> 8))) << 8) >> 0x10) & 0x1f) << 5));
}

/* The texture animation callback: picks the frame whose span holds
 * lifeRate. The name is pret's SPL coinage, not a ROM or SDK symbol. */
void SPLAnim_Texture(ParticleElement *ptcl, PtclDef *def, int lifeRate) {
    struct TexAnim *anim = def->texAnim;
    int i;
    for (i = 0; i < anim->frameCount; i++) {
        if (lifeRate < anim->step * (i + 1)) {
            ptcl->texture = anim->textures[i];
            return;
        }
    }
}

/* The child particles' scale callback: the scale runs from 1.0 at birth to
 * child->endScale at lifeRate 255. The name is pret's SPL coinage, not a ROM
 * or SDK symbol. */
void SPLAnim_ChildScale(ParticleElement *ptcl, PtclDef *def, int lifeRate) {
    int endScale;
    int delta;
    endScale = def->child->endScale;
    delta = (endScale - 0x1000) * (lifeRate - 255) / 255;
    ptcl->animScale = endScale + delta;
}

/* The particle's 0x40 halfword (SPL's visibility): the base alpha in bits 0-4
 * (SPLEmitter_EmitParticles seeds it), the animated alpha in bits 5-9. This
 * callback rewrites the halfword whole, so it uses the local visibility view
 * above rather than spl_particle_views.h's bitfield spelling. */

/* The child particles' alpha callback: the animated alpha fades from 31 at
 * birth to 0 at lifeRate 255. The name is pret's SPL coinage, not a ROM or
 * SDK symbol. */
void SPLAnim_ChildAlpha(struct ParticleAlphaView *ptcl, void *def, int lifeRate) {
    u16 *visibility = &ptcl->visibility;
    u16 alpha = ((255 - lifeRate) * 31) / 255;
    *visibility = (*visibility & ~0x3e0) | ((alpha & 0x1f) << 5);
}
