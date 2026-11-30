//cpp
#include "dFdBrightness_c.h"
#include "nitro/hw/registers.h"
#include "math/Approach.h"
#include "math/CalcLib.h"
#include "nitro/gx/g3x.h"
#include "nitro/fx/fx_cp.h"
/* dScMgTrampoline_c -- Trampoline Time. Draw a line on the touch screen
 * (up to three at once) and bounce Mario to the lit door. Three misses
 * end the round.
 *
 * Functions are written in reverse of ROM order; do not reorder.
 * `opt_loop_invariants off` above PaintSquare has no matching `on`, so it
 * applies to the whole file. Measured 2026-11-06: PaintSquare is the only
 * function in the TU whose bytes move when invariants are hoisted, and the
 * setting still cannot be narrowed to it -- this TU leaves codegen deferred,
 * so mwccarm reads the state at the end of the file and an `on` placed after
 * PaintSquare (or after the function following it) puts hoisting back for
 * PaintSquare as well.
 *
 * leftovers:
 * - TrmpFx_Spawn, ClearAll, UpdateAll and DrawAll stay free: no object
 *   receiver. InitPool, Link and Unlink are TrmpScorePopup methods.
 *   TrmpFx_Spawn is the entry dMgTrmpln2Mario_c calls.
 * - ov004 helpers and most data symbols are unnamed.
 */

/* Runtime asset handles resolved through the overlay 0 file table. */
enum d_s_mg_trampoline_AssetId {
    ASSET_D_2D_MG_BG_TRAMPOLINE_NCG_BIN = 0x00a5,
    ASSET_D_2D_MG_BG_TRAMPOLINE_NCL_BIN = 0x00a6,
    ASSET_D_2D_MG_BG_TRAMPOLINE_NSC_BIN = 0x00a7,
    ASSET_D_2D_MG_TRAMPOLINE_NCL_BIN = 0x0108
};

#include "dScMgTrampoline_c.h"
#include "TrmpScorePopup.h"
#include "TrmpLine.h"
#include "SpawnInfo.h"
#include "types.h"
#include "OamAttr.h"
#include "nitro/gx/g2.h"
#include "Sound.h"
#include "PlayerInput.h"
#include "nitro/fx/fx.h"
#include "LevelRng.h"
#include "decl_common.h"
#include "Vector2Math.h"
#include "dMgTrmplnShared.h"
#include "nitro/gx/gx_bgcnt.h"
#include "nitro/gx/gx_load.h"
#include "nitro/mi/memory.h"
extern "C" void Mg_RenderSpriteBoth(OamAttr *a0, int, int, int, int);
extern "C" void DrawOamSprite(OamAttr *attr, int, int, Matrix2x2 *mtx);
extern "C" void RenderOamMainScreen(OamAttr *oam, int, int, int, int);
extern "C" void Mg_CommitRecords(void);
extern "C" s32 GetGameLanguage(void);

/* Screen Y of the two trampoline rows. Read-only, so this is rodata. */
extern const int sTrmpRowScreenY[2] = {-48, 120};

OamAttr data_ov006_02134f28[1] = {{0x00f0, 0x81f0, 0x101c, 0xffff}};
OamAttr *sTrmpRowMarkerSprite = data_ov006_02134f28;
/* Named parameters keep the PMF @NNN literals stable once these are methods. */
void TrmpFx_Link(TrmpScorePopup *entry);

extern TrmpScorePopup *sTrmpFxList;

extern int sTrmpFxCount;

extern TrmpScorePopup *sTrmpFxPool;

extern int sTrmpBrushWord[];

