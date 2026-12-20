//cpp
/* The flower-petal minigame scene ("loves me, loves me not"): the player drags
 * petals off a flower with the stylus while a face watches. 11 functions
 * (.text 0x0212a554..0x0212b890, to the end of ov006's code), closing with
 * the factory and the petal record's empty constructor.
 *
 * `#pragma defer_codegen off` carries the codegen: functions are emitted in
 * source order and the destructor variants land where they are written. Do
 * not reorder.
 * The destructor is defined out of line so D1 and D0 come out in cartridge
 * order; the extra D2 is dropped at link. The factory's `new` expands the
 * inline constructor, so it also emits dScMgSingle3DBase_c's D2, likewise
 * dropped.
 *
 * The 0x16-entry petal table at 0x4f38 is an array of the Petal record from
 * dScMgFlower_c.h, and mFace is a FlowerFace member: the compiler builds and
 * tears both down. Petal's empty constructor and destructor are out of line
 * so each lands at its own cartridge address; their extra C2/D2 are dropped
 * at link.
 *
 * The FlowerFace and FallingPetal methods live in
 * src/minigames/unit020bfec0.cpp.
 */

#include "OamAttr.h"
#include "dScMgFlower_c.h"
#include "nitro/hw/registers.h"
#include "types.h"
#include "decl_common.h"
#include "LevelRng.h"
#include "math/CalcLib.h"
#include "nitro/fx/fx_trig.h"
#include "Sound.h"
#include "nitro/gx/g2.h"
#include "PlayerInput.h"
#include "Vector2.h"
#include "nitro/gx/gx_bgcnt.h"
#include "nitro/os/cache.h"
#include "nitro/gx/gx_load.h"
#include "nitro/fx/fx_trig.h"

extern OamAttr data_ov006_0213ab6c[1];
extern OamAttr data_ov006_0213ab74[1];
extern OamAttr data_ov006_0213ab7c[1];
extern OamAttr data_ov006_0213ab84[1];
extern OamAttr data_ov006_0213ab8c[1];
OamAttr data_ov006_0213ab6c[1] = {
    {0x00e0, 0xc1d8, 0x1018, 0xffff},
};
OamAttr data_ov006_0213ab74[1] = {
    {0x00e0, 0xc1e0, 0x1118, 0xffff},
};
OamAttr data_ov006_0213ab7c[1] = {
    {0x00e0, 0xc1e0, 0x0110, 0xffff},
};
OamAttr data_ov006_0213ab84[1] = {
    {0x00e0, 0xc1e0, 0x0108, 0xffff},
};
OamAttr data_ov006_0213ab8c[1] = {
    {0x00e0, 0xc1e0, 0x0100, 0xffff},
};
OamAttr *sFlowerFaceSprites[] = {
    data_ov006_0213ab8c, data_ov006_0213ab84, data_ov006_0213ab7c,
    data_ov006_0213ab74, data_ov006_0213ab6c,
};

#pragma defer_codegen off

/* The first two OAM attribute words, copied whole from the petal template. */
struct SpriteAttr {
    int a, b;
};
/* The petal's template. */
extern SpriteAttr *data_ov006_0213abe0;

extern "C" {
char sFlowerBgUpNcgPath[36] = "/MG/d_2d_mg_bg_flower_up_ncg.bin";
char sFlowerBgDownNcgPath[36] = "/MG/d_2d_mg_bg_flower_down_ncg.bin";
char sFlowerBgUpNscPath[36] = "/MG/d_2d_mg_bg_flower_up_nsc.bin";
char sFlowerBgDownNscPath[36] = "/MG/d_2d_mg_bg_flower_down_nsc.bin";
char sFlowerBgUpNclPath[36] = "/MG/d_2d_mg_bg_flower_up_ncl.bin";
char sFlowerBgDownNclPath[36] = "/MG/d_2d_mg_bg_flower_down_ncl.bin";
char sFlowerNcgPath[28] = "/MG/d_2d_mg_flower_ncg.bin";
char sFlowerNclPath[28] = "/MG/d_2d_mg_flower_ncl.bin";
extern void Mg_SetTopScreenYOffset(int n);
void Mg_RenderSpriteBoth(OamAttr *a0, int a1, int a2, int a3, int a4);
int Mg_RenderSubSpriteScaled(void *a0, int a1, int a2, int a3, int a4, int a5, u16 a6);
void FreeGfxSlotsById(int a);
void *Ov004_LoadFileByPath(void *arg);
void DecompressLZ16(void *src, void *dst);
void Ov004_Deallocate(void *ptr);
extern int gFrameStep;
extern u8 gMainScreenLayers;
extern u8 gSubScreenLayers;
}

