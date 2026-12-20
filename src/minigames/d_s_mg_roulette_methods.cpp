//cpp
/* dScMgRoulette_c -- Mushroom Roulette. Racers are dealt onto a spinning
 * board, the countdown runs, and each racer is paid by the tile it stops on.
 *
 * _ZTS15dScMgRoulette_c 0x0213e30c. _ZTI15dScMgRoulette_c 0x0213e300.
 * _ZTV15dScMgRoulette_c 0x0213e39c. The destructor is inline in the
 * header: D1 at 0x0210788c, D0 at 0x02107920, no D2. InitResources is the
 * key function.
 * 40 functions, .text 0x0210788c..0x0210a400.
 *
 * Functions are in reverse ROM order; do not reorder.
 */

// leftovers:
// - Apart from RouletteBoard's two states (StateSpin, StateSlow), the
//   RouletteBoard_, RouletteRacer_ and RouletteStrip_ helpers are still free
//   functions over their record. RouletteStrip_LinkAll, which decl_common.h
//   declares, keeps its char* parameter. mMeter stays bytes in
//   the header, reached through the local RouletteStrip view. Most func_
//   and data_ helpers are unnamed in symbols.txt.
// - unk_53e0..unk_53f4 are only written in this unit (StartRound and phase 3), so
//   they stay unnamed.

/* Runtime asset handles resolved through the overlay 0 file table. */
enum dScMgRoulette_c_AssetId {
    ASSET_D_2D_MG_BG_ROULETTE_NCG_BIN = 0x006f,
    ASSET_D_2D_MG_BG_ROULETTE_NCL_BIN = 0x0070,
    ASSET_D_2D_MG_BG_ROULETTE_NSC_BIN = 0x0071,
    ASSET_D_2D_MG_ROULETTE_NCG_BIN = 0x00e9,
    ASSET_D_2D_MG_ROULETTE_NCL_BIN = 0x00ea,
    ASSET_D_2D_YAKU_NSC_BIN = 0x01e4
};

#include "OamAttr.h"
#include "common.h"
#include "nitro/hw/registers.h"
#include "types.h"
#include "Vector2.h"
#include "dScMgRoulette_c.h"
#include "dExtSimpleModel_c.h"
#include "decl_common.h"
#include "PlayerInput.h"
#include "nitro/fx/fx.h"
#include "nitro/fx/fx_trig.h"
#include "Sound.h"
#include "math/Approach.h"
#include "math/CalcLib.h"
#include "math/MtxStack.h"
#include "LevelRng.h"
#include "nitro/gx/gx_bgcnt.h"
#include "nitro/gx/gx_load.h"
#include "nitro/fx/fx_cp.h"
#include "SpawnInfo.h"

extern OamAttr data_ov006_0213769c[1];
extern OamAttr data_ov006_021376a4[1];
extern OamAttr data_ov006_021376ac[2];
extern OamAttr data_ov006_021376bc[2];
extern OamAttr data_ov006_021376cc[2];
extern OamAttr data_ov006_021376dc[2];
extern OamAttr data_ov006_02137714[10];
extern OamAttr data_ov006_02137764[10];
extern OamAttr data_ov006_021377b4[30];
extern OamAttr data_ov006_021378a4[30];
OamAttr data_ov006_0213769c[1] = {
    {0x00f0, 0x81f0, 0x00a1, 0xffff},
};
OamAttr data_ov006_021376a4[1] = {
    {0x00f0, 0x81f0, 0x10a1, 0xffff},
};
OamAttr data_ov006_021376ac[2] = {
    {0x80ec, 0x41fc, 0x10a0, 0x0000},
    {0x000c, 0x01fc, 0x1120, 0xffff},
};
OamAttr data_ov006_021376bc[2] = {
    {0x40fc, 0x41e8, 0x1046, 0x0000},
    {0x40fc, 0x0008, 0x104a, 0xffff},
};
OamAttr data_ov006_021376cc[2] = {
    {0x40fc, 0x41e8, 0x0046, 0x0000},
    {0x40fc, 0x0008, 0x004a, 0xffff},
};
OamAttr data_ov006_021376dc[2] = {
    {0x80ec, 0x41fc, 0x00a0, 0x0000},
    {0x000c, 0x01fc, 0x0120, 0xffff},
};
OamAttr *sRouletteStripSprites[] = {
    data_ov006_02137714, data_ov006_02137764, data_ov006_021376cc, data_ov006_021376bc,
    data_ov006_021376dc, data_ov006_021376ac, data_ov006_0213769c, data_ov006_021376a4,
    data_ov006_021377b4, data_ov006_021378a4,
};
OamAttr data_ov006_02137714[10] = {
    {0x00e8, 0x01e4, 0x0066, 0x0000}, {0x80f0, 0x41e4, 0x00a0, 0x0000},
    {0x0010, 0x21e4, 0x0066, 0x0000}, {0x40e8, 0x41ec, 0x0046, 0x0000},
    {0x4010, 0x41ec, 0x0046, 0x0000}, {0x00e8, 0x1014, 0x0066, 0x0000},
    {0x80f0, 0x5014, 0x00a0, 0x0000}, {0x0010, 0x3014, 0x0066, 0x0000},
    {0x00e8, 0x000c, 0x0046, 0x0000}, {0x0010, 0x000c, 0x0046, 0xffff},
};
OamAttr data_ov006_02137764[10] = {
    {0x00e8, 0x01e4, 0x1066, 0x0000}, {0x80f0, 0x41e4, 0x10a0, 0x0000},
    {0x0010, 0x21e4, 0x1066, 0x0000}, {0x40e8, 0x41ec, 0x1046, 0x0000},
    {0x4010, 0x41ec, 0x1046, 0x0000}, {0x00e8, 0x1014, 0x1066, 0x0000},
    {0x80f0, 0x5014, 0x10a0, 0x0000}, {0x0010, 0x3014, 0x1066, 0x0000},
    {0x00e8, 0x000c, 0x1046, 0x0000}, {0x0010, 0x000c, 0x1046, 0xffff},
};
OamAttr data_ov006_021377b4[30] = {
    {0x00d4, 0x01a4, 0x0066, 0x0000}, {0x40d4, 0x41ac, 0x0046, 0x0000},
    {0x40d4, 0x01cc, 0x004a, 0x0000}, {0x40d4, 0x41dc, 0x0046, 0x0000},
    {0x40d4, 0x01fc, 0x004a, 0x0000}, {0x40d4, 0x400c, 0x0046, 0x0000},
    {0x40d4, 0x002c, 0x004a, 0x0000}, {0x40d4, 0x003c, 0x004a, 0x0000},
    {0x00d4, 0x1054, 0x0066, 0x0000}, {0x00d4, 0x004c, 0x0046, 0x0000},
    {0x80dc, 0x41a4, 0x00a0, 0x0000}, {0x80fc, 0x41a4, 0x00a0, 0x0000},
    {0x0024, 0x21a4, 0x0066, 0x0000}, {0x4024, 0x61ac, 0x0046, 0x0000},
    {0x4024, 0x21cc, 0x004a, 0x0000}, {0x4024, 0x61dc, 0x0046, 0x0000},
    {0x4024, 0x21fc, 0x004a, 0x0000}, {0x4024, 0x600c, 0x0046, 0x0000},
    {0x4024, 0x202c, 0x004a, 0x0000}, {0x4024, 0x203c, 0x004a, 0x0000},
    {0x0024, 0x3054, 0x0066, 0x0000}, {0x0024, 0x204c, 0x0046, 0x0000},
    {0x80dc, 0x4054, 0x00a0, 0x0000}, {0x80fc, 0x4054, 0x00a0, 0x0000},
    {0x001c, 0x01a4, 0x00a0, 0x0000}, {0x001c, 0x0054, 0x00a0, 0x0000},
    {0x00d4, 0x01a4, 0x0066, 0x0000}, {0x40d4, 0x41ac, 0x0046, 0x0000},
    {0x40d4, 0x01cc, 0x004a, 0x0000}, {0x40d4, 0x41dc, 0x0046, 0xffff},
};
OamAttr data_ov006_021378a4[30] = {
    {0x00d4, 0x01a4, 0x1066, 0x0000}, {0x40d4, 0x41ac, 0x1046, 0x0000},
    {0x40d4, 0x01cc, 0x104a, 0x0000}, {0x40d4, 0x41dc, 0x1046, 0x0000},
    {0x40d4, 0x01fc, 0x104a, 0x0000}, {0x40d4, 0x400c, 0x1046, 0x0000},
    {0x40d4, 0x002c, 0x104a, 0x0000}, {0x40d4, 0x003c, 0x104a, 0x0000},
    {0x00d4, 0x1054, 0x1066, 0x0000}, {0x00d4, 0x004c, 0x1046, 0x0000},
    {0x80dc, 0x41a4, 0x10a0, 0x0000}, {0x80fc, 0x41a4, 0x10a0, 0x0000},
    {0x0024, 0x21a4, 0x1066, 0x0000}, {0x4024, 0x61ac, 0x1046, 0x0000},
    {0x4024, 0x21cc, 0x104a, 0x0000}, {0x4024, 0x61dc, 0x1046, 0x0000},
    {0x4024, 0x21fc, 0x104a, 0x0000}, {0x4024, 0x600c, 0x1046, 0x0000},
    {0x4024, 0x202c, 0x104a, 0x0000}, {0x4024, 0x203c, 0x104a, 0x0000},
    {0x0024, 0x3054, 0x1066, 0x0000}, {0x0024, 0x204c, 0x1046, 0x0000},
    {0x80dc, 0x4054, 0x10a0, 0x0000}, {0x80fc, 0x4054, 0x10a0, 0x0000},
    {0x001c, 0x01a4, 0x10a0, 0x0000}, {0x001c, 0x0054, 0x10a0, 0x0000},
    {0x00d4, 0x01a4, 0x1066, 0x0000}, {0x40d4, 0x41ac, 0x1046, 0x0000},
    {0x40d4, 0x01cc, 0x104a, 0x0000}, {0x40d4, 0x41dc, 0x1046, 0xffff},
};

