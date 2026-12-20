//cpp
/* Bob-omb Squad. The player aims a Bob-omb with the stylus and fires it
 * up the board; a shot that reaches a target knocks the balls loose.
 * 76 functions (.text 0x020fa75c..0x020ff420), the class's whole linker
 * unit, closing with its factory dScMgPachinko_c_classInit. Below it is the
 * pair-match card game (d_s_mg_m_carlo2.cpp); above it is the next class's
 * destructor.
 *
 * _ZTS15dScMgPachinko_c 0x0213d960. _ZTI15dScMgPachinko_c 0x0213d948.
 * _ZTV15dScMgPachinko_c 0x0213d9cc. The destructor is the key function:
 * D1 at 0x020fa75c, D0 at 0x020fa780, no D2.
 *
 * The 30 functions from 0x020fc8c0 up were folded in from one-function
 * sources. The ball drawer at 0x020fc8c0 was the last to match: its
 * products go through FX_Mul, under opt_prelinearize off. 0x020fcb4c,
 * 0x020fdaf0 and 0x020fe394 depend on spellings that look interchangeable
 * (declaration order, which of two locals is read first); each one is
 * noted at its function.
 *
 * Functions run in ROM order here, lowest address first, under `#pragma
 * defer_codegen off`. Do not reorder.
 *
 * Everything between D0 and StartRound is a dScMgPachinko_c member: every
 * caller passes the scene in r0. The five state tables are pointer-to-member
 * tables on the scene, filled at static init from &dScMgPachinko_c:: member
 * pointers: balls (7 states), Bob-ombs (5), pipes (4), the flyer (5) and the
 * background (4).
 */

// leftovers:
// - The func_ and data_ helpers are unnamed in symbols.txt.
// - Ball_AimAtTarget and BobOmb_StateAim keep the field-base addressing
//   above; natural indexing misses in each (AimAtTarget's note gives the
//   sizes; StateAim's note gives its two measurements, 2026-11-13).
//   Re-measured (#821, round 42): AimAtTarget's three trailing record
//   writes as mBall[i].f are 0x24c of 0x240, through the `ball` pointer
//   already in scope 0x234, and with the angle read through it as well
//   0x228. They are spelled as `ball`'s own initialiser, re-evaluated
//   (#821 r73, identical object); `ball->` for any one of the three is
//   0x23c-0x244.
// - The BG2 character fills (ClearAimLine, _CheckTargetsLeft,
//   _DrawAimLine, InitResources) go through a volatile zero; in
//   ClearAimLine a by-reference fill wrapper is 7 words off
//   (measured 2026-11-06). Re-measured (#821, round 42): plain locals are
//   short in all four (0x98 of 0xac, 0xc8 of 0xd0, 0x404 of 0x40c, 0x41c
//   of 0x42c), and passing the 0 straight to MI_CpuFill16 gives the same
//   short sizes in the first three.
// - PlotSubBg2Pixels, Ball_DrawAll, Ball_AimAtTarget and BobOmb_StateAim
//   each keep one optimizer pragma. No file-wide form exists (#821, round
//   42): opt_loop_invariants off over the whole file moves 4 other
//   functions, opt_common_subs off 32, opt_propagation off 51, and
//   opt_prelinearize off is an internal compiler error in Bg_Update.

#pragma defer_codegen off

#include "OamAttr.h"
#include "types.h"
#include "PlayerInput.h"
#include "nitro/hw/registers.h"
#include "nitro/fx/fx.h"
#include "nitro/fx/fx_trig.h"
#include "dScMgPachinko_c.h"
#include "SpawnInfo.h"
#include "LevelRng.h"
#include "math/CalcLib.h"

/* The five state tables are pointer-to-member tables on the scene. */
typedef void (dScMgPachinko_c::*PMF)(int);

/* The sprite record Mg_RenderSpriteBothScaled draws; only handled by pointer here. */
struct OamAttr;

/* The 2x2 rotate-and-scale matrix Ball_DrawAll hands the sprite
   drawer. */
#include "Matrix2x2.h"

/* The two functions that keep the ROM's field-base addressing
 * (Ball_AimAtTarget, BobOmb_StateAim) reach a record field as the scene
 * plus the field's whole-scene offset, then add the pre-scaled index
 * i * 0x38; each one's note gives what mBall[i].f / mShot[i].f measured.
 * Ball_AimAtTarget spells it through mBall itself; SHOT_OFF is the
 * whole-scene offset StateAim adds to its scene cursor. */
#define SHOT_BASE ((int)&((dScMgPachinko_c *)0)->mShot)
#define SHOT_OFF(member) (SHOT_BASE + (int)&((dScMgPachinko_shot *)0)->member)

/* A random integer in [0, n): the top 15 bits of the shared generator, scaled. */
#define PACHINKO_RAND(n) (((((u32)RandomIntInternal(&data_0209d4b8.value) >> 16) & 0x7fff) * (n)) >> 15)

namespace cstd {
s16 atan2(s32, s32);
int sqrt(unsigned long long val);
}

namespace Sound {
    void PlayBank2_2D(unsigned int id);
}

extern "C" {

/* --- shared ov004, main and library helpers --- */
extern void Mg_RenderSpriteBoth(OamAttr *a0, int a1, int a2, int a3, int a4);
extern void Mg_DrawBigNumber(int x, int y, int h, int a, int b, int c, int d);
extern int Mg_GetSubmittedScore(void);
extern void Mg_DrawTopRightCounter(int a, int b);
extern int Mg_GetTopRecord(void);
extern void Mg_DrawTopLeftCounter(int score);
extern void Mg_SubmitScore(int self);
extern void SetBg2Offset(int a, int b);
struct OamAttr;
#include "OAM.h"
#include "nitro/gx/gx_bgcnt.h"
#include "nitro/gx/g2.h"
#include "nitro/gx/gx_load.h"
#include "nitro/mi/memory.h"

extern OamAttr *sPachinkoFxSpritesB[];
extern OamAttr *sPachinkoTargetSprites[];

extern OamAttr data_ov006_02137618[1];
OamAttr *sPachinkoBobOmbSprites = data_ov006_02137618;
OamAttr data_ov006_02137618[1] = {
    {0x00f8, 0x41f8, 0x1114, 0xffff},
};

extern OamAttr data_ov006_0213ac28[1];
OamAttr *sPachinkoDecoSprite = data_ov006_0213ac28;
OamAttr data_ov006_0213ac28[1] = {
    {0x8000, 0xc1e8, 0x211c, 0xffff},
};

extern void Mg_RenderSpriteBothPalMtx(OamAttr *sprite, int x, int y, int a3, Matrix2x2 *m);
extern int Mg_RenderSpriteBothScaled(OamAttr *a, int b, int c, int d, int e, int f, int g);
extern void Mg_SetSharedState(int a);
extern void Mg_SetTopScreenYOffset(int a);
extern void func_02012718(int a, int b);
extern void FreeGfxSlotsById(int arg);
extern void *LoadFile(int handle);
extern void DecompressLZ16(void *src, void *dst);
extern void Deallocate(void *p);
/* local extern: nitro/gx/gx_load.h leaves GX_LoadBG3Scr out until
 * decl_common.h's non-const spelling of it goes. */
extern void GX_LoadBG3Scr(void *dst, u32 offset, u32 len);

/* --- ROM data this TU reads --- */
extern unsigned char gMainScreenLayers;
extern u8 gSubScreenLayers;

/* Pipe and target tables, address order. Equal sizes stay in this order. */
extern const unsigned char sPachinkoPipeRiseStartFrames[4] = {4, 5, 6, 0};
extern const unsigned char sPachinkoPipeSinkStartFrames[4] = {6, 5, 4, 0};
extern const unsigned char sPachinkoPipeRiseFrames[8] = {0, 1, 2, 3, 2, 1, 0, 0};
extern const unsigned char sPachinkoPipeSinkFrames[8] = {7, 8, 9, 10, 9, 8, 0, 0};
extern const int data_ov006_0212eb24[2] = {0x38, 0xc8};
extern const int sPachinkoPipeKinds[2] = {1, 2};
extern const u8 sPachinkoPipeIdleFrames[8] = {11, 12, 13, 14, 15, 14, 13, 12};
extern const u8 sPachinkoPipeIdleTimes[8] = {4, 2, 3, 2, 4, 2, 3, 2};
extern const s32 data_ov006_0212eb44[3] = {0x30, 0x70, 0xb0};
extern const int sPachinkoPipeRiseStops[4] = {0x10, 0x94, 0x20, 0xa4};
extern const s32 sPachinkoPipeSinkStops[4] = {0x6c, 0xf0, 0x5c, 0xe0};
extern const int sPachinkoTargetX[4] = {0x38, 0x68, 0x98, 0xc8};
extern OamAttr *sPachinkoFxSpritesA[];
extern OamAttr *sPachinkoPipeSprites[];
extern OamAttr *sPachinkoFlyerSprites[];
extern const int sPachinkoWaveColumnX[5] = {0x18, 0x50, 0x80, 0xb0, 0xe0};
extern const int sPachinkoPopSfx[6] = {383, 384, 385, 386, 387, 387};
extern OamAttr *sPachinkoBallSprites[];
extern u16 sPachinkoPopScores[];
extern u8 sPachinkoWaveSlots[];

/* The five state tables; their definitions are the tail of this file. */
extern PMF sPachinkoBgStateTable[];
extern PMF sPachinkoPipeStateTable[];
extern PMF sPachinkoBobOmbStateTable[];
extern PMF sPachinkoFlyerStateTable[];
extern PMF sPachinkoBallStateTable[];

} /* extern "C" */
extern int func_020126e8(int a);
extern int func_02012468(int a, int b, int c, int d, int e, int f, int g, short h);
extern void func_020126ac(int a0, int a1, int a2, int a3, int s0);
extern int Sound_PlayIfNotActive(int handle, int player, int id, short unused);

/* Both D1 and D0 come from this one definition. */
dScMgPachinko_c::~dScMgPachinko_c()
{
}

void dScMgPachinko_c::Deco_DrawAll() {
    for (int i = 0; i < 3; i++) {
        if (mRow[i].visible != 0) {
            OAM::Render(false, sPachinkoDecoSprite, mRow[i].x >> 12, mRow[i].y >> 12, -1, -1,
                        0x1000, 0x1000, mRow[i].angle, -1);
        }
    }
}

void dScMgPachinko_c::Deco_UpdateAll() {
    int i;

    for (i = 0; i < 3; i++) {
        mRow[i].x = (data_ov006_0212eb44[i] << 12) - mBg[0].x;
        mRow[i].y = -mBg[0].y;
        if (mRow[i].dir != 0) {
            mRow[i].angle -= 0x40;
            if ((s16)mRow[i].angle <= -0x1000) {
                mRow[i].angle = -0x1000;
                mRow[i].dir = 0;
            }
        } else {
            mRow[i].angle += 0x40;
            if ((s16)mRow[i].angle >= 0x1000) {
                mRow[i].angle = 0x1000;
                mRow[i].dir++;
            }
        }
    }
}

