//cpp
/* dMap_c -- the touch-screen minimap actor (ov002). It derives from dBase_c; the class
 * name is the cartridge's RTTI spelling (_ZTS6dMap_c at 0x0210c158, _ZTI6dMap_c
 * at 0x0210c168, _ZTV6dMap_c at 0x0210c1c0).
 *
 * One translation unit, twelve functions, 0x020f975c..0x020fb8f8: the
 * destructor pair, the two coordinate helpers FixTHIPaintingRoomPos and
 * UpdateLevelSpecific, the five fBase_c/dBase_c virtuals it overrides
 * (InitResources, CleanupResources, OnPendingDestroy, Render, Behavior), the
 * two minimap-space projection helpers (GetPosFromMinimapPos,
 * GetPosOnMinimap), and the MAP registry factory dMap_c_classInit at the
 * tail, written as `return new dMap_c();`. This is dMap_c's key-function TU, so the object also
 * carries the class's vtable and RTTI chain; the manifest licenses those
 * against their ROM homes (config/tu_manifest.d/ov002/dMap_c.json).
 *
 * leftovers:
 * - The camera's follow word is mTargetPlayer in dCamera_c.h, a dActor_c *;
 *   this TU reads it as the object the map follows.
 * - The player-list copy keeps an (int) launder on &o->mPos: the ROM
 *   forms the copy source with `add r, o, #0x5c` plus three offset loads;
 *   a plain `playerPos = o->mPos` uses [r8,#0x5c] addressing and shortens
 *   Behavior by 4 bytes. The focus copy already goes through a pointer
 *   local, so `&focus->mPos` needs no launder.
 * - GetPosFromMinimapPos and GetPosOnMinimap are static fx32 methods.
 */
#include "dMap_c.h"
#include "SpawnInfo.h"
#include "decl_common.h"
#include "types.h"
#include "nitro/fx/fx.h"
#include "nitro/fx/fx_trig.h"
#include "PlayerInput.h"
#include "private/controller_input.h"
#include "daPly_c.h"
#include "dActor_c.h"
#include "dCamera_c.h"
#include "dFdBrightness_c.h"
#include "SaveData.h"
#include "OAM.h"
#include "nitro/gx/g2.h"
#include "nitro/gx/gx.h"
#include "nitro/gx/gx_load.h"
#include "nitro/gx/gx_bgcnt.h"
#include "nitro/hw/registers.h"
#include "nitro/fx/fx_cp.h"
#include "math/CalcLib.h"

#pragma defer_codegen off
/* Codegen is deferred by default in mwccarm 2004/b56. With it off, .text is
 * emitted in SOURCE order, so this file is written in ascending ROM order.
 * Every member now builds under the default optimisation settings. */

struct Event {
    static int GetBit(unsigned int bit);
};

/* An icon is drawn when it lies within 16 pixels of the 256x192 screen. */
#define ICON_X_VISIBLE(x) ((u16)((x) + 0x10) < 0x120)
#define ICON_Y_VISIBLE(y) ((u16)((y) + 0x10) < 0xe0)

extern "C" {
extern signed char gCurrentSublevel;
extern u8 gCurrentStarId;
}

extern "C" int SublevelToLevel(int i);
int IsStarCollected(int level, int star);
extern "C" {
extern u8 gLevelClearActive;
extern u8 gGamePaused;
extern u8 gVsExitScreenActive;
extern u8 gLocalPlayerId;
extern u8 gLevelClearStep;
extern u8 gGameMode;
extern daPly_c *gPlayers[];
extern s8 gCurrentMinimapID;
/* Per star-marker slot: the marker type (4 = draw a red-coin icon instead). */
extern u8 gStarMarkerTypes[];
extern int gFrameStep;
/* Set by the red Bob-omb Buddy's red-coin hint (messages 0x15b..0x15f) until
   that talk ends: type-4 marker slots draw MM_RED_COIN. */
extern u8 gShowRedCoinMarkers;
/* Per cap slot: the cap icon is shown on the map (written by CapIconMgr's
   CapIconMgr_SetMapIconShown), and the character it shows (0 M, 1 L, 2 W). */
extern u8 gMapCapIconShown[];
extern u8 gMapCapIconCharacters[];
extern u8 data_0209d660;
extern s32 gGlobalTimer;
extern dFdBrightness_c *gSceneFader;
extern dCamera_c *gCamera;
extern u32 gNextActorUpdateMask;
extern u8 gCameraPressState[];
extern s8 gNextSublevel;
extern u8 gVsTimeUp;
extern u8 gVsExitingCourse;
extern ControllerInput data_0209f498[];
extern u8 gSubScreenLayers;
extern u8 gMapIntroRotating;
extern u8 gMapIntroZooming;
extern dActor_c *STAR_MARKERS[12];
extern int gMapCapIconActors[];
extern dActor_c *gSpikeBombs[];
extern dActor_c *gCastleKeyRabbit;
extern void SetSubBg2Offset(s32 a, s32 b);
}

/* gGameMode is 0 in the adventure (StartFile stores it), 1 in VS and 2 in
   the castle-fall cutscene. This int-returning predicate is what makes the
   ROM materialize 0/1 before testing it. */
static inline int IsGameMode(int mode) {
    return gGameMode == mode;
}