/* 32-byte BG palette loaded at offset 0xe0. Color 2 is 0x7fff. */
extern const unsigned char sTrmpBrushPltt[32] = {
    0x00, 0x00, 0x00, 0x00, 0xff, 0x7f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

extern dFdBrightness_c *gSceneFader;

int sTrmpTouchBlocked = 1;
extern "C" {
void SetBg2Offset(int a, int b);
}

extern unsigned char gMainScreenLayers;
struct OamAttr;

struct Matrix2x2;
extern int func_020126e8(int a);

extern int func_02012468(int a, int b, int c, int d, int e, int f, int g, short h);

extern short sTrmpGoalRow[];

extern int sTrmpComboCount;

extern int sTrmp3DLives;

extern int sTrmpMariosInPlay;

extern int sTrmpAnyOnLedge[];
void TrmpLine_UpdateAll(void);
void TrmpLine_CreateStartLineT1(void);

extern s16 sTrmpIntroFromX;

extern s16 sTrmpStartTouchX;

extern s16 sTrmpStartTouchY;
extern "C" {
extern void *LoadFile(int handle);

extern void DecompressLZ16(void *src, void *dst);
}

extern "C" void Deallocate(void *ptr);

extern int sTrmpNcgByLanguage[];

extern "C" void InitialiseVramGlobals(void);

extern const s16 data_02082414[];
extern "C" int Trmp3DMario_InitPool(unsigned char *a0, int a1);
void TrmpFx_InitPool(TrmpScorePopup *records, int count);
void TrmpLine_LoadTextures(void);
extern "C" void Trmp3DMario_ResetAll(unsigned int n, int spawnHeight);
void TrmpFx_ClearAll(void);


extern "C" void func_02012718(int, int);
void TrmpFx_UpdateAll(void);
void TrmpFx_DrawAll(void);
OamAttr data_ov006_02134ef8[1] = {{0x40fc, 0x01f8, 0x1078, 0xffff}};
OamAttr data_ov006_02134ef0[1] = {{0x40fc, 0x01f8, 0x107a, 0xffff}};
OamAttr *sTrmpDoorSignSprites[] = {data_ov006_02134ef8, data_ov006_02134ef0};

OamAttr data_ov006_02134f0c[3] = {
    {0x00e0, 0x81f0, 0x1014, 0x0000},
    {0x4000, 0x81f0, 0x1018, 0x0000},
    {0x4010, 0x41f0, 0x1058, 0xffff},
};
OamAttr *sTrmpArrowSprite = data_ov006_02134f0c;
extern "C" void Trmp3DMario_DrawAll(void);
void TrmpLine_DrawAll(void);
dScMgTrampoline_c *dScMgTrampoline_c_classInit(void);

OamAttr data_ov006_02134d64[3] = {
    {0x40f8, 0x81d8, 0x0002, 0x0000},
    {0x40f8, 0x81f8, 0x0006, 0x0000},
    {0x00f8, 0x4018, 0x0040, 0xffff},
};
OamAttr data_ov006_02134d7c[3] = {
    {0x40f8, 0x81d8, 0x0002, 0x0000},
    {0x40f8, 0x81f8, 0x0006, 0x0000},
    {0x00f8, 0x4018, 0x0044, 0xffff},
};
OamAttr data_ov006_02134d94[3] = {
    {0x40f8, 0x81d8, 0x0082, 0x0000},
    {0x40f8, 0x81f8, 0x0086, 0x0000},
    {0x00f8, 0x4018, 0x0040, 0xffff},
};
OamAttr data_ov006_02134dac[3] = {
    {0x40f8, 0x81d8, 0x0002, 0x0000},
    {0x40f8, 0x81f8, 0x0006, 0x0000},
    {0x00f8, 0x4018, 0x0040, 0xffff},
};
OamAttr data_ov006_02134dc4[3] = {
    {0x00f8, 0x4018, 0x0000, 0x0000},
    {0x40f8, 0x81d8, 0x0002, 0x0000},
    {0x40f8, 0x81f8, 0x0006, 0xffff},
};
OamAttr data_ov006_02134ddc[3] = {
    {0x40f8, 0x81d8, 0x0002, 0x0000},
    {0x40f8, 0x81f8, 0x0006, 0x0000},
    {0x00f8, 0x4018, 0x0000, 0xffff},
};
OamAttr data_ov006_02134df4[3] = {
    {0x40f8, 0x81d8, 0x0002, 0x0000},
    {0x40f8, 0x81f8, 0x0006, 0x0000},
    {0x00f8, 0x4018, 0x0044, 0xffff},
};
OamAttr data_ov006_02134e0c[3] = {
    {0x40f8, 0x81e8, 0x0082, 0x0000},
    {0x40f8, 0x8008, 0x0086, 0x0000},
    {0x00f8, 0x41d8, 0x0044, 0xffff},
};
OamAttr data_ov006_02134e24[3] = {
    {0x40f8, 0x81e8, 0x0082, 0x0000},
    {0x40f8, 0x8008, 0x0086, 0x0000},
    {0x00f8, 0x41d8, 0x0040, 0xffff},
};
OamAttr data_ov006_02134e3c[3] = {
    {0x00f8, 0x4018, 0x0044, 0x0000},
    {0x40f8, 0x81d8, 0x0002, 0x0000},
    {0x40f8, 0x81f8, 0x0006, 0xffff},
};
OamAttr data_ov006_02134e54[3] = {
    {0x40f8, 0x81e8, 0x0002, 0x0000},
    {0x40f8, 0x8008, 0x0006, 0x0000},
    {0x00f8, 0x41d8, 0x0000, 0xffff},
};
OamAttr data_ov006_02134e6c[3] = {
    {0x40f8, 0x81d8, 0x0002, 0x0000},
    {0x40f8, 0x81f8, 0x0006, 0x0000},
    {0x00f8, 0x4018, 0x0000, 0xffff},
};
OamAttr data_ov006_02134e84[3] = {
    {0x40f8, 0x81d8, 0x0002, 0x0000},
    {0x40f8, 0x81f8, 0x0006, 0x0000},
    {0x00f8, 0x4018, 0x0040, 0xffff},
};
OamAttr data_ov006_02134e9c[3] = {
    {0x40f8, 0x81d8, 0x0002, 0x0000},
    {0x40f8, 0x81f8, 0x0006, 0x0000},
    {0x00f8, 0x4018, 0x0000, 0xffff},
};
OamAttr data_ov006_02134eb4[3] = {
    {0x40f8, 0x81d8, 0x0082, 0x0000},
    {0x40f8, 0x81f8, 0x0086, 0x0000},
    {0x00f8, 0x4018, 0x0044, 0xffff},
};

OamAttr *sTrmpPuffItalian[3] = {data_ov006_02134e9c, data_ov006_02134d94, data_ov006_02134eb4};
OamAttr *sTrmpPuffGerman[3] = {data_ov006_02134e6c, data_ov006_02134d64, data_ov006_02134d7c};
OamAttr *sTrmpPuffEnglish[3] = {data_ov006_02134dc4, data_ov006_02134e84, data_ov006_02134e3c};
OamAttr *sTrmpPuffSpanish[3] = {data_ov006_02134e54, data_ov006_02134e24, data_ov006_02134e0c};
OamAttr *sTrmpPuffFrench[3] = {data_ov006_02134ddc, data_ov006_02134dac, data_ov006_02134df4};

extern OamAttr *sMgTextSpritesEnglish[];

extern OamAttr *sMgTextSpritesSpanish[];

extern OamAttr *sMgTextSpritesFrench[];

extern OamAttr *sMgTextSpritesGerman[];

extern OamAttr *sMgTextSpritesItalian[];

/* Data owned by the same original TU. */
BaseSpawnInfo<dScMgTrampoline_c> g_profile_MG_TRAMPOLINE = {
    dScMgTrampoline_c_classInit,
    0x180,
    0x180,
};

int sTrmpNcgByLanguage[] = {0x107, 0x109, 0x104, 0x105, 0x106};

OamAttr **sTrmpTextSpritesByLanguage[] = {sMgTextSpritesEnglish, sMgTextSpritesSpanish,
                                          sMgTextSpritesFrench, sMgTextSpritesGerman,
                                          sMgTextSpritesItalian};

OamAttr **sTrmpPuffXByLanguage[] = {sTrmpPuffEnglish, sTrmpPuffSpanish, sTrmpPuffFrench,
                                    sTrmpPuffGerman, sTrmpPuffItalian};

TrmpScorePopup::TrmpScorePopup() {}

/* `new dScMgTrampoline_c` reproduces it: the inline dScMgD3DBase_c
   constructor, then this class's vtable, the three element arrays and the
   door mark's clear. */
dScMgTrampoline_c *dScMgTrampoline_c_classInit(void) {
    return new dScMgTrampoline_c;
}

void dScMgTrampoline_c::InitDisplay() {
    void *bgChar, *bgScr, *bgPltt, *objChar, *objPltt;
    volatile u16 fill;

    bgChar = LoadFile(ASSET_D_2D_MG_BG_TRAMPOLINE_NCG_BIN);
    bgScr = LoadFile(ASSET_D_2D_MG_BG_TRAMPOLINE_NSC_BIN);
    bgPltt = LoadFile(ASSET_D_2D_MG_BG_TRAMPOLINE_NCL_BIN);
    objChar = LoadFile(sTrmpNcgByLanguage[GetGameLanguage()]);
    objPltt = LoadFile(ASSET_D_2D_MG_TRAMPOLINE_NCL_BIN);

    G2_SetBG2Priority(2);
    G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x512, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x8800,
                         GX_BG_CHARBASE_0x10000);
    G2_BG2Mosaic(0);

    {
        char *dst = (char *)G2_GetBG2CharPtr();
        fill = 0;
        MIi_CpuClear16(fill, dst, 0x4000);
    }
    DecompressLZ16(bgChar, ((char *)G2_GetBG2CharPtr() + 0x4000));
    DecompressLZ16(bgScr, (void *)G2_GetBG2ScrPtr());
    GX_LoadBGPltt(bgPltt, 0x1a0, 0x60);

    G2_SetBG3Priority(1);
    G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x9800,
                         GX_BG_CHARBASE_0x18000);
    G2_BG3Mosaic(0);

    DecompressLZ16(objChar, G2_GetOBJCharPtr());
    GX_LoadOBJPltt(objPltt, 0, 0x60);

    Deallocate(bgChar);
    Deallocate(bgScr);
    Deallocate(bgPltt);
    Deallocate(objChar);
    Deallocate(objPltt);

    InitBrush(3);
}