/* Written first so D1 and D0 are emitted first, as in the cartridge. The
 * body is empty: the compiler destroys mFace, then the petal table, in
 * reverse of construction; the rest of the teardown is the inlined base
 * destructors. */
dScMgFlower_c::~dScMgFlower_c() {}

/* The petal record's destructor, which __cxa_vec_cleanup runs on each of
 * mPetals. Empty, like its constructor. */
dScMgFlower_c::Petal::~Petal() {}

/* Per-frame petal update: released petals drift and fall, speeding up to
 * 0x4000, and go inactive once below the screen. mPetalsSettled stays 1 only if
 * no petal is still on the flower, held, or falling. */
void dScMgFlower_c::UpdatePetals() {
    int i;

    mPetalsSettled = 1;
    for (i = 0; i < PETAL_NUM; i++) {
        if (mPetals[i].active == 0)
            continue;
        if (mPetals[i].held == 1) {
            mPetalsSettled = 0;
            continue;
        }
        if (mPetals[i].released == 0) {
            mPetalsSettled = 0;
            continue;
        }
        if (i == mHeldPetal)
            continue;
        mPetals[i].fallSpeed += 0x100;
        if (mPetals[i].fallSpeed >= 0x4000)
            mPetals[i].fallSpeed = 0x4000;
        mPetals[i].pos.x += mPetals[i].driftX;
        mPetals[i].pos.y += mPetals[i].fallSpeed;
        if (mPetals[i].pos.y >= 0x100000)
            mPetals[i].active = 0;
        else
            mPetalsSettled = 0;
    }
}

/* Round setup, called by InitResources and by StartRound when a round
 * restarts. Clears the cursor, wipes all 0x16 petal records and rolls the
 * petal count (1-2 when the hold counter reads exactly 0x14, else a 1-in-10
 * chance of 20-21, otherwise 8-15). The petals are laid out on a circle
 * (angle = base + i * full turn / count, a (0, 3.0) offset rotated by that
 * angle and moved to (8.0, 6.0)), shuffled by swapping angle and position
 * with random partners, and the round state is reset. The rotation takes
 * the angle signed; the swap moves it as the stored u16. */
