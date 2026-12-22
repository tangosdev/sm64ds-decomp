//cpp
/* Picture Poker: the scene, the player's cards and the dealer's cards
 * (ov006/dScMgCard_c, 37 functions).
 *
 * Keep definition order: the compiler emits functions in reverse. The scene
 * destructor is inline in dScMgCard_c.h, so its D1 and D0 come out first,
 * as in the cartridge. The two card destructors are defined at the bottom
 * of this file and their D1s follow the scene's D0. The card constructors
 * are implicit and come out after the factory that uses them.
 *
 * leftovers:
 *   - the ov004 and ov006 helpers are unnamed in symbols.txt.
 */

#include "dScMgCard_c.h"
#include "nitro/hw/registers.h"
#include "types.h"
#include "Vector2.h"
#include "OamAttr.h"
#include "PlayerInput.h"
#include "decl_common.h"
#include "Sound.h"
#include "math/Approach.h"
#include "LevelRng.h"
#include "nitro/gx/gx_load.h"
#include "nitro/gx/g2.h"
#include "nitro/gx/gx_bgcnt.h"
#include "math/CalcLib.h"

extern OamAttr data_ov006_02135024[2];
extern OamAttr data_ov006_02135034[2];
extern OamAttr data_ov006_02135044[2];
OamAttr *data_ov006_02135018[] = {
    data_ov006_02135034,
    data_ov006_02135024,
    data_ov006_02135044,
};
OamAttr data_ov006_02135024[2] = {
    {0x00f8, 0x41f8, 0x10c2, 0x0000},
    {0x40f8, 0x81f0, 0x2122, 0xffff},
};
OamAttr data_ov006_02135034[2] = {
    {0x00f8, 0x41f8, 0x10c2, 0x0000},
    {0x40f8, 0x81f0, 0x0122, 0xffff},
};
OamAttr data_ov006_02135044[2] = {
    {0x00f8, 0x41f8, 0x10c2, 0x0000},
    {0x40f8, 0x81f0, 0x1122, 0xffff},
};

extern OamAttr data_ov006_02136980[2];
extern OamAttr data_ov006_02136990[2];
extern OamAttr data_ov006_021369a0[2];
OamAttr *data_ov006_02136974[] = {
    data_ov006_02136990,
    data_ov006_02136980,
    data_ov006_021369a0,
};
OamAttr data_ov006_02136980[2] = {
    {0x00f8, 0x41f8, 0x10c0, 0x0000},
    {0x40f8, 0x81f0, 0x2122, 0xffff},
};
OamAttr data_ov006_02136990[2] = {
    {0x00f8, 0x41f8, 0x10c0, 0x0000},
    {0x40f8, 0x81f0, 0x0122, 0xffff},
};
OamAttr data_ov006_021369a0[2] = {
    {0x00f8, 0x41f8, 0x10c0, 0x0000},
    {0x40f8, 0x81f0, 0x1122, 0xffff},
};

/* By-value five-card ordering table. */
typedef struct 
{
  s32 v[5];
} Five;

/* Sprite template record; attr3 terminates the table at 0xffff. */
typedef struct OamAttrTmpl {
    u32 attr0; /* 0x0 */
    u16 attr2; /* 0x4 */
    u16 attr3; /* 0x6 */
} OamAttrTmpl;

extern "C" {
extern OamAttr *sCardObjSprites[];
extern OamAttr *sMgCardSprites[];
extern void Hud_RenderSprite(OamAttr *sprite, int x, int y, int a3, int a4);
extern "C" void *data_ov006_021369ec[];
extern "C" void *data_ov006_021369b0[];
extern "C" void *data_ov006_0213509c[];
extern "C" void *data_ov006_02134fdc[];
int sCardFaceWeights[6] = {5, 5, 5, 5, 5, 5};
OamAttr **sCardPayoutHighlightSprites[] = {
    (OamAttr **)data_ov006_021369ec, (OamAttr **)data_ov006_021369b0,
    (OamAttr **)data_ov006_02136974, (OamAttr **)data_ov006_0213509c,
    (OamAttr **)data_ov006_02135018, (OamAttr **)data_ov006_02134fdc};
int sCardHandPayouts[7] = {0, 2, 3, 4, 6, 8, 16};
unsigned short sCardFaceSprites[36] = {0, 0, 0, 0, 0, 0,  1, 2, 4, 3, 0,  1,  2, 6, 5, 0,  1,  2,
                                       8, 7, 0, 1, 2, 10, 9, 0, 1, 2, 12, 11, 0, 1, 2, 14, 13, 0};
extern "C" OamAttr data_ov006_02134074[];
extern "C" OamAttr data_ov006_02134124[];
OamAttr *sCardHudSprites[] = {data_ov006_02134074, data_ov006_02134124};
extern int sCardSelectLocked[];
extern int sCardSwapRequested;
extern int data_ov006_02141770;
extern const Five sCardHandOrder;
extern void RenderOamMainScreen(OamAttr *a0, int a1, int a2, int a3, int a4);
extern void Mg_DrawScoreTally(void *a0, int a1, int a2, int a3);
extern "C" OamAttr data_ov006_0213402c[];
OamAttr *data_ov006_02134028 = data_ov006_0213402c;
extern void Mg_SaveRecordPair(int a0, int a1);
extern void Mg_ShowBanner(int a0, int a1, int a2, int a3, int a4, s16 a5);
extern void Mg_SubmitScore(int v);
extern void Mg_SetSharedState(int v);
extern int sMgCoinsBetPlaced;
extern int sCardDrawsLeft;
extern int gMgCoinsInPlay;
extern void FreeGfxSlotsById(int arg);
extern s16 gMgCoinsStatus;
extern u8 gMainScreenLayers;
extern u8 gSubScreenLayers;
extern void *LoadFile(int);
extern int GetGameLanguage(void);
extern void DecompressLZ16(void *, void *);
}
void MgCoins_Update(void);
extern void MgCoins_StartPayout(int a);
extern void MgCoins_Reset(void);
extern void LoadCard2SubBg3(void *);

/* `new` inlines the implicit constructor: the base chain, this class's
   vptr, mDealer, then the two hands through __cxa_vec_ctor. The two card
   classes' implicit constructors are generated here, as the ROM's
   _ZN12dMgCardObj_cC1Ev (0x020dbe30) and _ZN17dMgDilarCardObj_cC1Ev
   (0x020dbe14), the last two functions of the run. */
void *dScMgCard_c_classInit() {
    return new dScMgCard_c;
}

/* Engine calls by their C++ names. The parameter types are read off the
   ROM's mangled names: `j` unsigned int, `t` unsigned short, `s` short,
   `Riii` int reference, `Rsss` short reference. */

/* Slot 0. Loads and decompresses the OBJ tiles and palettes for both
 * engines, sets blending, patches the OAM template list, spawns the two rows
 * of five card sprites and resets the shared counters. It ends with a
 * virtual call to StartRound(-1), which resets the round. */
/* One OAM attribute-template entry: the list is a u32 attr word, then the two
 * 16-bit attrs, then an 8-byte stride. Spelled as a struct rather than as casts
 * off a u32* because the ROM addresses all three off ONE base register at
 * displacements 0/4/6; `*((u16 *)e + 2)` makes b56 materialise a second base
 * (`add r2, r3, #4`), and that one extra instruction moves the literal pool. */