void dScMgPachinko_c::Deco_ShowAll() {
    int i;
    for (i = 0; i < 3; i++) {
        if (mRow[i].active == 0) {
            mRow[i].active = 1;
            mRow[i].visible = 1;
            mRow[i].x = (data_ov006_0212eb44[i] << 12) - mBg[0].x;
            mRow[i].y = -mBg[0].y;
            mRow[i].unk12 = 0;
            mRow[i].angle = 0;
            mRow[i].dir = 0;
        }
    }
}

void dScMgPachinko_c::Deco_HideAll() {
    int i;
    for (i = 0; i < 3; i++) {
        mRow[i].active = 0;
        mRow[i].visible = 0;
    }
}

void dScMgPachinko_c::Bg_StateSinkOut(int i) {
    int y;
    mBg[i].x += mBg[i].vx;
    mBg[i].y += mBg[i].vy;
    if (mBg[i].vx <= -0x1000)
        mBg[i].vx += 0x40;
    if (mBg[i].vy >= 0x3000)
        mBg[i].vy += 0x100;
    y = mBg[i].y >> 12;
    SetBg2Offset(mBg[i].x >> 12, y);
    if (y < 0x40) return;
    mBg[i].timer = 600;
    mBg[i].state = 0;
    gMainScreenLayers &= ~DISPLAY_LAYER_BG2;
    Deco_HideAll();
}

void dScMgPachinko_c::Bg_StateScroll(int i) {
    int x;

    mBg[i].x += mBg[i].vx;
    if (mBg[i].vx <= -0x2000)
        mBg[i].vx -= 0x100;

    x = mBg[i].x >> 12;
    SetBg2Offset(x, mBg[i].y >> 12);

    if (x > -0x90) return;

    mBg[i].vy = 0x800;
    mBg[i].state = 3;
}

void dScMgPachinko_c::Bg_StateRiseIn(int i) {
    int y;
    int x;

    mBg[i].x += mBg[i].vx;
    mBg[i].y += mBg[i].vy;
    if (mBg[i].vx <= -0x2000)
        mBg[i].vx -= 0x100;
    if (mBg[i].vy <= -0xc00)
        mBg[i].vy += 0x40;
    x = mBg[i].x >> 12;
    y = mBg[i].y >> 12;
    if (y <= 0) {
        y = 0;
        mBg[i].y = 0;
        mBg[i].vy = 0;
        mBg[i].state = 2;
    }
    SetBg2Offset(x, y);
}

void dScMgPachinko_c::Bg_StateWaiting(int idx) {
    int x, y;

    if (mPhase == 2)
        return;
    if (mBg[idx].timer != 0) {
        mBg[idx].timer--;
        return;
    }
    gMainScreenLayers |= DISPLAY_LAYER_BG2;
    mBg[idx].x = 0x100000;
    mBg[idx].y = 0x40000;
    mBg[idx].vx = -0x1000;
    mBg[idx].vy = -0x1000;
    x = mBg[idx].x >> 12;
    y = mBg[idx].y >> 12;
    mBg[idx].state = 1;
    G2_SetBG2Offset(x, y);
    Deco_ShowAll();
}

/* Dispatches through sPachinkoBgStateTable (0x02142604). */
void dScMgPachinko_c::Bg_Update() {
    if (mBg[0].active) {
        (this->*sPachinkoBgStateTable[mBg[0].state])(0);
    }
    Deco_UpdateAll();
}

void dScMgPachinko_c::Bg_Start() {
    mBg[0].active = 1;
    mBg[0].x = 0x100000;
    mBg[0].y = 0x40000;
    mBg[0].vx = 0;
    mBg[0].vy = 0;
    mBg[0].state = 0;
    mBg[0].timer = 0;
    G2_SetBG2Offset(mBg[0].x >> 12, mBg[0].y >> 12);
}

void dScMgPachinko_c::Bg_Stop() {
    gMainScreenLayers &= ~DISPLAY_LAYER_BG2;
    mBg[0].active = 0;
}

void dScMgPachinko_c::Target_DrawAll() {
    int i;
    for (i = 0; i < 4; i++) {
        if (mTarget[i].visible != 0) {
            Mg_RenderSpriteBoth(sPachinkoTargetSprites[mTarget[i].sprite], mTarget[i].x >> 0xc,
                                mTarget[i].y >> 0xc, -1, 1);
        }
    }
}

void dScMgPachinko_c::Target_ShowAll() {
    int i;
    for (i = 0; i < 4; i++) {
        mTarget[i].active = 1;
        mTarget[i].visible = 1;
        mTarget[i].x = sPachinkoTargetX[i] << 12;
        mTarget[i].y = 0xa0000;
        mTarget[i].sprite = 0;
    }
}

void dScMgPachinko_c::Target_HideAll() {
    int i;
    for (i = 0; i < 4; i++) {
        mTarget[i].active = 0;
        mTarget[i].visible = 0;
    }
}

void dScMgPachinko_c::Flyer_Draw() {
    if (mFlyer[0].visible == 0)
        return;
    int x = mFlyer[0].x;
    int y = mFlyer[0].y;
    Mg_RenderSpriteBoth(sPachinkoFlyerSprites[mFlyer[0].facing], x >> 0xc, y >> 0xc, -1, -1);
}

void dScMgPachinko_c::Flyer_CheckHits(int idx) {
    int i;
    int j;
    int dx;
    int dy;
    u8 state;

    if (mFlyer[idx].state == 0)
        return;

    for (i = 0; i < SHOT_NUM; i++) {
        if (mShot[i].active == 0)
            continue;
        if (mShot[i].state < 2)
            continue;
        dx = (mFlyer[idx].x - mShot[i].x) >> 12;
        dy = (mFlyer[idx].y - mShot[i].y) >> 12;
        if (cstd::sqrt(dx * dx + dy * dy) > 0x18)
            continue;

        mHitPause = 0x20;
        mShot[i].active = 0;
        mShot[i].visible = 0;
        Fx_Spawn(mFlyer[idx].x, mFlyer[idx].y, 2, 0, 0);
        for (j = 0; j < BALL_NUM; j++) {
            if (mBall[j].active == 0)
                continue;
            state = mBall[j].state;
            if (state == 0)
                continue;
            if (state < 5) {
                mBall[j].state = 6;
                mBall[j].timer = 16;
            }
        }
        mFlyer[idx].visible = 0;
        mFlyer[idx].active = 0;
        mFlyerOut = 0;
        Sound::PlayBank2_2D(0x18a);
        return;
    }
}

void dScMgPachinko_c::Flyer_StateLeave(int i) {
    mFlyer[i].sound =
        func_02012468(mFlyer[i].sound, 2, 0x189, 4, 0, 0, func_020126e8(mFlyer[i].x), 0);
    mFlyer[i].x += mFlyer[i].vx;
    if ((mFlyer[i].x >> 12) >= 0x110 || (mFlyer[i].x >> 12) <= -0x10) {
        mFlyer[i].active = 0;
        mFlyer[i].visible = 0;
        mFlyerOut = 0;
    }
}

void dScMgPachinko_c::Flyer_StatePause(int i) {
    if (mFlyer[i].delay != 0) {
        mFlyer[i].delay--;
        if ((s16)mFlyer[i].delay < 0)
            mFlyer[i].delay = 0;
        return;
    }
    mFlyer[i].state = 2;
    mFlyer[i].passes--;
}

void dScMgPachinko_c::Flyer_StateCross(int i) {
    int x;
    u8 flag;
    mFlyer[i].sound =
        func_02012468(mFlyer[i].sound, 2, 0x189, 4, 0, 0, func_020126e8(mFlyer[i].x), 0);
    mFlyer[i].x += mFlyer[i].vx;
    flag = mFlyer[i].facing;
    x = mFlyer[i].x >> 12;
    if (flag != 0) {
        if (x >= 0xc0)
            mFlyer[i].vx -= 0x80;
        else if (mFlyer[i].vx <= 0x3000)
            mFlyer[i].vx += 0x200;
        if (x >= 0xf0) {
            if (mFlyer[i].passes == 0) {
                mFlyer[i].state = 4;
                return;
            }
            mFlyer[i].x = 0xf0000;
            mFlyer[i].vx = 0;
            mFlyer[i].facing ^= 1;
            mFlyer[i].delay = PACHINKO_RAND(8) * 2 + 16;
            mFlyer[i].state = 3;
            return;
        }
    } else {
        if (x <= 0x40)
            mFlyer[i].vx += 0x80;
        else if (mFlyer[i].vx >= -0x3000)
            mFlyer[i].vx -= 0x200;
        if (x <= 0x10) {
            if (mFlyer[i].passes == 0) {
                mFlyer[i].state = 4;
                return;
            }
            mFlyer[i].x = 0x10000;
            mFlyer[i].vx = 0;
            mFlyer[i].facing ^= 1;
            mFlyer[i].delay = PACHINKO_RAND(8) * 2 + 16;
            mFlyer[i].state = 3;
            return;
        }
    }
}

/* Moves flyer i down: y += vy. While y is still below -0xc0 it slows
   (vy -= 0x60); once it reaches -0xc0 it snaps to -0xc0000 and stops.
   Then hands on to Flyer_StateCross. */
void dScMgPachinko_c::Flyer_StateDescend(int i) {
    mFlyer[i].y += mFlyer[i].vy;
    if (mFlyer[i].y >> 12 >= -0xc0) {
        mFlyer[i].y = -0xc0000;
        mFlyer[i].vy = 0;
    } else {
        mFlyer[i].vy -= 0x60;
    }
    Flyer_StateCross(i);
}

void dScMgPachinko_c::Flyer_StateWaiting(int idx) {
    unsigned int side;
    if (mFlyer[idx].delay != 0) {
        mFlyer[idx].delay--;
        if ((s16)mFlyer[idx].delay < 0)
            mFlyer[idx].delay = 0;
        return;
    }
    Sound::PlayBank2_2D(0x188);
    mFlyer[idx].state = 1;
    side = PACHINKO_RAND(2);
    mFlyer[idx].facing = side;
    if (side != 0) {
        mFlyer[idx].visible = 1;
        mFlyer[idx].x = -0x10000;
        mFlyer[idx].vx = 0x400;
    } else {
        mFlyer[idx].visible = 1;
        mFlyer[idx].x = 0x110000;
        mFlyer[idx].vx = -0x400;
    }
    mFlyer[idx].y = -0xf8000;
    mFlyer[idx].passes = PACHINKO_RAND(3) + 2;
    mFlyer[idx].vy = 0x2000;
}

/* Dispatches through sPachinkoFlyerStateTable (0x0214266c). */
void dScMgPachinko_c::Flyer_Update() {
    if (mFlyer[0].active == 0)
        return;
    (this->*sPachinkoFlyerStateTable[mFlyer[0].state])(0);
    Flyer_CheckHits(0);
}