/* Slot 0. Sets up the two cameras and the fog, then ends with a virtual
 * call to StartRound(-1), the scene's reset hook. */
s32 dScMgTrampoline_c::InitResources() {
    s32 fov;

    this->mScrollY = 0x20;
    this->mScrollTargetY = this->mScrollY;
    InitDisplay();
    gMainScreenLayers =
        DISPLAY_LAYER_BG0 | DISPLAY_LAYER_BG2 | DISPLAY_LAYER_BG3 | DISPLAY_LAYER_OBJ;
    G3X_SetFog(false, 0, 2, 0x1000);
    REG_DISP3DCNT = (REG_DISP3DCNT & ~0x3000) | 8;
    InitialiseVramGlobals();
    G2_SetBG0Priority(1);
    fov = FX_Div(0xc0000, data_02082414[0]);
    this->mCameras[0].mLookAt.x = 0;
    this->mCameras[0].mLookAt.y = -0x64000;
    this->mCameras[0].mLookAt.z = 0;
    this->mCameras[0].mPos.x = 0;
    this->mCameras[0].mPos.y = 0;
    this->mCameras[0].mPos.z = fov;
    this->mCameras[0].mFovAngle = 0x400;
    Camera_UpdateMatrices(&mCameras[0]);
    this->mCameras[1].mLookAt.x = 0;
    this->mCameras[1].mLookAt.y = 0x82000;
    this->mCameras[1].mLookAt.z = 0;
    this->mCameras[1].mPos.x = 0;
    this->mCameras[1].mPos.y = 0;
    this->mCameras[1].mPos.z = fov;
    this->mCameras[1].mFovAngle = 0x400;
    Camera_UpdateMatrices(&mCameras[1]);
    if (Trmp3DMario_InitPool((unsigned char *)mMarios, 4) == 0)
        return 0;
    mScorePopups->TrmpFx_InitPool(5);
    TrmpLine::LoadTextures();
    Mg_SetTopScreenYOffset(0x10);
    StartRound(-1);
    return 1;
}
void TrmpLine_ClearAll(u32);