extern s32 GetMinimapID(dActor_c *actor, s32 arg);
extern s32 GetMinimapScale(s32 idx);
struct MinimapDesc;
extern void UpdateMinimap(MinimapDesc *a, u32 b, u32 c, u32 d, u32 e);
Vector3 *Vec3_DivScalarInPlace(Vector3 *v, int s);

/* The centre of the 256x192 touch screen, (128, 96) in 20.12 fixed point:
 * the screen point the minimap is drawn around. A file-scope Vector3 with a
 * non-trivial destructor, so mwcc emits __sinit_d_map.cpp to construct it
 * and register ~Vector3() (was the handwritten __sinit_ov002_0210804c). */
static Vector3 sMapScreenCenter(0x80000, 0, 0x60000);

/* The complete-object destructor: store this class's vptr and chain to
 * dBase_c's destructor. dMap_c adds no member with a destructor of its own,
 * so the body is empty and the compiler writes the whole thing.
 */
dMap_c::~dMap_c() {}
/* The deleting destructor has no text of its own: the single ~dMap_c() above
 * emits D1, D0 and D2 together, and D0 is D1 plus the inline operator
 * delete. The cartridge keeps D1 and D0 only; the manifest deadstrips D2.
 */

/*
 * Bends a position inside the THI painting room so the minimap draws it in the
 * right place -- the room's real geometry and its map are not the same shape.
 *
 * It only fires on one specific place: level 0x1d, sublevel 5, room 2. Three
 * guards in a row, and any of them failing leaves the position untouched.
 *
 * Two zones, split at p0.z, each anchored on its own reference point and
 * scaled DIFFERENTLY per axis -- the far zone's x scale is even computed from
 * how far past the anchor the point is (`0xc00 - depth/-0x2e60`), so the
 * correction stretches with distance rather than being a fixed factor.
 *
 * No `this`: the ROM keeps r0 (the Vector3) in r4 and clobbers r1 before any
 * use, so the only incoming pointer is the argument. See include/dMap_c.h.
 */
void dMap_c::FixTHIPaintingRoomPos(Vector3 &v_) {
    struct Vector3 *v = &v_;
    struct Vector3 p0, p1, out, out2;

    p0.x = 0xfee30000;
    p0.y = 0;
    p0.z = 0xff564000;
    p1.x = -0x1440000;
    p1.y = 0;
    p1.z = 0xff741000;

    if (SublevelToLevel(gCurrentSublevel) != 0x1d)
        return;
    if (gCurrentSublevel != 5)
        return;
    if (gCurrentMinimapID != 2)
        return;

    if (v->z <= p0.z) {
        int factor;
        Vec3_Sub(&out, v, &p0);
        factor = 0xc00 - (FX_Div(out.z, 0xffffd1a0) >> 12);
        v->x = p0.x + FX_MUL(out.x, factor);
        v->z = p0.z + FX_MUL(out.z, 0x200);
    } else {
        if (v->x > p1.x)
            return;
        Vec3_Sub(&out2, v, &p1);
        v->x = p1.x + FX_MUL(out2.x, 0x400);
        v->z = p1.z + FX_MUL(out2.z, 0xe00);
    }
}

/* Per-sublevel touch-ups to the minimap tilemaps. Each tile object is one
 * 32x32 screen block, the blocks stacked downward from just below BG3's
 * character base (InitResources), so a fixed patch position is a negative
 * offset from G2S_GetBG3CharPtr -- the screen base register itself moves
 * with the active minimap. Each case writes rows of consecutive u16 tile
 * numbers, and only when its condition holds (cases 7 and 8 also need
 * gCurrentStarId >= 2): a star collected, an event bit, or a bit in
 * gSaveBlock. */