extern OamAttr data_ov006_02138c1c[4];
OamAttr *data_ov006_02138c18 = data_ov006_02138c1c;
OamAttr data_ov006_02138c1c[4] = {
    {0x00ec, 0x81e8, 0x0000, 0x0000},
    {0x80ec, 0x9008, 0x0000, 0x0000},
    {0x400c, 0x41e8, 0x0004, 0x0000},
    {0x400c, 0x0008, 0x0024, 0xffff},
};

/* The scene's profile. Its factory follows this unit's .text in the ROM and
   is kept in d_s_mg_roulette.cpp, but the profile itself sits in this unit's
   .data, between the &RouletteBoard::StateSpin and StateSlow records. */
void *dScMgRoulette_c_classInit(void);
BaseSpawnInfo<void> g_profile_MG_ROULETTE = {dScMgRoulette_c_classInit, 0x17f, 0x17f};

/* Local views of the records the helpers walk. */

/* One row of the 12-entry angle table at sRouletteSlowStops, copied whole. */
typedef struct {
    short v[12];
} ShortTbl12;

/* One payout strip, 0x18 bytes. The scene's mMeter holds four, linked into
   sRouletteStrips; each collects the racers paid at one multiplier. */
struct RouletteStrip {
    RouletteRacer *racers[5]; /* 0x00, filled in order; 0 ends the list */
    s16 payoutIndex;  /* 0x14, sRoulettePayoutMultipliers index; ResetAll
                         gives strip i index i */
    s16 count;        /* 0x16, racers added this round */
};
typedef char RouletteStrip_size_must_be_0x18[sizeof(RouletteStrip) == 0x18 ? 1 : -1];

/* The active minigame scene's mCredits, or 0 with no scene. */
#define SCENE_BONUS ((gMgScene != 0) \
                        ? gMgScene->mCredits : 0)

/* Thirty-seven tile centres. mwcc emits __sinit_d_s_mg_roulette_methods.cpp
   from this array: each Vector2(x, y) is two stores and a ~Vector2()
   registration, in this order. The centres are 20.12 positions. */
Vector2 sRouletteTiles[37] = {
    Vector2(0x70000, 0x24000), Vector2(0xa0000, 0x24000), Vector2(0xd0000, 0x24000),
    Vector2(0x70000, 0x4c000), Vector2(0xa0000, 0x4c000), Vector2(0xd0000, 0x4c000),
    Vector2(0x70000, 0x74000), Vector2(0xa0000, 0x74000), Vector2(0xd0000, 0x74000),
    Vector2(0x70000, 0x9c000), Vector2(0xa0000, 0x9c000), Vector2(0xd0000, 0x9c000),
    Vector2(0x88000, 0x24000), Vector2(0xb8000, 0x24000), Vector2(0x88000, 0x4c000),
    Vector2(0xb8000, 0x4c000), Vector2(0x88000, 0x74000), Vector2(0xb8000, 0x74000),
    Vector2(0x88000, 0x9c000), Vector2(0xb8000, 0x9c000), Vector2(0x70000, 0x38000),
    Vector2(0xa0000, 0x38000), Vector2(0xd0000, 0x38000), Vector2(0x70000, 0x60000),
    Vector2(0xa0000, 0x60000), Vector2(0xd0000, 0x60000), Vector2(0x70000, 0x88000),
    Vector2(0xa0000, 0x88000), Vector2(0xd0000, 0x88000), Vector2(0x88000, 0x38000),
    Vector2(0xb8000, 0x38000), Vector2(0x88000, 0x60000), Vector2(0xb8000, 0x60000),
    Vector2(0x88000, 0x88000), Vector2(0xb8000, 0x88000), Vector2(0x38000, 0x38000),
    Vector2(0x38000, 0x88000),
};