s32 dScMgCard_c::InitResources()
{
    void *mainTiles, *mainPalette, *subTiles, *subPalette;
    int pos[2];

    Mg_SetTopScreenYOffset(0x20);
    LoadCard2SubBg3(this);
    gMainScreenLayers = DISPLAY_LAYER_BG0 | DISPLAY_LAYER_OBJ;
    gSubScreenLayers = 0x18;
    mainTiles = LoadFile(0xbd);
    mainPalette = LoadFile(0xbe);
    subTiles = LoadFile(sCardNcgByLanguage[GetGameLanguage()]);
    subPalette = LoadFile(0xbb);
    DecompressLZ16(mainTiles, G2_GetOBJCharPtr());
    GX_LoadOBJPltt(mainPalette, 0, 0x20);
    DecompressLZ16(subTiles, G2S_GetOBJCharPtr());
    GXS_LoadOBJPltt(subPalette, 0, 0x100);
    Deallocate(mainTiles);
    Deallocate(mainPalette);
    Deallocate(subTiles);
    Deallocate(subPalette);
    G2_SetBlendAlpha(0, 1, 0x10, 8);
    G2S_BlendNone();

    {
        OamAttrTmpl *entry = (OamAttrTmpl *)data_ov006_02134028;
        u16 last;
        do {
            entry->attr0 = (entry->attr0 & ~0xc00) | 0x400;
            /* NOT `entry->attr2 &= ~0xf000;`. Compound assignment makes b56 CSE the
             * field's address and materialise it (`add r2, r3, #4`), then reach
             * attr3 at +2 off that; the ROM keeps ONE base and uses +4 / +6.
             * The extra instruction moves the literal pool and shifts every
             * pc-relative load in the function. */
            u16 bits = entry->attr2;
            entry->attr2 = (bits & ~0xf000);
            last = entry->attr3;
            entry++;
        } while (last != 0xffff);
    }

    G2_SetBG0Priority(1);

    Camera_InitDealerView(&mCamera);
    if (mDealer.Load() == 0)
        return 0;

    {
        int y = 0x2c;
        int i;
        for (i = 0; i < 5; i++) {
            pos[0] = y << 12;
            pos[1] = 0x80000;
            mPlayerHand[i].DealIn(pos);
            pos[1] = 0x10000;
            mDealerHand[i].DealIn(pos);
            y += 0x28;
        }
    }

    mState = 0;
    mStateTimer = 0;
    mCredits = Mg_GetSavedRecord0();
    mCreditsShown = mCredits;
    {
        int r = Mg_GetSavedRecord1();
        if (gMgScene != 0)
            gMgScene->mHudScore = r;
    }
    mScore = 0;
    Mg_PlaceBannersOnTopScreen();
    StartRound(-1);
    return 1;
}

/* Slot 18 resets the round: clear the selected-card counter and highlights,
 * restore the face weights, redeal both hands, and restart at state 1.
 * The inherited actor-style name is retained for the existing interface;
 * it does not establish this scene callback's original name or event. */
void dScMgCard_c::StartRound(int mode)
{
    int i;

    mDealCount = 0;
    mPlayerHandFace = 6;
    mPlayerHandFace2 = 6;
    mDealerHandFace = 6;
    mDealerHandFace2 = 6;
    mDealer.StartShuffle(4, 5, &mDealCount);

    mDealer.mReserved = 1;
    mDealer.mHand = 2;
    dScMgCard_c::FillWeights(5);

    for (i = 0; i < 5; i++) {
        mPlayerHand[i].Redeal();
        mDealerHand[i].Redeal();
    }

    MgCoins_Reset();

    gMgCoinsShowDelta = 1;
    sCardSwapRequested = 0;
    sCardSelectLocked[0] = 0;
    data_ov006_02141770 = 0;
    unk_539a = 0;
    sCardDrawsLeft = 1;
    mState = 1;
}

/* Slot 19 advances the round-end sequence: show the comparison result,
 * settle the score, fly both hands off, and wait for the final timer.
 * Returns 1 when complete. The inherited actor-style name does not imply
 * that a Picture Poker player has been swallowed. */
int dScMgCard_c::CanEndState(int mode)
{
    switch (mState) {
    case 0xe: {
        int r = dScMgCard_c::CompareHands(mPlayerHand, mDealerHand);
        if (r == -1)
            FreeGfxSlotsById(0xa);
        else if (r == 1)
            FreeGfxSlotsById(9);
        mStateTimer = 0;
        mState += 1;
        break;
    }
    case 0xf:
        if (mDealer.IsIdle() != 0) {
            int r = dScMgCard_c::CompareHands(mPlayerHand, mDealerHand);
            if (r == -1) {
                MgCoins_StartLose();
                mStateTimer = 0;
            } else if (r == 1) {
                int v = sCardHandPayouts[dScMgCard_c::EvaluateHand(mPlayerHand, 0)];
                MgCoins_StartPayout(v * gMgCoinsInPlay);
                mStateTimer = 0;
            } else {
                MgCoins_StartRefund();
                mStateTimer = 30;
            }
            mState += 1;
        }
        break;
    case 0x10:
        if (gMgCoinsStatus == 1) {
            int r = dScMgCard_c::CompareHands(mPlayerHand, mDealerHand);
            dScMgCard_c::EvaluateHand(mPlayerHand, 0);
            if (r == -1) {
                mState += 1;
            } else {
                return 1;
            }
        } else {
            if (ApproachLinear2(mStateTimer, 0, 1) != 0)
                FreeGfxSlotsById(0x1d);
        }
        break;
    case 0x11: {
        int i;
        dScMgBase_c *g = gMgScene;
        if ((g != 0 ? g->mCredits : 0) != 0)
            return 1;
        for (i = 0; i < 5; i++) {
            mPlayerHand[i].FlyOff();
            mDealerHand[i].FlyOff();
        }
        mStateTimer = 60;
        mState += 1;
        break;
    }
    case 0x12:
        if (ApproachLinear2(mStateTimer, 0, 1) != 0)
            return 1;
        break;
    }
    return 0;
}

/* Slot 21 selects a tier from 1 to 4 according to mHudScore and passes it
 * to MgCoins_RaiseBet. The inherited name does not establish an actor
 * ground-pound event or the original name of this scene callback. */
void dScMgCard_c::OnDealDone() {
    int x = mHudScore;
    int v;
    if (x < 5) {
        v = 1;
    } else if (x < 10) {
        v = 2;
    } else if (x < 15) {
        v = 3;
    } else {
        v = 4;
    }
    MgCoins_RaiseBet(v);
}

/* dScMgCard_c::UpdateState -- the round's own state machine, one long
 * switch on mState that Behavior drives every frame; the tail past the
 * switch Updates all ten cards, both hands, every frame. Steps 1-5 arm
 * the prompt and read the touched slot, mirroring the pick onto the
 * matching card of BOTH hands and waiting for the lift; 6-8 run the
 * dealer's reveal the same way; 9-13 settle the round -- arrange both
 * hands, flip and lift them, evaluate and compare them, then pay the
 * win out or take the loss's chip. mState mostly just `++`s and
 * mStateTimer carries each step's countdown; the two highlight pairs
 * and the card states carry the rest. The singleton
 * gMgScene is the active dScMgBase_c (see its own note in
 * notes/minigame-provenance.md): mCredits is the coin counter,
 * mHudScore the chip tally, mBestHudScore its high-water mark. Coined name;
 * the ROM's symbol is address-only. */