void dMap_c::UpdateLevelSpecific() {
    int sublevel = gCurrentSublevel;
    switch (sublevel) {
    case 7: {
        u16 *p;
        u16 tile;
        int i;
        if (!IsStarCollected(SublevelToLevel(sublevel), 1))
            return;
        if (gCurrentStarId < 2)
            return;
        p = (u16 *)((char *)G2S_GetBG3CharPtr() - 0x734);
        tile = 0x39c;
        for (i = 0; i < 4; i++) {
            p[0] = tile;
            p[1] = tile + 1;
            p[2] = tile + 2;
            p[3] = tile + 3;
            p += 0x10;
            tile += 0x20;
        }
        break;
    }
    case 8: {
        u16 tile;
        int i;
        u16 *p;
        if (!IsStarCollected(SublevelToLevel(sublevel), 1))
            return;
        if (gCurrentStarId < 2)
            return;
        p = (u16 *)((char *)G2S_GetBG3CharPtr() - 0x6ea);
        tile = 0x35c;
        for (i = 0; i < 6; i++) {
            p[0] = tile;
            p[1] = tile + 1;
            p[2] = tile + 2;
            p[3] = tile + 3;
            p += 0x10;
            tile += 0x20;
        }
        break;
    }
    case 0x12: {
        u16 tile;
        int i;
        u16 *p;
        if (!(gSaveBlock.file.flags1 & 0x204))
            return;
        p = (u16 *)((char *)G2S_GetBG3CharPtr() - 0x748);
        tile = 0x35d;
        for (i = 0; i < 6; i++) {
            p[0] = tile;
            p[1] = tile + 1;
            p[2] = tile + 2;
            p += 0x10;
            tile += 0x20;
        }
        break;
    }
    case 1: {
        u16 tile;
        int i;
        u16 *p;
        if (!(gSaveBlock.file.flags2 & 0x80000))
            return;
        p = (u16 *)((char *)G2S_GetBG3CharPtr() - 0x73a);
        tile = 0x396;
        for (i = 0; i < 4; i++) {
            p[0] = tile;
            p[1] = tile + 1;
            p[2] = tile + 2;
            p[3] = tile + 3;
            p[4] = tile + 4;
            p[5] = tile + 5;
            p[6] = tile + 6;
            p[7] = tile + 7;
            p[8] = tile + 8;
            p[9] = tile + 9;
            p += 0x10;
            tile += 0x20;
        }
        break;
    }
    case 4: {
        u16 tile;
        int i;
        u16 *p;
        if (!(gSaveBlock.file.flags2 & 0x80000))
            return;
        p = (u16 *)((char *)G2S_GetBG3CharPtr() - 0x1ca4);
        tile = 0x38e;
        for (i = 0; i < 4; i++) {
            p[0] = tile;
            p[1] = tile + 1;
            p[2] = tile + 2;
            p[3] = tile + 3;
            p[4] = tile + 4;
            p[5] = tile + 5;
            p[6] = tile + 6;
            p[7] = tile + 7;
            p[8] = tile + 8;
            p[9] = tile + 9;
            p[10] = tile + 10;
            p[11] = tile + 11;
            p[12] = tile + 12;
            p[13] = tile + 13;
            p[14] = tile + 14;
            p[15] = tile + 15;
            p[16] = tile + 16;
            p[17] = tile + 17;
            p += 0x20;
            tile += 0x20;
        }
        break;
    }
    case 0x10: {
        u16 tile;
        int i;
        u16 *p;
        if (!Event::GetBit(0xe))
            return;
        p = (u16 *)((char *)G2S_GetBG3CharPtr() - 0x736);
        tile = 0x3de;
        for (i = 0; i < 2; i++) {
            p[0] = tile;
            p[1] = tile + 1;
            p += 0x10;
            tile += 0x20;
        }
        break;
    }
    case 0x18: {
        u16 tile;
        int i;
        u16 *p;
        if (!Event::GetBit(0xe))
            return;
        p = (u16 *)((char *)G2S_GetBG3CharPtr() - 0x752);
        tile = 0x3be;
        for (i = 0; i < 3; i++) {
            p[0] = tile;
            p[1] = tile + 1;
            p += 0x10;
            tile += 0x20;
        }
        break;
    }
    case 0x19: {
        u16 *p;
        if (!Event::GetBit(0xe))
            return;
        p = (u16 *)((int)G2S_GetBG3CharPtr() - 0x712);
        p[0] = 0x3fe;
        p[1] = 0x3ff;
        break;
    }
    }
}

/* dMap_c::CleanupResources() at 0x020f9e8c (ov002) -- vtable slot 3.
 * Returns VS_FAIL (1); the minimap holds no SharedFilePtr/heap resources
 * to release on death. dMap_c : dBase_c : fBase_c.
 */
s32 dMap_c::CleanupResources() {
    return 1;
}

/* dMap_c::OnPendingDestroy() at 0x020f9e94 (ov002) -- vtable slot 12.
 * Empty override; the minimap does nothing when marked for destruction.
 */
void dMap_c::OnPendingDestroy() {}

static inline int IsVsMode(void) {
    return gGameMode == 1;
}