void dScMgPachinko_c::Target_Choose() {
    int targets;
    int i;
    if (mFlyerOut != 0) {
        return;
    }
    mFlyer[0].active = 1;
    mFlyer[0].state = 0;
    mFlyer[0].sound = 0;
    mFlyer[0].delay = (PACHINKO_RAND(32) << 3) + 512;
    targets = 0;
    for (i = 0; i < 4; i++) {
        if (mTarget[i].active != 0) {
            targets++;
        }
    }

    if (targets == 1) {
        mFlyer[0].delay = (PACHINKO_RAND(32) << 2) + 512;
    }
    mFlyerOut++;
}

void dScMgPachinko_c::Fx_DrawAll() {
    int i;
    for (i = 0; i < FX_NUM; i++) {
        if (mFx[i].visible) {
            int type = mFx[i].kind;
            int x = mFx[i].x >> 12;
            int y = mFx[i].y >> 12;
            int idx = mFx[i].frame;
            if (type != 2) {
                Mg_RenderSpriteBoth(sPachinkoFxSpritesA[idx], x, y, -1, -1);
            } else {
                Mg_RenderSpriteBoth(sPachinkoFxSpritesB[idx], x, y, -1, -1);
            }
        }
    }
}

void dScMgPachinko_c::Fx_UpdateAll() {
    int i;
    int lastFrame;
    u8 target;

    for (i = 0; i < FX_NUM; i++) {
        if (mFx[i].active == 0)
            continue;
        mFx[i].timer++;
        if (mFx[i].timer < 6)
            continue;
        mFx[i].timer = 0;
        mFx[i].frame++;
        lastFrame = 3;
        if (mFx[i].kind == 2)
            lastFrame = 5;
        target = mFx[i].target;
        if (target != 0 && lastFrame - 2 == mFx[i].frame) {
            mTarget[target - 1].active = 0;
            mTarget[target - 1].sprite = 1;
        }
        if (mFx[i].frame >= lastFrame) {
            mFx[i].visible = 0;
            mFx[i].active = 0;
            if (mFx[i].points != 0)
                Popup_SpawnScore(i, mFx[i].points);
        }
    }
}

void dScMgPachinko_c::Fx_Spawn(int x, int y, int kind, int points, int target) {
    int i;
    for (i = 0; i < FX_NUM; i++) {
        if (mFx[i].active == 0) {
            mFx[i].x = x;
            mFx[i].y = y;
            mFx[i].active = 1;
            mFx[i].visible = 1;
            mFx[i].timer = 0;
            mFx[i].frame = 0;
            mFx[i].kind = kind;
            mFx[i].points = points;
            mFx[i].target = target;
            return;
        }
    }
}

void dScMgPachinko_c::CheckTargetsLeft() {
    volatile unsigned short zero;
    int count = 0;
    int i;
    for (i = 0; i < 4; i++) {
        if (mTarget[i].active != 0) {
            count++;
            break;
        }
    }
    if (count != 0)
        return;
    mPhase = 2;
    mEndTimer = 64;
    {
        unsigned chars = (unsigned)G2S_GetBG2CharPtr();
        zero = 0;
        MI_CpuFill16((void *)chars, zero, 0x6000);
    }
    mUnused5c30 = 0;
    BobOmb_ClearAll();
    Pipe_SetAll(1);
}

/* Does not read `this`. */
void dScMgPachinko_c::DrawScore() {
    Mg_DrawTopRightCounter(Mg_GetSubmittedScore(), 6);
}

/* Draws the high score: the stored best comes back from Mg_GetTopRecord
   as a full word and goes straight to the HUD's number drawer. Does not
   read `this`. */
void dScMgPachinko_c::DrawTopRecord() {
    Mg_DrawTopLeftCounter(Mg_GetTopRecord());
}

void dScMgPachinko_c::Popup_DrawAll() {
    int i;
    for (i = 0; i < POPUP_NUM; i++) {
        if (mPopup[i].timer != 0)
            Mg_DrawBigNumber(mPopup[i].x >> 12, mPopup[i].y >> 12, mPopup[i].points, -1, -1, 0, 0);
    }
}

void dScMgPachinko_c::Popup_UpdateAll() {
    int i;
    for (i = 0; i < POPUP_NUM; i++) {
        if (mPopup[i].timer != 0) {
            mPopup[i].timer--;
            if ((s16)mPopup[i].timer < 0)
                mPopup[i].timer = 0;
        }
    }
}

void dScMgPachinko_c::Popup_SpawnScore(int idx, unsigned short points) {
    int i;
    for (i = 0x1d; i >= 0; i--) {
        if (mPopup[i].timer != 0)
            continue;
        mPopup[i].x = mFx[idx].x;
        mPopup[i].y = mFx[idx].y;
        mPopup[i].timer = 48;
        mPopup[i].points = points;
        Mg_SubmitScore(mPopup[i].points + Mg_GetSubmittedScore());
        if ((unsigned int)Mg_GetSubmittedScore() < 0xbb8) return;
        if (mPromptEnabled != 0)
            mPromptEnabled = 0;
        return;
    }
}

void dScMgPachinko_c::ClearAimLine() {
    volatile unsigned short zero;
    int shotNo = mAimShot;
    int dx, dy;

    if (shotNo == 0) return;

    dx = 0x80 - (mShot[shotNo - 1].x >> 12);
    dy = 0x20 - (mShot[shotNo - 1].y >> 12);

    if (dx < -6) return;
    if (dx > 6) return;
    if (dy < -6) return;
    if (dy > 6) return;
    if (mShot[shotNo - 1].state != 2)
        return;

    mAimShot = 0;
    {
        char *dst = (char *)G2S_GetBG2CharPtr();
        zero = 0;
        MI_CpuFill16(dst, zero, 0x6000);
    }
}

#pragma push
/* Kept (#821 r79): py, line, tileY and lineOfs recomputed in the inner loop, do-while loops and
   a py counter are 10, 10 and 34 words off of 32. */
#pragma opt_loop_invariants off
/* Sets the 2x2 block of pixels centred on (x, y) in the sub BG2 character
   data, 4bpp tiles laid out 32 to a row: y picks the tile row and the
   4-byte line inside the tile, x the tile column and the nibble. It does
   not read `this`.
   Kept, measured (#821, 2026-11-16): without opt_loop_invariants off this
   body is the right 0x80 (j's zero still comes off the stack) but 10 of 32
   words off: py & 7 and py >> 3 swap order and xb, lineOfs and rowTile
   rotate registers. 36 orders of the staged assignments land on the same
   10 words or a word short; dropping x0 (a fresh px), or hoisting rowTile
   and xb out of the inner loop, is 0x7c, and the unstaged one-line index
   is 0x78. dScMgPachinko2_c's twin keeps the same pragma.
   The byte-offset store stays too (#821, re-measured 2026-11-16): the ROM
   adds lineOfs to the tile's address as a register offset. With tile =
   rowTile + (x >> 3), bp[tile * 8 + line] is 0x7c, and (bp + tile * 8)[line],
   a u32 *tile local or bp[tile * 8 + (lineOfs >> 2)] is 0x84. A 32-byte
   tile type (u32 (*)[8], a { u32 line[8]; } struct, a tile row pointer,
   either operand order) is the right 0x80 but 15 of 32 words off: line * 4
   is folded into the tile base and the registers rotate. */
void dScMgPachinko_c::PlotSubBg2Pixels(int x, int y, int colour) {
    int i, j, py, line, tileY, lineOfs, rowTile, xb, x0;
    u32 *bp;
    x0 = x;
    for (i = 0; i < 2; i++)
    {
        py = y - 1 + i;
        line = py & 7;
        tileY = py >> 3;
        lineOfs = line * 4;
        for (j = 0; j < 2; j++)
        {
            rowTile = tileY * 32;
            xb = x0 - 1;
            x = xb + j;
            bp = (u32 *)G2S_GetBG2CharPtr();
            *(u32 *)((char *)(bp + (rowTile + (x >> 3)) * 8) + lineOfs) |= colour << ((x & 7) * 4);
        }
    }
}
#pragma pop

void dScMgPachinko_c::DrawAimLine() {
    int i;
    int idx;
    int tx;
    int ty;
    int cx;
    int cy;
    int dx;
    int adx;
    int dy;
    int ady;
    volatile u16 fill;

    if (mAimShot == 0)
        return;
    idx = mAimShot - 1;
    if (mShot[idx].x != mShot[idx].prevX || mShot[idx].y != mShot[idx].prevY) {
        char *buf = (char *)G2S_GetBG2CharPtr();
        fill = 0;
        MI_CpuFill16(buf, fill, 0x6000);
        for (i = 0; i < 2; i++) {
            if (i == 0) {
                cx = 0x6c;
                tx = mShot[idx].x >> 12;
                cy = 0x22;
                ty = mShot[idx].y >> 12;
                if (ty >= 0x22)
                    ty += 4;
                else
                    ty -= 4;
                tx -= 4;
            } else {
                cx = 0x94;
                tx = mShot[idx].x >> 12;
                cy = 0x22;
                ty = mShot[idx].y >> 12;
                if (ty >= 0x22)
                    ty += 4;
                else
                    ty -= 4;
                tx += 4;
            }
            dx = tx - cx;
            adx = dx;
            if (dx < 0) adx = -dx;
            dy = ty - cy;
            ady = dy;
            if (dy < 0) ady = -dy;
            if (adx >= ady) {
                mLineErr = adx / 2;
                for (;;) {
                    if (dx == 0) {
                        PlotSubBg2Pixels(cx, cy, 2);
                        break;
                    } else if (dx > 0) {
                        cx++;
                        mLineErr += ady;
                        if (mLineErr > adx) {
                            if (dy >= 0) cy++; else cy--;
                            mLineErr -= adx;
                        }
                        PlotSubBg2Pixels(cx, cy, 2);
                        if (cx == tx)
                            break;
                    } else {
                        cx--;
                        mLineErr += ady;
                        if (mLineErr > adx) {
                            if (dy >= 0) cy++; else cy--;
                            mLineErr -= adx;
                        }
                        PlotSubBg2Pixels(cx, cy, 2);
                        if (cx == tx)
                            break;
                    }
                }
            } else {
                mLineErr = ady / 2;
                for (;;) {
                    if (dy == 0) {
                        PlotSubBg2Pixels(cx, cy, 2);
                        break;
                    } else if (dy > 0) {
                        cy++;
                        mLineErr += adx;
                        if (mLineErr > ady) {
                            if (dx >= 0) cx++; else cx--;
                            mLineErr -= ady;
                        }
                        PlotSubBg2Pixels(cx, cy, 2);
                        if (cy == ty)
                            break;
                    } else {
                        cy--;
                        mLineErr += adx;
                        if (mLineErr > ady) {
                            if (dx >= 0) cx++; else cx--;
                            mLineErr -= ady;
                        }
                        PlotSubBg2Pixels(cx, cy, 2);
                        if (cy == ty)
                            break;
                    }
                }
            }
        }
    }
    mShot[idx].prevX = mShot[idx].x;
    mShot[idx].prevY = mShot[idx].y;
}