void dScMgCard_c::UpdateState()
{
    int cnt3;
    int i;
    int j;
    int k;
    int n;
    int ok;
    int idx;
    int v5;
    int v4;
    int r;
    int a;
    int b;
    int t4;
    int t5;
    dScMgBase_c *g;
    int a0;
    int a1;
    s16 cnt;

    switch (mState) {
    case 1:
        if (mPromptBlinkCount == 0) {
            mPromptEnabled = 1;
            mPromptBlinkCount = 1;
            mPromptBlinkTimer = 0;
        }
        if (mDealer.IsBusy() != 0)
            mState++;
        break;
    case 2:
        if (mDealer.IsIdle() != 0) {
            mStateTimer = 16;
            mState++;
        } else {
            cnt = mDealCount;
            if (cnt > 0) {
                idx = cnt - 1;
                if (cnt != 0) {
                    if (mPlayerHand[idx].mState == 0) {
                        mPlayerHand[idx].mState = 1;
                        mDealerHand[idx].mState = 1;
                    }
                }
            }
        }
        break;
    case 3:
        mStateTimer--;
        if (mStateTimer == 0)
            mState++;
        break;
    case 4:
        ok = 0;
        if (gTouchInfo[gActivePlayerSlot].held != 0 && gTouchInfo[gActivePlayerSlot].edge != 0)
            ok = 1;
        if (ok != 0 && dScMgCard_c::AllLifted(mPlayerHand) != 0 && sCardSelectLocked[0] == 0) {
            v5 = gTouchInfo[gActivePlayerSlot].x;
            v4 = gTouchInfo[gActivePlayerSlot].y;
            if (dScMgCard_c::AllInState(mPlayerHand, 2) != 0) {
                r = v5 - 0x80;
                if (r < 0)
                    r = -r;
                if (r < 0x48) {
                    r = v4 - 0x58;
                    if (r < 0)
                        r = -r;
                    if (r < 0x14) {
                        sCardSwapRequested = 1;
                        sCardSelectLocked[0] = 1;
                        mState++;
                        sMgCoinsBetPlaced = 1;
                        Sound::PlayBank2_2D(0x151);
                        g = gMgScene;
                        a0 = g ? g->mCredits : 0;
                        a1 = g ? g->mHudScore : 0;
                        Mg_SaveRecordPair(a0, a1);
                    }
                }
            } else {
                r = v5 - 0x80;
                if (r < 0)
                    r = -r;
                if (r < 0x48) {
                    r = v4 - 0x58;
                    if (r < 0)
                        r = -r;
                    if (r < 0x14) {
                        sCardSwapRequested = 1;
                        sCardSelectLocked[0] = 1;
                        mState++;
                        sMgCoinsBetPlaced = 1;
                        Sound::PlayBank2_2D(0x151);
                        g = gMgScene;
                        a0 = g ? g->mCredits : 0;
                        a1 = g ? g->mHudScore : 0;
                        Mg_SaveRecordPair(a0, a1);
                        cnt3 = 0;
                        i = cnt3;
                        do {
                            r = mPlayerHand[i].mState;
                            i++;
                            if (r == 3)
                                cnt3++;
                        } while (i < 5);
                        if (cnt3 < 2)
                            Sound::PlayBank2_2D(0x144);
                        else
                            Sound::PlayBank2_2D(0x145);
                    }
                }
            }
        }
        break;
    case 5:
        if (sCardSelectLocked[0] != 0 && dScMgCard_c::AllInState(mPlayerHand, 2) != 0 &&
            mDealer.IsIdle() != 0) {
            mState++;
        } else if (mDealer.IsIdle() != 0) {
            r = dScMgCard_c::CountInState(mPlayerHand, 6);
            if (r != 0) {
                mDealCount = 0;
                mDealer.mReserved = 0;
                mDealer.StartDeal((s16)r, &mDealCount);
            }
        } else {
            r = dScMgCard_c::FindInState(mPlayerHand, 6);
            if (r > -1 && mDealCount != 0) {
                mPlayerHand[r].mState = 5;
                mDealCount--;
            }
        }
        break;
    case 6:
        dScMgCard_c::MarkSingles(mDealerHand);
        mState++;
        break;
    case 7:
        if (dScMgCard_c::AllInState(mDealerHand, 1) != 0 && mDealer.IsIdle() != 0) {
            sCardDrawsLeft--;
            if (sCardDrawsLeft == 0) {
                mState++;
            } else {
                mState = 4;
                sCardSwapRequested = 0;
                sCardSelectLocked[0] = 0;
                data_ov006_02141770 = 0;
            }
        } else if (mDealer.IsIdle() != 0) {
            r = dScMgCard_c::CountInState(mDealerHand, 6);
            if (r != 0) {
                mDealCount = 0;
                mDealer.mReserved = 0;
                mDealer.StartDeal((s16)r, &mDealCount);
            }
        } else {
            r = dScMgCard_c::FindInState(mDealerHand, 6);
            if (r > -1 && mDealCount != 0) {
                mDealerHand[r].mState = 5;
                mDealCount--;
            }
        }
        break;
    case 8:
        j = 0;
        mPromptEnabled = j;
        do {
            mDealerHand[j].mState = 2;
            j++;
        } while (j < 5);
        mState++;
        break;
    case 9:
        a = dScMgCard_c::ArrangeHand(mPlayerHand);
        b = dScMgCard_c::ArrangeHand(mDealerHand);
        if (a != 0 || b != 0)
            Sound::PlayBank2_2D(0x152);
        mState++;
        break;
    case 10:
        if (dScMgCard_c::AllInState(mPlayerHand, 8) != 0 &&
            dScMgCard_c::AllInState(mDealerHand, 8) != 0) {
            mStateTimer = 20;
            mState++;
        }
        break;
    case 11:
        mStateTimer--;
        if (mStateTimer == 0) {
            k = 0;
            do {
                mPlayerHand[k].mLiftFlag = 1;
                mDealerHand[k].mLiftFlag = 1;
                k++;
            } while (k < 5);
            dScMgCard_c::SettleHand(mPlayerHand);
            dScMgCard_c::SettleHand(mDealerHand);
            Sound::PlayBank2_2D(0x147);
            mStateTimer = 60;
            mState++;
        }
        break;
    case 12:
        mStateTimer--;
        if (mStateTimer == 0) {
            t4 = dScMgCard_c::EvaluateHand(mDealerHand, &mDealerHandFace);
            t5 = dScMgCard_c::EvaluateHand(mPlayerHand, &mPlayerHandFace);
            if (sCardSelectLocked[0] != 0 && sCardSelectLocked[0] != 0) {
                /* the hand-value fanfares sit at sound bank 22 up */
                Mg_ShowBanner(t4 + 22, 0x80, 0x48, 0, -1, 1);
                Mg_ShowBanner(t5 + 22, 0x80, 0x78, 0, -1, 2);
                if (t4 != t5) {
                    mDealerHandFace = 6;
                    mDealerHandFace2 = 6;
                    mPlayerHandFace = 6;
                    mPlayerHandFace2 = 6;
                } else if (mDealerHandFace != mPlayerHandFace) {
                    mDealerHandFace2 = 6;
                    mPlayerHandFace2 = 6;
                }
            }
            r = dScMgCard_c::CompareHands(mPlayerHand, mDealerHand);
            if (r == -1) {
                g = gMgScene;
                a0 = g ? g->mCredits : 0;
                a1 = g ? g->mHudScore : 0;
                Mg_SaveRecordPair(a0, a1 - 1);
                mStateTimer = 90;
            } else if (r == 1) {
                g = gMgScene;
                {
                    int *tbl = sCardHandPayouts;
                    int scale;
                    int prod;
                    a0 = g ? g->mCredits : 0;
                    r = tbl[t5];
                    scale = gMgCoinsInPlay;
                    prod = r * scale + a0;
                    r = g ? g->mHudScore : 0;
                    Mg_SaveRecordPair(prod, r + 1);
                }
                mStateTimer = 30;
            } else {
                mStateTimer = 90;
            }
            mState++;
        }
        break;
    case 13:
        mStateTimer--;
        if (mStateTimer == 0) {
            r = dScMgCard_c::CompareHands(mPlayerHand, mDealerHand);
            if (r == -1) {
                mDealer.PlayLose();
                g = gMgScene;
                if (g != 0) {
                    if (g->mHudScore > 0) {
                        g->mHudScore = g->mHudScore - 1;
                    }
                }
                Mg_SetSharedState(MG_STATE_LOSE);
            } else if (r == 1) {
                mDealer.PlayWin();
                g = gMgScene;
                if (g != 0) {
                    if (g->mHudScore < 0x270f) {
                        g->mHudScore++;
                    }
                    a1 = g->mHudScore;
                    if (a1 > g->mBestHudScore)
                        g->mBestHudScore = a1;
                }
                Mg_SubmitScore(mHudScore);
                Mg_SetSharedState(MG_STATE_WIN);
            } else {
                Mg_SetSharedState(MG_STATE_DRAW);
                Sound::PlayBank2_2D(0x140);
                Sound::PlayBank2_2D(0x138);
            }
            mPromptEnabled = 0;
            mStateTimer = 0;
            mState++;
        }
        break;
    }

    for (n = 0; n < 5; n++) {
        mPlayerHand[n].Update();
        mDealerHand[n].Update();
    }
    sCardSwapRequested = 0;
}

