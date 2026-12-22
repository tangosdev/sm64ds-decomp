//cpp
/* unit020be0dc -- ov007 unit 0x020be0dc..0x020bed60: 14 functions, .text only.
 *
 * The title menu's figures and the particle-tracking sprites that follow
 * them. ov007 is the title and
 * file-select menu program that dScDSMT_c hosts; outside dScDSMT_c it has no
 * ROM RTTI or vtable, so no class name is claimed and the file keeps the
 * unit<addr> name.
 *
 * What the code does. The module owns one 0x108-byte record,
 * sParticleSprites (Ov007ParticleSprites): a sprite group on the sub
 * screen, the tracking records ParticleTrack_UpdateAll fills for it, and sixteen OBJ
 * affine matrices. ParticleSprites_Create (called from the init dispatcher,
 * func_ov007_020b7138) builds the group and fills the matrices
 * (ParticleSprites_InitAffine); ParticleSprites_Destroy (called from
 * func_ov007_020b6f4c, which tears every menu module down) frees it.
 * ParticleSprites_Update runs each frame: it pins the group's extra node to
 * the shown figure's bone 0 on screen (Figure_GetActive picks the
 * figure), looks up that figure's particle system, and moves each item onto
 * a particle (func_ov007_020be684, whose callback ParticleSprites_ProjectParticle
 * projects a particle into screen pixels). ParticleSprites_UploadAffine copies the
 * affine matrices into the sub screen's OAM buffer.
 *
 * The figures are the two 0x1c-byte Ov007Figure records the work block
 * holds (figure, altFigure). Figure_Create builds one around an
 * Ov007Model and Ov007Figure::Destroy frees it; func_ov007_020be9ac poses it
 * each frame and Ov007Figure::AimParticles then aims its particle system along
 * bone 0's motion; func_ov007_020be980 starts an animation on it and
 * Ov007Figure::HoldAnim holds that animation.
 *
 * Edges: the bss word 0x02104bc0 is referenced by 0x020be0dc..0x020be964
 * and nothing else in the overlay. The .rodata tables put the figure
 * functions in the same unit: data_ov007_020d7c5c (Ov007Figure::Destroy,
 * Figure_Create) lies between data_ov007_020d7c58
 * (ParticleSprites_Update, ParticleSprites_ProjectParticle) and data_ov007_020d7c6c
 * (ParticleSprites_Create), and one unit's .rodata is contiguous.
 * Figure_Create alone uses the bss array 0x02104bc4..0x02104bd4,
 * right after 0x02104bc0. Ov007Figure::AimParticles references no ov007 data; its
 * one caller is func_ov007_020be9ac and it works on the same figure record.
 * The previous function, MenuSound_Play, is the last of the sound
 * module (bss 0x02104ba4..0x02104bc0); the next one, MeshScene_Poke,
 * starts unit020bed60 (bss 0x02104bd4).
 *
 * Emission order: mwccarm 2004/b56 emits one .text section per function in
 * the reverse of source order, so the highest-address function is written
 * first here and the functions come out in ROM order.
 *
 */
#include "Ov007MenuState.h"
#include "Ov007Work.h"
#include "Ov007Display.h"
#include "Ov007SpriteGroup.h"
#include "Vector3s.h"
#include "dExtModel_c.h"
#include "nitro/fx/fx.h"
#include "nitro/fx/fx_trig.h"
#include "nitro/fx/fx_vec.h"
#include "nitro/gx/gxcommon.h"
#include "types.h"
#include "Ov007Model.h"
#include "Ov007Figure.h"
#include "Particle__System.h"
#include "nitro/fx/fx_cp.h"
#include "Ov007MenuMem.h"

/* Vector3 declares a constructor and destructor under C++, which makes its
 * assignment copy word by word. The ROM copies these with C's ldm/stm block
 * move, which C++ keeps for a struct with an array member. */
/* Kept (#821 r72): no C++ spelling of three named ints (VecFx32, Vector3, a
   plain or tagged struct, a temporary) copies memory to memory with ldm/stm;
   the same copy compiled as C does (measured on Picker_ResetPoints). */
typedef struct Vec3Words {
    fx32 w[3];
} Vec3Words;

/* The same for Vector3s's six-byte halfword copy. */
typedef struct Vec3sWords {
    s16 w[3];
} Vec3sWords;