int dMap_c::Render() {
    u8 flag20c = gLevelClearActive;
    u8 flag2c4 = gGamePaused;
    u8 flag294 = gVsExitScreenActive;
    int i;
    int j;
    u8 idx = gLocalPlayerId;

    if ((u8)(flag294 | (flag2c4 | flag20c)) == 0 ||
        !(gSaveBlock.file.flags2 & FILE_FLAGS2_INTRO_DONE) ||
        (flag20c != 0 && gLevelClearStep < 3)) {
        daPly_c *player = gPlayers[idx];
        if (IsVsMode()) {
            OAM::RenderSub(OAM::MM_VS_PLAYER_ICONS[player->param1 + idx * 4],
                           this->mPlayerIconX[idx], this->mPlayerIconY[idx], -1, 2);
            {
                u16 ang = this->mAngle + ((player->mAngle.y ^ 0xffff) + 0x8001);
                s16 cs = FX_CosIdx((u16)(s16)ang >> 4);
                this->mArrowMatrixA = (s16)FX_MUL(cs, this->mArrowScale);
                s16 sn = FX_SinIdx((u16)(s16)ang >> 4);
                this->mArrowMatrixB = (s16)FX_MUL(sn, this->mArrowScale);
                this->mArrowMatrixC = -this->mArrowMatrixB;
                this->mArrowMatrixD = this->mArrowMatrixA;
                OAM::Render(1, &OAM::MM_ARROW, this->mPlayerIconX[idx], this->mPlayerIconY[idx], -1,
                            2, this->mArrowScale, ang);
            }
            {
                for (i = 0, j = 0; i < 4; i++, j += 4) {
                    if (i != idx) {
                        int y = this->mPlayerIconY[i];
                        if (ICON_Y_VISIBLE(y)) {
                            int x = this->mPlayerIconX[i];
                            if (ICON_X_VISIBLE(x)) {
                                if (gCurrentMinimapID == this->mPlayerMapIDs[i]) {
                                    OAM::RenderSub(
                                        OAM::MM_VS_PLAYER_ICONS_S[j + gPlayers[i]->param1], x, y,
                                        -1, 2);
                                }
                            }
                        }
                    }
                }
            }
        } else {
            u16 flickerTimer = player->mTeleportTimer;
            /* While the timer is nonzero the icon is skipped on alternate
             * spans of 10. */
            if (flickerTimer == 0 || ((flickerTimer / 10) & 1) == 0) {
                if (this->mInIntroCutscene == 0) {
                    int icon;
                    if (player->HasNoCap() != 0)
                        icon = player->mCharacter * 4 + 3;
                    else
                        icon = player->param1 + player->mCharacter * 4;
                    OAM::RenderSub(OAM::MM_PLAYER_ICONS[icon], this->mPlayerIconX[idx],
                                   this->mPlayerIconY[idx], -1, 2);
                }
                if (gSaveBlock.file.flags2 & FILE_FLAGS2_INTRO_DONE) {
                    u8 s = this->mArrowType;
                    if (s != 0) {
                        u16 ang;
                        if (s == 1)
                            ang = (player->mAngle.y ^ 0xffff) + 0x8001;
                        else
                            ang = this->mAngle + ((player->mAngle.y ^ 0xffff) + 0x8001);
                        {
                            s16 cs = FX_CosIdx((u16)(s16)ang >> 4);
                            this->mArrowMatrixA = (s16)FX_MUL(cs, this->mArrowScale);
                            s16 sn = FX_SinIdx((u16)(s16)ang >> 4);
                            this->mArrowMatrixB = (s16)FX_MUL(sn, this->mArrowScale);
                            this->mArrowMatrixC = -this->mArrowMatrixB;
                            this->mArrowMatrixD = this->mArrowMatrixA;
                            OAM::Render(1, &OAM::MM_ARROW, this->mPlayerIconX[idx],
                                        this->mPlayerIconY[idx], -1, 2, this->mArrowScale, ang);
                        }
                    }
                }
            }
        }

        {
            u8 *p = gStarMarkerTypes;
            for (i = 0; i < 12; p++, i++) {
                s8 lvl = this->mStarMapIDs[i];
                if (lvl >= 0) {
                    if (*p != 4) {
                        if (gCurrentMinimapID == lvl) {
                            this->mStarIconAnimFrame[i] += gFrameStep;
                            if (this->mStarIconAnimFrame[i] >= 12)
                                this->mStarIconAnimFrame[i] = 0;
                            {
                                int flag = 0;
                                u8 k = *p;
                                if (k != 3) {
                                    if (this->mStarIconAnimFrame[i] % 12 > 4)
                                        flag = 1;
                                }
                                int icon = flag + k * 2;
                                {
                                    int y = this->mStarIconY[i];
                                    if (ICON_Y_VISIBLE(y)) {
                                        int x = this->mStarIconX[i];
                                        if (ICON_X_VISIBLE(x)) {
                                            OAM::RenderSub(OAM::MM_STAR_MARKERS[icon], x, y, -1, 2);
                                        }
                                    }
                                }
                            }
                        } else {
                            this->mStarIconAnimFrame[i] = 0;
                        }
                    } else {
                        if (gShowRedCoinMarkers != 0) {
                            OAM::Render(true, &OAM::MM_RED_COIN, this->mStarIconX[i],
                                        this->mStarIconY[i], -1, 2, 0);
                        }
                    }
                } else {
                    this->mStarIconAnimFrame[i] = 0;
                }
            }
        }

        {
            u8 *p1 = gMapCapIconShown;
            u8 *p2 = gMapCapIconCharacters;
            OamAttr **tbl = IsVsMode() ? OAM::MM_VS_CAP_ICONS : OAM::MM_CAP_ICONS;
            for (i = 0; i < 9; i++, p1++, p2++) {
                if (*p1 != 0) {
                    if (gCurrentMinimapID == this->mCapMapIDs[i]) {
                        int y = this->mCapIconY[i];
                        if (ICON_Y_VISIBLE(y)) {
                            int x = this->mCapIconX[i];
                            if (ICON_X_VISIBLE(x)) {
                                OAM::Render(true, tbl[*p2], x, y, -1, 2, 0);
                            }
                        }
                    }
                }
            }
        }

        if (!(gSaveBlock.file.flags1 & 0x40) && (gSaveBlock.file.flags2 & 0x20000)) {
            this->mStarKeyBlinkTimer += 1;
            if (this->mStarKeyBlinkTimer >= 5)
                this->mStarKeyBlinkTimer = 0;
            if (this->mStarKeyMapID >= 0) {
                if (data_0209d660 == 0 || !(gGlobalTimer & 8)) {
                    int sel = this->mStarKeyBlinkTimer < 2;
                    OAM::Render(true, OAM::MM_STAR_KEYS[sel], this->mStarKeyIconX,
                                this->mStarKeyIconY, -1, 2, 0);
                }
            }
        }

        for (i = 0; i < 8; i++) {
            if (gCurrentMinimapID == this->mSpikeBombMapIDs[i]) {
                int y = this->mSpikeBombIconY[i];
                if (ICON_Y_VISIBLE(y)) {
                    int x = this->mSpikeBombIconX[i];
                    if (ICON_X_VISIBLE(x)) {
                        OAM::Render(true, &OAM::MM_SPIKE_BOMB, x, y, -1, 2, 0);
                    }
                }
            }
        }
    }

    return 1;
}