/* Slot 6. mDealer is the 0x270-byte table this family of scenes shares;
 * Dealer::Update steps it. */
s32 dScMgCard_c::Behavior()
{
    mFrameCounter += 1;
    mDealer.Update();
    UpdateState();
    MgCoins_Update();
    return 1;
}

/* dScMgCard_c::Render -- vtable slot 9.
 *
 * Attributed by tools/rtti_vtables.py --own dScMgCard_c, this class's own slot 9
 * (dScMgBase_c::Render). */
s32 dScMgCard_c::Render()
{
    int hiddenRank;
    short state;
    int i;
    int y;

    Camera_InitDealerView(&mCamera);

    state = this->mState;
    if (state > 3 && state < 0x11) {
        hiddenRank = -1;
        if (state > 0xe) {
            if (this->mFrameCounter & 8) {
                if (dScMgCard_c::CompareHands(mPlayerHand, mDealerHand) == 1) {
                    hiddenRank = 6 - dScMgCard_c::EvaluateHand(mPlayerHand, 0);
                }
            }
        }

        i = 0;
        y = 0xc;
        for (; i < 6; i++) {
            if (i != hiddenRank)
                RenderOamMainScreen(sCardPayoutRowSprites[i], 40, y, -1, -1);
            y += 0x10;
        }

        RenderOamMainScreen(data_ov006_02134028, 40, 56, -1, -1);
    }

    DrawCredits(0xc, 0xc, 0);
    DrawScoreTally(0xe0, 0x14, 1);

    if (this->mScore < this->mHudScore)
        this->mScore = this->mHudScore;
    Mg_SubmitScore(this->mScore);

    MgCoins_Draw();

    RenderHud();

    {
        /* The player's five cards, element 4 first: a card outside the marked
         * pair always draws, a marked one draws on the blink phase only.
         * Spelled as indexed member access -- mValue read, Render() called
         * through the element's own vtable, k walking 4 down to 0 -- which
         * matches the cartridge byte-identically (0x228/0x228). The folded
         * one-walker member form (a typed pointer stepping back 0x30 a
         * card) is the spelling that measurably moves bytes (0x210), and is
         * not used. */
        int k;
        for (k = 4; k >= 0; k--) {
            unsigned char face = mPlayerHand[k].mValue;
            if ((this->mPlayerHandFace != face && this->mPlayerHandFace2 != face) ||
                (this->mFrameCounter & 8))
                mPlayerHand[k].Render();
        }
    }

    {
        /* the dealer's five: same walk, the dealer's pair */
        int k;
        for (k = 4; k >= 0; k--) {
            unsigned char face = mDealerHand[k].mValue;
            if ((this->mDealerHandFace != face && this->mDealerHandFace2 != face) ||
                (this->mFrameCounter & 8))
                mDealerHand[k].Render();
        }
    }

    mDealer.Draw();
    return 1;
}

/* Slot 3. Only clears three ov006 globals; `this` is never read. */
s32 dScMgCard_c::CleanupResources()
{
    sCardSwapRequested = 0;
    sCardSelectLocked[0] = 0;
    data_ov006_02141770 = 0;
    return 1;
}

/* dScMgCard_c::FillWeights -- sets every one of the six card-face weights to
 * the same value: the deal code passes 5 ("all six faces equally likely"),
 * the win/lose branches pass 0 (the deck goes dead). Coined name; the ROM's
 * symbol is address-only. */
void dScMgCard_c::FillWeights(int v) {
    int i;
    for (i = 0; i < 6; i++) {
        sCardFaceWeights[i] = v;
    }
}

/* dScMgCard_c::DrawCardValue -- one weighted draw from the six-face deck:
 * roll the seeded RNG scaled by the weight total, then walk the weights
 * subtracting until the running sum goes negative -- that face is the draw,
 * and its weight is spent. Coined name; the ROM's symbol is address-only. */
int dScMgCard_c::DrawCardValue(void)
{
  int value = 0;
  int sum = 0;
  int i;
  for (i = 0; i < 6; i++)
  {
      sum += sCardFaceWeights[i];
  }

  sum = RAND_FX_SCALE(sum);
  for (i = 0; i < 6; i++)
  {
      sum -= sCardFaceWeights[i];
      if (sum < 0) {
          value = i & 0xff;
          sCardFaceWeights[i] -= 1;
          break;
      }
  }

  return value;
}

/* dScMgCard_c::FindInState -- index of the first card in the hand sitting in
 * the given state, or -1 when no card is. Coined name; the ROM's symbol is
 * address-only. */
int dScMgCard_c::FindInState(const dMgCardObj_c *hand, int state)
{
    int i;
    for (i = 0; i < 5; i++) {
        if (state == hand->mState)
            return i;
        hand++;
    }
    return -1;
}

/* dScMgCard_c::CountInState -- how many of the hand's five cards sit in the
 * given state. Coined name; the ROM's symbol is address-only. */
int dScMgCard_c::CountInState(const dMgCardObj_c *hand, int state)
{
    int count = 0;
    int i;
    for (i = 0; i < 5; i++) {
        if (state == hand->mState)
            count++;
        hand++;
    }
    return count;
}

/* dScMgCard_c::AllInState -- true only when every card of the hand sits in
 * the given state. Coined name; the ROM's symbol is address-only. */
int dScMgCard_c::AllInState(const dMgCardObj_c *hand, int state)
{
    int i;
    for (i = 0; i < 5; i++) {
        if (state != hand->mState)
            return 0;
        hand++;
    }
    return 1;
}

/* dScMgCard_c::AllLifted -- true only when every card of the hand is raised
 * to the full 0x4000 lift. Coined name; the ROM's symbol is address-only. */
int dScMgCard_c::AllLifted(const dMgCardObj_c *hand)
{
    int i;
    for (i = 0; i < 5; i++) {
        if (hand->mLift < 0x4000)
            return 0;
        hand++;
    }
    return 1;
}