/* Ov007Figure::AimParticles and ParticleSprites_Update read a bone's translation
   through `pos`, a pointer to the bone matrix's t row (the SDK's VecFx32,
   math/Matrix.h). Kept (#821 r77): the Vec3Words/Vec3sWords copies stay
   under r72's measurement: their destinations are game vector types whose
   C++ assignment is memberwise. Measured with pos a Vector3 *:
   `prevPos = *pos;` gives Ov007Figure::AimParticles 0x1f0 and
   `sys->position = *pos;` 0x1ec (ROM 0x1e0). */

/* One 0xc-byte particle tracking record of the kind ParticleTrack_UpdateAll fills (as
 * dPa_c's edStarKiraCallback_c::trackingRecords). ParticleTrack_UpdateAll claims a free
 * record for each particle of the system, tagging it with its mask argument
 * (only when that is < 4), and calls the callback, here
 * ParticleSprites_ProjectParticle, which writes the particle's screen point. */
typedef struct TrackingRecord TrackingRecord;
struct TrackingRecord {
    short screenX; /* 0x00: ParticleSprites_ProjectParticle's first output, in pixels */
    short screenY; /* 0x02: its second output */
    /* 0x04: the callback's 0xfff, scaled down by the particle's age over its
   * lifetime (ParticleTrack_UpdateAll); this file turns it into an affine index */
    short lifeScale;
    /* 0x06 bits 0-1: the mask the record was claimed with; this file passes
   * an OAM priority and copies it back into the node */
    unsigned char priority : 2;
    /* 0x06 bits 2-7: bit 2 is set while ParticleTrack_UpdateAll sees the particle */
    unsigned char flags : 6;
    unsigned char pad_07;
    void *particle; /* 0x08: the tracked particle, 0 = free */
};

typedef char TrackingRecord_size_must_be_0xc[sizeof(TrackingRecord) == 0xc ? 1 : -1];

/* NitroSDK's GXOamAffine: one OBJ affine matrix, its four Q8 parameters in
 * the fourth halfword of four consecutive OAM entries. */
typedef struct GXOamAffine {
    unsigned short _0[3];
    short PA;
    unsigned short _1[3];
    short PB;
    unsigned short _2[3];
    short PC;
    unsigned short _3[3];
    short PD;
} GXOamAffine;

typedef char GXOamAffine_size_must_be_0x20[sizeof(GXOamAffine) == 0x20 ? 1 : -1];

/* sParticleSprites: the 0x108-byte record ParticleSprites_Create
 * allocates; medium-confidence name. */
typedef struct Ov007ParticleSprites {
    Ov007SpriteGroup *group;  /* 0x00 */
    TrackingRecord *tracking; /* 0x04: one per item */
    /* 0x08: sixteen OBJ affine matrices (PA, PB, PC, PD in Q12);
   * ParticleSprites_InitAffine fills each with a uniform scale */
    int affine[16][4];
} Ov007ParticleSprites;

typedef char
    Ov007ParticleSprites_size_must_be_0x108[sizeof(Ov007ParticleSprites) == 0x108 ? 1 : -1];

Ov007ParticleSprites *sParticleSprites;
extern int data_ov007_02103230;
extern char data_ov007_02103234[]; /* "2DEffect" */
extern const int data_ov007_020d7c6c[11];
extern const u16 data_ov007_020d7c58[];

extern "C" void ParticleTrack_UpdateAll(void *sys, TrackingRecord *buf, int count,
                                        unsigned int mask, void *cb);
extern "C" void ParticleTrack_Clear(char *self);
extern "C" void OamNode_SetAnimation(Ov007OamNode *node, int animIndex, int mode, int rev,
                                     int frame);
extern void *func_ov007_020b7690(int i);
extern void Camera_ProjectPoint(struct Ov007Camera *cam, void *pos, int *outX, int *outY);
extern void SpriteGroup_Destroy(Ov007SpriteGroup *grp);
extern "C" void SpriteGroup_AddToList(Ov007SpriteGroup *grp, Ov007OamList *list);
extern "C" Ov007SpriteGroup *SpriteGroup_Create(const int *layout, int extraAnims);
extern "C" void SpriteItem_UpdateVisibility(Ov007SpriteItem *item);