/* One frame of the minimap: pick the map for the focus object, scroll and
 * scale the BG, then project every icon onto the screen.
 */
s32 dMap_c::Behavior() {
    dActor_c *focus;
    Vector3 miniPos, focusPos, clampedWorld, playerPos, scrollDelta;
    Vector3 *focusPosSrc;
    daPly_c *player;
    dCamera_c *cam;
    u32 flagsOr;
    s32 i;

    cam = gCamera;
    player = gPlayers[gLocalPlayerId];
    focus = 0;

    if (gSceneFader->IsAtStart() != 0 && !(gNextActorUpdateMask & ACTOR_UPDATE_MASK_STAGE_ENDING) &&
        gTransitionFader == 0 && gCameraPressState[gLocalPlayerId] == 0 &&
        player->Unk_020ca8f8() != 1) {
        u8 touching;

        if (this->mTouchCircleTimer != 0) {
            this->mTouchCircleTimer -= gFrameStep;
        }

        flagsOr = gGamePaused | gLevelClearActive | gVsExitScreenActive;
        if (!(u8)flagsOr && gNextSublevel < 0 && gVsTimeUp == 0 && gVsExitingCourse == 0 &&
            data_0209d660 == 0 &&
            ((touching = data_0209f498[gActivePlayerSlot].touching) != 0 ||
             this->mTouchCircleTimer != 0)) {
            gSubScreenLayers |= 4;
            if (touching != 0) {
                this->mTouchCircleTimer = 30;
                SetSubBg2Offset(256 - data_0209f498[gActivePlayerSlot].tx,
                                128 - data_0209f498[gActivePlayerSlot].ty);
            }
            G2S_SetBlendAlpha(4, 0x28, 4, 0xd);
            if (data_0209f498[gActivePlayerSlot].mode != 2)
                G2S_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_512x256, GX_BG_COLORMODE_16,
                                      GX_BG_SCRBASE_0x9800, GX_BG_CHARBASE_0x00000);
            else
                G2S_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_512x256, GX_BG_COLORMODE_16,
                                      GX_BG_SCRBASE_0xa800, GX_BG_CHARBASE_0x00000);
        } else {
            if (IsVsMode() || (gSaveBlock.file.flags2 & FILE_FLAGS2_INTRO_DONE)) {
                gSubScreenLayers &= ~4;
                if (!(u8)flagsOr) {
                    GXS_SetVisiblePlane(gSubScreenLayers);
                    G2S_BlendNone();
                }
                this->mTouchCircleTimer = 0;
            }
        }
    } else {
        if ((gSaveBlock.file.flags2 & FILE_FLAGS2_INTRO_DONE) || gTransitionFader != 0)
            gSubScreenLayers &= ~4;
    }

    if (cam != 0) {
        if ((SublevelToLevel(gCurrentSublevel) == 0x1d && gCurrentSublevel != 1 &&
             gCurrentSublevel != 0x33 && gCurrentSublevel != 3) ||
            SublevelToLevel(gCurrentSublevel) == 4 ||
            (SublevelToLevel(gCurrentSublevel) == 0x13 && gCurrentSublevel == 0x2e) ||
            (IsGameMode(0) && (gSaveBlock.file.flags2 & FILE_FLAGS2_INTRO_DONE) == 0 &&
             this->mInIntroCutscene == 0)) {
            this->mAngle = 0;
        } else if (this->mInIntroCutscene != 0) {
            if (gMapIntroRotating != 0) {
                this->mAngle += 0x40;
                if ((u16)this->mAngle >= 0x8000)
                    gMapIntroRotating = 0;
            }
        } else if (data_0209d660 == 0 && !(cam->mFlags & 0xc000) && !(cam->mFlags & 8)) {
            this->mAngle = (cam->mAngleY & 0xffe0);
        }
        /* The camera's target player is what the map follows. */
        focus = cam->mTargetPlayer;
    }

    if (focus != 0) {
        if (this->mInIntroCutscene != 0) {
            if (gMapIntroZooming != 0) {
                this->mInvScale -= 9;
                if (this->mTargetInvScale > this->mInvScale) {
                    this->mInvScale = this->mTargetInvScale;
                    gMapIntroZooming = 0;
                    gMapIntroRotating = 1;
                }
            }
        } else if (data_0209d660 != 0) {
            if (this->mInvScale < 0xbb8)
                this->mInvScale += 0x1c;
        } else if (this->mTargetInvScale > this->mInvScale) {
            this->mInvScale += 0x1c;
            if (this->mTargetInvScale < this->mInvScale)
                this->mInvScale = this->mTargetInvScale;
        } else if (this->mTargetInvScale < this->mInvScale) {
            this->mInvScale -= 0x1c;
            if (this->mTargetInvScale > this->mInvScale)
                this->mInvScale = this->mTargetInvScale;
        }

        this->mCurrentScale = FX_Div(this->mScale, this->mInvScale);
        {
            fx32 cs = FX_CosIdx((u16)this->mAngle >> 4);
            this->mBgMatrixA = FX_MUL(cs, this->mInvScale);
        }
        {
            fx32 sn = FX_SinIdx((u16)this->mAngle >> 4);
            this->mBgMatrixB = FX_MUL(sn, this->mInvScale);
        }
        this->mBgMatrixC = -this->mBgMatrixB;
        this->mBgMatrixD = this->mBgMatrixA;
        this->mMapCenterWorld = this->mMapOrigin;
        this->mMapCenterX = this->mMapCenterOffset +
                            ((FX_MUL(this->mMapCenterWorld.x, this->mScale) + 0x800) >> 12);
        this->mMapCenterY = this->mMapCenterOffset +
                            ((FX_MUL(this->mMapCenterWorld.z, this->mScale) + 0x800) >> 12);

        focusPosSrc = &focus->mPos;
        focusPos = *focusPosSrc;
        FixTHIPaintingRoomPos(focusPos);
        GetPosOnMinimap(&focusPos, &this->mMapCenterWorld, this->mCurrentScale, this->mAngle,
                        &miniPos);
        {
            s32 p = gLocalPlayerId;
            this->mPlayerIconX[p] = (miniPos.x + 0x800) >> 12;
            this->mPlayerIconY[p] = (miniPos.z + 0x800) >> 12;

            /* The small clamp box. Unlike the other three copies of this level test, the ROM
             * branches on `!= 1` here, so the 0x1d arm passes for every sublevel. */
            if ((SublevelToLevel(gCurrentSublevel) == 0x1d &&
                 (gCurrentSublevel != 1 || (gCurrentSublevel != 0x33 && gCurrentSublevel != 3))) ||
                (SublevelToLevel(gCurrentSublevel) == 0x13 && gCurrentSublevel == 0x2e)) {
                if (this->mPlayerIconX[p] < 0x60) {
                    miniPos.x = 0x60000;
                } else if (this->mPlayerIconX[p] > 0xa0) {
                    miniPos.x = 0xa0000;
                }
                if (this->mPlayerIconY[p] < 0x40) {
                    miniPos.z = 0x40000;
                } else if (this->mPlayerIconY[p] > 0x80) {
                    miniPos.z = 0x80000;
                }
            } else {
                if (this->mPlayerIconX[p] < 0x24) {
                    miniPos.x = 0x24000;
                } else if (this->mPlayerIconX[p] > 0xdc) {
                    miniPos.x = 0xdc000;
                }
                if (this->mPlayerIconY[p] < 0x24) {
                    miniPos.z = 0x24000;
                } else if (this->mPlayerIconY[p] > 0x9c) {
                    miniPos.z = 0x9c000;
                }
            }
        }

        GetPosFromMinimapPos(miniPos, this->mMapCenterWorld, this->mCurrentScale, this->mAngle,
                             clampedWorld);
        Vec3_Sub(&scrollDelta, &focusPos, &clampedWorld);
        VEC_Add(&this->mMapCenterWorld, &scrollDelta, &this->mMapCenterWorld);
        this->mMapCenterX = this->mMapCenterOffset +
                            ((FX_MUL(this->mMapCenterWorld.x, this->mScale) + 0x800) >> 12);
        this->mMapCenterY = this->mMapCenterOffset +
                            ((FX_MUL(this->mMapCenterWorld.z, this->mScale) + 0x800) >> 12);

        /* Project each object list onto the map. A missing object gets map id -1. Stars whose
         * kind byte in gStarMarkerTypes is 4 are the ones Render draws as MM_RED_COIN. */
        for (i = 0; i < 4; i++) {
            daPly_c *o = gPlayers[i];
            if (o != 0) {
                /* the (int) launder keeps the ROM's precomputed copy source */
                playerPos = *(Vector3 *)((int)&o->mPos);
                FixTHIPaintingRoomPos(playerPos);
                GetPosOnMinimap(&playerPos, &this->mMapCenterWorld, this->mCurrentScale,
                                this->mAngle, &miniPos);
                this->mPlayerIconX[i] = (miniPos.x + 0x800) >> 12;
                this->mPlayerIconY[i] = (miniPos.z + 0x800) >> 12;
                if (i != gLocalPlayerId)
                    this->mPlayerMapIDs[i] = GetMinimapID(o, -1);
                else
                    this->mPlayerMapIDs[i] = GetMinimapID(o, gCurrentMinimapID);
            } else {
                this->mPlayerMapIDs[i] = -1;
            }
        }

        for (i = 0; i < 12; i++) {
            dActor_c *o = STAR_MARKERS[i];
            if (o != 0) {
                GetPosOnMinimap(&o->mPos, &this->mMapCenterWorld, this->mCurrentScale, this->mAngle,
                                &miniPos);
                this->mStarIconX[i] = (miniPos.x + 0x800) >> 12;
                this->mStarIconY[i] = (miniPos.z + 0x800) >> 12;
                if (gStarMarkerTypes[i] != 4)
                    this->mStarMapIDs[i] = GetMinimapID(o, -1);
                else
                    this->mStarMapIDs[i] = 1;
            } else {
                this->mStarMapIDs[i] = -1;
            }
        }

        for (i = 0; i < 9; i++) {
            dActor_c *o = (dActor_c *)gMapCapIconActors[i];
            if (o != 0) {
                GetPosOnMinimap(&o->mPos, &this->mMapCenterWorld, this->mCurrentScale, this->mAngle,
                                &miniPos);
                this->mCapIconX[i] = (miniPos.x + 0x800) >> 12;
                this->mCapIconY[i] = (miniPos.z + 0x800) >> 12;
                this->mCapMapIDs[i] = GetMinimapID(o, -1);
            } else {
                this->mCapMapIDs[i] = -1;
            }
        }

        /* The star key: Render blinks it under the same two flag tests. */
        if (!(gSaveBlock.file.flags1 & 0x40) && (gSaveBlock.file.flags2 & 0x20000)) {
            dActor_c *o = gCastleKeyRabbit;
            if (o == 0) {
                this->mStarKeyMapID = -1;
            } else {
                GetPosOnMinimap(&o->mPos, &this->mMapCenterWorld, this->mCurrentScale, this->mAngle,
                                &miniPos);
                this->mStarKeyIconX = (miniPos.x + 0x800) >> 12;
                this->mStarKeyIconY = (miniPos.z + 0x800) >> 12;
                this->mStarKeyMapID = 1;
            }
        }

        for (i = 0; i < 8; i++) {
            dActor_c *o = gSpikeBombs[i];
            if (o != 0) {
                GetPosOnMinimap(&o->mPos, &this->mMapCenterWorld, this->mCurrentScale, this->mAngle,
                                &miniPos);
                this->mSpikeBombIconX[i] = (miniPos.x + 0x800) >> 12;
                this->mSpikeBombIconY[i] = (miniPos.z + 0x800) >> 12;
                this->mSpikeBombMapIDs[i] = o->mAreaId;
            } else {
                this->mSpikeBombMapIDs[i] = -1;
            }
        }
    }

    {
        s32 id = GetMinimapID(focus, gCurrentMinimapID);
        if (id != gCurrentMinimapID && id < 0x10) {
            if (id >= 0) {
                if ((SublevelToLevel(gCurrentSublevel) == 0x1d && gCurrentSublevel != 1 &&
                     gCurrentSublevel != 0x33 && gCurrentSublevel != 3) ||
                    SublevelToLevel(gCurrentSublevel) == 4 ||
                    (SublevelToLevel(gCurrentSublevel) == 0x13 && gCurrentSublevel == 0x2e) ||
                    SublevelToLevel(gCurrentSublevel) == -1)
                    REG_DB_BG3CNT = ((0x1f - id) << 8) | ((REG_DB_BG3CNT & 0x43) | 0x4010);
                else
                    REG_DB_BG3CNT = ((0x1f - id) << 8) | ((REG_DB_BG3CNT & 0x43) | 0x10);
                gSubScreenLayers |= DISPLAY_LAYER_BG3;
            } else {
                gSubScreenLayers &= ~DISPLAY_LAYER_BG3;
            }
            GXS_SetVisiblePlane(gSubScreenLayers);
            gCurrentMinimapID = id;
            this->mTargetInvScale = GetMinimapScale(id);
        }
    }

    UpdateMinimap((MinimapDesc *)&this->mBgMatrixA, this->mMapCenterX, this->mMapCenterY,
                  this->mMapCenterX - 0x80, this->mMapCenterY - 0x60);
    return 1;
}