/* The stylus origin (0, 0) a round starts from. StartRound copies the whole
   pair into mTouchStart and mTouch, and the two struct copies are what keep
   retail's second pair of reads (field-by-field halfword copies would be
   folded into one). */
extern Vec2s data_020a0dbc;

void dScMgTrampoline_c::StartRound(int /* arg */) {
    volatile unsigned short fill;
    int heightMix;

    G2_SetBlendAlpha(1, 0x3e, 0x10, 0x10);

    mTouchStart = data_020a0dbc;
    mTouch = data_020a0dbc;

    sTrmpAnyOnLedge[0] = 0;
    mLevel = 0;
    if (mLevel > 0x270e)
        mLevel = 0x270e;
    /* mLevel is u32 on dScMgBase_c (dScMg3DEsp_c's evidence). This function
       divides and takes a remainder of it, where signedness IS codegen -- it
       reads the field SIGNED, which is what this header used to declare
       locally. Cast at the use site rather than retype the shared base. */
    heightMix = (((s32)mLevel % 5) << 12) / 4;
    mScrollY = FX_MUL(0x1000 - heightMix, 0x20) + FX_MUL(heightMix, 0x50);
    mScrollTargetY = mScrollY;
    mScrollHoldTimer = 0;
    Trmp3DMario_ResetAll(mLevel, mScrollY);

    TrmpLine::ClearAll(mLevel);
    TrmpFx_ClearAll();
    Puff_ClearAll(0, sTrmpPuffXByLanguage[GetGameLanguage()]);

    mDoorMark.Hide();

    mInputEnabled = 0;
    mRoundOver = 0;
    mDoorSwitchTimer = RAND_FX_SCALE(0x2d0) + 0x2d0;
    mDoorBlinkTimer = 0;
    mDoorBlinkPhase = 1;
    mArrow1X = 0;
    mArrow2X = 0;

    SetDoorSide(0);

    {
        char *dst = (char *)G2_GetBG3CharPtr();
        fill = 0;
        MIi_CpuClear16(fill, dst, 0x6000);
    }

    BeginIntro();
}

/* dScMgTrampoline_c::CanEndState, from its vtable slot. */
int dScMgTrampoline_c::CanEndState(int /* mode */) {
    Puff_ClearAll(0, sTrmpPuffXByLanguage[GetGameLanguage()]);
    return 1;
}

void dScMgTrampoline_c::BeginIntro() {
    short startX;
    short startY;

    mTimer = 90;
    startX = sTrmpStartTouchX;
    mTouchStart.x = startX;
    startY = sTrmpStartTouchY;
    mTouchStart.y = startY;
    mTouch.x = startX;
    mTouch.y = startY;
    mDragSoundHandle = 0;
    mState = &dScMgTrampoline_c::StateIntro;
}

void dScMgTrampoline_c::StateIntro() {
    int counter;

    TrmpLine::UpdateAll();
    mTimer -= 1;
    counter = mTimer;

    if (counter == 0) {
        if (mPromptBlinkCount == 0) {
            mPromptEnabled = 1;
            mPromptBlinkCount = 1;
            mPromptBlinkTimer = 0;
        }

        {
            int dst = (int)G2_GetBG3CharPtr();
            volatile u16 fill = 0;
            MIi_CpuClear16(fill, (char *)dst, 0x6000);
        }

        TrmpLine::CreateStartLineT1();
        func_02012718(0x1af, 0x8000);
        BeginPlay();
        return;
    }

    {
        int t = FX_Div(counter << 12, 0x5a000);
        /* Kept volatile: the ROM spills the previous point to the stack
           across the random draw; plain locals DIFF (measured 2026-11-08).
           Re-measured 2026-11-16 (#821 r22): a whole-struct copy
           `Vec2s prev = mTouch` keeps the stack slot but loads it with
           ldrh, not ldrsh (10/104); member-wise Vec2s, s16[2] (assigned
           or brace-initialised) and (&prev)->x are all kept in registers.
           Kept (#821 r79): `const Vec2s prev = mTouch`, `Vec2s prev(mTouch)`
           and the copy's fields cast back to s16 are 10 words off (ldrh);
           the copy taken before the FX_Div is 0x1a4. */
        volatile s16 prevX = mTouch.x;
        volatile s16 prevY = mTouch.y;
        int penX = sTrmpStartTouchX * t + sTrmpIntroFromX * (0x1000 - t);

        mTouch.x = (s16)(penX >> 12);
        mTouch.y = sTrmpStartTouchY;

        mTouch.y += ((RAND_FX() - 0x800) << 2) >> 12;

        Mg_DrawLine(prevX, prevY, mTouch.x, mTouch.y, 2, 0xc);

        mDragSoundHandle =
            func_02012468(mDragSoundHandle, 2, 0x1b0, 2, 0, func_020126e8(penX), 0, 0);
    }
}