/* the figure and its files */
extern const int data_ov007_020d7c5c[2][2]; /* [figureIndex][index]: animation file */
extern void *data_ov007_02104bc4[2][2];
extern "C" void func_ov007_020b3edc(int idx);
extern "C" void *func_ov007_020b3f20(int idx);
extern "C" int func_ov007_020aebac(void);
extern void func_ov007_020bc02c(Ov007Model *model, void *viewMatrix);
extern "C" void Model_StartBoneAnim(void *model, int anim, int a2);
extern void func_ov007_020bc53c(Ov007Model *model);
extern "C" void func_ov007_020bc6b4(Ov007Model *model, void *files, int count);
extern "C" Ov007Model *func_ov007_020bc6d4(void *file, int flags);

/* Points the figure's particle system along bone 0's motion: on the frames
 * the model steps, refreshes the figure's yaw and remembered position; while
 * the model is shown and its animation is not finished, moves the system to
 * the bone and aims it along the motion since the last step, faster and
 * spawning more often the faster the bone moves; otherwise hides it. */
void Ov007Figure::AimParticles() {
    struct ModelComponents *comps = this->model->model;
    Matrix4x3 *bone0 = comps->transforms;
    int *row = bone0->r.m[2];
    int yaw;
    VecFx16 motion;
    Particle::System *sys;
    int frames;
    int vel;
    int speed;
    VecFx32 *pos = &bone0->t;
    yaw = FX_Atan2(row[0], row[2]);
    motion.x = (pos->x - this->prevPos.x);
    motion.y = (pos->y - this->prevPos.y);
    motion.z = (pos->z - this->prevPos.z);
    if (this->model->animTick != 0) {
        this->yaw = yaw;
        *(Vec3Words *)&this->prevPos = *(Vec3Words *)pos;
    }
    sys = (Particle::System *)func_ov007_020b7690(this->particleIndex);
    {
        Ov007Model *m = this->model;
        if (m->visible != 0 && (unsigned)m->boneAnim->state <= 1) {
            vel = 0;
            frames = 0x1000;
            if (motion.x != 0 || motion.y != 0 || motion.z != 0) {
                int mag = (short)VEC_Fx16Mag(&motion);
                int t;
                if (mag <= 0)
                    speed = 0;
                else if (mag >= 0xfa0)
                    speed = 0x1000;
                else
                    speed = FX_Div(mag, 0xfa0);
                if (mag <= 0x1f4)
                    t = 0;
                else if (mag >= 0x3e8)
                    t = 0x1000;
                else
                    t = FX_Div(mag - 0x1f4, 0x1f4);
                frames -= t;
                VEC_Fx16Normalize(&motion, &motion);
                *(Vec3sWords *)&sys->direction = *(Vec3sWords *)&motion;
                vel = (short)FX_MUL(speed, 0x460);
            }
            sys->emitInterval = (((frames << 2) >> 12) + 1);
            sys->callbackVelocity = vel;
            sys->stopGenerate = 0;
            *(Vec3Words *)&sys->position = *(Vec3Words *)pos;
        } else {
            sys->stopGenerate = 1;
        }
    }
}

/* Builds figure `index` (0 the figure, 1 the second) for the work block's
 * figureIndex: makes the model from file 3, then hands func_ov007_020bc6b4
 * two animation files to bind to it -- the figure's own from
 * data_ov007_020d7c5c and a shared one (0xe, or 0xf when
 * func_ov007_020aebac returns 0). */
Ov007Figure *Figure_Create(int index, int figureIndex) {
    Ov007Figure *fig;
    void *file;
    int flags;

    fig = (Ov007Figure *)func_ov007_020c3df4(0, sizeof(Ov007Figure));
    fig->index = index;
    fig->figureIndex = figureIndex;
    /* Only a pointer-typed conditional gives the ROM's arm order (moveq #0
     * before movne #1); every int spelling tried swaps the two. */
    fig->particleIndex = (int)((index == 0) ? (char *)0 : (char *)1);

    file = func_ov007_020b3f20(3);
    data_ov007_02104bc4[index][0] = func_ov007_020b3f20(data_ov007_020d7c5c[figureIndex][index]);
    data_ov007_02104bc4[index][1] = func_ov007_020b3f20(func_ov007_020aebac() != 0 ? 0xe : 0xf);

    flags = 2;
    if (index == 1)
        flags |= 8;
    fig->model = func_ov007_020bc6d4(file, flags);
    func_ov007_020bc6b4(fig->model, data_ov007_02104bc4[index], 2);

    fig->yaw = 0;
    fig->prevPos.z = 0;
    fig->prevPos.y = fig->prevPos.z;
    fig->prevPos.x = fig->prevPos.y;
    fig->update = 0;
    return fig;
}