void dScMgPachinko_c::Pipe_DrawAll() {
    int i;
    for (i = 0; i < 2; i++) {
        if (mPipe[i].visible != 0)
            Mg_RenderSpriteBoth(sPachinkoPipeSprites[mPipe[i].sprite], mPipe[i].x >> 12,
                                mPipe[i].y >> 12, -1, 2);
    }
}

void dScMgPachinko_c::Pipe_SetAll(int phase) {
    int i;
    for (i = 0; i < 2; i++) {
        if (mPipe[i].active) {
            mPipe[i].state = 3;
            mPipe[i].laps = 0;
            mPipe[i].phase = phase;
        }
    }
}

void dScMgPachinko_c::Pipe_StateIdle(int idx) {
    u16 *counter = &mPipe[idx].timer;
    u8 *frame = &mPipe[idx].frame;
    u16 c = *counter;
    *counter = c + 1;
    u8 oldFrame = *frame;
    if (*counter >= sPachinkoPipeIdleTimes[oldFrame]) {
        *counter = 0;
        *frame = *frame + 1;
        if (*frame >= 8) {
            *frame = 0;
            mPipe[idx].laps = mPipe[idx].laps + 1;
        }
        mPipe[idx].sprite = sPachinkoPipeIdleFrames[*frame];
    }
    if (mPipe[idx].phase != 0) {
        mPipe[idx].laps = 0;
        return;
    }
    if (mPipe[idx].laps >= 2) {
        mPipe[idx].state = 0;
        mPipe[idx].laps = 0;
    }
}

void dScMgPachinko_c::Pipe_StateSink(int i) {
    int x;

    if (mPipe[i].phase != 0) {
        mPipe[i].timer++;
        if (mPipe[i].timer < 4)
            return;
        mPipe[i].timer = 0;
        mPipe[i].frame++;
        if (mPipe[i].frame >= 3) {
            mPipe[i].frame = 0;
            mPipe[i].state = 1;
            mPipe[i].phase = 0;
            return;
        }
        mPipe[i].sprite = sPachinkoPipeSinkStartFrames[mPipe[i].frame];
        return;
    }

    mPipe[i].timer++;
    if (mPipe[i].timer >= 4) {
        mPipe[i].timer = 0;
        mPipe[i].frame++;
        if (mPipe[i].frame >= 6)
            mPipe[i].frame = 0;
        mPipe[i].sprite = sPachinkoPipeSinkFrames[mPipe[i].frame];
    }

    mPipe[i].x += mPipe[i].vel;
    x = mPipe[i].x >> 12;
    if (x >= sPachinkoPipeSinkStops[i + 2]) {
        if (mPipe[i].vel >= 0x800)
            mPipe[i].vel -= 0x80;
    } else {
        mPipe[i].vel += 0x80;
    }
    if (x < sPachinkoPipeSinkStops[i])
        return;

    mPipe[i].x = sPachinkoPipeSinkStops[i] << 12;
    mPipe[i].vel = -0x1000;
    mPipe[i].phase++;
    mPipe[i].timer = 0;
    mPipe[i].frame = 0;
    mPipe[i].sprite = sPachinkoPipeSinkStartFrames[0];
}

void dScMgPachinko_c::Pipe_StateRise(int i) {
    int x;

    if (mPipe[i].phase != 0) {
        (mPipe[i].timer)++;
        if (mPipe[i].timer < 4) {
            return;
        }
        mPipe[i].timer = 0;
        (mPipe[i].frame)++;
        if (mPipe[i].frame >= 3) {
            mPipe[i].frame = 0;
            mPipe[i].state = 2;
            mPipe[i].phase = 0;
            return;
        }
        mPipe[i].sprite = sPachinkoPipeRiseStartFrames[mPipe[i].frame];
        return;
    }

    (mPipe[i].timer)++;
    if (mPipe[i].timer >= 4) {
        mPipe[i].timer = 0;
        (mPipe[i].frame)++;
        if (mPipe[i].frame >= 6) {
            mPipe[i].frame = 0;
        }
        mPipe[i].sprite = sPachinkoPipeRiseFrames[mPipe[i].frame];
    }

    mPipe[i].x = mPipe[i].x + mPipe[i].vel;
    x = mPipe[i].x >> 0xc;
    if (x <= sPachinkoPipeRiseStops[i + 2]) {
        if (mPipe[i].vel <= -0x800) {
            mPipe[i].vel = mPipe[i].vel + 0x80;
        }
    } else {
        mPipe[i].vel = mPipe[i].vel - 0x80;
    }

    if (x > sPachinkoPipeRiseStops[i]) {
        return;
    }
    mPipe[i].x = sPachinkoPipeRiseStops[i] << 0xc;
    mPipe[i].vel = 0x1000;
    (mPipe[i].phase)++;
    mPipe[i].timer = 0;
    mPipe[i].frame = 0;
    mPipe[i].sprite = sPachinkoPipeRiseStartFrames[0];
}

/* Rolls a random kind for pipe n from sPachinkoPipeKinds and resets it to
   rise (or, for kind 2, sink). */
void dScMgPachinko_c::Pipe_StatePick(int n) {
    u32 rnd = RandomIntInternal(&data_0209d4b8.value);
    int kind = sPachinkoPipeKinds[(((rnd >> 16) & 0x7fff) * 2) >> 15];
    mPipe[n].state = kind;
    mPipe[n].phase = 0;
    if (mPipe[n].state == 2) {
        mPipe[n].sinking = 1;
        mPipe[n].vel = 0x1000;
    } else {
        mPipe[n].sinking = 0;
        mPipe[n].vel = -0x1000;
    }
    mPipe[n].timer = 0;
    mPipe[n].frame = 0;
    mPipe[n].visible = 1;
}

/* Dispatches through sPachinkoPipeStateTable (0x02142624). */
void dScMgPachinko_c::Pipe_UpdateAll() {
    int i;
    for (i = 0; i < 2; i++) {
        if (mPipe[i].active != 0) {
            (this->*sPachinkoPipeStateTable[mPipe[i].state])(i);
        }
    }
}

void dScMgPachinko_c::Pipe_ResetAll() {
    int i;
    for (i = 0; i < 2; i++) {
        mPipe[i].active = 1;
        mPipe[i].visible = 0;
        mPipe[i].state = 0;
        mPipe[i].phase = 0;
        mPipe[i].sprite = 0;
        mPipe[i].timer = 0;
        mPipe[i].x = data_ov006_0212eb24[i] << 12;
        mPipe[i].y = 0x68000;
        mPipe[i].vel = 0;
        mPipe[i].velY = 0;
        mPipe[i].sinking = 0;
        mPipe[i].laps = 0;
    }
}

#pragma push
/* Kept (#821 r79): FX_Mul's operands swapped, FX_Mul(scale, trig) at the call, a one-expression
   or s64-parameter FX_Mul, trig locals first, the sine product first and scale re-read per call
   are 6 to 44 words off of 60; 6 is the floor (scale lands in sl, not ip). */
#pragma opt_prelinearize off
static inline int FX_Mul(int v1, int v2)
{
    s64 t = (s64)v1 * v2;
    return (int)((t + 0x800) >> 12);
}

/* Draws the 30 balls. A ball with `visible` set is drawn with the sprite
 * `sprite` picks, at its position plus offX/offY, through a 2x2
 * rotate-and-scale matrix: `rotation` is the angle (>> 4 indexes the shared
 * sine/cosine table) and the 20.12 `scale` is the scale. The products go through FX_Mul; spelled out in the body
 * they put the scale in the first smull's Rm instead of the table value.
 * Kept, measured (#821, 2026-11-16): without opt_prelinearize off this local
 * FX_Mul (and the SDK's own fx32 FX_Mul body) is 42 of 60 words off, every
 * callee-saved register in the loop rotated. Through fx.h's FX_MUL macro it is
 * 6 words off: the scale lands in sl instead of ip, so the two smulls take
 * other registers. 36 orders of the scale, sprite and matrix locals, the
 * matrix stores and the x/y reads, swapped FX_MUL operands, a fx32 or long
 * scale and an `idx` local all stay at 6. A ball pointer (local or walked)
 * is 56; a function-scope matrix 42.
 * Re-measured (#821, round 18): FX_MUL without the pragma stays 6 words off
 * with fx64 casts on both operands or on the scale alone, a block-scope loop
 * counter and a u16 rotation local. The sine product first is 18 off, fx16
 * or int sine/cosine locals 42, the scale re-read per product 52. */
void dScMgPachinko_c::Ball_DrawAll() {
    int i;
    for (i = 0; i < BALL_NUM; i++) {
        if (mBall[i].visible != 0) {
            int scale = mBall[i].scale;
            int sprite = mBall[i].sprite;
            Matrix2x2 m;
            int cosv = FX_Mul(FX_CosIdx(mBall[i].rotation >> 4), scale);
            int sinv = FX_Mul(FX_SinIdx(mBall[i].rotation >> 4), scale);
            int x = (mBall[i].x + mBall[i].offX) >> 12;
            int y = (mBall[i].y + mBall[i].offY) >> 12;
            m.m00 = cosv;
            m.m01 = sinv;
            m.m10 = -sinv;
            m.m11 = cosv;
            Mg_RenderSpriteBothPalMtx(sPachinkoBallSprites[sprite], x, y, -1, &m);
        }
    }
}
#pragma pop

void dScMgPachinko_c::Ball_CountNearby(int i) {
    int x, y, cnt;

    if (mBall[i].state == 5)
        return;
    x = mBall[i].x >> 12;
    y = mBall[i].y >> 12;
    cnt = 0;
    if (y >= 0xd0) cnt++;
    if (x >= 0x120 || x <= -0x20) cnt++;
    if (cnt != 0) {
        mBall[i].active = 0;
        mBall[i].visible = 0;
    }
}

void dScMgPachinko_c::Ball_CheckPipes(int idx) {
    int i;
    int dx;
    int dy;

    if (mBall[idx].state == 5)
        return;

    for (i = 0; i < 4; i++) {
        if (mTarget[i].active == 0)
            continue;

        dx = (mTarget[i].x - mBall[idx].x) >> 12;
        dy = (mTarget[i].y - mBall[idx].y) >> 12;
        if (dx < -0x10 || dx > 0x18 || dy < -0x10 || dy > 0x18)
            continue;

        mBall[idx].active = 0;
        mBall[idx].visible = 0;
        Fx_Spawn(mTarget[i].x, mTarget[i].y, 2, 0, i + 1);
        Pipe_SetAll(0);
        func_02012718(0x18c, mBall[idx].x);
        return;
    }
}

#pragma push
/* Kept (#821 r79): the angle read as ball->angle with the trig inline in FX_MUL, and a u16 & to
   the angle slot, are 0x234 and 0x23c against 0x240. */