extern "C" {

int GetGameLanguage(void);
void Hud_RenderSprite(OamAttr *a0, int a1, int a2, int a3, int a4);
void RenderOamBothScreens(void *a0, int a1, int a2, int a3, int a4, Matrix2x2 *a5);
void *LoadFile(int id);
void DecompressLZ16(void *src, void *dst);
void Ov004_Deallocate(void *p);
void FreeGfxSlotsById(int a);

void *Ov004_LoadFile(int id);
void Mg_LoseCredits(int c);
void Mg_GainCredits(int c);
void Mg_DrawNumberRotated(int, int, int, int, int, int, u16);

int sRouletteResultsTimer;
int sRouletteResultIndex = -1;
/* Yaw for camera presets 1..3, stored as bytes so preset * 2 is a byte offset. */
char data_ov006_0213e2e0[8] = {0x00, 0x08, 0x00, 0x08, 0x00, 0x10, 0x00, 0x00};
RouletteStrip *sRouletteStrips[4];
void *sRouletteLandedRacer;
extern int gGlobalTimer;
/* The first of the two blink frames in sRouletteStripSprites for each strip's
   marker: {0, 2, 6, 8} for strips 0..3. A horizontal pair adds 2. */
extern const s32 sRouletteStripSpriteBase[4] = {
    0,
    2,
    6,
    8,
};
extern OamAttr **sRouletteTextSpritesByLanguage[];
extern const int sRoulettePayoutMultipliers[4] = {
    12,
    6,
    3,
    2,
};
extern OamAttr *sRouletteRacerSprites;
/* Bet tiles: 0..0xb are single numbers, 0xc..0x1c pairs of numbers and
 * 0x1d..0x22 groups of four (RouletteRacer_GetPayout checks 1, 2 and 4
 * table entries for them and pays 12, 6 and 3). */
static inline int Roulette_IsSingleTile(int tile) {
    return tile <= 0xb;
}

static inline int Roulette_IsPairTile(int tile) {
    return tile >= 0xc && tile <= 0x1c;
}

static inline int Roulette_IsQuadTile(int tile) {
    return tile >= 0x1d && tile <= 0x22;
}

extern ShortTbl12 sRouletteSlowStops;

/* The single number (0..0xb) under each of the twelve stops in
   sRouletteSlowStops, in wheel order. */
extern const short sRouletteStopTiles[12] = {
    2, 9, 5, 6, 4, 8, 1, 10, 3, 11, 0, 7,
};

extern const int sRouletteTileBounds[7] = {
    0x38, 0x58, 0x80, 0x90, 0xb0, 0xc0, 0xe8,
};
extern const int sRouletteRowEdgesY[8] = {
    0x10, 0x30, 0x40, 0x58, 0x68, 0x80, 0x90, 0xb0,
};
/* The numbers each group-of-four tile (0x1d..0x22) covers. */
extern const short sRouletteQuadNumbers[6][4] = {
    {0, 1, 3, 4}, {1, 2, 4, 5}, {3, 4, 6, 7}, {4, 5, 7, 8}, {6, 7, 9, 10}, {7, 8, 10, 11},
};
/* The numbers each pair tile (0xc..0x1c) covers. */
extern const short sRoulettePairNumbers[17][2] = {
    {0, 1}, {1, 2}, {3, 4}, {4, 5}, {6, 7}, {7, 8}, {9, 10}, {10, 11}, {0, 3},
    {1, 4}, {2, 5}, {3, 6}, {4, 7}, {5, 8}, {6, 9}, {7, 10}, {8, 11},
};
extern s32 sMgCoinRiseFrames;
extern u16 gMgCoinsStatus;
extern u8 gMainScreenLayers;
extern u8 gSubScreenLayers;

/* This file's helpers. The file runs from the highest address down, so
   most calls between them are forward references. */
}
int Sound_PlayIfNotActive(int a, int b, int c, short d);
void MgCoins_StartPayout(int);
void MgCoins_Update(void);
void MgCoins_Reset(void);
void RouletteResults_Draw(void);
void RouletteStrip_AddRacer(RouletteStrip *strip, RouletteRacer *racer);
void RouletteStrip_Reset(RouletteStrip *strip);
void RouletteBoard_Update(RouletteBoard *board);
int RouletteBoard_LoadModels(RouletteBoard *);
void RouletteBoard_StartSpin(RouletteBoard *);
void RouletteBoard_Draw(RouletteBoard *);
void RouletteBoard_StartSlowdown(RouletteBoard *board);
void RouletteBoard_SetStateSpin(RouletteBoard *board);
int RouletteBoard_FreeModels(RouletteBoard *board);
short Roulette_TileAt(int x, int y);
int RouletteRacer_GetPayout(RouletteRacer *racer, int tile);
void RouletteRacer_CheckLandingB(RouletteRacer *racer);
int RouletteRacer_CheckLandingA(RouletteRacer *racer);
void RouletteRacer_Update(RouletteRacer *racer);
void RouletteRacer_Release(RouletteRacer *racer);
void RouletteRacer_Draw(RouletteRacer *);
void RouletteRacer_Init(RouletteRacer *racer);
void RouletteRacer_PlaceAtStart(RouletteRacer *racer);
void RouletteRacer_MoveToTile(RouletteRacer *racer, int tile);
void RouletteRacer_SetTarget(RouletteRacer *racer, Vector2 *target);
void RouletteRacer_SetVelocityToward(RouletteRacer *racer, Vector2 *target, int scale);
void RouletteRacer_AimAt(RouletteRacer *racer, Vector2 *target);
void RouletteStrip_DrawRacers(RouletteStrip *strip);
void RouletteStrip_Draw(RouletteStrip *strip, int y);

/* Sets up both screens: the sub BG layers, the board tiles, map and
   palette, and the shared OBJ tiles and palettes for both engines. Then
   sets up the camera, the dealer and the board and starts the first round. */
s32 dScMgRoulette_c::InitResources() {
    void *bgChars, *bgMap, *file, *pltt;

    Mg_SetTopScreenYOffset(0x20);

    G2S_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x2000,
                          GX_BG_CHARBASE_0x04000);
    G2S_SetBG0Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x2800,
                      GX_BG_CHARBASE_0x04000, GX_BG_EXTPLTT_01);

    bgChars = LoadFile(ASSET_D_2D_MG_BG_ROULETTE_NCG_BIN);
    bgMap = LoadFile(ASSET_D_2D_MG_BG_ROULETTE_NSC_BIN);
    file = LoadFile(ASSET_D_2D_YAKU_NSC_BIN);
    pltt = LoadFile(ASSET_D_2D_MG_BG_ROULETTE_NCL_BIN);
    DecompressLZ16(bgChars, G2S_GetBG2CharPtr());
    DecompressLZ16(bgMap, G2S_GetBG2ScrPtr());
    DecompressLZ16(file, G2S_GetBG0ScrPtr());
    GXS_LoadBGPltt(pltt, 0x1a0, 0x60);
    Deallocate(bgChars);
    Deallocate(bgMap);
    Deallocate(file);
    Deallocate(pltt);

    G2S_BG0Mosaic(0);
    G2S_BG2Mosaic(0);
    SetSubBg0Offset(0, 0);
    SetSubBg2Offset(0, 0);
    G2S_SetBG0Priority(2);
    G2S_SetBG2Priority(2);

    file = LoadFile(ASSET_D_2D_MG_ROULETTE_NCG_BIN);
    pltt = LoadFile(ASSET_D_2D_MG_ROULETTE_NCL_BIN);
    DecompressLZ16(file, G2_GetOBJCharPtr());
    DecompressLZ16(file, G2S_GetOBJCharPtr());
    GX_LoadOBJPltt(pltt, 0, 0x100);
    GXS_LoadOBJPltt(pltt, 0, 0x100);
    Deallocate(file);
    Deallocate(pltt);

    gMainScreenLayers = DISPLAY_LAYER_BG0 | DISPLAY_LAYER_OBJ;
    gSubScreenLayers = DISPLAY_LAYER_BG0 | DISPLAY_LAYER_BG2 | DISPLAY_LAYER_OBJ;
    G2_SetBG0Priority(1);

    Camera_InitDealerView(&mCamera);
    if (mDealer.Load() == 0)
        return 0;
    if (RouletteBoard_LoadModels(&mBoard) == 0)
        return 0;

    mCredits = Mg_GetSavedRecord0();
    mCreditsShown = mCredits;
    Mg_PlaceBannersOnTopScreen();
    RouletteStrip_LinkAll((char *)mMeter);
    StartRound(-1);
    return 1;
}

static inline int IsSpinStopped(const RouletteBoard &board) {
    return board.mSpinSpeed == 0;
}

/* One frame of the round, by mPhase: 1 deals the racers out one at a time,
   2 runs the countdown and scores the board, 3 pays out per landed tile and
   4 announces the result. The racer update loops run every frame. */
