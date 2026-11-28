#ifndef PRIVATE_SPL_INTERNAL_H
#define PRIVATE_SPL_INTERNAL_H

/* Shared declarations for the libspl translation units. This mirrors the
 * library's internal header: the C views, cross-TU prototypes and utility
 * tables every implementation file sees. */
#include "common.h"
#include "math/MtxStack.h"
#include "nitro/fx/fx.h"
#include "nitro/fx/fx_mtx33.h"
#include "nitro/fx/fx_mtx43.h"
#include "nitro/fx/fx_trig.h"
#include "nitro/fx/fx_vec.h"
#include "nitro/gx/g3imm.h"
#include "nitro/gx/g3imm_cmd.h"
#include "nitro/mi/memory.h"
#include "private/spl_particle_views.h"
#include "types.h"

struct ParticleAlphaView {
    char pad0[0x40];
    u16 visibility; /* 0x40 */
};

/* ---- shared types, hoisted from the merged sources ---- */
typedef struct Node {
    struct Node *next;
    struct Node *prev;
} Node;

typedef struct List {
    Node *head;
    int count;
} List;

/* Particle::System (include/Particle__System.h) as the child spawn reads it:
   the second particle list holds the children. */
typedef struct SystemListView {
    u8 pad_00[0x10];
    List children;        /* 0x10 */
    PtclDef *mDefinition; /* 0x18 */
} SystemListView;

struct TexParam {
    u32 fmt : 4;
    u32 sizeS : 4;
    u32 sizeT : 4;
    u32 repeat : 2;
    u32 flip : 2;
    u32 color0 : 1;
};

struct Tex {
    int f0;
    u32 texAddr;
    u32 pltAddr;
    struct TexParam param;
    u16 width;
    u16 height;
};

extern u32 gSPLRandomState;
/* The color animation (func_0204d294's ColorRampInit; SPL's SPLColorAnim). */
typedef struct ColorRampInit {
    u16 startColor;           /* 0x0 */
    u16 endColor;             /* 0x2 */
    u8 pad[4];                /* 0x4 */
    u16 randomStartColor : 1; /* 0x8 bit 0 */
    u16 frest : 15;
} ColorRampInit;

/* The texture animation (func_0204d150's TexAnimInit; SPL's SPLTexAnim). */
typedef struct TexAnimInit {
    u8 textures[8];        /* 0x0 */
    u32 frameCount : 8;    /* 0x8 bits 0-7 */
    u32 step : 8;          /* bits 8-15 */
    u32 randomizeInit : 1; /* bit 16 */
    u32 prest : 15;
} TexAnimInit;

/* The runtime texture animation record (SPL's SPLTexAnim), shared by the
 * emitter initialisation and the texture animation callback. */
struct TexAnim {
    u8 textures[8]; /* 0x0 */
    u8 frameCount;  /* 0x8 */
    u8 step;        /* 0x9 */
};

extern VecFx16 sUpVector;
extern void (*sRotationFunctions[])(int, int, void *);
extern void (*sPlaneDrawingFunctions[])(u8, u8);
extern Node *SPLList_PopFront(List *list);
extern void SPLList_PushFront(List *list, Node *node);
extern Node *SPLList_Erase(List *listHead, Node *node);
extern void SPLRandom_VecFx32(VecFx32 *out);
extern void SPLRandom_VecFx32_XY(VecFx32 *out);
extern void MTX_Scale43_(Matrix4x3 *m, int sx, int sy, int sz);
extern void G3_LoadMtx43(void *m);
extern void G3_MultMtx43(void *m);

void SPLAnim_Scale(ParticleElement *ptcl, PtclDef *def, int lifeRate);
void SPLAnim_Color(ParticleElement *ptcl, PtclDef *data, int age);
void SPLAnim_Alpha(struct ParticleAlphaView *ptcl, PtclDef *def, int lifeRate);
void SPLAnim_Texture(ParticleElement *ptcl, PtclDef *def, int lifeRate);
void SPLAnim_ChildScale(ParticleElement *ptcl, PtclDef *def, int lifeRate);
void SPLAnim_ChildAlpha(struct ParticleAlphaView *ptcl, void *def, int lifeRate);
void SPLEmitter_EmitParticles(ParticleSystem *sys, List *list);
void SPLEmitter_EmitChildren(ParticleElement *self, SystemListView *sys, List *freelist);
void SPLUtil_DrawXYPlane(int tileS, int tileT);
void SPLUtil_DrawXZPlane(int tileS, int tileT);
void SPLUtil_RotateXYZ(int sin, int cos, MtxFx43 *mat);
void SPLUtil_RotateY(int sin, int cos, MtxFx43 *mat);
void SPLDraw_Billboard(ManagerView *mgr, ParticleElement *ptcl);
void SPLDraw_Child_Billboard(ManagerView *mgr, ParticleElement *ptcl);
void SPLDraw_DirectionalBillboard(ManagerView *mgr, ParticleElement *ptcl);
void SPLDraw_Child_DirectionalBillboard(ManagerView *mgr, ParticleElement *ptcl);
void SPLDraw_Polygon(ManagerView *mgr, ParticleElement *ptcl);
void SPLDraw_Child_Polygon(ManagerView *mgr, ParticleElement *ptcl);
void SPLUtil_SetTexture(struct Tex *self);
void SPLUtil_SetTexture_Stub(void *texture);
void SPLEmitter_Init(ParticleSystem *o, void *p18, struct Vector3 *src3);
void SPLEmitter_Update(void *manager, void *self);
void SPLManager_DoDraw(char *self);
void SPLEmitter_Emit(void *self, void *list);

#endif