/* Frees a figure built by Figure_Create: releases its files (3, its
 * animation file, 0xe) and its model. It always releases 0xe, even when
 * Figure_Create loaded 0xf instead. */
void Ov007Figure::Destroy() {
    func_ov007_020b3edc(3);
    func_ov007_020b3edc(data_ov007_020d7c5c[this->figureIndex][this->index]);
    func_ov007_020b3edc(0xe);
    if (this->model != 0) {
        func_ov007_020bc53c(this->model);
        this->model = 0;
    }
    func_ov007_020c3d1c(this);
}

/* Poses a figure for the frame: hides its model while the main model plays
 * animation 1 or 2, and hides the second figure while figureIndex is 0;
 * then poses the model under viewMatrix, runs the figure's hook and
 * Ov007Figure::AimParticles. */
void Ov007Figure::func_ov007_020be9ac(Ov007Model *owner, void *viewMatrix) {
    switch (owner->boneAnim->anim) {
    case 0:
        break;
    case 1:
    case 2: {
        Ov007Model *m = this->model;
        if (m->visible != 0)
            m->visible = 0;
        break;
    }
    }

    {
        Ov007Model *m = this->model;
        if (m->visible != 0 && this->index == 1 && this->figureIndex == 0)
            m->visible = 0;
    }

    func_ov007_020bc02c(this->model, viewMatrix);
    if (this->update != 0)
        this->update(this);
    AimParticles();
}

/* Starts animation `anim` on the figure's model and shows it. */
void Ov007Figure::func_ov007_020be980(int anim, int a2) {
    Model_StartBoneAnim(this->model, anim, a2);
    this->model->visible = 1;
    this->model->animTick = 1;
}

/* Holds the figure's bone animation if it is playing; returns its state. */
int Ov007Figure::HoldAnim() {
    s32 *state = &this->model->boneAnim->state;
    if (*state == 0) {
        *state = 1;
        return 1;
    }
    return *state;
}

/* from + (to - from) * t, with t a Q12 weight. */
static inline int BlendFx(int from, int to, int t) {
    return (int)(((s64)(0x1000 - t) * from + (s64)t * to) >> 12);
}

/* Fills the sixteen affine matrices with uniform scales: matrix i scales by
 * the reciprocal of a Q12 blend from 0x12c (i = 0) to 1 (i = 15). */
void ParticleSprites_InitAffine(void) {
    int i;
    for (i = 0; i < 16; i++) {
        int *m = sParticleSprites->affine[i];
        int t = FX_DivS32(i * 0x1000, 15);
        int scale = FX_Inv(BlendFx(0x12c, 0x1000, t));
        m[0] = scale;
        m[1] = 0;
        m[2] = 0;
        m[3] = scale;
    }
}

/* Picks a figure: none while the model is not ready; while the model's
 * bone animation is animation 0, the figure (or, from frame 0x7c on with
 * figureIndex 1, the second figure); otherwise the figure only in main
 * state 0xb. */
Ov007Figure *Figure_GetActive(void) {
    Ov007Work *work = gMenuWork;
    Ov007AnimPlayer *r2;
    Ov007Figure *res = 0;
    if (work->modelReady == 0)
        return res;
    r2 = work->model->boneAnim;
    if (r2->anim == 0) {
        if (r2->frame >= 124) {
            if (work->figureIndex == 1)
                return work->altFigure;
        }
        return work->figure;
    }
    if (work->states[1]->currentState == 0xb)
        res = work->figure;
    return res;
}

/* ParticleTrack_UpdateAll's callback: projects a particle at pos through camera 0 into
 * screen pixels, lifted by the figure's row (or 0x14b for camera preset
 * 4), with a full life scale. */