#pragma opt_common_subs off
/* Re-aims ball `i` at a randomly chosen active target. Bails out if no
 * mTarget slot is active, or if the ball has sunk below y=0. Takes the length
 * of the ball's current velocity vector, scales it to 9/10, picks a random
 * active mTarget, and rewrites the velocity as that speed pointed along
 * atan2 towards the chosen target, then fires a sound whose pan comes from
 * the ball's x.
 *
 * The two velocity-component base offsets must be introduced in the order
 * below: the constant pool emits 0x4668 before 0x466c, and the declaration
 * order is what fixes it.
 * opt_common_subs stays off: typed mBall[i] spellings land at 0x1fc-0x260 of 0x240 with or without it, so the field-base forms remain.
 * Kept, re-measured (#821, 2026-11-16): this body without the pragma is 0x23c;
 * the plain typed body (one sqrt expression, while-loop re-roll, every field
 * as mBall[i].f) is 0x260 without it and 0x230 with it. The ROM reaches each
 * field as its own this + offset base indexed by i * 0x38, the shape common
 * subexpressions off gives. Round 18: a `ball` pointer for every field is
 * 0x204 without the pragma and 0x200 with it; the squared length summed in
 * an s64 local is 0x260 / 0x230, as the one-expression form. */
void dScMgPachinko_c::Ball_AimAtTarget(int i) {
    int idx;
    int n;
    int factor;
    int dist;
    int *pY;
    int *pVx;
    int *pVy;
    char *angBase;
    s16 angle;
    int count = 0, j;
    for (j = 0; j < 4; j++) {
        if (mTarget[j].active != 0) {
            count++;
            break;
        }
    }
    if (!count)
        return;
    n = i * 0x38;
    {
        pY = &mBall[i].y;
        int y = *pY;
        if ((y >> 12) < 0)
            return;
    }
    {
        s32 *velXBase = &mBall[i].velX;
        s32 *velYBase = &mBall[i].velY;
        int a = *velXBase;
        s64 distSq = (s64)a * a;
        int b = *velYBase;
        pVx = velXBase;
        distSq += (s64)b * b;
        pVy = velYBase;
        dist = cstd::sqrt((u64)distSq);
    }
    factor = dist * 9 / 10;
    idx = PACHINKO_RAND(4);
    for (;;) {
        if (mTarget[idx].active != 0)
            break;
        idx = PACHINKO_RAND(4);
    }
    {
        dScMgPachinko_ball *ball = (dScMgPachinko_ball *)((char *)mBall + n);
        s32 *xBase = &ball->x;
        int targetY = mTarget[idx].y;
        int yval = *pY;
        int targetX = mTarget[idx].x;
        int entX = *xBase;
        angBase = (char *)&mBall[0].angle;
        angle = cstd::atan2((targetY - yval) >> 12, (targetX - entX) >> 12);
        *(u16 *)(angBase + n) = angle;
        u16 angU = *(u16 *)(angBase + n);
        {
            fx16 cosv = FX_CosIdx(angU >> 4);
            *pVx = FX_MUL(cosv, factor);
        }
        {
            u16 angU2 = *(u16 *)(angBase + n);
            fx16 sinv = FX_SinIdx(angU2 >> 4);
            *pVy = FX_MUL(sinv, factor);
        }
        int fieldByte = ((dScMgPachinko_ball *)((char *)mBall + n))->level;
        int div40 = (fieldByte * 0x180) / 40;
        int e8ret = func_020126e8(*xBase);
        func_020126ac(0x186, 6, 0, div40 - 0x80, e8ret);
        ((dScMgPachinko_ball *)((char *)mBall + n))->state = 4;
        ((dScMgPachinko_ball *)((char *)mBall + n))->target = (u8)idx;
    }
}
#pragma pop

void dScMgPachinko_c::Ball_CheckFall(int idx) {
    if (mBall[idx].fallPlayed != 0)
        return;
    if ((mBall[idx].y >> 0xc) < -0xf2)
        return;
    mBall[idx].fallPlayed++;
    func_02012718(0x184, mBall[idx].x);
}

void dScMgPachinko_c::Ball_StatePop(int i) {
    if (mBall[i].timer != 0) {
        mBall[i].timer--;
        if (mBall[i].timer != 0)
            return;
        Fx_Spawn(mBall[i].x, mBall[i].y, 2, sPachinkoPopScores[0], 0);
        func_02012718(0x18b, mBall[i].x);
        return;
    }
    mBall[i].active = 0;
    mBall[i].visible = 0;
}

void dScMgPachinko_c::Ball_StateSpinAway(int i) {
    int n = i * 0x38;
    int x;
    int y;
    int f;

    mBall[i].x += mBall[i].velX;
    mBall[i].y += mBall[i].velY;
    mBall[i].rotation += 0x800;
    if (mBall[i].spinRadius <= 0x30000) {
        mBall[i].spinRadius += 0x800;
    }
    {
        fx16 c = FX_CosIdx(mBall[i].rotation >> 4);
        mBall[i].offX = FX_MUL(c, mBall[i].spinRadius);
    }
    {
        fx16 s = FX_SinIdx(mBall[i].rotation >> 4);
        mBall[i].offY = FX_MUL(s, mBall[i].spinRadius);
    }

    x = (mBall[i].x + mBall[i].offX) >> 12;
    y = (mBall[i].y + mBall[i].offY) >> 12;
    mBall[i].sound = Sound_PlayIfNotActive(mBall[i].sound, 2, 0x187, 0);
    f = 0;
    if (x >= 0x130 || x <= -0x30) {
        f++;
    }
    if (y >= 0xf0 || y <= -0x110) {
        f++;
    }
    if (f != 0) {
        mBall[i].active = 0;
        mBall[i].visible = 0;
    }
}

void dScMgPachinko_c::Ball_StateGlide(int idx) {
    u16 target;

    mBall[idx].x += mBall[idx].velX;
    mBall[idx].y += mBall[idx].velY;
    target = mBall[idx].angle - 0x4000;
    if ((s16)mBall[idx].rotation > (s16)target) {
        mBall[idx].rotation -= 0x100;
        if ((s16)mBall[idx].rotation <= (s16)target)
            mBall[idx].rotation = target;
    } else if ((s16)mBall[idx].rotation < (s16)target) {
        mBall[idx].rotation += 0x100;
        if ((s16)mBall[idx].rotation >= (s16)target)
            mBall[idx].rotation = target;
    }
    Ball_CheckHitByBobOmb(idx);
    Ball_CheckPipes(idx);
    Ball_CountNearby(idx);
}

void dScMgPachinko_c::Ball_StateDive(int i) {
    unsigned short t;
    int lim;

    if (mBall[i].timer != 0) {
        (mBall[i].timer)--;
        if (mBall[i].timer == 0) {
            func_02012718(0x185, mBall[i].x);
        }
    }

    mBall[i].x += mBall[i].velX;
    mBall[i].y += mBall[i].velY;

    t = mWaveLevel;
    if (t > 12)
    {
        lim = 0xd80 + ((t - 12) << 7);
    }
    else
    {
        lim = 0x600 + t * 0xa0;
    }

    if (mBall[i].velY <= lim) {
        mBall[i].velY += t * 4 + 8;
    }

    Ball_CheckHitByBobOmb(i);
    Ball_CheckPipes(i);
    Ball_CountNearby(i);

    mBall[i].angle = cstd::atan2(mBall[i].velY, mBall[i].velX);
    mBall[i].rotation = mBall[i].angle - 0x4000;

    Ball_AimAtTarget(i);
}

void dScMgPachinko_c::Ball_StateDrift(int i) {
    Ball_CheckFall(i);
    if (mBall[i].started == 0) {
        mBall[i].started++;
        if (mWaveLevel > 0xc)
            mBall[i].velY = ((PACHINKO_RAND(8)) << 7) + 0xb80 + ((mWaveLevel - 0xc) << 7);
        else
            mBall[i].velY = mWaveLevel * 0xa0 + (((PACHINKO_RAND(8)) << 7) + 0x400);
        if (PACHINKO_RAND(2) != 0) {
            mBall[i].velX = (mWaveLevel << 7) + 0x600;
            mBall[i].driftDir = 0;
        } else {
            mBall[i].velX = -((mWaveLevel << 7) + 0x600);
            mBall[i].driftDir = 0;
        }
        mBall[i].timer = (PACHINKO_RAND(32) << 3) + 32;
    } else {
        int x;
        mBall[i].y += mBall[i].velY;
        mBall[i].x += mBall[i].velX;
        x = mBall[i].x >> 12;
        if (x > 0xf0) {
            mBall[i].velX = -mBall[i].velX;
            if (mBall[i].driftDir != 0) {
                if (mBall[i].driftDir == 1)
                    mBall[i].driftDir = 2;
                else
                    mBall[i].driftDir = 1;
            }
            mBall[i].x = 0xf0000;
        }
        if (x < 0x10) {
            mBall[i].velX = -mBall[i].velX;
            if (mBall[i].driftDir != 0) {
                if (mBall[i].driftDir == 1)
                    mBall[i].driftDir = 2;
                else
                    mBall[i].driftDir = 1;
            }
            mBall[i].x = 0x10000;
        }
        Ball_CheckHitByBobOmb(i);
        Ball_CheckPipes(i);
        Ball_CountNearby(i);
        if (mBall[i].timer != 0) {
            mBall[i].timer--;
            if (mBall[i].velX > 0) {
                mBall[i].rotation -= 0x80;
                if ((s16)mBall[i].rotation <= -0x1800)
                    mBall[i].rotation = -0x1800;
            } else if (mBall[i].velX < 0) {
                mBall[i].rotation += 0x80;
                if ((s16)mBall[i].rotation >= 0x1800)
                    mBall[i].rotation = 0x1800;
            }
            if ((s16)mBall[i].timer < 0)
                mBall[i].timer = 0;
            return;
        }
        if (mBall[i].driftDir == 0) {
            if (mBall[i].velX > 0) {
                mBall[i].velX -= 0x20;
                mBall[i].rotation += 0x80;
                if ((s16)mBall[i].rotation >= 0)
                    mBall[i].rotation = 0;
                if (mBall[i].velX <= 0) {
                    mBall[i].driftDir = PACHINKO_RAND(2) + 1;
                    mBall[i].timer = PACHINKO_RAND(16) << 2;
                    mBall[i].rotation = 0;
                }
            } else if (mBall[i].velX < 0) {
                mBall[i].velX += 0x20;
                mBall[i].rotation -= 0x80;
                if ((s16)mBall[i].rotation < 0)
                    mBall[i].rotation = 0;
                if (mBall[i].velX >= 0) {
                    mBall[i].driftDir = PACHINKO_RAND(2) + 1;
                    mBall[i].timer = PACHINKO_RAND(16) << 2;
                    mBall[i].rotation = 0;
                }
            }
        } else if (mBall[i].driftDir == 1) {
            mBall[i].velX += 0x20;
            mBall[i].rotation -= 0x80;
            if ((s16)mBall[i].rotation <= -0x1800)
                mBall[i].rotation = -0x1800;
            if (mBall[i].velX >= (mWaveLevel << 7) + 0x600) {
                mBall[i].driftDir = 0;
                mBall[i].velX = (mWaveLevel << 7) + 0x600;
                mBall[i].timer = (PACHINKO_RAND(32) << 3) + 16;
            }
        } else {
            mBall[i].velX -= 0x20;
            mBall[i].rotation += 0x80;
            if ((s16)mBall[i].rotation >= 0x1800)
                mBall[i].rotation = 0x1800;
            if (mBall[i].velX <= -((mWaveLevel << 7) + 0x600)) {
                mBall[i].driftDir = 0;
                mBall[i].velX = -((mWaveLevel << 7) + 0x600);
                mBall[i].timer = (PACHINKO_RAND(32) << 3) + 16;
            }
        }
    }
    Ball_AimAtTarget(i);
}