s32 dScMgRoulette_c::Behavior() {
    switch (mPhase) {
    case 0:
        break;
    case 1:
        if (mDealer.IsAnimDone() != 0) {
            if (mBoard.mRollSound == 0) {
                mBoard.mRollSound = 1;
            }
        }
        if (mPromptBlinkCount == 0) {
            mPromptEnabled = 1;
            mPromptBlinkCount = 1;
            mPromptBlinkTimer = 0;
        }
        if (mDealer.IsAnimDone() != 0) {
            mPhaseTimer -= 1;
            if (mPhaseTimer == 0) {
                mCameraPreset = 1;
                if (mDealIndex < mRacerCount) {
                    Vector2 dealPos;
                    int dealY;
                    /* The int cast keeps the negation out of the add that uses
                       it, as the ROM does; without it Behavior's size changes
                       (measured 2026-11-06). The long long round trip it used
                       to go through was doing nothing.
                       Kept (#821 r81): an inline s32 GetDealIndex() in place of
                       the cast (three spellings) keeps 0x6e8 but swaps the
                       negate/add and the two stack stores; `0x80000 -
                       mDealIndex * 0x10000` is 0x6e4. */
                    dealY = (int)(0 - (mDealIndex << 16)) + 0x80000;
                    dealPos.x = 0x20000;
                    dealPos.y = dealY;
                    RouletteRacer_AimAt(&mRacers[mDealIndex], &dealPos);
                    mDealIndex += 1;
                    mPhaseTimer = 8;
                    Mg_LoseCredits(1);
                    Sound::PlayBank2_2D(0x14d);
                } else {
                    for (int i = 0; i < mRacerCount; i++)
                        mRacers[i].state = 1;
                    mPhaseTimer = 600;
                    mDealer.PlayIdle();
                    mPhase += 1;
                    mDealIndex = 0;
                    Sound::PlayBank2_2D(0x15b);
                }
            }
        }
        break;
    case 2: {
        int timer = mPhaseTimer;
        if (timer % 60 == 0 && timer > 0 && timer <= 180) {
            Sound::PlayBank2_2D(0xa6);
        }
        mPhaseTimer -= 1;
        if (mPhaseTimer == 0) {
            {
                short tileType;
                for (int i = 0; i < mRacerCount; i++) {
                    mRacers[i].tile =
                        Roulette_TileAt(mRacers[i].target.x >> 12, mRacers[i].target.y >> 12);
                    tileType = mRacers[i].tile;
                    if (Roulette_IsPairTile(tileType) || Roulette_IsQuadTile(tileType)) {
                        RouletteRacer_SetVelocityToward(&mRacers[i], &sRouletteTiles[tileType],
                                                        0x100);
                    } else {
                        RouletteRacer_MoveToTile(&mRacers[i], tileType);
                    }
                }
            }
            mDealIndex = 0;
            mCameraPreset += 1;
            mPhase += 1;
            mBoard.mBraking = 1;
            mPhaseTimer = 1;
            Sound::PlayBank2_2D(0x15a);
            {
                int sounded = 0;
                for (int j = 0; j < mRacerCount; j++) {
                    if (mRacers[j].tile == 0x25) {
                        RouletteRacer_Init(&mRacers[j]);
                        if (sounded == 0) {
                            Sound::PlayBank2_2D(0x15c);
                            sounded = 1;
                        }
                    } else {
                        mRacers[j].state = 3;
                        mTargetScore += 1;
                    }
                }
                Mg_SaveRecordPair(mRacerCount - mTargetScore + SCENE_BONUS, 0);
            }
        }
        break;
    }
    case 3: {
        if (IsSpinStopped(mBoard)) {
            mPromptEnabled = 0;
            short wait = mPhaseTimer;
            mPhaseTimer -= 1;
            if (wait == 0) {
                int tile = mBoard.mStopTile;
                mScore = 0;
                for (int j = 0; j < mRacerCount; j++) {
                    int payout = RouletteRacer_GetPayout(&mRacers[j], tile);
                    if (payout == 2) {
                        RouletteStrip_AddRacer((RouletteStrip *)mMeter[3], &mRacers[j]);
                    } else if (payout == 3) {
                        RouletteStrip_AddRacer((RouletteStrip *)mMeter[2], &mRacers[j]);
                    } else if (payout == 6) {
                        RouletteStrip_AddRacer((RouletteStrip *)mMeter[1], &mRacers[j]);
                    } else if (payout == 0xc) {
                        RouletteStrip_AddRacer((RouletteStrip *)mMeter[0], &mRacers[j]);
                    }
                    mScore += payout;
                }
                Mg_SaveRecordPair(mScore + SCENE_BONUS, 0);
                unk_53f4 = 0;
                mDealIndex = 0;
                mPhaseTimer = 90;
                mPhase += 1;
            }
        }
        break;
    }
    case 4: {
        mPhaseTimer -= 1;
        if (mPhaseTimer == 0) {
            short target = mTargetScore;
            short score = mScore;
            if (score > target) {
                mDealer.PlayWin();
                Mg_SetSharedState(MG_STATE_WIN);
            } else if (score < target) {
                mDealer.PlayLose();
                Mg_SetSharedState(MG_STATE_LOSE);
            } else {
                Mg_SetSharedState(MG_STATE_TIE);
            }
            mCameraPreset = 0;
            mPhase += 1;
        }
        break;
    }
    }

    for (int n = 0; n < mRacerCount; n++)
        RouletteRacer_Update(&mRacers[n]);
    for (int n = 0; n < mRacerCount; n++)
        RouletteRacer_CheckLandingB(&mRacers[n]);
    RouletteBoard_Update(&mBoard);
    mDealer.Update();
    MgCoins_Update();
    return 1;
}

/* A tail-call veneer to RouletteResults_Draw. */
void Roulette_DrawResultsThunk(dScMgRoulette_c *) {
    RouletteResults_Draw();
}

/* Draws the racers back to front, the cursor on the selected tile, the
   countdown (its volume ramps over the last 3 seconds), and moves the camera
   to the current preset. */
s32 dScMgRoulette_c::Render() {
    DrawCredits(0xc, 0xc, 0);
    MgCoins_Draw();

    {
        int i = mRacerCount - 1;
        for (; i >= 0; i--)
            RouletteRacer_Draw(&mRacers[i]);
    }

    Roulette_DrawResultsThunk(this);

    {
        if (IsSpinStopped(mBoard)) {
            if (mPhase < 8) {
                if (gGlobalTimer & 8) {
                    s16 idx = mBoard.mStopTile;
                    Hud_RenderSprite(data_ov006_02138c18, sRouletteTiles[idx].x >> 12,
                                     sRouletteTiles[idx].y >> 12, -1, 1);
                }
            }
        }
    }

    if (mPhase == 2) {
        int timer = mPhaseTimer;
        if (timer <= 180) {
            int frames = timer + 59;
            s16 rem = frames % 60;
            int seconds = frames / 60;
            int vol = rem * 0x88 + 0x1000;
            if (vol > 0x2000)
                vol = 0x2000;
            Mg_DrawNumberRotated(0x80, 0x60, seconds, 1, -1, FX_Inv(vol), 0);
        }
    }

    {
        s16 preset = mCameraPreset;
        if (preset != 0) {
            int off = preset * 0xc;
            s16 angle = *(s16 *)(data_ov006_0213e2e0 + preset * 2);
            {
                int d1 = *(int *)(data_ov006_0213e354 + off);
                int b1 = *(int *)(data_ov006_0213e350 + off);
                int a1 = *(int *)(data_ov006_0213e34c + off);
                mCamera.mPos.x = a1;
                mCamera.mPos.y = b1;
                mCamera.mPos.z = d1;
            }
            {
                int f2 = *(int *)(data_ov006_0213e378 + off);
                int e2 = *(int *)(data_ov006_0213e374 + off);
                int d2 = *(int *)(data_ov006_0213e370 + off);
                mCamera.mLookAt.x = d2;
                mCamera.mLookAt.y = e2;
                mCamera.mLookAt.z = f2;
            }
            mCamera.mFovAngle = angle;
            Camera_UpdateMatrices(&mCamera);
        } else {
            Camera_InitDealerView(&mCamera);
        }
        if (preset != 0)
            RouletteBoard_Draw(&mBoard);
        else
            mDealer.Draw();
    }

    return 1;
}