void dScMgFlower_c::DealPetals() {
    int shuffleIndex;
    int petalIndex;
    int clearIndex;
    int baseAngle;

    mCursor.x = 0;
    mCursor.y = 0;
    mPrevCursor.x = mCursor.x;
    mPrevCursor.y = mCursor.y;
    Mg_SetTopScreenYOffset(0x20);
    for (clearIndex = 0; clearIndex < PETAL_NUM; clearIndex++) {
        mPetals[clearIndex].active = 0;
        mPetals[clearIndex].held = 0;
        mPetals[clearIndex].released = 0;
        mPetals[clearIndex].counted = 0;
        mPetals[clearIndex].pos.x = 0;
        mPetals[clearIndex].pos.y = 0;
        mPetals[clearIndex].touchStartX = 0;
        mPetals[clearIndex].touchStartY = 0;
        mPetals[clearIndex].driftX = 0;
        mPetals[clearIndex].fallSpeed = 0;
    }
    if (mHoldTimer == 20) {
        mPetalsLeft = MG_RAND(2) + 1;
    } else if (MG_RAND(10) == 0) {
        mPetalsLeft = MG_RAND(2) + 20;
    } else {
        mPetalsLeft = MG_RAND(8) + 8;
    }
    baseAngle = MG_RAND(0x10000);
    for (petalIndex = 0; petalIndex < mPetalsLeft; petalIndex++) {
        mPetals[petalIndex].angle = baseAngle + petalIndex * 0x10000 / mPetalsLeft;
        mPetals[petalIndex].pos.x = 0;
        mPetals[petalIndex].pos.y = 0x30000;
        mPetals[petalIndex].pos.Rotate(mPetals[petalIndex].angle);
        mPetals[petalIndex].pos.x += 0x80000;
        mPetals[petalIndex].pos.y += 0x60000;
        mPetals[petalIndex].active = 1;
    }
    for (shuffleIndex = 0; shuffleIndex < mPetalsLeft; shuffleIndex++) {
        int swapIndex;
        swapIndex = MG_RAND(mPetalsLeft);
        if (swapIndex != shuffleIndex) {
            u16 savedAngle;
            /* Vector2's empty destructor gives this local the 8-byte stack
               home that makes DealPetals's frame 0x1c (0x14 without it; a
               plain POD pair, an int[2] and two scalar temps all lose the
               slot -- measured, 2004/b56). */
            Vector2 savedPosition;
            savedAngle = mPetals[shuffleIndex].angle;
            mPetals[shuffleIndex].angle = mPetals[swapIndex].angle;
            mPetals[swapIndex].angle = savedAngle;
            savedPosition.x = mPetals[shuffleIndex].pos.x;
            savedPosition.y = mPetals[shuffleIndex].pos.y;
            mPetals[shuffleIndex].pos.x = mPetals[swapIndex].pos.x;
            mPetals[shuffleIndex].pos.y = mPetals[swapIndex].pos.y;
            mPetals[swapIndex].pos.x = savedPosition.x;
            mPetals[swapIndex].pos.y = savedPosition.y;
        }
    }
    mHeldPetal = -1;
    mPetalToggle = 0;
    mState = 0;
    mHintTimer = 0;
    mResultTimer = 0;
    mFaceSprite = 2;
    mPetalsSettled = 0;
    mBgScrollPhase = 0;
    G2_BlendNone();
    G2S_SetBlendAlpha(4, 8, 6, 0xa);
}

/* Slot 18: bump mHoldTimer (reset once it passes 0x14), reset the face
 * object mFace and restart the round. */
void dScMgFlower_c::StartRound(int /* arg */) {
    if (mHoldTimer <= 20) {
        mHoldTimer++;
    } else {
        mHoldTimer = 0;
    }
    mFace.Reset();
    DealPetals();
}

/* Slot 9. Scrolls the two sub-screen background layers off the sine table
 * (mBgScrollPhase steps 0xc0 a frame), draws the face, then one sprite per
 * live petal; the held petal gets a different palette. */
s32 dScMgFlower_c::Render() {
    int i;

    mBgScrollPhase += 0xc0;
    {
        int off = (FX_SinIdx(mBgScrollPhase >> 4) + 0x80) / 0x100;
        SetSubBg2Offset(off, off + 8);
    }
    {
        int off = (0x80 - FX_SinIdx(mBgScrollPhase >> 4)) / 0x100;
        SetSubBg3Offset(off, off);
    }
    Mg_RenderSpriteBoth(sFlowerFaceSprites[mFaceSprite], 128, 96, -1, 1);

    for (i = 0; i < PETAL_NUM; i++) {
        if (mPetals[i].active != 0) {
            SpriteAttr *spriteTemplate = data_ov006_0213abe0;
            struct SpriteAttr attr = *spriteTemplate;
            int palette = 1;
            attr.a = (attr.a & 0xc1fffcff) | 0x100;
            if (mHeldPetal == i)
                palette = 0;
            Mg_RenderSubSpriteScaled(&attr, mPetals[i].pos.x >> 12, mPetals[i].pos.y >> 12, -1,
                                     palette, 0x1000, (s16)(mPetals[i].angle + 0x8000));
        }
    }

    Camera_InitFlowerView(&mCamera);
    mFace.Draw();
    return 1;
}

/* Slot 6, the whole minigame: pick up a petal within the stylus radius, drag it,
 * drop it, flip "loves me" and "loves me not", and run the end-of-round
 * results. */