void dScMgPachinko_c::Ball_StateFall(int i) {
    if (mBall[i].started == 0) {
        mBall[i].started++;
        if (mWaveLevel > 0xc) {
            mBall[i].velY = (PACHINKO_RAND(8) << 7) + 0xb80 + ((mWaveLevel - 0xc) << 7);
        } else {
            mBall[i].velY = mWaveLevel * 0xa0 + ((PACHINKO_RAND(8) << 7) + 0x400);
        }
    } else {
        mBall[i].y += mBall[i].velY;
    }
    Ball_CheckFall(i);
    Ball_CheckHitByBobOmb(i);
    Ball_CheckPipes(i);
    Ball_CountNearby(i);
    Ball_AimAtTarget(i);
}

void dScMgPachinko_c::Ball_StateWaiting(int idx) {
    if (mBall[idx].timer != 0) {
        mBall[idx].timer--;
        return;
    }
    mBall[idx].state = PACHINKO_RAND(2) + 1;
    mBall[idx].started = 0;
    mBall[idx].visible = 1;
    mBall[idx].sprite = 0;
    mBall[idx].rotation = 0;
    mBall[idx].spinRadius = 0;
    mBall[idx].offX = 0;
    mBall[idx].offY = 0;
    mBall[idx].scale = 0x1000;
    mBall[idx].fallPlayed = 0;
}

void dScMgPachinko_c::Ball_UpdateAll() {
    int i;
    for (i = 0; i < BALL_NUM; i++) {
        if (mBall[i].active != 0) {
            (this->*sPachinkoBallStateTable[mBall[i].state])(i);
        }
    }
}

/* Ball `i` against every live Bob-omb: the first shot that has left the
 * launcher (state 2 or later) and lies within 0x18 pixels pops the ball. The
 * ball takes the shot's heading as its spin rotation, starts spinning away
 * (state 5) at 0x2000 along it, plays the pop sound and spawns the burst for
 * the shot's combo (capped at 5), and the shot's combo goes up by one.
 *
 * Two spellings are load-bearing, measured 2026-11-13:
 * - dx is taken before dy, and every operand of the sum of squares carries its
 *   own (s64) cast: (s64)dx * dx moves the loop counter and record base into
 *   other registers (16 words), and dy first emits the y field's offset to the
 *   literal pool ahead of x (5 words).
 * - the cosine and sine of the offset pair go through named fx16 locals;
 *   inline, the spin radius and the table read swap registers (16 words).
 */

void dScMgPachinko_c::Ball_CheckHitByBobOmb(int i) {
    int j;

    for (j = 0; j < SHOT_NUM; j++) {
        int dx;
        int dy;
        s64 distsq;

        if (mShot[j].active == 0)
            continue;
        if (mShot[j].state < 2)
            continue;
        dx = (mBall[i].x - mShot[j].x) >> 12;
        dy = (mBall[i].y - mShot[j].y) >> 12;
        distsq = (s64)dx * (s64)dx + (s64)dy * (s64)dy;
        if (cstd::sqrt(distsq) <= 0x18) {
            fx16 cosv;
            fx16 sinv;
            int cc;

            mBall[i].state = 5;
            mBall[i].rotation = mShot[j].angle;
            mBall[i].velX = FX_MUL(FX_CosIdx(mBall[i].rotation >> 4), 0x2000);
            mBall[i].velY = FX_MUL(FX_SinIdx(mBall[i].rotation >> 4), 0x2000);
            mBall[i].spinRadius = 0;
            cosv = FX_CosIdx(mBall[i].rotation >> 4);
            mBall[i].offX = FX_MUL(cosv, mBall[i].spinRadius);
            sinv = FX_SinIdx(mBall[i].rotation >> 4);
            mBall[i].offY = FX_MUL(sinv, mBall[i].spinRadius);
            cc = mShot[j].combo;
            if (cc >= 5)
                cc = 5;
            func_02012718(sPachinkoPopSfx[cc], mBall[i].x);
            Fx_Spawn(mBall[i].x, mBall[i].y, 2, sPachinkoPopScores[cc], 0);
            mShot[j].combo++;
            return;
        }
    }
}

void dScMgPachinko_c::SpawnWave() {
    int i;
    int ones;
    int tens;

    if (mWaveTimer != 0) {
        mWaveTimer--;
        if ((s16)mWaveTimer < 0)
            mWaveTimer = 0;
        return;
    }
    mWaveTimer = 80;
    for (i = 0; i < BALL_NUM; i++) {
        u32 ra;
        u32 rb;
        if (mBall[i].active != 0)
            continue;
        mBall[i].active = 1;
        ra = RandomIntInternal(&data_0209d4b8.value);
        rb = RandomIntInternal(&data_0209d4b8.value);
        mBall[i].x = (sPachinkoWaveColumnX[((rb >> 16) & 0x7fff) * 5 >> 15] +
                      (((ra >> 16) & 0x7fff) * 4 >> 15) * 8)
                     << 12;
        mBall[i].y = -0x100000;
        mBall[i].velX = 0;
        mBall[i].velY = 0;
        mBall[i].state = 0;
        mBall[i].started = 0;
        ra = RandomIntInternal(&data_0209d4b8.value);
        mBall[i].timer = (((ra >> 16) & 0x7fff) * 8 >> 15) << 4;
        mBall[i].rotation = 0;
        mBall[i].sound = 0;
        mBall[i].level = mWaveLevel;
        mWaveSpawns++;
        if (mWaveLevel == 0)
            break;
        {
            int r = PACHINKO_RAND(16);
            int lvl = mWaveLevel >> 1;
            if (lvl >= 4) lvl = 4;
            if (sPachinkoWaveSlots[r + lvl * 4] == 0)
                break;
        }
        if (PACHINKO_RAND(2)) {
            mBall[i].x = 0x100000;
            mBall[i].angle = 0xc000 - ((PACHINKO_RAND(12) + 1) << 9);
        } else {
            mBall[i].x = 0;
            mBall[i].angle = ((PACHINKO_RAND(12) + 1) << 9) + 0xc000;
        }
        mBall[i].spinRadius = 0;
        mBall[i].offX = 0;
        mBall[i].offY = 0;
        mBall[i].rotation = mBall[i].angle - 0x4000;
        mBall[i].y = -0x60000;
        mBall[i].velX = FX_MUL(FX_CosIdx(mBall[i].angle >> 4), 0xe80);
        mBall[i].velY = FX_MUL(FX_SinIdx(mBall[i].angle >> 4), 0xe80);
        mBall[i].state = 3;
        mBall[i].visible = 1;
        mBall[i].sprite = 0;
        mBall[i].scale = 0x1000;
        mBall[i].timer = 16;
        break;
    }
    ones = mWaveSpawns;
    for (tens = 0; ones >= 0xa; tens++) ones -= 0xa;
    if (tens != 0 && ones == 0)
        mWaveLevel++;
    if (mWaveLevel > 0x28)
        mWaveLevel = 0x27;
    mWaveTimer -= mWaveLevel << 2;
    if ((s16)mWaveTimer <= 32)
        mWaveTimer = 32;
}

void dScMgPachinko_c::BobOmb_ClearAll() {
    int i;
    for (i = 0; i < SHOT_NUM; i++) {
        mShot[i].active = 0;
        mShot[i].visible = 0;
    }
}

void dScMgPachinko_c::BobOmb_DrawAll() {
    int i;
    for (i = 0; i < SHOT_NUM; i++) {
        if (mShot[i].visible == 0)
            continue;
        Mg_RenderSpriteBothScaled(sPachinkoBobOmbSprites, mShot[i].x >> 12, mShot[i].y >> 12, -1,
                                  -1, 0x1000, 0);
    }
}

void dScMgPachinko_c::BobOmb_UpdateAll() {
    int i;
    for (i = 0; i < SHOT_NUM; i++) {
        if (mShot[i].active != 0) {
            (this->*sPachinkoBobOmbStateTable[mShot[i].state])(i);
        }
    }
}

void dScMgPachinko_c::CountLaunch() {
    if (mPlayStarted == 0)
        mPlayStarted += 1;
}

void dScMgPachinko_c::BobOmb_StateWaitGrab(int i) {
    unsigned int slot = gActivePlayerSlot;
    int grabbed = 0;
    int dx, dy;

    if (gTouchInfo[slot].held != 0)
        grabbed = gTouchInfo[slot].edge != 0;
    if (grabbed != 0) {
        dx = (mShot[i].x >> 12) - gTouchInfo[slot].x;
        dy = (mShot[i].y >> 12) - gTouchInfo[slot].y;
        mShot[i].state = 1;
        mShot[i].offX = dx << 12;
        mShot[i].offY = dy << 12;
        mShot[i].combo = 0;
    }
    DrawAimLine();
}

