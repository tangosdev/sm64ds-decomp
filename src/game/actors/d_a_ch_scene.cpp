//cpp
/* ov002/daChScene_c -- EXIT (349), a scene-transition trigger volume.
 *
 * ov002 is mixed. RTTI at ov002 0x02108680 reads `11daChScene_c`; the debug
 * table names EXIT. Historical coined alias: Exit. Ugly RTTI name is final.
 *
 * mwccarm emits ordinary function sections in reverse source order. Keep the
 * ROM-high factory first. The inline destructor in daChScene_c emits the
 * retail D1/D0 pair first and emits no D2 body. Leaf: _ZTI at ov002
 * 0x02108674 is pointed at by exactly one word, 0x021086b0, this class's
 * own vtable slot.
 *
 * LoadLevel, StartExitFaderWipe and IsStarCollectedInLevel are arm9 C
 * helpers with no shared header yet, so they keep a local extern "C" block. The data_ globals are arm9 data this TU does
 * not own.
 */

#include "common.h"
#include "daChScene_c.h"
#include "dScene_c.h"
#include "dFdColor_c.h"
#include "daPly_c.h"
#include "dCamera_c.h"
#include "Sound.h"
#include "math/CalcLib.h"
#include "math/MtxStack.h"
#include "SpawnInfo.h"

extern "C" {
/* local extern: these three have no shared header yet. LoadLevel takes the
   definition's wide spelling; the caller narrows the packed bytes itself. */
void StartExitFaderWipe(int);
}
void LoadLevel(int levelID, u32 entranceID, int starID, u32 arg3, s8 returnState);
int IsStarCollectedInLevel(signed char levelID, int starID);

extern u8 gLevelSpecificSetting;
extern unsigned char gLocalPlayerId;
extern daPly_c *gPlayers[];
extern signed char gNextSublevel;
extern signed char gCurrentSublevel;
extern unsigned char gCurrentStarId;
extern dCamera_c *gCamera;
extern dFdColor_c gSceneColorFader;

/* -------------------------------------------------------------------------- */
/* -------------------------------------------------------------------------- */
/* Reconstructed source-style name: SM64DS proves daChScene_c through RTTI,
 * allocation size, vtable identity, and the CH_SCENE registry profile;
 * later EAD lineage supplies classInit. Exact original spelling is not
 * preserved. Historical alias: daChScene_c_Spawn.
 *
 * Every instruction the cartridge has here falls out of the one `new`. */
daChScene_c *daChScene_c_classInit() {
    return new daChScene_c();
}

extern "C" SpawnInfo<daChScene_c> g_profile_CH_SCENE = {
    daChScene_c_classInit,
    0x015d, /* behavior priority */
    0x015d, /* render priority */
    0,      /* actorFlags */
    0,
    0,
    0,
    0,
};

/* -------------------------------------------------------------------------- */
/* -------------------------------------------------------------------------- */
s32 daChScene_c::InitResources() {
    if (gCurrentSublevel == 8 && gCurrentStarId != 1) {
        if (IsStarCollectedInLevel(8, 1) != 0)
            return 0;
    }

    if ((unsigned char)(param1 >> 24) == 0x12) {
        if (IsStarCollectedInLevel(0x12, 1) != 0) {
            mPos.x += 0x802000;
        }
    }

    if (gCurrentSublevel == 0x20) {
        mScale.x = 0x2bc0000;
        mScale.y = 0x3200000;
    } else if (gCurrentSublevel == 0x22) {
        mScale.x = 0x3e80000;
        mScale.y = 0x3e80000;
    } else {
        mScale.x = (((param1 & 15) + 1) * 0x64000) >> 1;
        mScale.y = (((param1 >> 4) & 15) + 1) * 0x64000;
    }

    if (mAngle.x == 0) {
        mScale.x += 0x64000;
        mScale.y += 0x64000;
        mPos.y -= 0x32000;
    }

    Matrix4x3_FromTranslation(&mInvMat, mPos.x, mPos.y, mPos.z);
    Matrix4x3_ApplyInPlaceToRotationY(&mInvMat, -mAngle.y);
    Matrix4x3_ApplyInPlaceToRotationX(&mInvMat, -mAngle.x);
    MTX_Inverse43(&mInvMat, &mInvMat);

    mPos.y += mScale.y >> 1;
    return 1;
}