/* dScMgCard_c::CompareHands -- poker comparison of the two five-card hands:
 * histogram each hand's face counts, find each hand's strongest count and
 * its runner-up (preferring the higher face index on equal counts), then
 * compare strongest count, runner-up count,
 * strongest face, runner-up face, in that order. Singleton face values do
 * not break ties. Coined name; the ROM's symbol is address-only. */
int dScMgCard_c::CompareHands(const dMgCardObj_c *handA, const dMgCardObj_c *handB)
{
    short countsA[6];
    short countsB[6];
    /* Integer round-trips preserve the pinned compiler's histogram stores. */
    short *countA = (short *)(int)countsA;
    short *countB = (short *)(int)countsB;
    int bestCountA, nextCountA;
    short bestFaceA, nextFaceA;
    int bestCountB, nextCountB;
    short bestFaceB, nextFaceB;
    int i;
    short faceTemp;

    countA[0] = 0;
    countA[1] = 0;
    countA[2] = 0;
    countA[3] = 0;
    countA[4] = 0;
    countA[5] = 0;
    countB[0] = 0;
    countB[1] = 0;
    countB[2] = 0;
    countB[3] = 0;
    countB[4] = 0;
    countB[5] = 0;

    bestCountA = 0;
    bestFaceA = 6;
    nextCountA = 0;
    nextFaceA = 6;
    bestCountB = 0;
    nextCountB = 0;
    bestFaceB = 6;
    nextFaceB = 6;

    for (i = 0; i < 5; i++) {
        countsA[handA->mValue]++;
        handA++;
        countsB[handB->mValue]++;
        handB++;
    }

    for (i = 0; i < 6; i++) {
        if (bestCountA <= countsA[i]) {
            nextCountA = bestCountA;
            nextFaceA = bestFaceA;
            bestCountA = countsA[i];
            bestFaceA = i;
        } else if (nextCountA <= countsA[i]) {
            nextCountA = countsA[i];
            nextFaceA = i;
        }
        if (bestCountB <= countsB[i]) {
            nextCountB = bestCountB;
            nextFaceB = bestFaceB;
            bestCountB = countsB[i];
            bestFaceB = i;
        } else if (nextCountB <= countsB[i]) {
            nextCountB = countsB[i];
            nextFaceB = i;
        }
    }

    if (bestCountA == nextCountA && bestFaceA < nextFaceA) {
        faceTemp = bestFaceA;
        bestFaceA = nextFaceA;
        nextFaceA = faceTemp;
    }
    if (bestCountB == nextCountB && bestFaceB < nextFaceB) {
        faceTemp = bestFaceB;
        bestFaceB = nextFaceB;
        nextFaceB = faceTemp;
    }

    if (bestCountA > bestCountB) return 1;
    if (bestCountA < bestCountB) return -1;
    if (nextCountA > nextCountB) return 1;
    if (nextCountA < nextCountB) return -1;
    if (bestCountA == 1 && bestCountB == 1) return 0;
    if (bestFaceA > bestFaceB) return 1;
    if (bestFaceA < bestFaceB) return -1;
    if (nextCountA == 1 && nextCountB == 1) return 0;
    if (nextFaceA > nextFaceB) return 1;
    if (nextFaceA < nextFaceB) return -1;
    return 0;
}

/* dScMgCard_c::EvaluateHand -- score one hand on the poker scale (nothing,
 * one pair, two pair, three of a kind, full house, four, five), and when out
 * is non-null, name the faces of the winning combination into it. Coined
 * name; the ROM's symbol is address-only. */
int dScMgCard_c::EvaluateHand(const dMgCardObj_c *hand, s16 *out)
{
    s16 counts[6] = {0};
    int i;
    int j;
    int result = 0;
    int bestCount = 0;
    int nextCount = 0;
    s16 bestFace = 6;
    s16 nextFace = bestFace;

    for (i = 0; i < 5; i++) {
        counts[hand->mValue]++;
        hand++;
    }

    for (j = 0; j < 6; j++) {
        s16 count = counts[j];
        if (bestCount <= count) {
            nextCount = bestCount;
            nextFace = bestFace;
            bestCount = count;
            bestFace = j;
        } else if (nextCount <= count) {
            nextCount = count;
            nextFace = j;
        }
    }

    if (bestCount == nextCount && bestFace < nextFace) {
        s16 faceTemp = bestFace;
        bestFace = nextFace;
        nextFace = faceTemp;
    }

    switch (bestCount) {
    case 2:
        result = (nextCount == 2) ? 2 : 1;
        break;
    case 3:
        result = (nextCount == 2) ? 4 : 3;
        break;
    case 4:
        result = 5;
        break;
    case 5:
        result = 6;
        break;
    default:
        break;
    }

    if (out != 0) {
        if (bestCount > 1)
            out[0] = bestFace;
        if (nextCount > 1)
            out[1] = nextFace;
    }
    return result;
}

/* dScMgCard_c::MarkSingles -- stamp every card whose face appears exactly
 * once in the hand to state 4: the settle step for the cards left out of
 * the winning combination. Coined name; the ROM's symbol is address-only. */
void dScMgCard_c::MarkSingles(dMgCardObj_c *hand){
    int i;
    dMgCardObj_c *card;
    short counts[6];
    short *count = (short *)(int)counts;
    count[0] = 0;
    count[1] = 0;
    count[2] = 0;
    count[3] = 0;
    count[4] = 0;
    count[5] = 0;
    card = hand;
    for (i = 0; i < 5; i++) {
        counts[card->mValue]++;
        card++;
    }
    for (i = 0; i < 5; i++) {
        if (counts[hand->mValue] == 1)
            hand->mState = 4;
        hand++;
    }
}

/* dScMgCard_c::ArrangeHand -- the sort that pulls a scored hand together:
 * histogram the faces, decide the winning combination's two faces (the
 * stronger face first), then bubble the five cards by combination rank
 * through the order table at sCardHandOrder, stamp the combination
 * cards' mComboFlag, and SetHome every card to its sorted slot. Returns
 * whether the order changed at all. Coined name; the ROM's symbol is
 * address-only. */
int dScMgCard_c::ArrangeHand(dMgCardObj_c *hand) {
    s16 counts[6];
    Five order;
    s16 i;
    s32 j;
    s32 t;
    s32 n;
    dMgCardObj_c *p;
    s16 *count;
    s32 bestCount;
    s32 nextCount;
    s32 bestFace;
    s32 nextFace;
    bestCount = 0;
    count = (s16 *)(u32)counts;
    count[0] = bestCount;
    count[1] = bestCount;
    count[2] = bestCount;
    count[3] = bestCount;
    count[4] = bestCount;
    bestFace = 6;
    nextCount = bestCount;
    nextFace = bestFace;
    i = bestCount;
    count[5] = bestCount;
    for (i = 0; i < 5; i++) {
        s32 idx = hand[i].mValue;
        counts[idx] = (s16)(counts[idx] + 1);
    }
    p = hand;

    for (i = 0; i < 6; i++) {
        s32 v = counts[i];
        if (bestCount <= v) {
            nextCount = bestCount;
            nextFace = bestFace;
            bestCount = v;
            bestFace = i;
        } else if (nextCount <= v) {
            nextCount = v;
            nextFace = i;
        }
    }

    if (bestCount == nextCount) {
        if (bestCount > 1) {
            if (nextCount > 1) {
                p = hand;
                for (t = 0; t < 5; t++) {
                    s32 c = p->mValue;
                    if (bestFace == c) {
                        break;
                    }
                    if (nextFace == c) {
                        s32 face = nextFace;
                        nextFace = bestFace;
                        bestFace = face;
                        break;
                    }
                    p++;
                }
            }
        }
    }
    order = sCardHandOrder;
    n = 4;

    {
        do {
            s32 k = 0;
            while (k < n) {
                s32 v1 = order.v[k];
                dMgCardObj_c *ptr1 = &hand[v1];
                s32 u1 = ptr1->mValue;
                s32 next = k + 1;
                s32 v2;
                dMgCardObj_c *ptr2 = &hand[order.v[next]];
                s32 u2 = ptr2->mValue;
                if (u1 == bestFace && bestCount > 1)
                    u1 = -2;
                else if (u1 == nextFace && nextCount > 1)
                    u1 = -1;
                else
                    u1 = 0;
                if (u2 == bestFace && bestCount > 1)
                    u2 = -2;
                else if (u2 == nextFace && nextCount > 1)
                    u2 = -1;
                else
                    u2 = 0;
                if (u1 > u2) {
                    order.v[k] = order.v[next];
                    order.v[next] = v1;
                }

                k++;
            }

            n = n - 1;
        } while (n > 0);
    }

    {
        dMgCardObj_c *q = hand;
        for (j = 0; j < 5; j++) {
            s32 c = q->mValue;
            if ((bestFace == c && bestCount > 1) || (nextFace == c && nextCount > 1))
                q->mComboFlag = 1;
            else
                q->mComboFlag = 0;
            q++;
        }
    }
    for (j = 0; j < 5; j++) {
        s32 v = order.v[j];
        dMgCardObj_c *ptr = &hand[v];
        ptr->SetHome(j);
    }

    for (j = 0; j < 5; j++) {
        if (j != order.v[j]) {
            return 1;
        }
    }

    return 0;
}