void dScMgTrampoline_c::BeginPlay() {
    mTimer = 30;
    mInputEnabled = 1;
    mDoorMark.Show(mDoorSide);
    mDragSoundHandle = 0;
    Sound::PlayBank2_2D(0x1b6);
    mState = &dScMgTrampoline_c::StatePlay;
}

void dScMgTrampoline_c::UpdateScroll() {
    int level = sTrmpComboCount / 10;
    int oldLevel = mLevel;
    Trmp3DMario_SetSpawnHeight(mScrollY);
    Trmp3DMario_SetTuning((level << 8) + 0x1000);
    if (oldLevel != level) {
        mLevel = level;
        if (mLevel > 0x270e)
            mLevel = 0x270e;
        if (mScrollTargetY < 0x50) {
            mScrollHoldTimer = 120;
            Sound::PlayBank2_2D(0x1b2);
        }
    }
    if (ApproachLinear(mScrollHoldTimer, 0, 1) != 0) {
        if (mScrollY == mScrollTargetY) {
            int target;
            mScrollTargetY = (level << 3) + 0x20;
            target = mScrollTargetY;
            if (target > 0x50)
                target = 0x50;
            mScrollTargetY = target;
        }
        ApproachLinear(mScrollY, mScrollTargetY, 2);
        mScrollOffsetY = 0;
    } else {
        mScrollOffsetY = (mScrollHoldTimer & 2) >> 1;
    }
}

void dScMgTrampoline_c::StatePlay() {
    int oldCombo = sTrmpComboCount;
    TrmpLine::UpdateAll();
    Trmp3DMario_UpdateAll();
    if (sTrmpComboCount > oldCombo) {
        if (sTrmpComboCount == 3)
            mPromptEnabled = 0;
    }
    UpdateScroll();

    if (sTrmp3DLives == 0) {
        mInputEnabled = 0;
        BeginResults();
    } else {
        if (ApproachLinear(mTimer, 0, 1)) {
            if (sTrmpComboCount >= 5 || sTrmpMariosInPlay < 3) {
                int i;
                for (i = 0; i < 4; i++) {
                    if (Trmp3DMario_IsOffstage(&mMarios[i])) {
                        mMarios[i].Trmp3DMario_EnterWalkIn();
                        break;
                    }
                }
            }
            mTimer = 360;
            {
                int speedUp = sTrmpComboCount * 2;
                if (speedUp > 180)
                    speedUp = 180;
                mTimer -= speedUp;
            }
        }
    }

    if (sTrmpAnyOnLedge[0] == 0) {
        if (ApproachLinear2(mDoorSwitchTimer, 0, 1)) {
            if (GetDoorSide()) {
                SetDoorSide(0);
                mDoorMark.Show(mDoorSide);
            } else {
                SetDoorSide(1);
                mDoorMark.Show(mDoorSide);
            }
            Sound::PlayBank2_2D(0x1b6);
            {
                unsigned int rnd = RandomIntInternal(&data_0209e650.value) & 0x7fffffff;
                int scaled = (rnd >> 19) * 0x2d0;
                mDoorSwitchTimer = (s16)((scaled >> 12) + 0x2d0);
                mDoorBlinkTimer = 0;
                mDoorBlinkPhase = 1;
            }
        }
    }

    if (mDoorSwitchTimer <= 60) {
        if (ApproachLinear2(mDoorBlinkTimer, 0, 1)) {
            mDoorBlinkTimer = 10;
            if (mDoorBlinkPhase != 0)
                mDoorBlinkPhase = 0;
            else
                mDoorBlinkPhase = 1;
        }
    }

    if (mDoorSide != 0) {
        ApproachLinear(mArrow1X, 0, 1);
        ApproachLinear(mArrow2X, 0x20, 1);
    } else {
        ApproachLinear(mArrow1X, 0x20, 1);
        ApproachLinear(mArrow2X, 0, 1);
    }
}

void dScMgTrampoline_c::BeginResults() {
    Trmp3DMario_StartAll();
    mTimer = 90;
    mState = &dScMgTrampoline_c::StateResults;
}

void dScMgTrampoline_c::StateResults() {
    Trmp3DMario_UpdateAll();
    if (ApproachLinear(mTimer, 0, 1) == 0)
        return;
    if (Trmp3DMario_CountFinished() == 0)
        return;
    Mg_SetSharedState(MG_STATE_GAME_OVER);
    mPromptEnabled = 0;
    mTimer = 180;
    mState = &dScMgTrampoline_c::StateWaitExit;
}