/* What InitResources loads the map graphics with. */

int GetMinimapTilesFile(void);
extern "C" {
void *LoadFile(int handle);
void DecompressLZ16(void *src, void *dst);
}

extern "C" void Deallocate(void *ptr);
int GetMinimapPaletteFile(void);

int GetLevelMinimapScale(void);
extern "C" {
extern u8 gNumMinimapTileObjs;
extern u16 *gMinimapTileObjs;
extern s32 gRunningKuppaScript;
}

static inline int IsKuppaScriptRunning() {
    return gRunningKuppaScript != 0;
}

int dMap_c::InitResources() {
    u16 *p;
    s32 i;

    G2S_SetBG3Priority(2);
    G2S_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0xf800,
                          GX_BG_CHARBASE_0x10000);
    G2S_BG3Mosaic(0);

    {
        int id1 = GetMinimapTilesFile();
        if (id1 != 0) {
            void *f1 = LoadFile(id1);
            DecompressLZ16(f1, G2S_GetBG3CharPtr());
            Deallocate(f1);
        }
    }

    {
        int id2 = GetMinimapPaletteFile();
        if (id2 != 0) {
            void *f2 = LoadFile(id2);
            GXS_BeginLoadBGExtPltt();
            GXS_LoadBGExtPltt(f2, 0x6000, 0x200);
            GXS_EndLoadBGExtPltt();
            GXS_LoadBGPltt(f2, 0, 2);
            Deallocate(f2);
        }
    }

    p = gMinimapTileObjs;
    for (i = 0; i < gNumMinimapTileObjs; i++) {
        if (*p != 0) {
            void *f3 = LoadFile(*p);
            /* Each tile object fills one 32x32 text screen block,
             * stacked downward from BG3's screen base. */
            DecompressLZ16(f3, (char *)G2S_GetBG3ScrPtr() - i * sizeof(u16[32][32]));
            Deallocate(f3);
        }
        p++;
    }

    {
        if (!IsVsMode()) {
            UpdateLevelSpecific();
        }
    }

    gCurrentMinimapID = GetMinimapID(gPlayers[gLocalPlayerId], -1);

    if (gCurrentMinimapID >= 0) {
        if ((SublevelToLevel(gCurrentSublevel) == 0x1d && gCurrentSublevel != 1 &&
             gCurrentSublevel != 0x33 && gCurrentSublevel != 3) ||
            SublevelToLevel(gCurrentSublevel) == 4 ||
            (SublevelToLevel(gCurrentSublevel) == 0x13 && gCurrentSublevel == 0x2e) ||
            SublevelToLevel(gCurrentSublevel) == -1) {
            REG_DB_BG3CNT = (((0x1f - gCurrentMinimapID) << 8) | ((REG_DB_BG3CNT & 0x43) | 0x4010));
            mMapWidth = 256;
            mMapCenterOffset = 0x80;

            if (SublevelToLevel(gCurrentSublevel) == 4) {
                mMapOrigin.x = 0x258000;
                mMapOrigin.y = 0;
                mMapOrigin.z = 0x64000;
            } else if (SublevelToLevel(gCurrentSublevel) == 0x1d && gCurrentSublevel != 1 &&
                       gCurrentSublevel != 0x33 && gCurrentSublevel != 3) {
                mMapOrigin.x = -0x2bc000;
                mMapOrigin.y = 0;
                mMapOrigin.z = -0x2bc000;
            } else {
                SublevelToLevel(gCurrentSublevel);
                mMapOrigin.x = 0;
                mMapOrigin.y = 0;
                mMapOrigin.z = 0;
            }
            mArrowType = 1;
        } else {
            REG_DB_BG3CNT = (((0x1f - gCurrentMinimapID) << 8) | ((REG_DB_BG3CNT & 0x43) | 0x10));
            mMapWidth = 128;
            mMapCenterOffset = 0x40;
            mMapOrigin.x = 0;
            mMapOrigin.y = 0;
            mMapOrigin.z = 0;
            mArrowType = 2;
        }
        gSubScreenLayers |= DISPLAY_LAYER_BG3;
    } else {
        gSubScreenLayers &= ~DISPLAY_LAYER_BG3;
    }

    mTargetInvScale = GetMinimapScale(gCurrentMinimapID);

    if (IsGameMode(0) && (gSaveBlock.file.flags2 & FILE_FLAGS2_INTRO_DONE) == 0 &&
        !IsKuppaScriptRunning()) {
        mInvScale = mTargetInvScale << 1;
        mAngle = 0;
        mInIntroCutscene = 1;
    } else {
        mInvScale = mTargetInvScale;
        mInIntroCutscene = 0;
    }

    gVsExitingCourse = 0;
    mBgMatrixA = 0x1000;
    mBgMatrixB = 0;
    mBgMatrixC = 0;
    mBgMatrixD = 0x1000;
    mArrowMatrixA = 0x1000;
    mArrowMatrixB = 0;
    mArrowMatrixC = 0;
    mArrowMatrixD = 0x1000;
    unk_1ec = 0;
    mArrowScale = 0x1000;
    unk_090 = 0;
    unk_094 = 0;
    unk_098 = 0;
    unk_09c = 0;

    mScale = GetLevelMinimapScale();
    mScale = ((mMapWidth) << 12) / (mScale) / 10;

    return 1;
}