/* Frees the slider's two model files. */
s32 dScMgRoulette_c::CleanupResources() {
    RouletteBoard_FreeModels(&mBoard);
    return 1;
}

/* Runs the end of the round, phases 5 to 9. Returns 1 when it is done. */
int dScMgRoulette_c::CanEndState(int /* mode */) {

    switch (mPhase) {
    case 5:
        FreeGfxSlotsById(0x1d);
        if (RouletteResults_Tick() != 0)
            (mPhase)++;
        break;
    case 6:
        if (mDealer.IsIdle() != 0) {
            mPhaseTimer = 60;
            mDealIndex = 0;
            (mPhase)++;
        }
        break;
    case 7:
        (mPhaseTimer)--;
        if (mPhaseTimer == 0) {
            if (mScore != 0)
                MgCoins_StartPayout(mScore);
            (mPhase)++;
        }
        break;
    case 8:
        (mPhase)++;
        /* fall through */
    case 9:
    default:
        if (gMgCoinsStatus <= 1)
            return 1;
        break;
    }
    return 0;
}

/* Resets the round: the dealer, the racers, the score and the board, with
   one racer per bonus the scene holds, up to five. InitResources calls it
   with -1. */
void dScMgRoulette_c::StartRound(int /* arg */) {

    int i;
    RouletteRacer *racer;
    int count;

    RouletteStrip_ResetAll();
    mDealer.StartSwap();

    mScore = 0;
    mPhaseTimer = 10;

    racer = mRacers;
    for (i = 0; i < 5; i++) {
        RouletteRacer_PlaceAtStart(racer);
        racer++;
    }

    mDealIndex = 0;
    mTargetScore = 0;
    count = 0;
    if (gMgScene != 0)
        count = gMgScene->mCredits;
    if (count >= 5)
        count = 5;
    mRacerCount = count;

    RouletteBoard_StartSpin(&mBoard);

    sRouletteLandedRacer = 0;
    mCameraPreset = 0;
    unk_53e0 = 0x100;
    unk_53ea = 0;
    unk_53ec = 0;
    unk_53ed = 0;
    unk_53ee = 0;
    unk_53ef = 0;
    unk_53f0 = 0;
    mPhase = 1;

    MgCoins_Reset();
    gMgCoinsShowDelta = 1;
}

void RouletteRacer_AimAt(RouletteRacer *racer, Vector2 *target) {
    racer->home.x = target->x;
    racer->home.y = target->y;
    RouletteRacer_SetVelocityToward(racer, target, 0x80);
}

void RouletteRacer_SetVelocityToward(RouletteRacer *racer, Vector2 *target, int scale) {
    Vector2 delta;
    Vector2 step;
    racer->target.x = target->x;
    racer->target.y = target->y;
    delta.SetDiff(&racer->target, &racer->pos);
    step.SetScaled(&delta, scale);
    racer->step.x = step.x;
    racer->step.y = step.y;
    if (racer->step.x < 0)
        racer->step.x = -racer->step.x;
    if (racer->step.y < 0)
        racer->step.y = -racer->step.y;
}

void RouletteRacer_SetTarget(RouletteRacer *racer, Vector2 *target) {
    Vector2 delta;
    racer->target.x = target->x;
    racer->target.y = target->y;
    delta.SetDiff(&racer->target, &racer->pos);
    racer->step.x = delta.x;
    racer->step.y = delta.y;
    if (racer->step.Normalize()) {
        racer->step.Scale(0x18000);
    }
    if (racer->step.x < 0)
        racer->step.x = -racer->step.x;
    if (racer->step.y < 0)
        racer->step.y = -racer->step.y;
}

/* Clamps the racer's target into a box round the tile's centre and slides
   it there: tiles 0x23 and 0x24 get the box to their right, tiles up to 0xb
   one centred on them; any other tile leaves the racer alone. */
void RouletteRacer_MoveToTile(RouletteRacer *racer, int tile) {
    Vector2 goal;
    goal.x = racer->target.x;
    goal.y = racer->target.y;
    if ((unsigned short)(short)(tile - 0x23) <= 1) {
        Vector2 centre = sRouletteTiles[tile];
        int lo = centre.x + 0x8000;
        int hi = centre.x + 0x18000;
        if (goal.x >= lo) {
            if (goal.x <= hi)
                hi = goal.x;
            lo = hi;
        }
        goal.x = lo;
        lo = centre.y - 0x20000;
        hi = centre.y + 0x20000;
        if (goal.y >= lo) {
            if (goal.y <= hi)
                hi = goal.y;
            lo = hi;
        }
        goal.y = lo;
        RouletteRacer_SetVelocityToward(racer, &goal, 0x100);
        return;
    }
    if (!Roulette_IsSingleTile(racer->tile))
        return;
    Vector2 centre = sRouletteTiles[tile];
    int lo = centre.x - 0x10000;
    int hi = centre.x + 0x10000;
    if (goal.x >= lo) {
        if (goal.x <= hi)
            hi = goal.x;
        lo = hi;
    }
    goal.x = lo;
    lo = centre.y - 0xc000;
    hi = centre.y + 0xc000;
    if (goal.y >= lo) {
        if (goal.y <= hi)
            hi = goal.y;
        lo = hi;
    }
    goal.y = lo;
    RouletteRacer_SetVelocityToward(racer, &goal, 0x100);
}

/* First call builds the goal at (0xc000, 0xc000) and registers ~Vector2. */
void RouletteRacer_Init(RouletteRacer *racer) {
    static Vector2 sRouletteRacerGoal(0xc000, 0xc000);
    RouletteRacer_SetVelocityToward(racer, &sRouletteRacerGoal, 0x80);
    racer->state = 7;
}

void RouletteRacer_PlaceAtStart(RouletteRacer *racer) {
    racer->pos.x = 0xc000;
    racer->pos.y = 0xc000;
    racer->target.x = racer->pos.x;
    racer->target.y = racer->pos.y;
    racer->step.x = 0;
    racer->step.y = 0;
    racer->state = 6;
    racer->tile = 0x25;
    racer->payout = 0;
    racer->priority = 1;
}

void RouletteRacer_Release(RouletteRacer *racer) {
    racer->tile = 0x25;
    racer->state = 1;
    RouletteRacer_SetVelocityToward(racer, &racer->home, 0x100);
}