void ParticleSprites_ProjectParticle(void *pos, unsigned short *outX, unsigned short *outY,
                                     int *outScale) {
    int x;
    int y;

    Camera_ProjectPoint(gMenuWork->cameras[0], pos, &x, &y);

    if (gMenuWork->cameraPreset == 4) {
        y = y + 331;
    } else {
        y = y + data_ov007_020d7c58[gMenuWork->figureIndex];
    }

    *outX = x;
    *outY = y;
    *outScale = 0xfff;
}

/* Moves each item's node onto the particle it tracks: ParticleTrack_UpdateAll updates
 * the tracking records (claiming new ones at the extra node's priority while
 * that node is visible), then every item shows while its record holds a
 * particle, at the record's screen point. */
void func_ov007_020be684(void *system, Ov007SpriteGroup *grp) {
    int i;
    int priority;
    Ov007OamNode *extra;
    TrackingRecord *rec;
    Ov007SpriteItem *item;

    extra = grp->extra->node;
    if (extra->visible != 0)
        priority = extra->priority;
    else
        priority = 4;
    ParticleTrack_UpdateAll(system, sParticleSprites->tracking, *grp->layout, (u8)priority,
                            (void *)&ParticleSprites_ProjectParticle);

    for (i = 0; i < *grp->layout; i++) {
        item = grp->items[i];
        rec = &sParticleSprites->tracking[i];
        item->node->visible = rec->particle != 0;
        item->node->x = rec->screenX << 12;
        item->node->y = rec->screenY << 12;
        item->node->priority = rec->priority;
        item->node->affineIndex = (rec->lifeScale << 4) >> 12;
        if (rec->particle != 0)
            SpriteItem_UpdateVisibility(item);
    }
}

/* Builds the sprite group (and its tracking records) at
 * sParticleSprites in the sub OAM list: every item shows sprite bank 2's
 * animation 1 with an 8-pixel margin, the extra record animations 2 and 0
 * with a 0x20-pixel one. */
void ParticleSprites_Create(void) {
    Ov007SpriteBank **banks;
    Ov007SpriteItem *item;
    int i;

    banks = gMenuWork->display->spriteBanks;

    sParticleSprites = (Ov007ParticleSprites *)func_ov007_020c3df4(0, sizeof(Ov007ParticleSprites));
    sParticleSprites->group = SpriteGroup_Create(data_ov007_020d7c6c, 2);

    sParticleSprites->tracking = (TrackingRecord *)func_ov007_020c3df4(
        data_ov007_02103234, data_ov007_020d7c6c[0] * sizeof(TrackingRecord));

    SpriteGroup_AddToList(sParticleSprites->group, gMenuWork->display->oamListSub);

    for (i = 0; i < sParticleSprites->group->layout[0]; i++) {
        item = sParticleSprites->group->items[i];
        item->node->anims[0] = &banks[2]->anims[1];
        item->margin = 8;
        OamNode_SetAnimation(item->node, 0, 1, 0, 0);
        ParticleTrack_Clear((char *)&sParticleSprites->tracking[i]);
    }

    item = sParticleSprites->group->extra;
    item->node->anims[0] = &banks[2]->anims[2];
    item->node->anims[1] = &banks[2]->anims[0];
    item->margin = 0x20;

    ParticleSprites_InitAffine();
}

void ParticleSprites_Destroy(void) {
    if (sParticleSprites == 0)
        return;
    if (sParticleSprites->tracking != 0) {
        func_ov007_020c3d1c(sParticleSprites->tracking);
        sParticleSprites->tracking = 0;
    }
    if (sParticleSprites->group != 0) {
        SpriteGroup_Destroy(sParticleSprites->group);
        sParticleSprites->group = 0;
    }
    func_ov007_020c3d1c(sParticleSprites);
    sParticleSprites = 0;
}

/* Once func_ov007_020b7690 has particle systems 0 and 1, copies the sixteen
 * affine matrices into the sub screen's OAM buffer, Q12 down to Q8. */
void ParticleSprites_UploadAffine(void) {
    GXOamAttr *oam = (GXOamAttr *)gMenuWork->display->oamSub;
    int i;
    if (func_ov007_020b7690(0) == 0)
        return;
    if (func_ov007_020b7690(1) == 0)
        return;
    for (i = 0; i < 16; i++) {
        int *s = sParticleSprites->affine[i];
        GXOamAffine *d = (GXOamAffine *)(oam + i * 4);
        d->PA = (s[0] >> 4);
        d->PB = (s[1] >> 4);
        d->PC = (s[2] >> 4);
        d->PD = (s[3] >> 4);
    }
}