#pragma push
#pragma opt_propagation off
/* One Bob-omb's stylus frame (mShot[i]). While the stylus is down the shot
 * follows the touch point through its grab offset, clamped into the 8..0xf8 x
 * 8..0xb8 box, the offset is re-derived, and the drag-speed sound is re-armed
 * at 0x17b or 0x17c depending on whether the distance from the launcher grew
 * by more than ten. On release the launch fires: the pull-back vector becomes
 * the shot's angle and speed (the square root scaled by 1.953, clamped to
 * 0xa000), that speed drives the sine table into velX/velY, and the shot is
 * re-seated at 0x80000, 0x28000 if the pull was too short.
 *
 * Four spellings only move registers, and each was measured:
 * - dy is taken before dx in both distance blocks;
 * - the second sine read goes through a named `const s16 *` (non-const changes
 *   the size; doing the same to the first read is worse), which keeps the two
 *   reads of FX_SinCosTable_ from sharing one table base;
 * - the last y clamp stores through `py`, assigned between the two x clamps;
 * - the first velocity word's table index is a block-scope local, not inline
 *   and not at function scope.
 * `opt_propagation off` was measured against deleting it outright.
 * The field-base form stays (measured 2026-11-13): typed mShot[i] under
 * opt_propagation off recomputes i * 0x38 after each call and branch (0x3e8
 * bytes of 0x3bc); typed without the pragma is the right size but schedules
 * the touch loads, the x/y reloads and the clamps differently (74 words,
 * unmoved by declaration order, idx type, vx/vy order, `py`, inline touch
 * reads, `+=` or else-if clamps).
 * Kept, re-measured (#821, 2026-11-16) in dScMgPachinko2_c::Ball_StateAim's
 * typed shape without the pragma: 0x3bc and 65 of 239 words off, every one in
 * the held branch (touch loads, x/y stores and reloads, clamp addresses); the
 * release branch, FX_CosIdx/FX_SinIdx products included, is exact. 16 held-
 * branch variants (touch locals or inline, int or u32 idx, operand and
 * read order) give 65-71; a shot pointer for the x clamps 62. With the pragma
 * that shape is 0x3e8. Round 18: plain mShot[i] at every use with typed
 * touch reads is 84 off (0x3e8 with the pragma); the twin's flat byte-view
 * touch reads bring it to 35, a launder for a pragma, so not taken.
 * The two velocity reads stay hand-indexed into FX_SinCosTable_: through
 * FX_CosIdx / FX_SinIdx the products take swapped registers (17-22 DIFF in
 * eleven spellings: inline, index local, fx16 local, speed read first).
 */
void dScMgPachinko_c::BobOmb_StateAim(int i) {
    /* Kept (#821 r73): (char *)&mShot[0].f + off is neutral for 11 of the 13
       fields but not x/y (0x3b4 / 0x3c4), and x/y through an inline
       (char *)this with the rest field-based is 0x3ac: the cursor copy pins. */
    char *c = (char *)this;
    s32 cx;
    s32 *py;
    s32 cy;
    u32 idx = gActivePlayerSlot;

    if (gTouchInfo[idx].held != 0) {
        int off = i * 0x38;
        s32 vy, vx;

        cx = gTouchInfo[idx].x;
        cy = gTouchInfo[idx].y;
        s32 grab = *(s32 *)(c + SHOT_OFF(offX) + off);
        dScMgPachinko_shot *shot = (dScMgPachinko_shot *)((char *)mShot + off);
        shot->x = (cx << 12) + grab;
        *(s32 *)(c + SHOT_OFF(y) + off) = (cy << 12) + *(s32 *)(c + SHOT_OFF(offY) + off);

        vy = *(s32 *)(c + SHOT_OFF(y) + off) >> 12;
        vx = *(s32 *)(c + SHOT_OFF(x) + off) >> 12;
        if (vx >= 0xf8)
            shot->x = 0xf8000;
        py = (s32 *)(c + SHOT_OFF(y) + off);
        if (vx <= 8)
            shot->x = 0x8000;
        if (vy >= 0xb8)
            *py = 0xb8000;
        if (vy <= 8)
            *py = 0x8000;

        {
            s32 nx = (*(s32 *)(c + SHOT_OFF(x) + off) >> 12) - gTouchInfo[gActivePlayerSlot].x;
            s32 ny = (*(s32 *)(c + SHOT_OFF(y) + off) >> 12) - gTouchInfo[gActivePlayerSlot].y;

            *(s32 *)(c + SHOT_OFF(offX) + off) = nx << 12;
            *(s32 *)(c + SHOT_OFF(offY) + off) = ny << 12;
        }

        {
            s32 dy = 0x80 - (*(s32 *)(c + SHOT_OFF(x) + off) >> 12);
            s32 dx = 0x20 - (*(s32 *)(c + SHOT_OFF(y) + off) >> 12);
            s32 dist = cstd::sqrt((dy * dy + dx * dx));
            s32 prev = *(s32 *)(c + SHOT_OFF(dist) + off);

            *(s32 *)(c + SHOT_OFF(dist) + off) = dist;
            if (dist > prev) {
                if (dist > prev + 10)
                    *(s32 *)(c + SHOT_OFF(sound) + off) =
                        Sound_PlayIfNotActive(*(s32 *)(c + SHOT_OFF(sound) + off), 2, 0x17b, 0);
                else
                    *(s32 *)(c + SHOT_OFF(sound) + off) =
                        Sound_PlayIfNotActive(*(s32 *)(c + SHOT_OFF(sound) + off), 2, 0x17c, 0);
            }
        }
    } else {
        int off = i * 0x38;
        s32 dy, dx, dist;

        *(u8 *)(c + SHOT_OFF(state) + off) = 2;
        dy = 0x80 - (*(s32 *)(c + SHOT_OFF(x) + off) >> 12);
        dx = 0x20 - (*(s32 *)(c + SHOT_OFF(y) + off) >> 12);
        dist = cstd::sqrt((dy * dy + dx * dx));
        if (dist >= 0x10) {
            {
                s16 ang = cstd::atan2(dx, dy);
                ((dScMgPachinko_shot *)((char *)mShot + off))->angle = ang;
            }
            *(s32 *)(c + SHOT_OFF(speed) + off) = cstd::sqrt((dy * dy + dx * dx)) << 8;
            *(s32 *)(c + SHOT_OFF(speed) + off) += *(s32 *)(c + SHOT_OFF(speed) + off) >> 2;
            *(s32 *)(c + SHOT_OFF(speed) + off) += *(s32 *)(c + SHOT_OFF(speed) + off) >> 2;
            *(s32 *)(c + SHOT_OFF(speed) + off) += *(s32 *)(c + SHOT_OFF(speed) + off) >> 2;
            if (*(s32 *)(c + SHOT_OFF(speed) + off) >= 0xa000)
                *(s32 *)(c + SHOT_OFF(speed) + off) = 0xa000;
            mNextBallDelay = (u16)(*(s32 *)(c + SHOT_OFF(speed) + off) >> 10);
            if (mNextBallDelay == 0)
                mNextBallDelay = 1;
            mUnused5c31 = 0;
            {
                int ai = (*(u16 *)(c + SHOT_OFF(angle) + off) >> 4) * 2 + 1;
                *(s32 *)(c + SHOT_OFF(velX) + off) =
                    FX_MUL(FX_SinCosTable_[ai], *(s32 *)(c + SHOT_OFF(speed) + off));
            }
            {
                const s16 *sp = &FX_SinCosTable_[(*(u16 *)(c + SHOT_OFF(angle) + off) >> 4) * 2];
                *(s32 *)(c + SHOT_OFF(velY) + off) =
                    FX_MUL(*sp, *(s32 *)(c + SHOT_OFF(speed) + off));
            }
            *(s16 *)(c + SHOT_OFF(timer) + off) = 0;
            if (dist >= 0x40)
                Sound::PlayBank2_2D(0x17e);
            else
                Sound::PlayBank2_2D(0x17d);
        } else {
            *(s32 *)(c + SHOT_OFF(x) + off) = 0x80000;
            *(s32 *)(c + SHOT_OFF(y) + off) = 0x28000;
            *(u8 *)(c + SHOT_OFF(state) + off) = 0;
        }
    }
    DrawAimLine();
}
#pragma pop

void dScMgPachinko_c::BobOmb_StateFlying(int idx) {
    int old;
    int x, y;

    mShot[idx].x += mShot[idx].velX;
    mShot[idx].y += mShot[idx].velY;
    mShot[idx].gravity += 0x10;
    old = mShot[idx].velY;
    mShot[idx].velY = old + mShot[idx].gravity;
    if (mShot[idx].velY >= 0x8000)
        mShot[idx].velY = 0x8000;

    mShot[idx].angle = cstd::atan2(mShot[idx].velY >> 12, mShot[idx].velX >> 12);

    if (old < 0 && mShot[idx].velY >= 0)
        mShot[idx].timer = 64;

    if (mShot[idx].timer != 0) {
        mShot[idx].timer--;
        if ((s16)mShot[idx].timer <= 0)
            mShot[idx].state = 4;
    }

    x = mShot[idx].x >> 12;
    y = mShot[idx].y >> 12;
    if (y <= -0x120)
        mShot[idx].state = 4;
    if (y >= 0xd0)
        mShot[idx].state = 4;
    if (x >= 0x140 || x <= -0x40)
        mShot[idx].state = 4;

    ClearAimLine();
    if (mAimShot != 0)
        DrawAimLine();
}

void dScMgPachinko_c::BobOmb_StateFallAway(int i) {
    int n = i * 0x38;
    u16 v;
    mShot[i].speed = mShot[i].speed + mShot[i].gravity;
    mShot[i].gravity = mShot[i].gravity + 0x10;
    mShot[i].x += FX_MUL(FX_CosIdx(mShot[i].angle >> 4), 0x800);
    {
        fx16 s = FX_SinIdx(mShot[i].angle >> 4);
        mShot[i].y += FX_MUL(s, mShot[i].speed);
    }
    v = mShot[i].timer;
    if (v != 0) {
        mShot[i].timer = v - 1;
        if ((s16)mShot[i].timer < 0)
            mShot[i].timer = 0;
    } else {
        mShot[i].state = 4;
    }
}

void dScMgPachinko_c::BobOmb_StateRemove(int idx) {
    mShot[idx].active = 0;
    mShot[idx].visible = 0;
}

void dScMgPachinko_c::UpdateNextBall() {
    int i;

    if (mNextBallDelay == 0)
        return;
    mNextBallDelay--;
    if ((s16)mNextBallDelay > 0)
        return;
    mNextBallDelay = 0;

    for (i = 0; i < SHOT_NUM; i++) {
        if (mShot[i].active == 0) {
            mShot[i].active = 1;
            mShot[i].visible = 1;
            mShot[i].state = 0;
            mShot[i].gravity = 0;
            mShot[i].x = 0x80000;
            mShot[i].y = 0x28000;
            mShot[i].offX = 0;
            mShot[i].offY = 0;
            mShot[i].combo = 0;
            mShot[i].velX = 0;
            mShot[i].velY = 0;
            mShot[i].timer = 0;
            mShot[i].sound = 0;
            mShot[i].dist = 4;
            mAimShot = i + 1;
            if (mBallsServed != 0) {
                Sound::PlayBank2_2D(0x18d);
                return;
            }
            mBallsServed++;
            return;
        }
    }
}