void dScMgTrampoline_c::StateWaitExit() {
    int slot, tapped;
    mTimer -= 1;
    if (mTimer != 0) {
        slot = gActivePlayerSlot;
        tapped = 0;
        if (gTouchInfo[slot].held != 0 && gTouchInfo[slot].edge != 0)
            tapped = 1;
        if (tapped == 0)
            return;
    }
    {
        int dst;
        volatile unsigned short fill;
        dst = (int)G2_GetBG3CharPtr();
        fill = 0;
        MIi_CpuClear16(fill, (char *)dst, 0x6000);
    }
    mRoundOver = 1;
    mState = &dScMgTrampoline_c::StateDone;
}

void dScMgTrampoline_c::StateDone() {}

s16 dScMgTrampoline_c::GetDoorSide() {
    return mDoorSide;
}

void dScMgTrampoline_c::SetDoorSide(short value) {
    sTrmpGoalRow[0] = value;
    mDoorSide = value;
}

void dScMgTrampoline_c::UpdateTouchInput() {
    int slot;
    int edge;

    if (mInputEnabled == 0) {
        mTouching = 0;
        return;
    }

    slot = gActivePlayerSlot;
    edge = (gTouchInfo[slot].held != 0 && gTouchInfo[slot].edge != 0);
    if (edge) {
        mTouch.x = gTouchInfo[slot].x;
        mTouchStart.x = mTouch.x;
        mTouch.y = gTouchInfo[slot].y;
        mTouchStart.y = mTouch.y;
        mTouching = 1;
        mDragSoundHandle = 0;
    }

    if (mTouching != 1)
        return;

    slot = gActivePlayerSlot;
    if (gTouchInfo[slot].held != 0) {
        Mg_DrawLine(mTouch.x, mTouch.y, gTouchInfo[slot].x, gTouchInfo[slot].y, 2, 4);
        slot = gActivePlayerSlot;
        mTouch.x = gTouchInfo[slot].x;
        mTouch.y = gTouchInfo[slot].y;
        mDragSoundHandle =
            func_02012468(mDragSoundHandle, 2, 0x1b0, 2, 0, func_020126e8(mTouch.x << 12), 0, 0);
    } else {
        edge = (gTouchInfo[slot].held == 0 && gTouchInfo[slot].edge != 0);
        if (edge != 0) {
            mTouchReleased = 1;
        }
    }
}

/* Slot 6. The field at 0x5004 is a pointer to member function: the current
 * state, one of the five State functions. The header keeps it as two raw
 * words, so it is cast to dScMgTrampoline_c::State here to dispatch. */
s32 dScMgTrampoline_c::Behavior() {
    int saved = sTrmpComboCount;
    TrmpFx_UpdateAll();
    (this->*mState)();
    UpdateTouchInput();
    mDoorMark.Update();
    if (saved != sTrmpComboCount)
        Mg_SubmitScore(sTrmpComboCount);
    return 1;
}

/* Draws the three miss icons, the two door arrows, and the flashing mark.
   The arrows slide in mArrow1X / mArrow2X; mDoorBlinkPhase picks the frame
   on the lit side. */
s32 dScMgTrampoline_c::Render() {
    int lives;
    int iconX;
    int i;
    int side;
    int door0Frame, door1Frame;
    int rowY;

    mDoorMark.Render(mScrollY);
    TrmpFx_DrawAll();

    if (mDrawSubScreen == 1) {
        lives = sTrmp3DLives;
        iconX = 0x6e;
        for (i = 0; i < 3; i++) {
            if (i >= lives) {
                int language = GetGameLanguage();
                DrawOamSprite(sTrmpTextSpritesByLanguage[language][1], iconX, 12, 0);
            } else {
                RenderOamMainScreen(sTrmpLifeIconSprite, iconX, 12, -1, -1);
            }
            iconX += 0x12;
        }
    }

    Mg_DrawTopRightCounter(sTrmpComboCount, 4);

    side = mDoorSide;
    door0Frame = 1;
    door1Frame = 1;
    if (side == 0) {
        if (mDoorBlinkPhase != 0)
            door0Frame = 0;
    }
    if (side != 0) {
        if (mDoorBlinkPhase != 0)
            door1Frame = 0;
    }

    rowY = sTrmpRowScreenY[0] - (mScrollY + mScrollOffsetY);
    Mg_RenderSpriteBoth(sTrmpArrowSprite, mArrow1X + 240, rowY, -1, 2);
    Mg_RenderSpriteBoth(sTrmpDoorSignSprites[door0Frame], 240, rowY - 32, -1, 2);

    rowY = sTrmpRowScreenY[1] - (mScrollY + mScrollOffsetY);
    Mg_RenderSpriteBoth(sTrmpArrowSprite, mArrow2X + 240, rowY, -1, 2);
    Mg_RenderSpriteBoth(sTrmpDoorSignSprites[door1Frame], 240, rowY - 32, -1, 2);

    if (mRoundOver == 0) {
        Trmp3DMario_DrawAll();
        TrmpLine::DrawAll();
    }
    return 1;
}