s32 dScMgFlower_c::Behavior() {
    int releaseIndex;
    int playerSlot;
    int newlyCounted;
    Vector2 toCursor;
    Vector2 toCursor2;
    Vector2 drag;

    if (mPromptBlinkCount == 0) {
        mPromptEnabled = 1;
        mPromptBlinkCount = 1;
        mPromptBlinkTimer = 0;
    }
    if (mHintTimer > 0) {
        if (mHeldPetal == -1) {
            mHintTimer -= 1;
            if (mHintTimer <= 0) {
                if (mPetalsLeft >= 1)
                    mFaceSprite = 2;
            }
        } else {
            mHintTimer = 60;
        }
    }
    switch (mState) {
    case 0:
        mPrevCursor.x = mCursor.x;
        mPrevCursor.y = mCursor.y;
        playerSlot = gActivePlayerSlot;
        if (gTouchInfo[playerSlot].held != 0) {
            int touchY = gTouchInfo[playerSlot].y;
            int touchX = gTouchInfo[playerSlot].x;
            mCursor.x = touchX << 12;
            mCursor.y = touchY << 12;
        }
        if (mHoldTimer > 20) {
            if (mPetalsLeft > 0) {
                for (releaseIndex = 0; releaseIndex < mPetalsLeft; releaseIndex++) {
                    mPetals[releaseIndex].released = 1;
                    mPetals[releaseIndex].counted = 1;
                }
                mPetalsLeft = 0;
                Sound::PlayBank2_2D(0x10d);
                FreeGfxSlotsById(0x1d);
            }
        } else if (mHeldPetal < 0) {
            int touchPressed;
            if (gTouchInfo[playerSlot].held != 0 && gTouchInfo[playerSlot].edge != 0)
                touchPressed = 1;
            else
                touchPressed = 0;
            /* Prefer attached petals; then allow re-grabbing a falling petal. */
            if (touchPressed != 0) {
                int attachedIndex;
                for (attachedIndex = 0; attachedIndex < PETAL_NUM; attachedIndex++) {
                    if (mPetals[attachedIndex].active != 0 && mPetals[attachedIndex].held != 1 &&
                        mPetals[attachedIndex].released != 1) {
                        int withinGrabRadius;
                        toCursor.SetDiff(&mPetals[attachedIndex].pos, &mCursor);
                        withinGrabRadius = toCursor.Len() < 0x18000;
                        if (withinGrabRadius != 0) {
                            Sound::PlayBank2_2D(0x109);
                            mPetals[attachedIndex].held = 1;
                            mPetals[attachedIndex].driftX = 0;
                            mPetals[attachedIndex].fallSpeed = 0;
                            mHeldPetal = attachedIndex;
                            mPetals[attachedIndex].touchStartX = mCursor.x;
                            mPetals[attachedIndex].touchStartY = mCursor.y;
                            FreeGfxSlotsById(0x1d);
                            mFaceSprite = 2;
                            break;
                        }
                    }
                }
                if (mHeldPetal < 0) {
                    int freeIndex;
                    for (freeIndex = 0; freeIndex < PETAL_NUM; freeIndex++) {
                        if (mPetals[freeIndex].active != 0 && mPetals[freeIndex].held != 1) {
                            int withinGrabRadius2;
                            toCursor2.SetDiff(&mPetals[freeIndex].pos, &mCursor);
                            withinGrabRadius2 = toCursor2.Len() < 0x18000;
                            if (withinGrabRadius2 != 0) {
                                mPetals[freeIndex].held = 1;
                                mPetals[freeIndex].driftX = 0;
                                mPetals[freeIndex].fallSpeed = 0;
                                mHeldPetal = freeIndex;
                                mPetals[freeIndex].touchStartX = mCursor.x;
                                mPetals[freeIndex].touchStartY = mCursor.y;
                                break;
                            }
                        }
                    }
                }
            }
        } else {
            newlyCounted = 0;
            if (gTouchInfo[playerSlot].held != 0) {
                drag.SetDiff(&mCursor, &mPrevCursor);
                Vector2 *pos = &mPetals[mHeldPetal].pos;
                pos->x += drag.x;
                pos->y += drag.y;
            } else {
                if (mPetals[mHeldPetal].released == 0) {
                    mPetals[mHeldPetal].released = 1;
                    if (mPetals[mHeldPetal].counted == 0) {
                        newlyCounted = 1;
                        mPetals[mHeldPetal].counted = 1;
                        mFace.PlayPetalPulled();
                    }
                }
                mPetals[mHeldPetal].held = 0;
                mHeldPetal = -1;
            }
            if (newlyCounted != 0) {
                mPetalsLeft -= 1;
                if (mPetalToggle == 1) {
                    mPetalToggle = 0;
                    if (mPetalsLeft >= 1) {
                        FreeGfxSlotsById(0x1d);
                        Mg_ShowBanner(0x13, 0x80, 0x18, 0, -1, 0xd);
                        mFaceSprite = 3;
                        Sound::PlayBank2_2D(0x104);
                    }
                } else {
                    mPetalToggle = 1;
                    if (mPetalsLeft >= 1) {
                        FreeGfxSlotsById(0x1d);
                        Mg_ShowBanner(0x10, 0x80, 0x18, 0, -1, 0xd);
                        mFaceSprite = 1;
                        Sound::PlayBank2_2D(0x103);
                    }
                }
                mHintTimer = 60;
            }
        }
        if (mPetalsLeft <= 0 && mPetalsSettled == 1) {
            if (mResultTimer > 0) {
                mResultTimer -= 1;
                if (mResultTimer <= 0) {
                    mState = 1;
                    Mg_SetSharedState(MG_STATE_RETRY_PROMPT_WIDE);
                }
                if (mFace.IsIdle() != 0) {
                    if (mPetalToggle == 1)
                        mFace.PlayLike();
                    else
                        mFace.PlayHate();
                }
            } else {
                FreeGfxSlotsById(0x1d);
                if (mHoldTimer > 20) {
                    if (mPetalsSettled == 1) {
                        Sound::PlayBank2_2D(0x106);
                        mFaceSprite = 4;
                        mResultTimer = 60;
                    }
                } else {
                    if (mPetalToggle == 1) {
                        mFaceSprite = 0;
                        mWinStreak += 1;
                        mLoseStreak = 0;
                        if (mWinStreak >= 3) {
                            Mg_ShowBanner(0x12, 0x80, 0x18, 0, -1, 0xd);
                            Sound::PlayBank2_2D(0x107);
                            mScore += 3;
                            if (mScore > 0x270f)
                                mScore = 0x270f;
                        } else {
                            Mg_ShowBanner(0x10, 0x80, 0x18, 0, -1, 0xd);
                            Sound::PlayBank2_2D(0x108);
                            mScore += 1;
                            if (mScore > 0x270f)
                                mScore = 0x270f;
                        }
                    } else {
                        mFaceSprite = 4;
                        mLoseStreak += 1;
                        mWinStreak = 0;
                        if (mLoseStreak >= 3) {
                            Mg_ShowBanner(0x11, 0x80, 0x18, 0, -1, 0xd);
                            Sound::PlayBank2_2D(0x105);
                        } else {
                            Mg_ShowBanner(0x13, 0x80, 0x18, 0, -1, 0xd);
                            Sound::PlayBank2_2D(0x106);
                        }
                    }
                    mResultTimer = 60;
                }
            }
        }
        UpdatePetals();
        break;
    case 1:
        if (mFace.IsIdle() != 0) {
            if (mPetalToggle == 1)
                mFace.PlayLike();
            else
                mFace.PlayHate();
        }
        mPromptEnabled = 0;
        UpdatePetals();
        break;
    default:
        break;
    }
    mFace.Update();
    return 1;
}