void RouletteRacer_Update(RouletteRacer *racer) {
    u8 state;
    s16 type;

    state = racer->state;
    if (state == 0 || state == 3) {
        ApproachLinear(racer->pos.x, racer->target.x, racer->step.x);
        ApproachLinear(racer->pos.y, racer->target.y, racer->step.y);
    }

    state = racer->state;
    if (state == 1) {
        RouletteRacer_CheckLandingA(racer);
        ApproachLinear(racer->pos.x, racer->target.x, racer->step.x);
        ApproachLinear(racer->pos.y, racer->target.y, racer->step.y);
    } else if (state == 7) {
        Vector2 out;
        ApproachLinear(racer->pos.x, racer->target.x, racer->step.x);
        ApproachLinear(racer->pos.y, racer->target.y, racer->step.y);
        out.SetDiff(&racer->target, &racer->pos);
        if (out.x != 0)
            return;
        if (out.y != 0)
            return;
        racer->state = 6;
        Mg_GainCredits(1);
    } else if (state == 4) {
        Vector2 out;
        ApproachLinear(racer->pos.x, racer->target.x, racer->step.x);
        ApproachLinear(racer->pos.y, racer->target.y, racer->step.y);
        out.SetDiff(&racer->target, &racer->pos);
        if (out.x != 0)
            return;
        if (out.y == 0) {
            racer->hop = 0x14;
            racer->state = 5;
        }
    } else if (state == 5) {
        s32 d;
        s32 q;
        d = sMgCoinRiseFrames;
        q = -((racer->hop - (d >> 1)) << 12) / d - 0x600;
        racer->pos.y += (s32)((((s64)q << 14) + 0x800) >> 12);
        racer->hop -= 1;
        if (racer->hop == 0)
            racer->state = 6;
    } else if (state == 2) {
        Vector2 vec;
        u8 idx = gActivePlayerSlot;
        if (gTouchInfo[idx].held != 0) {
            vec.x = gTouchInfo[idx].x << 12;
            vec.y = gTouchInfo[idx].y << 12;
            RouletteRacer_SetTarget(racer, &vec);
        } else {
            type = Roulette_TileAt(racer->target.x >> 12, racer->target.y >> 12);
            racer->tile = type;
            if (type != 0x25) {
                type = racer->tile;
                if (Roulette_IsPairTile(type) || Roulette_IsQuadTile(type))
                    RouletteRacer_SetVelocityToward(racer, &sRouletteTiles[type], 0x100);
                else
                    RouletteRacer_MoveToTile(racer, type);
                Sound::PlayBank2_2D(0x15e);
            } else {
                Sound::PlayBank2_2D(0x15f);
                RouletteRacer_Release(racer);
            }
            sRouletteLandedRacer = 0;
            racer->state = 1;
        }
        ApproachLinear(racer->pos.x, racer->target.x, racer->step.x);
        ApproachLinear(racer->pos.y, racer->target.y, racer->step.y);
    }
}

int RouletteRacer_CheckLandingA(RouletteRacer *racer) {
    int idx;
    int flag;
    int dx;
    int dy;
    if (sRouletteLandedRacer != 0) {
        return 0;
    }
    idx = gActivePlayerSlot;
    flag = 0;
    if (gTouchInfo[idx].held) {
        if (gTouchInfo[idx].edge != 0) {
            flag = 1;
        }
    }
    if (flag == 0) {
        return 0;
    }
    idx = gActivePlayerSlot;
    dx = (racer->pos.x >> 0xc) - gTouchInfo[idx].x;
    dy = (racer->pos.y >> 0xc) - gTouchInfo[idx].y;
    if ((((dx >= (-8)) && (dx < 8)) && (dy >= (-8))) && (dy < 8)) {
        Sound::PlayBank2_2D(0x15d);
        sRouletteLandedRacer = (void *)racer;
        racer->state = 2;
        racer->grabX = dx << 0xc;
        racer->grabY = dy << 0xc;
        return 1;
    }
    return 0;
}

void RouletteRacer_CheckLandingB(RouletteRacer *racer) {
    int idx;
    int flag;
    int dx;
    int dy;
    int px, py, touchX, touchY;
    s16 tile;
    if (sRouletteLandedRacer != 0)
        return;
    idx = gActivePlayerSlot;
    flag = 0;
    if (gTouchInfo[idx].held) {
        if (gTouchInfo[idx].edge != 0) {
            flag = 1;
        }
    }
    if (flag == 0)
        return;
    if (racer->state != 1)
        return;
    idx = gActivePlayerSlot;
    px = racer->pos.x;
    py = racer->pos.y;
    touchX = gTouchInfo[idx].x;
    tile = racer->tile;
    px >>= 12;
    touchY = gTouchInfo[idx].y;
    py >>= 12;
    dx = px - touchX;
    dy = py - touchY;
    if (tile != 0x25)
        return;
    if (Roulette_TileAt(touchX, touchY) == 0x25)
        return;
    Sound::PlayBank2_2D(0x15d);
    sRouletteLandedRacer = (void *)racer;
    racer->state = 2;
    racer->grabX = dx << 12;
    racer->grabY = dy << 12;
}

void RouletteRacer_Draw(RouletteRacer *racer) {
    if (racer->state == 6)
        return;
    RenderOamBothScreens(sRouletteRacerSprites, racer->pos.x >> 0xc, racer->pos.y >> 0xc, -1,
                         racer->priority, 0);
    racer->priority = 1;
}

/* The 0x23 case tests `tile < 6`, the opposite of the case beside it, and
   the two share one `payout = 2`. */
int RouletteRacer_GetPayout(RouletteRacer *racer, int tile) {
    int landed = racer->tile;
    int payout = 0;

    if (Roulette_IsSingleTile(landed)) {
        if (landed == tile)
            payout = 0xc;
    } else if (Roulette_IsPairTile(landed)) {
        if (tile == sRoulettePairNumbers[landed - 0xc][0] ||
            tile == sRoulettePairNumbers[landed - 0xc][1])
            payout = 6;
    } else if (Roulette_IsQuadTile(landed)) {
        if (tile == sRouletteQuadNumbers[landed - 0x1d][0] ||
            tile == sRouletteQuadNumbers[landed - 0x1d][1] ||
            tile == sRouletteQuadNumbers[landed - 0x1d][2] ||
            tile == sRouletteQuadNumbers[landed - 0x1d][3])
            payout = 3;
    } else if ((landed == 0x23 && tile < 6) || (landed == 0x24 && tile >= 6)) {
        payout = 2;
    }
    racer->payout = payout;
    return payout;
}