/* Slot 3. */
s32 dScMgTrampoline_c::CleanupResources() {
    Mg_CommitRecords();
    return 1;
}

/* dScMgTrampoline_c::OnGraphCallback2, from its vtable slot. */
int dScMgTrampoline_c::OnGraphCallback2() {
    if (!dScMgD3DBase_c::OnGraphCallback2())
        return 0;
    if (mMenuOpen == 0) {
        if (mDrawSubScreen == 0) {
            gMainScreenLayers &= ~DISPLAY_LAYER_BG3;
            SetBg2Offset(0, mScrollY + mScrollOffsetY);
            G2_SetBG2Offset(0, mScrollY + mScrollOffsetY);
        } else {
            gMainScreenLayers |= DISPLAY_LAYER_BG3;
            SetBg2Offset(0, mScrollY + 0xc0 + mScrollOffsetY + Mg_GetTopScreenYOffset());
            G2_SetBG2Offset(0, mScrollY + 0xc0 + mScrollOffsetY + Mg_GetTopScreenYOffset());
        }
    }
    return 1;
}

/* dScMgTrampoline_c::OnGraphCallback3, from its vtable slot. */
int dScMgTrampoline_c::OnGraphCallback3() {
    return dScMgD3DBase_c::OnGraphCallback3() != 0;
}

/* dScMgTrampoline_c::OnGraphCallback0, from its vtable slot. */
int dScMgTrampoline_c::OnGraphCallback0() {
    volatile u16 fill;
    Vec2s from;
    Vec2s to;
    s16 startX;
    int dst;

    if (!dScMgBase_c::OnGraphCallback0())
        return 0;

    if (gSceneFader->IsAtStart()) {
        sTrmpTouchBlocked = 0;
    } else if (gSceneFader->IsBetweenStartAndEnd()) {
        sTrmpTouchBlocked = 1;
    }

    if (sTrmpTouchBlocked != 0)
        return 0;

    if (mMenuOpen != 0)
        return 0;

    if (mTouchReleased != 0) {
        startX = mTouchStart.x;
        if ((startX < 0x24 && mTouch.x < 0x24) || (startX > 0xd4 && mTouch.x > 0xd4)) {
            func_02012790(0xe);
        } else {
            from = mTouchStart;
            to = mTouch;
            if (TrmpLine::Create(&from.x, &to.x)) {
                func_02012718(0x1af, (mTouchStart.x + mTouch.x) << 11);
            } else {
                func_02012790(0xe);
            }
        }
        dst = (int)G2_GetBG3CharPtr();
        fill = 0;
        MIi_CpuClear16(fill, (char *)dst, 0x6000);
        mTouching = 0;
        mTouchReleased = 0;
    }
    return 1;
}

void dScMgTrampoline_c::InitBrush(int layer) {
    volatile unsigned short t0;
    volatile unsigned short t1;
    int tile = 0x7000;
    char *scrPtr;
    char *charPtr;
    int i;

    mBrushOnMain = 1;
    mBrushLayer = layer;

    switch (mBrushLayer) {
    case 0:
        scrPtr = (char *)G2_GetBG0ScrPtr();
        charPtr = (char *)G2_GetBG0CharPtr();
        break;
    case 1:
        scrPtr = (char *)G2_GetBG1ScrPtr();
        charPtr = (char *)G2_GetBG1CharPtr();
        break;
    case 2:
        scrPtr = (char *)G2_GetBG2ScrPtr();
        charPtr = (char *)G2_GetBG2CharPtr();
        break;
    case 3:
        scrPtr = (char *)G2_GetBG3ScrPtr();
        charPtr = (char *)G2_GetBG3CharPtr();
        break;
    default:
        return;
    }

    for (i = 0; i < 768; i++) {
        t0 = tile;
        MIi_CpuClear16(t0, scrPtr, 2);
        tile = (unsigned short)(tile + 1);
        scrPtr += 2;
    }

    t1 = 0;
    MIi_CpuClear16(t1, charPtr, 0x6000);
    GX_LoadBGPltt(sTrmpBrushPltt, 0xe0, 0x20);
}

/* Kept for PaintSquare: see the file comment above for why it reaches the
   whole TU instead of just that function. Kept (#821 r79): y recomputed
   from the row counter and the inner loop as a do-while are 0x180, a
   tile local 0x188, against 0x170. */
#pragma opt_loop_invariants off

/* Slot 34, the brush stamp. dScMgD3DBase_c does not override this slot,
   so each trampoline class has its own; they differ only in the shape
   table (sTrmpBrushWord here, _02142f78 in dScMgTrampoline2_c).
   bgLayer (+0x6c, in the base padding) picks the character base. No
   wrapped-region branch: a 3D minigame owns the top screen. */