/* dScMgCard_c::SettleHand -- the round's settle step: stamp all five cards
 * of one hand to state 9. Coined name; the ROM's symbol is address-only. */
void dScMgCard_c::SettleHand(dMgCardObj_c *hand) {
    int i;
    for (i = 0; i < 5; i++) {
        hand->mState = 9;
        hand++;
    }
}

/* dMgCardObj_c::DealIn -- deal one fresh card in: park it at the {x, y} the
 * source pair names, then retarget the approach steps off GetOffscreenY's
 * start height through the Vector2::SetDiff/Vector2::SetScaled transform pair (the same
 * 1:256 fixed-point rounding both hands use), reset the raise state, and
 * draw its face. The mid-body alias reads the just-stored position back
 * out through memory into the target -- spelled exactly so, because a
 * plain `mTarget = mPos;` lets the registers be reused and the reloads
 * vanish (DealIn diverges on 2004/b56). Coined name; the ROM's symbol is
 * address-only. */
void dMgCardObj_c::DealIn(const s32 *src)
{
    Vector2 delta;
    Vector2 step;
    mPos.x = src[0];
    mPos.y = src[1];
    {
        Vector2 *b = &mPos;
        mTarget = *b;
    }
    mPos.y = GetOffscreenY();
    mPos.x = 0x80000;
    delta.SetDiff(&mTarget, &mPos);
    step.SetScaled(&delta, 0x100);
    mStep = step;
    if (mStep.x < 0)
        mStep.x = -mStep.x;
    mLift = 0;
    mLiftFlag = 0;
    mValue = dScMgCard_c::DrawCardValue();
}

/* dMgCardObj_c::Redeal -- re-fly the card from its own target: the same
 * retarget off GetOffscreenY's start height as DealIn, but from the target
 * pair already on the card, and a wider reset -- the state, the raise
 * amount and its flag, the fly-away stagger, the combo marker -- before
 * drawing a fresh face. Coined name; the ROM's symbol is address-only. */
void dMgCardObj_c::Redeal()
{
    Vector2 delta;
    Vector2 step;
    mPos = mTarget;
    mPos.y = GetOffscreenY();
    mPos.x = 0x80000;
    delta.SetDiff(&mTarget, &mPos);
    step.SetScaled(&delta, 0x100);
    mStep = step;
    if (mStep.x < 0)
        mStep.x = -mStep.x;
    mState = 0;
    mLift = 0;
    mLiftFlag = 0;
    mFlyDelay = 0;
    mComboFlag = 0;
    mValue = dScMgCard_c::DrawCardValue();
}

/* dMgCardObj_c::Update -- vtable slot 1, the player's card motion state
 * machine. mState: 1 fly in from off-screen and settle (2, lift raising, on
 * both axes arriving -- the one card sound); 3 retreat a row (the touched
 * card dodging); 4 deal a fresh card at the deck position (6) after asking
 * GetOffscreenY for the start height; 7 fly home to the mHome.x slot (8);
 * 9 settle into the dealt row; 0xa fly off home after the mFlyDelay stagger.
 * The lift runs every frame below the state block (raised toward 0x4000 =
 * one flip frame per 0x1000 of mLift when mLiftFlag is set). The tail is
 * the touch hit-test: the engine globals gate it, then the card must be
 * mid-lift (state 2 or 3, via the st + 254 (0xfe) wrap trick), fully raised (mLift
 * 0x4000), and inside the touch's on-screen window, with 0x14f picking the
 * card up (state 3) and 0x150 putting it back (state 2). */
void dMgCardObj_c::Update()
{
    int yReached;

    if (mState == 0)
        return;

    if (mState == 1) {
        if (mFlyDelay != 0) {
            ApproachLinear2(mFlyDelay, 0, 1);
            return;
        }
        yReached = ApproachLinear(mPos.y, mTarget.y, mStep.y);
        if (ApproachLinear(mPos.x, mTarget.x, mStep.x) != 0 && yReached != 0) {
            Sound::PlayBank2_2D(0x144);
            mState = 2;
            mLiftFlag = 1;
        }
    }

    if (mLiftFlag != 0)
        ApproachLinear(mLift, 0x4000, 0x200);
    else
        ApproachLinear(mLift, 0, 0x200);

    {
        int state = mState;
        if (state == 3) {
            ApproachLinear(mPos.y, mTarget.y - 0x10000, 0x2000);
        } else if (state == 5) {
            yReached = ApproachLinear(mPos.y, mTarget.y, mStep.y);
            if (ApproachLinear(mPos.x, mTarget.x, mStep.x) != 0 && yReached != 0) {
                Sound::PlayBank2_2D(0x144);
                mState = 2;
                mLiftFlag = 1;
            }
        } else if (state == 2) {
            ApproachLinear(mPos.y, mTarget.y, 0x4000);
        } else if (state == 4 && mLift == 0) {
            int result = GetOffscreenY();
            if (ApproachLinear(mPos.y, result, 0x8000) != 0) {
                mPos.x = 0x80000;
                mState = 6;
                mValue = dScMgCard_c::DrawCardValue();
            }
        } else if (state == 7) {
            if (ApproachLinear(mPos.x, mHome.x, 0x6000) != 0)
                mState = 8;
        } else if (state == 9) {
            ApproachLinear(mPos.y, 0x80000, 0x6000);
        } else if (state == 0xa) {
            if (ApproachLinear2(mFlyDelay, 0, 1) != 0)
                ApproachLinear(mPos.x, mHome.x, mStep.x);
        }
    }

    if (sCardSwapRequested != 0) {
        if (mState == 3) {
            mState = 4;
            mLiftFlag = 0;
        }
        return;
    }
    if (sCardSelectLocked[0] != 0)
        return;

    {
        int touchIndex = gActivePlayerSlot;
        unsigned char touchHeld;
        int touchActive = 0;
        touchHeld = gTouchInfo[touchIndex].held;
        if (touchHeld != 0 && gTouchInfo[touchIndex].edge != 0)
            touchActive = 1;
        if (touchActive == 0)
            return;
        {
            unsigned char state = mState;
            if ((unsigned char)(state + 254) > 1)
                return;
            if (mLift != 0x4000)
                return;
            {
                int touchDeltaX = gTouchInfo[touchIndex].x - (mPos.x >> 12);
                int touchDeltaY = gTouchInfo[touchIndex].y - (mPos.y >> 12);
                if (touchDeltaX <= 7)
                    return;
                if (touchDeltaX >= 0x29)
                    return;
                if (touchDeltaY <= -1)
                    return;
                if (touchDeltaY >= 0x31)
                    return;
                if (state == 2) {
                    func_02012790(0x14f);
                    mState = 3;
                } else {
                    func_02012790(0x150);
                    mState = 2;
                }
            }
        }
    }
}