/* Slot 0. Sets up BG2 and BG3 on both screens, decompresses their tiles and
 * maps, loads the palettes and the OBJ tiles, then starts the first round.
 * 0x06400000 and 0x06600000 are the two OBJ VRAM banks. */
s32 dScMgFlower_c::InitResources() {
    void *fileData;

    mScore = Mg_GetSavedRecord0();

    gFrameStep = 1;

    G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0xa000,
                         GX_BG_CHARBASE_0x14000);
    G2_BG2Mosaic(0);
    G2_SetBG2Offset(0, 0); /* BG2OFS */
    G2_SetBG2Priority(3);

    G2S_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0xa000,
                          GX_BG_CHARBASE_0x14000);
    G2S_BG2Mosaic(0);
    G2S_SetBG2Offset(0, 0); /* DB_BG2OFS */
    G2S_SetBG2Priority(3);

    G2S_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0xa000,
                          GX_BG_CHARBASE_0x14000);
    G2S_BG3Mosaic(0);
    G2S_SetBG3Offset(0, 0); /* DB_BG3OFS */
    G2S_SetBG3Priority(3);

    fileData = Ov004_LoadFileByPath(&sFlowerBgUpNcgPath);
    DecompressLZ16(fileData, G2_GetBG2CharPtr());
    Ov004_Deallocate(fileData);

    fileData = Ov004_LoadFileByPath(&sFlowerBgDownNcgPath);
    DecompressLZ16(fileData, G2S_GetBG2CharPtr());
    Ov004_Deallocate(fileData);

    fileData = Ov004_LoadFileByPath(&sFlowerBgUpNscPath);
    DecompressLZ16(fileData, G2_GetBG2ScrPtr());
    Ov004_Deallocate(fileData);

    fileData = Ov004_LoadFileByPath(&sFlowerBgDownNscPath);
    DecompressLZ16(fileData, G2S_GetBG2ScrPtr());
    DecompressLZ16(fileData, G2S_GetBG3ScrPtr());
    Ov004_Deallocate(fileData);

    fileData = Ov004_LoadFileByPath(&sFlowerBgUpNclPath);
    DC_FlushRange(fileData, 0x1a0);
    GX_LoadBGPltt(fileData, 0x60, 0x1a0);
    Ov004_Deallocate(fileData);

    fileData = Ov004_LoadFileByPath(&sFlowerBgDownNclPath);
    DC_FlushRange(fileData, 0x1a0);
    GXS_LoadBGPltt(fileData, 0x60, 0x1a0);
    Ov004_Deallocate(fileData);

    G2_BlendNone();
    G2S_SetBlendAlpha(4, 8, 6, 0xa);

    gMainScreenLayers |= DISPLAY_LAYER_BG2;
    gSubScreenLayers |= 0xc;

    fileData = Ov004_LoadFileByPath(&sFlowerNcgPath);
    DecompressLZ16(fileData, G2_GetOBJCharPtr());
    DecompressLZ16(fileData, G2S_GetOBJCharPtr());
    Ov004_Deallocate(fileData);

    fileData = Ov004_LoadFileByPath(&sFlowerNclPath);
    DC_FlushRange(fileData, 0x100);
    GX_LoadOBJPltt(fileData, 0, 0x100);
    GXS_LoadOBJPltt(fileData, 0, 0x100);
    Ov004_Deallocate(fileData);

    sMgPlayAgainX = 0x40;
    sMgPlayAgainY = 0xa0;
    sMgQuitX = 0xc0;
    sMgQuitY = 0xa0;

    mWinStreak = 0;
    mLoseStreak = 0;
    mHoldTimer = 0;
    DealPetals();

    gMainScreenLayers |= DISPLAY_LAYER_BG0;
    G2_SetBG0Priority(1);
    mFace.Load();
    Camera_InitFlowerView(&mCamera);

    return 1;
}

/* The factory unit: the factory and the empty constructor of the petal
 * records, which follows it in the ROM. */
/* The body is empty: the compiler builds the petal table (through
 * __cxa_vec_ctor with Petal's own constructor and destructor), then mFace;
 * ~dScMgFlower_c() above tears them down in the reverse order. Everything
 * before them (dScMgBase_c's C2, dScMgSingle3DBase_c's vptr and mParticle,
 * then this class's own vptr) is the compiler's inlining of the base
 * constructors. */
inline dScMgFlower_c::dScMgFlower_c() {}

/* Reconstructed source-style name: SM64DS proves dScMgFlower_c through RTTI,
 * allocation size, vtable identity, and the MG_FLOWER registry profile;
 * later EAD lineage supplies classInit. Exact original spelling is not
 * preserved. Historical alias: func_ov006_0212b7f8. */
void *dScMgFlower_c_classInit() {
    return new dScMgFlower_c;
}

/* The petal record's constructor, which __cxa_vec_ctor runs on each of
 * mPetals. Empty, like its destructor. */
dScMgFlower_c::Petal::Petal() {}