void dScMgPachinko_c::ResetRound() {
    int i, j, k, l, m, n;

    mPhase = 0;

    for (i = 0; i < POPUP_NUM; i++) {
        mPopup[i].x = 0;
        mPopup[i].y = 0;
        mPopup[i].points = 0;
        mPopup[i].timer = 0;
    }

    for (j = 0; j < 3; j++) {
        mRow[j].active = 0;
        mRow[j].visible = 0;
    }

    for (k = 0; k < 2; k++) {
        mPipe[k].x = 0;
        mPipe[k].y = 0;
        mPipe[k].vel = 0;
        mPipe[k].velY = 0;
        mPipe[k].timer = 0;
        mPipe[k].sprite = 0;
        mPipe[k].state = 0;
        mPipe[k].pad12 = 0; /* a byte nothing else touches */
        mPipe[k].active = 0;
        mPipe[k].visible = 0;
    }

    for (l = 0; l < SHOT_NUM; l++) {
        mShot[l].x = 0;
        mShot[l].y = 0;
        mShot[l].prevX = 0;
        mShot[l].prevY = 0;
        mShot[l].speed = 0;
        mShot[l].gravity = 0;
        mShot[l].angle = 0;
        mShot[l].timer = 0;
        mShot[l].active = 0;
        mShot[l].state = 0;
        mShot[l].visible = 0;
    }

    for (m = 0; m < BALL_NUM; m++) {
        mBall[m].active = 0;
        mBall[m].visible = 0;
        mBall[m].state = 0;
    }

    for (n = 0; n < FX_NUM; n++) {
        mFx[n].active = 0;
        mFx[n].visible = 0;
    }

    mFlyer[0].active = 0;
    mFlyer[0].state = 0;
    mFlyer[0].visible = 0;
    mEndTimer = 0;
    mUnused5c22 = 0;
    mUnused5c1e = 0;
    mUnused5c30 = 0;
    mUnused5c31 = 0;
    mPlayStarted = 0;
    mWaveTimer = 0;
    mFlyerOut = 0;
    mWaveSpawns = 0;
    mWaveLevel = 0;
    mHitPause = 0;
    mBallsServed = 0;

    Mg_SubmitScore(0);
    Target_HideAll();
    Bg_Stop();
    Bg_Start();
}

/* Vtable slot 18, an override of
   dScMgBase_c::StartRound(int). The signature must repeat the base
   declaration exactly, or mwcc appends a slot instead of overriding. */
void dScMgPachinko_c::StartRound(int n)
{
    /* The score increment reads mLevel through a const view of `this`.
       Without it mwcc CSEs the +0xbc field address into its own register
       (add r2,r4,#0xbc / ldr [r2] / str [r2]) and the function grows a
       word; the cartridge re-issues ldr r1,[r4,#0xbc] / str r1,[r4,#0xbc].
       Same lever as dScMgPachinko2_c::StartRound. */
    const dScMgPachinko_c *ro = this;

    mPhase = 0;
    if (n == 9) {
        mLevel = ro->mLevel + 1;
        if (mLevel > 0x270e) mLevel = 0x270e;
    } else {
        mLevel = 0;
        if (mLevel > 0x270e) mLevel = 0x270e;
    }
    Bg_Stop();
    Bg_Start();
}

/* Vtable slot 9. */
s32 dScMgPachinko_c::Render()
{
    DrawTopRecord();
    DrawScore();
    Fx_DrawAll();
    Popup_DrawAll();
    BobOmb_DrawAll();
    Flyer_Draw();
    Ball_DrawAll();
    Target_DrawAll();
    Pipe_DrawAll();
    Deco_DrawAll();
    return 1;
}

/* Vtable slot 6. */
s32 dScMgPachinko_c::Behavior()
{
    switch (mPhase) {
    case 0:
        FreeGfxSlotsById(0x1d);
        ResetRound();
        Pipe_ResetAll();
        Target_ShowAll();
        mPhase = 1;
        mNextBallDelay = 16;
        mWaveTimer = 96;
        break;
    case 1:
        if (mPromptBlinkCount == 0) {
            mPromptEnabled = 1;
            mPromptBlinkCount = 1;
            mPromptBlinkTimer = 0;
        }
        if (mHitPause != 0) {
            Fx_UpdateAll();
            mHitPause--;
        } else {
            SpawnWave();
            CountLaunch();
            UpdateNextBall();
            BobOmb_UpdateAll();
            Ball_UpdateAll();
            Target_Choose();
            Flyer_Update();
            Pipe_UpdateAll();
            Popup_UpdateAll();
            CheckTargetsLeft();
            Fx_UpdateAll();
        }
        break;
    case 2:
        if (mEndTimer != 0) {
            mEndTimer--;
            if ((s16)mEndTimer <= 0) {
                Mg_SetSharedState(MG_STATE_RESULTS);
                mPromptEnabled = 0;
            }
        }
        Fx_UpdateAll();
        Ball_UpdateAll();
        Flyer_Update();
        Pipe_UpdateAll();
        Popup_UpdateAll();
        break;
    }
    Bg_Update();
    return 1;
}

/* Vtable slot 0. */
s32 dScMgPachinko_c::InitResources()
{
    char *b;
    char *dst;
    volatile u16 fillScr;
    volatile u16 fillZero;
    volatile u16 fillIdx;
    void *objChar;
    void *objPltt;
    void *f;
    int n;
    int y;
    int x;

    gMainScreenLayers |= DISPLAY_LAYER_BG3;
    G2_SetBG3Priority(1);
    G2_BG3Mosaic(false);
    G2_SetBG3Offset(0, 0);
    G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x9000,
                         GX_BG_CHARBASE_0x10000);

    f = LoadFile(0x5f);
    DecompressLZ16(f, (void *)G2_GetBG3CharPtr());
    Deallocate(f);

    f = LoadFile(0x60);
    GX_LoadBGPltt(f, 0x60, 0x1a0);
    Deallocate(f);

    f = LoadFile(0x61);
    GX_LoadBG3Scr(f, 0, 0x800);
    Deallocate(f);

    G2_SetBG2Priority(1);
    G2_BG2Mosaic(false);
    G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_512x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0xa000,
                         GX_BG_CHARBASE_0x18000);

    f = LoadFile(0x46);
    DecompressLZ16(f, G2_GetBG2CharPtr());
    Deallocate(f);

    b = (char *)G2_GetBG2ScrPtr();
    fillScr = 0x3073;
    MI_CpuFill16(b, fillScr, 0x1000);

    f = LoadFile(6);
    GX_LoadBG2Scr(f, 0, 0x800);
    Deallocate(f);

    objChar = LoadFile(0xe0);
    objPltt = LoadFile(0xe1);
    DecompressLZ16(objChar, G2_GetOBJCharPtr());
    GX_LoadOBJPltt(objPltt, 0, 0x100);

    gSubScreenLayers |= 0xd;
    G2S_SetBG2Priority(0);
    G2S_BG2Mosaic(false);
    G2S_SetBG2Offset(0, 0);
    G2S_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x2000,
                          GX_BG_CHARBASE_0x18000);

    InitBrush(0, 2, 0);

    b = (char *)G2S_GetBG2CharPtr();
    fillZero = 0;
    MI_CpuFill16(b, fillZero, 0x6000);

    n = 0;
    for (y = 0; y < 24; y++) {
        for (x = 0; x < 32; x++) {
            dst = (char *)((u16 *)G2S_GetBG2ScrPtr() + x + y * 0x20);
            fillIdx = n;
            MI_CpuFill16(dst, fillIdx, 2);
            n++;
        }
    }

    G2S_SetBG3Priority(2);
    G2S_BG3Mosaic(false);
    G2S_SetBG3Offset(0, 0);
    G2S_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000,
                          GX_BG_CHARBASE_0x08000);

    f = LoadFile(0x5c);
    DecompressLZ16(f, (void *)G2S_GetBG3CharPtr());
    Deallocate(f);

    f = LoadFile(0x5d);
    GXS_LoadBGPltt(f, 0x60, 0x1a0);
    Deallocate(f);

    f = LoadFile(0x5e);
    GXS_LoadBG3Scr(f, 0, 0x800);
    Deallocate(f);

    G2S_SetBG0Priority(1);
    G2S_BG0Mosaic(false);
    G2S_SetBG0Offset(0, 0);
    G2S_SetBG0Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x3000,
                      GX_BG_CHARBASE_0x08000, GX_BG_EXTPLTT_01);

    f = LoadFile(5);
    GXS_LoadBG0Scr(f, 0, 0x800);
    Deallocate(f);

    DecompressLZ16(objChar, G2S_GetOBJCharPtr());
    GXS_LoadOBJPltt(objPltt, 0, 0x100);
    Deallocate(objChar);
    Deallocate(objPltt);

    ResetRound();
    Pipe_ResetAll();
    Target_ShowAll();
    Mg_SetTopScreenYOffset(0x20);

    mRunDuringFade = 1;
    mNextBallDelay = 16;
    mWaveTimer = 96;
    mPhase = 1;
    mRunDuringFade = 1;
    return 1;
}

/* Reconstructed source-style name: SM64DS proves dScMgPachinko_c through RTTI,
 * allocation size, vtable identity, and the MG_PACHINKO registry profile;
 * later EAD lineage supplies classInit. Exact original spelling is not
 * preserved. Historical alias: MgBobOmbSquad_Spawn. */
void *dScMgPachinko_c_classInit() {
    return new dScMgPachinko_c;
}

BaseSpawnInfo<void> g_profile_MG_PACHINKO = {dScMgPachinko_c_classInit, 368, 368};

/* The five state tables, defined in retail copy order: Bob-ombs, balls,
   pipes, the flyer, then the background. Each &dScMgPachinko_c::X is its
   own {function, adjustment} constant in .data, which
   __sinit_d_s_mg_pachinko.cpp copies in. */
PMF sPachinkoBobOmbStateTable[5] = {
    &dScMgPachinko_c::BobOmb_StateWaitGrab, &dScMgPachinko_c::BobOmb_StateAim,
    &dScMgPachinko_c::BobOmb_StateFlying,   &dScMgPachinko_c::BobOmb_StateFallAway,
    &dScMgPachinko_c::BobOmb_StateRemove,
};
PMF sPachinkoBallStateTable[7] = {
    &dScMgPachinko_c::Ball_StateWaiting, &dScMgPachinko_c::Ball_StateFall,
    &dScMgPachinko_c::Ball_StateDrift,   &dScMgPachinko_c::Ball_StateDive,
    &dScMgPachinko_c::Ball_StateGlide,   &dScMgPachinko_c::Ball_StateSpinAway,
    &dScMgPachinko_c::Ball_StatePop,
};
PMF sPachinkoPipeStateTable[4] = {
    &dScMgPachinko_c::Pipe_StatePick,
    &dScMgPachinko_c::Pipe_StateRise,
    &dScMgPachinko_c::Pipe_StateSink,
    &dScMgPachinko_c::Pipe_StateIdle,
};
PMF sPachinkoFlyerStateTable[5] = {
    &dScMgPachinko_c::Flyer_StateWaiting, &dScMgPachinko_c::Flyer_StateDescend,
    &dScMgPachinko_c::Flyer_StateCross,   &dScMgPachinko_c::Flyer_StatePause,
    &dScMgPachinko_c::Flyer_StateLeave,
};
PMF sPachinkoBgStateTable[4] = {
    &dScMgPachinko_c::Bg_StateWaiting,
    &dScMgPachinko_c::Bg_StateRiseIn,
    &dScMgPachinko_c::Bg_StateScroll,
    &dScMgPachinko_c::Bg_StateSinkOut,
};