/* The figure's bone 0 transform. */
static inline Matrix4x3 *Bone0(Ov007Figure *fig) {
    return fig->model->model->transforms;
}

/* One frame: pins the extra node to the shown figure's bone 0 on screen
 * (animation by the figure and its frame, size by the bone's tilt, OAM
 * priority by its depth), runs the figure's particle system through the
 * item nodes, and shows the extra node only while the figure's model is
 * visible. Returns whether it is shown. */
int ParticleSprites_Update(void) {
    int modelVisible = 0;
    int shown;
    Ov007OamNode *node;
    void *system = 0;
    Ov007Figure *fig;
    int particleIndex;
    int screenX, screenY;

    node = sParticleSprites->group->extra->node;
    fig = Figure_GetActive();

    if (fig == 0) {
        particleIndex = data_ov007_02103230;
    } else {
        u8 kind = fig->figureIndex;
        VecFx32 *pos;

        switch (kind) {
        case 0:
            if (node->animIndex != 0)
                OamNode_SetAnimation(node, 0, 1, 0, 0);
            break;
        case 1: {
            int frame = fig->model->boneAnim->frame;
            if (frame >= 550) {
                if (node->animIndex != 1)
                    OamNode_SetAnimation(node, 1, 1, 0, 0);
            } else {
                if (node->animIndex != 0)
                    OamNode_SetAnimation(node, 0, 1, 0, 0);
            }
        } break;
        }

        pos = &Bone0(fig)->t;
        Camera_ProjectPoint(gMenuWork->cameras[0], pos, &screenX, &screenY);

        if (gMenuWork->cameraPreset == 4)
            screenY += 331;
        else
            screenY += data_ov007_020d7c58[gMenuWork->figureIndex];

        {
            int x = (short)screenX << 12;
            int y = (short)screenY << 12;
            node->x = x;
            node->y = y;
        }

        {
            int *row = Bone0(fig)->r.m[2];
            int yaw = FX_Atan2(row[0], row[2]);
            int turn = FX_DivS32(yaw << 12, 0xffff);
            unsigned int scale = ((turn * 18) >> 12) & 0xff;
            if (scale >= 18)
                scale = 17;
            if (node->animIndex == 0)
                OamNode_SetAnimation(node, 0, 0, 0, scale);
        }

        if (node->animIndex == 0)
            node->affineIndex = 0xf;
        else
            node->affineIndex = -1;

        if (pos->z > 0)
            node->priority = 0;
        else
            node->priority = 3;

        modelVisible = fig->model->visible;
        particleIndex = fig->particleIndex;
    }

    data_ov007_02103230 = particleIndex;
    if (particleIndex != -1)
        system = func_ov007_020b7690(particleIndex);

    if (system != 0) {
        Ov007OamNode *q = sParticleSprites->group->root;
        if (q->visible == 0)
            q->visible = 1;
        func_ov007_020be684(system, sParticleSprites->group);
    } else {
        Ov007OamNode *q = sParticleSprites->group->root;
        if (q->visible != 0)
            q->visible = 0;
    }

    SpriteItem_UpdateVisibility(sParticleSprites->group->extra);

    shown = node->visible;
    if (shown != 0 && modelVisible != 0)
        shown = 1;
    else
        shown = 0;
    node->visible = shown;
    return shown;
}

extern const u16 data_ov007_020d7c58[2] = {0x136, 0xf2};
extern const int data_ov007_020d7c5c[2][2] = {
    11,
    0,
    12,
    13,
};
int data_ov007_02103230 = 0xffffffff;
char data_ov007_02103234[] = {'2', 'D', 'E', 'f', 'f', 'e', 'c', 't', 0, 0, 0, 0};

/* A sprite group layout: [0] is the item count, [2] each item's animation
 * count. No code here reads the other words, so they are not typed further. */
extern const int data_ov007_020d7c6c[11] = {
    0x3c, 0x3e8, 1, 0xa, 0xa, 0xa, 0xa, 0x1e, 0x3c, 0, 0x7d0,
};
