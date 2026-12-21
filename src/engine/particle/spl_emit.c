/* libspl spl_emit.c: particle and child emission. mwccarm emits reverse source order. */
#include "private/spl_internal.h"

/* World up for SPLEmitter_ComputeOrthogonalAxes. Y is one unit in 20.12. */
VecFx16 sUpVector = {0, 0x1000, 0};

static inline u32 RandVal(void) {
    u32 s = gSPLRandomState * 0x5eedf715u + 0x1b0cb173u;
    gSPLRandomState = s;
    return s;
}

static inline int RandScale(void) {
    return (int)(((RandVal() >> 0x17) << 12) - 0x100000) >> 8;
}

static inline int FMul(int a, int b) {
    return FX_MUL(a, b);
}

void SPLEmitter_ComputeOrthogonalAxes(ParticleSystem *sys) {
    VecFx16 vecA;
    VecFx16 vecB;

    vecA = sUpVector;
    VEC_Fx16Normalize(&sys->direction, &vecB);

    if (vecA.x == vecB.x && vecA.y == vecB.y && vecA.z == vecB.z) {
        vecA.x = 0x1000;
        vecA.y = 0;
        vecA.z = 0;
    }

    sys->basisU.x = (s16)(FX_MUL(vecB.y, vecA.z) - FX_MUL(vecB.z, vecA.y));
    sys->basisU.y = (s16)(FX_MUL(vecB.z, vecA.x) - FX_MUL(vecB.x, vecA.z));
    sys->basisU.z = (s16)(FX_MUL(vecB.x, vecA.y) - FX_MUL(vecB.y, vecA.x));

    sys->basisV.x = (s16)(FX_MUL(vecB.y, sys->basisU.z) - FX_MUL(vecB.z, sys->basisU.y));
    sys->basisV.y = (s16)(FX_MUL(vecB.z, sys->basisU.x) - FX_MUL(vecB.x, sys->basisU.z));
    sys->basisV.z = (s16)(FX_MUL(vecB.x, sys->basisU.y) - FX_MUL(vecB.y, sys->basisU.x));
}

void SPLUtil_TiltCoordinates(VecFx32 *out, VecFx32 *in, int sel, ParticleSystem *sys) {
    switch (sel) {
    case 2:
        out->x = 0;
        out->y = in->x;
        out->z = in->y;
        break;
    case 1:
        out->x = in->y;
        out->y = 0;
        out->z = in->x;
        break;
    case 0:
        out->x = in->x;
        out->y = in->y;
        out->z = 0;
        break;
    case 3:
        out->x = FX_MUL(in->x, sys->basisU.x) + FX_MUL(in->y, sys->basisV.x);
        out->y = FX_MUL(in->x, sys->basisU.y) + FX_MUL(in->y, sys->basisV.y);
        out->z = FX_MUL(in->x, sys->basisU.z) + FX_MUL(in->y, sys->basisV.z);
        break;
    }
}