/* dMgCardObj_c::Render -- vtable slot 0, the player's card. Same table and
 * same index math as the dealer's Render above; the temporaries are spelled
 * out (idx, then e) where the dealer's stay one, because the two bodies'
 * register allocations differ and each spelling is the one its own bytes
 * need. */
void dMgCardObj_c::Render()
{
    int idx;
    unsigned short e;
    if (mState == 0) return;
    idx = (mValue + 1) * 5 + (mLift >> 12);
    e = sCardFaceSprites[idx];
    Hud_RenderSprite(sCardObjSprites[e], (mPos.x >> 12) + 24, (mPos.y >> 12) + 24, -1, -1);
}

/* dMgCardObj_c::GetOffscreenY -- vtable slot 2. The y the card starts flying
 * in from: 6 screens above the table in 1:4096 fixed point. DealIn reads it
 * through the virtual slot, so the dealer's override carries the same value. */
s32 dMgCardObj_c::GetOffscreenY()
{
    return -0x60000;
}

/* dScMgCard_c::RenderHud -- the hand-rank table and the hold prompt. States 4
 * through 0x10 stack six face sprites at x=0x14 from y=0xb0 down; the two
 * hands' highlight pairs (mPlayerHandFace/mPlayerHandFace2 for the player's hand,
 * mDealerHandFace/mDealerHandFace2 for the dealer's) name the rows drawn in a highlight
 * variant -- 1 for the player's values, 2 for the dealer's, and when both
 * hands name the same row the two variants alternate on mFrameCounter bit
 * 4. State 4, once the whole player hand is lifted, adds the prompt
 * sprite at (0x80, 0x58), its variant picking whether every card has
 * reached state 2. Coined name; the ROM's symbol is address-only. */
void dScMgCard_c::RenderHud()
{
    short state = mState;
    if (state > 3 && state < 0x11) {
        int y = 0xb0;
        int i;
        for (i = 0; i < 6; i++) {
            int highlight = 0;
            if ((i == mDealerHandFace && i == mPlayerHandFace) ||
                (i == mDealerHandFace2 && i == mPlayerHandFace2)) {
                if (mFrameCounter & 0x10) highlight = 1; else highlight = 2;
            } else if (i == mDealerHandFace || i == mDealerHandFace2) {
                if (mFrameCounter & 0x10) highlight = 2;
            } else if (i == mPlayerHandFace || i == mPlayerHandFace2) {
                if (mFrameCounter & 0x10) highlight = 1;
            }
            Hud_RenderSprite(sCardPayoutHighlightSprites[i][highlight], 0x14, y, -1, -1);
            y -= 0x10;
        }
    }
    if (mState != 4)
        return;
    if (dScMgCard_c::AllLifted(mPlayerHand) == 0)
        return;
    if (dScMgCard_c::AllInState(mPlayerHand, 2) == 0)
        Hud_RenderSprite(sCardHudSprites[0], 0x80, 0x58, -1, -1);
    else
        Hud_RenderSprite(sCardHudSprites[1], 0x80, 0x58, -1, -1);
}

/* dMgCardObj_c::SetHome -- aim the card at home slot n (the row pitch is
 * 0x28, the first slot sits at 0x2c) and put it into state 7, the fly-home
 * step. Coined name; the ROM's symbol is address-only. */
void dMgCardObj_c::SetHome(s32 n) {
    mHome.x = (n * 0x28 + 0x2c) << 0xc;
    mHome.y = 0x80000;
    mState = 7;
}

/* dMgCardObj_c::FlyOff -- the end-of-round fly-away: home becomes the
 * off-screen left, the y step tracks the card's own height, and the
 * x step's frame count becomes the stagger -- one card leaves per frame,
 * counted down from how high the card sits. State 0xa is the fly-away
 * step. Coined name; the ROM's symbol is address-only. */
void dMgCardObj_c::FlyOff() {
    mHome.x = -0x28000;
    mHome.y = mPos.y;
    int t = mPos.x;
    s32 ip = 0x80000 - t;
    mFlyDelay = ip / 0x10000;
    mStep.x = 0x10000;
    mStep.y = 0;
    mState = 0xa;
}

/* dMgDilarCardObj_c::GetOffscreenY -- vtable slot 2, the same answer the base
 * gives: both hands' cards fly in from 6 screens above the table (-0x60000
 * in 1:4096 fixed point), and the override exists so the dealer's class
 * carries the full set of its own slots. */
s32 dMgDilarCardObj_c::GetOffscreenY()
{
    return -0x60000;
}

/* dMgDilarCardObj_c::Update -- vtable slot 1, the dealer's card motion.
 * Same states as the player's card (see dMgCardObj_c::Update below) minus
 * the touch handling -- the dealer's card is never touched -- with state 9
 * approaching the row the card was dealt into (0x10000, the dealer's row,
 * where the base flies its player's cards to 0x80000) and the early-return
 * chain kept in exactly this order for the register allocation. */
void dMgDilarCardObj_c::Update()
{
    if (mState == 0)
        return;

    if (mLiftFlag != 0)
        ApproachLinear(mLift, 0x4000, 0x200);
    else
        ApproachLinear(mLift, 0, 0x200);

    u8 state = mState;

    if (state == 5) {
        int r5 = ApproachLinear(mPos.y, mTarget.y, mStep.y);
        int r0 = ApproachLinear(mPos.x, mTarget.x, mStep.x);
        if (r5 == 0)
            return;
        if (r0 != 0)
            mState = 1;
        return;
    }

    if (state == 4 && mLift == 0) {
        int v = GetOffscreenY();
        int r0 = ApproachLinear(mPos.y, v, 0x8000);
        if (r0 == 0)
            return;
        mPos.x = 0x80000;
        mState = 6;
        mValue = dScMgCard_c::DrawCardValue();
        return;
    }

    if (state == 7) {
        int r0 = ApproachLinear(mPos.x, mHome.x, 0x6000);
        if (r0 != 0)
            mState = 8;
        return;
    }

    if (state == 9) {
        ApproachLinear(mPos.y, 0x10000, 0x6000);
        return;
    }

    if (state == 1) {
        if (mFlyDelay != 0) {
            ApproachLinear2(mFlyDelay, 0, 1);
            return;
        }
        ApproachLinear(mPos.y, mTarget.y, mStep.y);
        ApproachLinear(mPos.x, mTarget.x, mStep.x);
        return;
    }

    if (state != 0xa)
        return;

    if (ApproachLinear2(mFlyDelay, 0, 1) == 0)
        return;

    ApproachLinear(mPos.x, mHome.x, mStep.x);
}