void dMap_c::GetPosFromMinimapPos(Vector3 &minimapPos, Vector3 &center, fx32 scale, short angle,
                                  Vector3 &out) {
    Vector3 offset;
    Vec3_Sub(&offset, &minimapPos, &sMapScreenCenter);
    Vec3_DivScalarInPlace(&offset, scale);
    Vec3_RotateYAndTranslate(&out, &center, angle, &offset);
}

void dMap_c::GetPosOnMinimap(Vector3 *pos, Vector3 *center, fx32 scale, short angle, Vector3 *out) {
    Vector3 offset;
    Vec3_Sub(&offset, pos, center);
    Vec3_MulScalarInPlace(&offset, scale);
    Vec3_RotateYAndTranslate(out, &sMapScreenCenter, -angle, &offset);
}

/* Reconstructed source-style name: SM64DS proves dMap_c through RTTI,
 * allocation size, vtable identity, and the MAP registry profile;
 * later EAD lineage supplies classInit. Exact original spelling is not
 * preserved. Historical alias: Minimap_Spawn. It was once labelled
 * the dMap_c constructor, but it takes no `this`: it is the registry factory. */
dMap_c *dMap_c_classInit() {
    return new dMap_c();
}

extern "C" BaseSpawnInfo<dMap_c> g_profile_MAP = {
    dMap_c_classInit, 0x014f, /* behavior priority */
    0x014f,                   /* render priority */
};

OamAttr *OAM::MM_PLAYER_ICONS[17] = {
    &OAM::MM_MARIO_ICON,       OAM::MM_MARIO_L_CAP_ICON,  OAM::MM_MARIO_W_CAP_ICON,
    OAM::MM_MARIO_NO_CAP_ICON, OAM::MM_LUIGI_M_CAP_ICON,  &OAM::MM_LUIGI_ICON,
    OAM::MM_LUIGI_W_CAP_ICON,  OAM::MM_LUIGI_NO_CAP_ICON, OAM::MM_WARIO_M_CAP_ICON,
    OAM::MM_WARIO_L_CAP_ICON,  &OAM::MM_WARIO_ICON,       OAM::MM_WARIO_NO_CAP_ICON,
    OAM::MM_YOSHI_M_CAP_ICON,  OAM::MM_YOSHI_L_CAP_ICON,  OAM::MM_YOSHI_W_CAP_ICON,
    &OAM::MM_YOSHI_ICON,       &OAM::MM_LUIGI_ICON,
};