short Roulette_TileAt(int x, int y) {
    short tile = 0x25;

    if (x > sRouletteTileBounds[0] && x <= sRouletteTileBounds[1]) {
        if (y > 0x10 && y <= 0x60) {
            tile = 0x23;
        } else if (y > 0x60 && y <= 0xb0) {
            tile = 0x24;
        }
    } else if (x > sRouletteTileBounds[1] && x <= sRouletteTileBounds[2]) {
        if (y > sRouletteRowEdgesY[0] && y <= sRouletteRowEdgesY[1]) {
            tile = 0;
        } else if (y > sRouletteRowEdgesY[1] && y <= sRouletteRowEdgesY[2]) {
            tile = 0x14;
        } else if (y > sRouletteRowEdgesY[2] && y <= sRouletteRowEdgesY[3]) {
            tile = 3;
        } else if (y > sRouletteRowEdgesY[3] && y <= sRouletteRowEdgesY[4]) {
            tile = 0x17;
        } else if (y > sRouletteRowEdgesY[4] && y <= sRouletteRowEdgesY[5]) {
            tile = 6;
        } else if (y > sRouletteRowEdgesY[5] && y <= sRouletteRowEdgesY[6]) {
            tile = 0x1a;
        } else if (y > sRouletteRowEdgesY[6] && y <= sRouletteRowEdgesY[7]) {
            tile = 9;
        }
    } else if (x > sRouletteTileBounds[2] && x <= sRouletteTileBounds[3]) {
        if (y > sRouletteRowEdgesY[0] && y <= sRouletteRowEdgesY[1]) {
            tile = 0xc;
        } else if (y > sRouletteRowEdgesY[1] && y <= sRouletteRowEdgesY[2]) {
            tile = 0x1d;
        } else if (y > sRouletteRowEdgesY[2] && y <= sRouletteRowEdgesY[3]) {
            tile = 0xe;
        } else if (y > sRouletteRowEdgesY[3] && y <= sRouletteRowEdgesY[4]) {
            tile = 0x1f;
        } else if (y > sRouletteRowEdgesY[4] && y <= sRouletteRowEdgesY[5]) {
            tile = 0x10;
        } else if (y > sRouletteRowEdgesY[5] && y <= sRouletteRowEdgesY[6]) {
            tile = 0x21;
        } else if (y > sRouletteRowEdgesY[6] && y <= sRouletteRowEdgesY[7]) {
            tile = 0x12;
        }
    } else if (x > sRouletteTileBounds[3] && x <= sRouletteTileBounds[4]) {
        if (y > sRouletteRowEdgesY[0] && y <= sRouletteRowEdgesY[1]) {
            tile = 1;
        } else if (y > sRouletteRowEdgesY[1] && y <= sRouletteRowEdgesY[2]) {
            tile = 0x15;
        } else if (y > sRouletteRowEdgesY[2] && y <= sRouletteRowEdgesY[3]) {
            tile = 4;
        } else if (y > sRouletteRowEdgesY[3] && y <= sRouletteRowEdgesY[4]) {
            tile = 0x18;
        } else if (y > sRouletteRowEdgesY[4] && y <= sRouletteRowEdgesY[5]) {
            tile = 7;
        } else if (y > sRouletteRowEdgesY[5] && y <= sRouletteRowEdgesY[6]) {
            tile = 0x1b;
        } else if (y > sRouletteRowEdgesY[6] && y <= sRouletteRowEdgesY[7]) {
            tile = 0xa;
        }
    } else if (x > sRouletteTileBounds[4] && x <= sRouletteTileBounds[5]) {
        if (y > sRouletteRowEdgesY[0] && y <= sRouletteRowEdgesY[1]) {
            tile = 0xd;
        } else if (y > sRouletteRowEdgesY[1] && y <= sRouletteRowEdgesY[2]) {
            tile = 0x1e;
        } else if (y > sRouletteRowEdgesY[2] && y <= sRouletteRowEdgesY[3]) {
            tile = 0xf;
        } else if (y > sRouletteRowEdgesY[3] && y <= sRouletteRowEdgesY[4]) {
            tile = 0x20;
        } else if (y > sRouletteRowEdgesY[4] && y <= sRouletteRowEdgesY[5]) {
            tile = 0x11;
        } else if (y > sRouletteRowEdgesY[5] && y <= sRouletteRowEdgesY[6]) {
            tile = 0x22;
        } else if (y > sRouletteRowEdgesY[6] && y <= sRouletteRowEdgesY[7]) {
            tile = 0x13;
        }
    } else if (x > sRouletteTileBounds[5] && x <= sRouletteTileBounds[6]) {
        if (y > sRouletteRowEdgesY[0] && y <= sRouletteRowEdgesY[1]) {
            tile = 2;
        } else if (y > sRouletteRowEdgesY[1] && y <= sRouletteRowEdgesY[2]) {
            tile = 0x16;
        } else if (y > sRouletteRowEdgesY[2] && y <= sRouletteRowEdgesY[3]) {
            tile = 5;
        } else if (y > sRouletteRowEdgesY[3] && y <= sRouletteRowEdgesY[4]) {
            tile = 0x19;
        } else if (y > sRouletteRowEdgesY[4] && y <= sRouletteRowEdgesY[5]) {
            tile = 8;
        } else if (y > sRouletteRowEdgesY[5] && y <= sRouletteRowEdgesY[6]) {
            tile = 0x1c;
        } else if (y > sRouletteRowEdgesY[6] && y <= sRouletteRowEdgesY[7]) {
            tile = 0xb;
        }
    }
    return tile;
}

int RouletteBoard_LoadModels(RouletteBoard *board) {
    board->mWheelFile = (BMD_File *)Ov004_LoadFile(0x21d);
    board->mBallFile = (BMD_File *)Ov004_LoadFile(0x21e);
    dExtSimpleModel_c::UpdateFileOffsets(*board->mWheelFile);
    dExtSimpleModel_c::UpdateFileOffsets(*board->mBallFile);
    if (board->mWheel.SetFile(board->mWheelFile, 1, -1) == 0)
        return 0;
    if (board->mBall.SetFile(board->mBallFile, 1, -1) == 0)
        return 0;
    board->mRollSound = 0;
    board->mRollSoundHandle = 0;
    return 1;
}

int RouletteBoard_FreeModels(RouletteBoard *res) {
    if (res->mWheelFile)
        Ov004_Deallocate(res->mWheelFile);
    if (res->mBallFile)
        Ov004_Deallocate(res->mBallFile);
    return 1;
}

void RouletteBoard_StartSpin(RouletteBoard *board) {
    board->mBallRadius = 0x4200;
    board->mBallRadiusVel = 0;
    board->mOrbitAngle = 0;
    board->mBoardAngle = 0;
    board->mAngleStep = 0x400;
    board->mBoardSpin = -0x200;
    board->mSpinSpeed = RAND_FX() + 0x2000;
    board->mBraking = 0;
    RouletteBoard_SetStateSpin(board);
}

void RouletteBoard_SetStateSpin(RouletteBoard *board) {
    board->mState = &RouletteBoard::StateSpin;
}

void RouletteBoard::StateSpin() {
    int spin = mSpinSpeed;
    int pull = FX_Div(FX_MUL(spin, spin), mBallRadius) - 0xc00;

    spin = mSpinSpeed;
    int scaled = FX_MUL(spin, 0x500);
    int step = FX_Div(scaled, mBallRadius);
    mAngleStep = (s16)step;

    mOrbitAngle += mAngleStep;

    mBallRadiusVel = (int)(((s64)mBallRadiusVel * 0xfe0 + 0x800) >> 12);

    mBallRadiusVel += pull;
    mBallRadius += mBallRadiusVel;

    int radius = mBallRadius;
    if (radius > 0x4200) {
        radius = 0x4200;
        mBallRadius = radius;
        mBallRadiusVel = 0;
    } else if (radius < 0x2c00) {
        ApproachLinear(mSpinSpeed, 0xfffff667, 0x28);
        RouletteBoard_StartSlowdown(this);
    } else {
        if (mRollSound == 1) {
            mRollSoundHandle = 0;
            mRollSound = 2;
        }
    }

    if (mBraking != 0) {
        ApproachLinear(mSpinSpeed, 0, 0x10);
    }

    u16 angle = mOrbitAngle;
    int dist = mBallRadius;
    int idx = angle >> 4;
    s16 val1 = FX_CosIdx(idx);
    s16 val0 = FX_SinIdx(idx);

    Vector3 ballPos;
    ballPos.x = FX_MUL(dist, val1);
    ballPos.y = FX_MUL(dist, 0x400) + 0x780;
    ballPos.z = FX_MUL(dist, val0);
    Matrix4x3_ApplyInPlaceToTranslation(&gScratchMtx, ballPos.x, ballPos.y, ballPos.z);

    mBall.mat4x3 = gScratchMtx;
}

void RouletteBoard_StartSlowdown(RouletteBoard *board) {
    board->mSpinSpeed += 0x140;
    board->mSlowBias = -board->mBoardAngle;
    board->mState = &RouletteBoard::StateSlow;
}