void dScMgTrampoline_c::PaintSquare(int cx, int cy, int colour, int size) {
    int half;
    int left;
    int j;
    int x;
    int *addr;
    int i;
    int y;

    half = size / 2;
    j = 0;
    if (j < size) {
        y = cy - half;
        left = cx - half;
        do {
            for (i = 0; i < size; i++) {
                x = i + left;
                if (x >= 0 && x < 0x100) {
                    if (y >= 0 && y < 0xc0) {
                        void *charBase;
                        switch (mBrushLayer) {
                        case 0:
                            charBase = G2_GetBG0CharPtr();
                            break;
                        case 1:
                            charBase = G2_GetBG1CharPtr();
                            break;
                        case 2:
                            charBase = G2_GetBG2CharPtr();
                            break;
                        case 3:
                            charBase = (void *)G2_GetBG3CharPtr();
                            break;
                        default:
                            return;
                        }

                        addr =
                            (int *)((char *)charBase + ((x / 8) + (y / 8) * 32) * 32 + (y & 7) * 4);

                        MIi_CpuCopy32(addr, sTrmpBrushWord, 4);
                        /* Kept as `-1 ^`: the `~` spelling DIFFs here (measured 2026-11-08). */
                        sTrmpBrushWord[0] = (sTrmpBrushWord[0] & (-1 ^ (0xf << ((x & 7) * 4)))) |
                                            (colour << ((x & 7) * 4));
                        MIi_CpuCopy32(sTrmpBrushWord, addr, 4);
                    }
                }
            }
            y++;
            j++;
        } while (j < size);
    }
}

void TrmpScorePopup::TrmpFx_InitPool(int count) {
    sTrmpFxPool = this;
    sTrmpFxCount = count;
}

/* .c-derived member: C linkage for the whole block */
void TrmpFx_Spawn(int x, int y) {
    int i;
    for (i = sTrmpFxCount - 1; i >= 0; i--) {
        if (sTrmpFxPool[i].active == 0) {
            sTrmpFxPool[i].Spawn(x, y);
            return;
        }
    }
}

/* .c-derived member: C linkage for the whole block */
void TrmpFx_ClearAll(void) {
    int i;
    for (i = 0; i < sTrmpFxCount; i++) {
        sTrmpFxPool[i].active = 0;
    }
    sTrmpFxList = 0;
}

/* .c-derived member: C linkage for the whole block */
void TrmpFx_UpdateAll(void) {
    int i;
    for (i = 0; i < sTrmpFxCount; i++) {
        sTrmpFxPool[i].Update();
    }
}

/* .c-derived member: C linkage for the whole block */
void TrmpFx_DrawAll(void) {
    TrmpScorePopup *node = sTrmpFxList;
    if (node == 0)
        return;
    do {
        node->Render();
        node = node->next;
    } while (node != 0);
}

void TrmpScorePopup::TrmpFx_Link() {
    TrmpScorePopup *node;
    next = sTrmpFxList;
    sTrmpFxList = this;
    node = next;
    int targetY = y - 0x10000;
    while (node) {
        node->targetY = targetY;
        node = node->next;
        targetY -= 0x10000;
    }
}

void TrmpScorePopup::TrmpFx_Unlink() {
    TrmpScorePopup *prev = sTrmpFxList;
    if (prev == this) {
        sTrmpFxList = next;
        return;
    }
    TrmpScorePopup *cur = prev->next;
    while (cur) {
        if (cur == this) {
            prev->next = next;
            return;
        }
        prev = cur;
        cur = cur->next;
    }
}

/* Fills a slot with fixed parameters and tail-calls TrmpFx_Link. */
void TrmpScorePopup::Spawn(int y, int number) {
    x = 0x110000;
    this->y = y;
    speed.x = -0x4000;
    speed.y = 0;
    targetX = 0xc0000;
    targetY = y;
    life = 0x80;
    active = 1;
    this->number = number;
    this->TrmpFx_Link();
}

void TrmpScorePopup::Update() {
    if (active == 0) {
        return;
    }
    if (ApproachLinear2(life, 0, 1)) {
        this->TrmpFx_Unlink();
        active = 0;
    }
    x += speed.x;
    ApproachLinear(y, targetY, 0x1800);
    func_0203d630(&speed, 0xf00);
}

void TrmpScorePopup::Render() {
    if (active == 0)
        return;
    Mg_DrawBigNumber(x >> 12, y >> 12, number, -1, -1, 0, 0);
}

void dScMgTrampoline_DoorMark::Init() {
    active = 0;
    shown = 0;
}

void dScMgTrampoline_DoorMark::Hide() {
    active = 0;
    shown = 0;
}

void dScMgTrampoline_DoorMark::Show(int side) {
    row = (s16)side;
    timer = 60;
    shown = 1;
    active = 1;
    Sound::PlayBank2_2D(0x1B7);
}

void dScMgTrampoline_DoorMark::Update() {
    if (active == 0)
        return;
    if (ApproachLinear2(timer, 0, 1) != 0) {
        active = 0;
    }
    if (((timer / 10) & 1) != 0) {
        shown = 0;
    } else {
        shown = 1;
    }
}

void dScMgTrampoline_DoorMark::Render(int scrollY) {
    if (active == 0)
        return;
    if (shown == 0)
        return;
    Mg_RenderSpriteBoth(sTrmpRowMarkerSprite, 208, sTrmpRowScreenY[row] - scrollY - 8, -1, -1);
}

TrmpScorePopup::~TrmpScorePopup() {}