/* dMgDilarCardObj_c::Render -- vtable slot 0, the dealer's card face down.
 * The sprite bank table sCardFaceSprites is indexed by the card's face
 * (mValue + 1, the +1 skipping the card-back row) and its flip frame
 * (mLift >> 12), and Hud_RenderSprite takes the 1:4096 fixed-point mPos.x/mPos.y
 * back down to pixels, plus the 24-pixel hand margin. Kept compact -- one index
 * temporary -- because that is the register shape the cartridge carries;
 * the base class's Render below spells its temporaries out instead, and
 * the two spellings are not interchangeable. */
void dMgDilarCardObj_c::Render()
{
  int k;
  if(mState==0) return;
  k = sCardFaceSprites[(mValue + 1) * 5 + (mLift >> 12)];
  Hud_RenderSprite(sCardObjSprites[k], (mPos.x >> 12) + 24, (mPos.y >> 12) + 24, -1, -1);
}

/* -------------------------------------------------------------------------- */
/* The ROM's D1 sets this class's vptr, then the base's, with no call: the
 * base destructor below is inlined into it. */
dMgDilarCardObj_c::~dMgDilarCardObj_c() {}

/* Defined last so its D1 sits below the dealer card's, as in the ROM.
 * auto_inline lets the dealer card's destructor above inline this body even
 * though it comes later. Without it that D1 calls this class's D2 and is 0x24
 * bytes, not 0x1c. With auto_inline on for the whole file, five scene methods
 * stop matching, so it is scoped to this one definition. Defining this
 * destructor `inline` instead puts its D1 between the scene's D1 and D0.
 * Round 64: both destructors defined `{}` in the class body give the right
 * bytes for both D1s, but both land between the scene's D1 and D0. auto_inline
 * on file-wide with inline_max_size 4, 8, 16 or 32 inlines into the class
 * factory and the dealer card's constructor and still leaves that D1 calling
 * this one (0x24); at 32 StartRound, ArrangeHand and UpdateState change too. */
#pragma push
/* Kept (#821 r79): the base destructor defined plainly before the dealer's is a 0x24 D1 that
   calls D2; an inline definition there or at the end of the file puts D1 between the scene's D1
   and D0, and D0 is not emitted. */
#pragma auto_inline on
dMgCardObj_c::~dMgCardObj_c() {}
#pragma pop

/* The destructor is DEFINED INLINE in include/dScMgCard_c.h. mwcc emits the
 * D1/D0 pair at ROM ordinals 1 and 2 (0x020d95a4 size 0x94, 0x020d9638 size
 * 0xa8) from the vtable slots that name them, in cartridge order -- written
 * out of line here it emitted D0 ahead of D1 and rombuild's fail-closed
 * isolate refused the TU. The header's own banner carries the full reason. */

/* The sprite-pointer table Render indexes by card kind: the elements are
 * not constant, so the cartridge fills it at load time from
 * sMgCardSprites in suit order. */
OamAttr *sCardObjSprites[15] = {sMgCardSprites[0],   sMgCardSprites[1],   sMgCardSprites[2],
                                sMgCardSprites[5],   sMgCardSprites[6],   sMgCardSprites[0xd],
                                sMgCardSprites[0xe], sMgCardSprites[0xb], sMgCardSprites[0xc],
                                sMgCardSprites[7],   sMgCardSprites[8],   sMgCardSprites[9],
                                sMgCardSprites[0xa], sMgCardSprites[3],   sMgCardSprites[4]};

/* The card-table templates Init rewrites in place: attr0's shape field to 1
   and attr2's palette bank to 0, walking until attr3 == 0xffff. */
OamAttr data_ov006_0213402c[8] = {
    {0x00cc, 0xc1dc, 0x0008, 0x0000}, {0x80cc, 0x401c, 0x0010, 0x0000},
    {0x80ec, 0x401c, 0x0090, 0x0000}, {0x400c, 0xc1dc, 0x0108, 0x0000},
    {0x800c, 0x401c, 0x0110, 0x0000}, {0x402c, 0x41dc, 0x0188, 0x0000},
    {0x402c, 0x41fc, 0x018c, 0x0000}, {0x002c, 0x001c, 0x0190, 0xffff},
};

/* The two play-field sprite lists sCardHudSprites selects between. */
OamAttr data_ov006_02134074[22] = {
    {0x40f8, 0x81c0, 0x01c0, 0x0000}, {0x40f8, 0x81e0, 0x01c4, 0x0000},
    {0x40f8, 0x8000, 0x01c8, 0x0000}, {0x40f8, 0x8020, 0x01cc, 0x0000},
    {0x80f0, 0x41b8, 0x0106, 0x0000}, {0x80f0, 0x4040, 0x0108, 0x0000},
    {0x80f0, 0x41d8, 0x0107, 0x0000}, {0x80f0, 0x41e0, 0x0107, 0x0000},
    {0x80f0, 0x41e8, 0x0107, 0x0000}, {0x80f0, 0x41f0, 0x0107, 0x0000},
    {0x80f0, 0x41f8, 0x0107, 0x0000}, {0x80f0, 0x4000, 0x0107, 0x0000},
    {0x80f0, 0x4008, 0x0107, 0x0000}, {0x80f0, 0x4010, 0x0107, 0x0000},
    {0x80f0, 0x4018, 0x0107, 0x0000}, {0x80f0, 0x4020, 0x0107, 0x0000},
    {0x80f0, 0x4028, 0x0107, 0x0000}, {0x80f0, 0x41d0, 0x0107, 0x0000},
    {0x80f0, 0x4030, 0x0107, 0x0000}, {0x80f0, 0x41c8, 0x0107, 0x0000},
    {0x80f0, 0x4038, 0x0107, 0x0000}, {0x80f0, 0x41c0, 0x0107, 0xffff},
};
OamAttr data_ov006_02134124[22] = {
    {0x40f8, 0x81c0, 0x0180, 0x0000}, {0x40f8, 0x81e0, 0x0184, 0x0000},
    {0x40f8, 0x8000, 0x0188, 0x0000}, {0x40f8, 0x8020, 0x018c, 0x0000},
    {0x80f0, 0x41b8, 0x0106, 0x0000}, {0x80f0, 0x4040, 0x0108, 0x0000},
    {0x80f0, 0x41d8, 0x0107, 0x0000}, {0x80f0, 0x41e0, 0x0107, 0x0000},
    {0x80f0, 0x41e8, 0x0107, 0x0000}, {0x80f0, 0x41f0, 0x0107, 0x0000},
    {0x80f0, 0x41f8, 0x0107, 0x0000}, {0x80f0, 0x4000, 0x0107, 0x0000},
    {0x80f0, 0x4008, 0x0107, 0x0000}, {0x80f0, 0x4010, 0x0107, 0x0000},
    {0x80f0, 0x4018, 0x0107, 0x0000}, {0x80f0, 0x4020, 0x0107, 0x0000},
    {0x80f0, 0x4028, 0x0107, 0x0000}, {0x80f0, 0x41d0, 0x0107, 0x0000},
    {0x80f0, 0x4030, 0x0107, 0x0000}, {0x80f0, 0x41c8, 0x0107, 0x0000},
    {0x80f0, 0x4038, 0x0107, 0x0000}, {0x80f0, 0x41c0, 0x0107, 0xffff},
};

/* Single-sprite lists between the play-field pair and the coin popup list;
   this scene does not index them. */
OamAttr data_ov006_021341d4[1] = {
    {0x80f0, 0x41fc, 0x000f, 0xffff},
};
OamAttr data_ov006_021341dc[1] = {
    {0x80f0, 0x41fc, 0x000e, 0xffff},
};
OamAttr data_ov006_021341e4[1] = {
    {0x80f0, 0x81f8, 0x0008, 0xffff},
};