void RouletteBoard::StateSlow() {
    int spinAbs;
    int pull;
    short sum;
    ShortTbl12 stops;
    short diff;
    short idx;
    int extra;
    int angidx;
    short t0, t1;
    int x, y, z;
    Vector3 ballPos;

    spinAbs = mSpinSpeed - 0x140;
    if (spinAbs < 0)
        spinAbs = -spinAbs;
    pull = FX_Div(FX_MUL(spinAbs, spinAbs), mBallRadius) - 0xc00;

    mAngleStep = FX_Div(FX_MUL(mSpinSpeed, 0x500), mBallRadius);

    mOrbitAngle += mAngleStep;

    mBallRadiusVel = FX_MUL(mBallRadiusVel, 0x600);
    mBallRadiusVel += pull;
    mBallRadius += mBallRadiusVel;

    if (mBallRadius > 0x2c00) {
        mBallRadius = 0x2c00;
        mBallRadiusVel = 0;
    } else if (mBallRadius < 0x1600) {
        mBallRadius = 0x1600;
        mBallRadiusVel = 0;
    }

    sum = mOrbitAngle + mSlowBias;

    stops = sRouletteSlowStops;

    for (idx = 0; idx < 12; idx++) {
        short ad;
        diff = sum - stops.v[idx];
        ad = diff < 0 ? (short)(-diff) : diff;
        if (ad < 0xaab)
            break;
    }

    mStopTile = sRouletteStopTiles[idx];

    extra = 0;
    if (mBallRadius < 0x2000) {
        if (diff < -0x400 && (diff - mAngleStep) >= -0x400) {
            mOrbitAngle = (stops.v[idx] - 0x400) - mSlowBias;
            mSpinSpeed = -FX_MUL(mSpinSpeed, 0xf00);
            ApproachLinear(mSpinSpeed, 0xfffff667, 0x30);
            if (mRollSound != 0) {
                Sound::PlayBank2_2D(0x159);
                mRollSound = 0;
            }
        } else if (diff > 0x400 && (diff - mAngleStep) <= 0x400) {
            mOrbitAngle = (stops.v[idx] + 0x400) - mSlowBias;
            mSpinSpeed = -FX_MUL(mSpinSpeed, 0xe00);
            if (mRollSound != 0) {
                Sound::PlayBank2_2D(0x159);
                mRollSound = 0;
            }
        } else {
            if (diff < 0)
                diff = -diff;
            if (diff > 0x400) {
                mBallRadius = 0x2000;
                mBallRadiusVel = 0;
            }
        }
        extra = FX_MUL(mBallRadius - 0x2000, 0x100);
    }

    ApproachLinear(mSpinSpeed, 0, 0x30);

    angidx = ((unsigned short)(sum + mBoardAngle)) >> 4;
    t0 = FX_CosIdx(angidx);
    t1 = FX_SinIdx(angidx);

    x = FX_MUL(mBallRadius, t0);
    y = FX_MUL(mBallRadius, 0x400) + 0x780 + extra;
    z = FX_MUL(mBallRadius, t1);
    ballPos.x = x;
    ballPos.y = y;
    ballPos.z = z;
    Matrix4x3_ApplyInPlaceToTranslation(&gScratchMtx, ballPos.x, ballPos.y, ballPos.z);

    mBall.mat4x3 = gScratchMtx;
}

void RouletteBoard_Update(RouletteBoard *c) {
    c->mBoardAngle += c->mBoardSpin;
    c->mWheel.data.bones[2].rotX = -c->mBoardAngle;
    c->mWheel.UpdateVerts();
    Matrix4x3_FromTranslation(&gScratchMtx, 0, 0, 0);
    c->mWheel.mat4x3 = gScratchMtx;
    (c->*(c->mState))();
    {
        short s = c->mRollSound;
        if (s == 0)
            return;
        if (s == 2)
            c->mRollSoundHandle = Sound_PlayIfNotActive(c->mRollSoundHandle, 2, 0x158, 0);
        else
            c->mRollSoundHandle = Sound_PlayIfNotActive(c->mRollSoundHandle, 2, 0x157, 0);
    }
}

void RouletteBoard_Draw(RouletteBoard *board) {
    board->mWheel.Render(0);
    board->mBall.Render(0);
}

void RouletteStrip_Reset(RouletteStrip *strip) {
    int i;
    for (i = 0; i < 5; i++)
        strip->racers[i] = 0;
    strip->payoutIndex = 4;
    strip->count = 0;
}

void RouletteStrip_AddRacer(RouletteStrip *strip, RouletteRacer *racer) {
    int i;
    strip->count += 1;
    for (i = 0; i < 5; i++) {
        if (strip->racers[i] == 0) {
            strip->racers[i] = racer;
            return;
        }
    }
}

void RouletteStrip_Draw(RouletteStrip *strip, int y) {
    int idx = GetGameLanguage();
    OamAttr *p = sRouletteTextSpritesByLanguage[idx][20];
    Hud_RenderSprite(p, 0xc, y, -1, -1);

    Mg_DrawBigNumber(0x1e, y, sRoulettePayoutMultipliers[strip->payoutIndex], 0, -1, 2, 0);

    {
        int b = y + 0x10;
        RenderOamBothScreens(sRouletteRacerSprites, 32, b, -1, 1, 0);
        Mg_DrawBigNumber(0x2e, b, strip->count, 0, -1, 1, 0);
    }
}

void RouletteStrip_DrawRacers(RouletteStrip *strip) {
    int i;
    for (i = 0; i < 5; i++) {
        RouletteRacer *racer = strip->racers[i];
        int tile, frame, payoutIndex, x, y;
        if (racer == 0)
            return;
        racer->priority = 0;
        payoutIndex = strip->payoutIndex;
        tile = racer->tile;
        frame = sRouletteStripSpriteBase[payoutIndex];
        if (gGlobalTimer & 8)
            frame++;
        if (tile >= 0xc && tile <= 0x13)
            frame += 2;
        x = sRouletteTiles[tile].x >> 12;
        y = sRouletteTiles[tile].y >> 12;
        if (payoutIndex == 3)
            x += 0x58;
        Hud_RenderSprite(sRouletteStripSprites[frame], x, y, -1, -1);
    }
}

void RouletteStrip_LinkAll(char *p) {
    int i;
    for (i = 0; i < 4; i++) {
        sRouletteStrips[i] = (RouletteStrip *)p;
        p += 0x18;
    }
}

void RouletteStrip_ResetAll(void) {
    int i;
    for (i = 0; i < 4; i++) {
        RouletteStrip_Reset(sRouletteStrips[i]);
        sRouletteStrips[i]->payoutIndex = (short)i;
    }
    sRouletteResultIndex = -1;
    sRouletteResultsTimer = 0;
}

int RouletteResults_Tick(void) {
    if (ApproachLinear(sRouletteResultsTimer, 0, 1) != 0) {
        int idx;
        sRouletteResultIndex = sRouletteResultIndex + 1;
        idx = sRouletteResultIndex;
        sRouletteResultsTimer = 120;
        while (idx < 4) {
            if (sRouletteStrips[idx]->count != 0)
                break;
            sRouletteResultIndex = sRouletteResultIndex + 1;
            idx = sRouletteResultIndex;
        }
        if (idx < 4) {
            func_02012790(0x26);
        }
    }
    return sRouletteResultIndex >= 4;
}

void RouletteResults_Draw(void) {
    int n = sRouletteResultIndex;
    int y;
    int i;
    if (n < 0)
        return;
    n = n + 1;
    if (n > 4)
        n = 4;
    y = 0x28;
    for (i = 0; i < n; i++) {
        RouletteStrip *strip = sRouletteStrips[i];
        if (strip->count > 0) {
            RouletteStrip_Draw(strip, y);
            y += 0x24;
        }
    }
    if (sRouletteResultIndex >= 4)
        return;
    RouletteStrip_DrawRacers(sRouletteStrips[sRouletteResultIndex]);
}

/* Empty, like the constructor; out of line because __cxa_vec_cleanup takes
   its address. */
RouletteRacer::~RouletteRacer() {}

/* The destructor pair, D1 at 0x0210788c and D0 at 0x02107920, is not
   defined here. It is declared inline as the class's first member in
   dScMgRoulette_c.h: that is the only form that makes the compiler emit D1
   below D0 with no D2, as the cartridge has them. */