/* -------------------------------------------------------------------------- */
/* -------------------------------------------------------------------------- */
s32 daChScene_c::Behavior() {
    Vector3 out1;
    Vector3 out2;
    daPly_c *player = gPlayers[gLocalPlayerId];
    if (mHorzSpeed != 0) {
        MTX_MultVec43(&player->mPos, &mInvMat, &out1);
        if (out1.z > mHorzSpeed || out1.z < -0x300000) {
            out1.z = mHorzSpeed;
            gScratchMtx = mInvMat;
            MTX_Inverse43(&gScratchMtx, &gScratchMtx);
            MTX_MultVec43(&out1, &gScratchMtx, &player->mPos);
        }
        mHorzSpeed -= 0x20000;
        if (mHorzSpeed < -0x300000) {
            mHorzSpeed = -0x300000;
            if (gNextSublevel < 0) {
                LoadDestinationLevel();
                dScene_c::SetAndStopColorFader();
                gSceneColorFader.color = 0x7fff;
            }
        }
    } else {
        if (gNextSublevel < 0) {
            if (player->IsStateEnteringLevel() == 0) {
                MTX_MultVec43(&player->mPos, &mInvMat, &out2);
                {
                    int a = out2.x;
                    if (a < 0)
                        a = -a;
                    if (a <= mScale.x) {
                        if (out2.y >= 0 && out2.y <= mScale.y) {
                            if ((out2.z ^ mScale.z) < 0) {
                                dCamera_c *cam;
                                mAngle.z = 0;
                                if (out2.y > 0x100000) {
                                    mAngle.z = 2;
                                } else if (out2.y > 0x60000) {
                                    mAngle.z = 1;
                                }
                                cam = gCamera;
                                if (player->Unk_020c9e5c(7)) {
                                    LoadDestinationLevel();
                                    StartExitFaderWipe(6);
                                    cam->SetFlag_3();
                                } else {
                                    player->SetNoControlState(6, -1, 0);
                                    if (mAngle.x != 0) {
                                        dActor_c *o;
                                        LoadDestinationLevel();
                                        StartExitFaderWipe(5);
                                        cam->SetFlag_3();
                                        o = dActor_c::FindWithActorID(0x12a, 0);
                                        while (o != 0) {
                                            if (Vec3_Dist(&o->mPos, &mPos) < 0x12c000)
                                                break;
                                            o = dActor_c::FindWithActorID(0x12a, o);
                                        }
                                        if (o != 0) {
                                            func_02012790(0x16);
                                        } else if (gNextSublevel == 0xd) {
                                            func_02012790(0x1e);
                                        } else {
                                            func_02012790(0x19);
                                        }
                                    } else {
                                        int t = (signed char)(int)((param1 >> 24));
                                        if (t == 0x1b || t == 0x12) {
                                            LoadDestinationLevel();
                                            dScene_c::SetAndStopColorFader();
                                            gSceneColorFader.color = 0x7fff;
                                        }
                                        mHorzSpeed = out2.z;
                                        cam->LookAtExit(*this);
                                        func_02012790(0x1e);
                                    }
                                }
                            }
                        }
                    }
                }
                mScale.z = out2.z;
            }
        }
    }
    return 1;
}

/* -------------------------------------------------------------------------- */
/* -------------------------------------------------------------------------- */
s32 daChScene_c::Render() {
    return 1;
}

/* -------------------------------------------------------------------------- */
/* -------------------------------------------------------------------------- */
void daChScene_c::OnPendingDestroy() {}

/* -------------------------------------------------------------------------- */
/* -------------------------------------------------------------------------- */
s32 daChScene_c::CleanupResources() {
    return 1;
}

/* -------------------------------------------------------------------------- */
/* -------------------------------------------------------------------------- */
/* Hand the exit band to the next level and load the destination param1
   names: level in the top byte, entrance in the next, and LoadLevel's last
   argument in the third (0xff passes as -1). */
void daChScene_c::LoadDestinationLevel() {
    gLevelSpecificSetting = (u8)mAngle.z;
    {
        u32 v = param1;
        u32 hi = v >> 24;
        u32 mid = (v >> 8) & 0xff;
        if (mid == 0xff)
            mid = -1;
        LoadLevel((s8)hi, (u8)(v >> 16), -1, 0, (s8)mid);
    }
}

/* recovered: real C++ deleting destructor -- the compiler emits the whole body
 *
 * D0 destroys through this class and its bases, then returns the object to its
 * heap; the deallocation is dActor_c's inline `operator delete`, which is why
 * nothing here mentions a heap. Nobody writes that body -- declaring the
 * destructor is enough.
 *
 * Deleted here twice over. The legacy file carried a hand-written mangled-name
 * D0 free function, which next to a real out-of-line D1 in the same TU is an
 * mwcc internal compiler error (ELFgen.c:483), confirmed on
 * InvisiblePole/daCamTag_c/daChRoom_c; and the out-of-line D1 it sat beside is
 * now gone too, into the class body. With the destructor inline, mwcc emits
 * exactly D1 then D0 and no D2 -- the ROM's shape -- so both variants are
 * licensed functions of this TU and neither needs a deadstrip policy row. */

/* recovered: real C++ destructor -- the compiler emits the whole body
 *
 * One vptr store and the base chain's own destruction, every bit of it a
 * consequence of `struct daChScene_c : dActor_c`. This class adds no member
 * with a destructor of its own; Matrix4x3 is a plain aggregate.
 *
 * The destructor body lives in the class declaration in
 * include/daChScene_c.h. Out of line here, mwcc emitted D2, D0, D1; the ROM
 * has D1 at 0x020b09b0 then D0 at 0x020b09d4 and no D2, and production
 * isolation places .text into the spanning delink in emission order, so the
 * out-of-line spelling fails linkcheck even with every byte matching. Inline
 * in the class body it emits D1, D0 and no D2. */