void SPLEmitter_EmitParticles(ParticleSystem *sys, SPLList *list) {
    int i;
    int count;
    int mag1;
    int mag2;
    int ringAngle;
    u16 arr[3];
    VecFx32 vecB;
    VecFx32 vecC;
    VecFx32 vecE;
    VecFx32 nrm;
    PtclDef *emitter;
    PtclData *def;
    ParticleElement *p;
    int acc;

    emitter = sys->mDefinition;
    def = emitter->data;
    acc = def->emissionCount + sys->emissionCountFractional;
    sys->emissionCountFractional = acc & 0xfff;
    count = acc >> 12;
    {
        u32 t = def->emissionType;
        if ((t == 2 || t == 3 || t == 5) && def->circleAxis == 3)
            SPLEmitter_ComputeOrthogonalAxes(sys);
    }
    i = 0;
    if (count <= 0)
        return;
    ringAngle = 0;
    do {
        p = (ParticleElement *)SPLList_PopFront(list);
        if (p == 0)
            return;
        SPLList_PushFront((SPLList *)&sys->particles, (SPLNode *)p);
        switch (def->emissionType) {
        case 0:
            p->offset.x = p->offset.y = p->offset.z = 0;
            break;
        case 1:
            SPLRandom_VecFx32(&p->offset);
            p->offset.x = FX_MUL(p->offset.x, sys->emitRadius);
            p->offset.y = FX_MUL(p->offset.y, sys->emitRadius);
            p->offset.z = FX_MUL(p->offset.z, sys->emitRadius);
            break;
        case 2:
            SPLRandom_VecFx32_XY(&vecB);
            vecB.x = FX_MUL(vecB.x, sys->emitRadius);
            vecB.y = FX_MUL(vecB.y, sys->emitRadius);
            SPLUtil_TiltCoordinates(&p->offset, &vecB, def->circleAxis, sys);
            break;
        case 3: {
            int q = ringAngle / count;
            fx16 s, c;
            ringAngle += 0x10000;
            s = FX_SinIdx(q >> 4);
            c = FX_CosIdx(q >> 4);
            vecC.x = FMul(s, sys->emitRadius);
            vecC.y = FMul(c, sys->emitRadius);
            vecC.z = 0;
            SPLUtil_TiltCoordinates(&p->offset, &vecC, def->circleAxis, sys);
            break;
        }
        case 4:
            SPLRandom_VecFx32(&p->offset);
            p->offset.x = FMul(FMul(p->offset.x, sys->emitRadius), RandScale());
            p->offset.y = FMul(FMul(p->offset.y, sys->emitRadius), RandScale());
            p->offset.z = FMul(FMul(p->offset.z, sys->emitRadius), RandScale());
            break;
        case 5:
            SPLRandom_VecFx32_XY(&vecE);
            vecE.x = FMul(FMul(vecE.x, sys->emitRadius), RandScale());
            vecE.y = FMul(FMul(vecE.y, sys->emitRadius), RandScale());
            SPLUtil_TiltCoordinates(&p->offset, &vecE, def->circleAxis, sys);
            break;
        }
        {
            u32 s;
            int b;
            s = gSPLRandomState * 0x5eedf715u + 0x1b0cb173u;
            gSPLRandomState = s;
            b = def->velocityRandom;
            mag1 = (sys->initVelPositionAmplifier *
                    ((b + 0xff) - ((b * (int)(s >> 0x18)) >> 7))) >> 8;
            s = gSPLRandomState * 0x5eedf715u + 0x1b0cb173u;
            gSPLRandomState = s;
            b = def->velocityRandom;
            mag2 = (sys->initVelAxisAmplifier * ((b + 0xff) - ((b * (int)(s >> 0x18)) >> 7))) >> 8;
        }
        if (p->offset.x == 0 && p->offset.y == 0 && p->offset.z == 0)
            SPLRandom_VecFx32(&nrm);
        else
            VEC_Normalize(&p->offset, &nrm);
        p->velocity.x = (nrm.x * mag1 + sys->direction.x * mag2) >> 12;
        p->velocity.y = (nrm.y * mag1 + sys->direction.y * mag2) >> 12;
        p->velocity.z = (nrm.z * mag1 + sys->direction.z * mag2) >> 12;
        p->basePosition = sys->position;
        {
            u32 s;
            int b;
            s = gSPLRandomState * 0x5eedf715u + 0x1b0cb173u;
            gSPLRandomState = s;
            b = def->scaleRandom;
            p->scale = (sys->baseScale * ((b + 0xff) - ((b * (int)(s >> 0x18)) >> 7))) >> 8;
        }
        p->animScale = 0x1000;
        if (def->hasColorAnim && emitter->colorAnim->flags.randomStartColor) {
            u32 s;
            struct SPLColorAnim *anim;
            s = gSPLRandomState * 0x5eedf715u + 0x1b0cb173u;
            gSPLRandomState = s;
            anim = emitter->colorAnim;
            arr[0] = anim->startColor;
            arr[1] = def->color;
            arr[2] = anim->endColor;
            p->color = arr[(s >> 0x14) % 3u];
        } else {
            p->color = def->color;
        }
        {
            u16 *q = (u16 *)&p->visibility;
            *q = (u16)((*q & ~0x1f) | (sys->baseAlpha & 0x1f));
            *q = (u16)((*q & ~0x3e0) | 0x3e0);
        }
        if (def->randomInitAngle) {
            u32 s = gSPLRandomState * 0x5eedf715u + 0x1b0cb173u;
            gSPLRandomState = s;
            p->angle = (u16)s;
        } else {
            p->angle = 0;
        }
        if (def->hasRotation) {
            p->angularSpeed =
                (s16)((u32)((def->maxRotation - def->minRotation) * (int)(RandVal() >> 0x14) +
                            (def->minRotation << 12)) >>
                      12);
        } else {
            p->angularSpeed = 0;
        }
        {
            u32 s = gSPLRandomState * 0x5eedf715u + 0x1b0cb173u;
            gSPLRandomState = s;
            p->lifetime = (u16)(((sys->particleLifetime *
                                  (0xff - ((def->lifetimeRandom * (int)(s >> 0x18)) >> 8))) >>
                                 8) +
                                1);
        }
        p->age = 0;
        {
            u32 hasTexAnim = def->hasTexAnim;
            if (hasTexAnim != 0 && emitter->texAnim->param.randomizeInit) {
                u32 s;
                struct SPLTexAnim *anim;
                s = gSPLRandomState * 0x5eedf715u + 0x1b0cb173u;
                gSPLRandomState = s;
                anim = emitter->texAnim;
                p->texture = anim->textures[(s >> 0x14) % anim->param.frameCount];
            } else if (hasTexAnim != 0 && !emitter->texAnim->param.randomizeInit) {
                p->texture = emitter->texAnim->textures[0];
            } else {
                p->texture = def->texture;
            }
        }
        p->loopTimeFactor = (u16)(0xffff / emitter->data->loopFrames);
        p->lifeRateFactor = (u16)(0xffff / p->lifetime);
        i += 1;
    } while (i < count);
}

