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
/* SPLNode/SPLList and SPLTexture/SPLTextureParam are the library's own names
   (pokeplatinum's spl_list.h and spl_texture.h). This older SDK's list is two
   words -- head and count -- where the newer one adds a last pointer, and the
   texture parameter bits are the older, smaller layout. */
typedef struct SPLNode {
    struct SPLNode *next;
    struct SPLNode *prev;
} SPLNode;

typedef struct SPLList {
    SPLNode *head;
    int count;
} SPLList;

/* Particle::System (include/Particle__System.h) as the child spawn reads it:
   the second particle list holds the children. */
typedef struct SystemListView {
    u8 pad_00[0x10];
    SPLList children;     /* 0x10 */
    PtclDef *mDefinition; /* 0x18 */
} SystemListView;

struct SPLTextureParam {
    u32 fmt : 4;
    u32 sizeS : 4;
    u32 sizeT : 4;
    u32 repeat : 2;
    u32 flip : 2;
    u32 color0 : 1;
};

struct SPLTexture {
    int f0;
    u32 texAddr;
    u32 pltAddr;
    struct SPLTextureParam param;
    u16 width;
    u16 height;
};

extern u32 gSPLRandomState;
/* The colour animation (pret's SPL name): a ramp from startColor through
 * the definition's base colour to endColor, with its three lifetime stops.
 * The emitter reads randomStartColor, SPLAnim_Color reads interpolate. */
struct SPLColorAnim {
    u16 startColor; /* 0x0 */
    u16 endColor;   /* 0x2 */
    u8 stop1;       /* 0x4 */
    u8 stop2;       /* 0x5 */
    u8 stop3;       /* 0x6 */
    u8 pad7;        /* 0x7 */
    union {
        u16 all;
        struct {
            u16 randomStartColor : 1; /* the colour is picked once, not animated */
            u16 loop : 1;
            u16 interpolate : 1; /* lerp between the stops, else step */
            u16 : 13;
        };
    } flags; /* 0x8 */
};

/* The texture animation (pret's SPL name): the frames, how many there are
 * and how long each one shows. */
struct SPLTexAnim {
    u8 textures[8]; /* 0x0 */
    union {
        u32 all;
        struct {
            u32 frameCount : 8;
            u32 step : 8;
            u32 randomizeInit : 1; /* the texture is picked once, not animated */
            u32 loop : 1;
            u32 : 14;
        };
    } param; /* 0x8 */
};

extern VecFx16 sUpVector;
extern void (*sRotationFunctions[])(int, int, void *);
extern void (*sPlaneDrawingFunctions[])(u8, u8);
extern SPLNode *SPLList_PopFront(SPLList *list);
extern void SPLList_PushFront(SPLList *list, SPLNode *node);
extern SPLNode *SPLList_Erase(SPLList *listHead, SPLNode *node);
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
void SPLEmitter_EmitParticles(ParticleSystem *sys, SPLList *list);
void SPLEmitter_EmitChildren(ParticleElement *self, SystemListView *sys, SPLList *freelist);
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
void SPLUtil_SetTexture(struct SPLTexture *self);
void SPLUtil_SetTexture_Stub(struct SPLTexture *texture);
void SPLEmitter_Init(ParticleSystem *o, void *p18, struct Vector3 *src3);
void SPLEmitter_Update(void *manager, void *self);
void SPLManager_DoDraw(void *self);
void SPLEmitter_Emit(void *self, void *list);

#endif