/* Particle::System (include/Particle__System.h) as the child spawn reads it:
   the second particle list holds the children. */

/* Spawn child->count particles from the parent particle self into sys's
   child list. SPLEmitter_Update calls it for a live particle at the emission
   interval (SPL's child emission). Each child takes the parent's position
   and offset, the parent velocity scaled by velocityRatio plus a random
   spread, and the parent's animated scale times scaleRatio. The other fields
   come from the child record or the parent. */
void SPLEmitter_EmitChildren(ParticleElement *self, SystemListView *sys, SPLList *freelist) {
    ParticleElement *p;
    PtclChild *def;
    int i;
    int eA, eB, eC, d1c;
    u32 rngA, rngC;

    def = sys->mDefinition->child;
    i = 0;
    if (i >= def->count)
        return;

    eA = 0;
    eB = 0;
    eC = 0;
    d1c = 0x1000;
    rngA = 0x5eedf715u;
    rngC = 0x1b0cb173u;

    do {
        int ratio;

        p = (ParticleElement *)SPLList_PopFront(freelist);
        if (p == 0)
            return;

        SPLList_PushFront(&sys->children, (SPLNode *)p);

        p->offset = self->offset;

        ratio = def->velocityRatio + 1;

        gSPLRandomState = gSPLRandomState * rngA + rngC;
        p->velocity.x = ((self->velocity.x * ratio) >> 8) +
                        ((def->spread * (int)(gSPLRandomState >> 0x17) - (def->spread << 8)) >> 8);

        gSPLRandomState = gSPLRandomState * rngA + rngC;
        p->velocity.y = ((self->velocity.y * ratio) >> 8) +
                        ((def->spread * (int)(gSPLRandomState >> 0x17) - (def->spread << 8)) >> 8);

        gSPLRandomState = gSPLRandomState * rngA + rngC;
        p->velocity.z = ((self->velocity.z * ratio) >> 8) +
                        ((def->spread * (int)(gSPLRandomState >> 0x17) - (def->spread << 8)) >> 8);

        p->basePosition = self->basePosition;

        {
            int c = self->scale;
            int m = (c * self->animScale) >> 12;
            p->scale = (m * (def->scaleRatio + 1)) >> 6;
        }

        p->animScale = d1c;

        if (def->flags.useChildColor)
            p->color = def->color;
        else
            p->color = self->color;

        {
            Visibility *q = &p->visibility;
            q->baseAlpha = ((self->visibility.baseAlpha * (self->visibility.animAlpha + 1)) >> 5);
            q->animAlpha = 0x1f;
        }

        {
            int mode = def->flags.rotationType;
            switch (mode) {
            case 0:
                p->angle = eB;
                p->angularSpeed = eB;
                break;
            case 1:
                p->angle = self->angle;
                p->angularSpeed = eA;
                break;
            case 2:
                p->angle = self->angle;
                p->angularSpeed = self->angularSpeed;
                break;
            }
        }

        p->lifetime = def->lifetime;
        p->age = eC;
        p->texture = def->texture;
        p->loopTimeFactor = 0xffff / (int)((u32)self->lifetime >> 1);
        p->lifeRateFactor = 0xffff / self->lifetime;

        i += 1;
    } while (i < def->count);
}
