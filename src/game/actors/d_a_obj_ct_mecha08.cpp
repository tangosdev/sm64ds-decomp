//cpp
/* Tick Tock Clock's up-and-down lift block (CT_MECHA08A/CT_MECHA08B): one
 * class behind two profiles. InitResources loads model and collision,
 * remembers home, seeds speed/timer from per-clock-setting tables. Behavior
 * runs the lift between mHomePos.y and mHomePos.y + 0x14a000; setting 3 parks
 * it at the top, setting 2 re-rolls the timer.
 *
 * 8 functions, ov065 .text 0x0211b7f0..0x0211bbdc, closing with the two
 * classInit factories. The destructor pair comes off the in-class
 * `~daObjCtMecha08_c() {}` and lands D1 (0x0211b7f0) then D0 (0x0211b834),
 * the cartridge's order. Source order is reverse ROM order (2004/b56 emits
 * .text back to front); do not reorder. The four file-scope handles fold
 * the __sinit_ov065_0211c9b8 shard (retail construction order).
 */

// Notes: the data_ov065_0211c0d0 motion table, gLevelSpecificSetting clock byte,
// data_0209e650 RNG, and the ov035 CLPS block stay linker-named.

/* Runtime asset handles resolved through the overlay 0 file table. */
enum daObjCtMecha08_c_AssetId {
    ASSET_CT_MECHA_OBJ08A_BMD = 0x05c8,
    ASSET_CT_MECHA_OBJ08A_KCL = 0x05c9,
    ASSET_CT_MECHA_OBJ08B_BMD = 0x05ca,
    ASSET_CT_MECHA_OBJ08B_KCL = 0x05cb
};

#include "daObjCtMecha08_c.h"
#include "SharedFilePtr.h"
#include "dBgW.h"
#include "math/CalcLib.h"
#include "LevelRng.h"
#include "SpawnInfo.h"

struct CLPS_Block;

/* File-scope objects at the end of this file construct the four resource
 * handles (model files 0x5c8/0x5ca, collision files 0x5c9/0x5cb). mwcc
 * emits __sinit_d_a_obj_ct_mecha08.cpp from those definitions. The
 * CT_MECHA08A handles are named like the 08B pair: this class is a lift
 * block, not a gear. */
extern ModelFile gCtMechaObj08aModelFile;
extern ClsnFile gCtMechaObj08aCollisionFile;

enum {
    CLOCK_SETTING_RANDOM = 2,  /* Behavior re-rolls the timer at random */
    CLOCK_SETTING_STOPPED = 3, /* Behavior parks the lift at the top */
    LIFT_TRAVEL = 0x14a000     /* height above mHomePos.y */
};

extern CLPS_Block data_ov035_021121b8;
/* The lift's motion for one clock setting and direction. */
struct LiftMotion {
    s32 vertSpeed;
    u16 moveTimer;
};
extern const LiftMotion data_ov065_0211c0d0[4][2] = {
    {{0xb000, 0x14}, {-0x9000, 0x1e}},
    {{0x12000, 0xf}, {-0xb000, 0xf}},
    {{0xb000, 0x14}, {-0x9000, 0x0}},
    {{0x0, 0x0}, {0x0, 0x0}},
};
extern u8 gLevelSpecificSetting; /* arm9 clock setting */

/* int-returning, so the ROM materializes the 0/1 before testing it. */
static inline int IsInRange(s32 v, s32 lo, s32 hi) {
    return v >= lo && v <= hi;
}

static inline s32 Clamp(s32 v, s32 lo, s32 hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

daObjCtMecha08_c *daObjCtMecha08_c_classInit_CT_MECHA08A() {
    return new daObjCtMecha08_c();
}

daObjCtMecha08_c *daObjCtMecha08_c_classInit_CT_MECHA08B() {
    return new daObjCtMecha08_c();
}

extern "C" SpawnInfo<daObjCtMecha08_c> g_profile_CT_MECHA08A = {
    daObjCtMecha08_c_classInit_CT_MECHA08A,
    116,
    239,
    0x00000002,
    0x00060000,
    0x00300000,
    0x01000000,
    0x00000000,
};

extern "C" SpawnInfo<daObjCtMecha08_c> g_profile_CT_MECHA08B = {
    daObjCtMecha08_c_classInit_CT_MECHA08B,
    117,
    240,
    0x00000002,
    0x00060000,
    0x00300000,
    0x01000000,
    0x00000000,
};

/* Load both files, remember the placed position as home, and start moving in
   direction 0 with that direction's speed and timer for the current clock
   setting. */
int daObjCtMecha08_c::InitResources() {
    mModel.SetFile(dExtSimpleModel_c::LoadFile(gCtMechaObj08aModelFile), 1, -1);
    UpdateModelPosAndRotY();
    UpdateClsnPosAndRot();
    mMeshCollider.SetFile(dBgW_Kc::LoadFile(gCtMechaObj08aCollisionFile), mClsnMat, 0x199, mAngle.y,
                          data_ov035_021121b8);

    mHomePos.x = mPos.x;
    mHomePos.y = mPos.y;
    mHomePos.z = mPos.z;
    mMoveDir = 0;

    u8 setting = gLevelSpecificSetting;
    mMoveTimer = data_ov065_0211c0d0[setting][mMoveDir].moveTimer;
    mSpeed.y = data_ov065_0211c0d0[setting][mMoveDir].vertSpeed;
    mTerminalVelocity = -0x3c000;
    return 1;
}

/* Setting 3 parks the lift at the top of its travel. Otherwise it moves under
   its own speed, and each time the timer runs out it clamps back inside
   [mHomePos.y, mHomePos.y + 0x14a000], turns round, and reloads speed and timer.
   Setting 2 overrides the timer with 0xa plus a random multiple of 0x14, at most 0x6e.
   The in-range test is an int-returning inline, which is what makes the ROM
   materialize its 0/1 before branching on it. */
int daObjCtMecha08_c::Behavior() {
    if (gLevelSpecificSetting == CLOCK_SETTING_STOPPED) {
        mPos.y = mHomePos.y + LIFT_TRAVEL;
        UpdateModelPosAndRotY();
        if (IsClsnInRange(0, 0) != 0)
            UpdateClsnPosAndRot();
    } else {
        if (DecIfAbove0_Short(&mMoveTimer) == 0) {
            s32 lower, upper;

            UpdatePos(0);
            lower = mHomePos.y;
            upper = lower + LIFT_TRAVEL;
            if (!IsInRange(mPos.y, lower, upper)) {
                mPos.y = Clamp(mPos.y, lower, upper);

                mMoveDir ^= 1;

                int setting = gLevelSpecificSetting;
                u8 d = mMoveDir;
                mMoveTimer = data_ov065_0211c0d0[setting][d].moveTimer;
                d = mMoveDir;
                mSpeed.y = data_ov065_0211c0d0[setting][d].vertSpeed;
                if (gLevelSpecificSetting == CLOCK_SETTING_RANDOM) {
                    u32 rnd = RandomIntInternal(&data_0209e650.value);
                    mMoveTimer = (u16)((rnd % 6) * 20 + 10);
                }
            }
        }

        UpdateModelPosAndRotY();
        if (IsClsnInRange(0, 0) != 0)
            UpdateClsnPosAndRot();
    }
    return 1;
}

int daObjCtMecha08_c::Render() {
    mModel.Render(0);
    return 1;
}

/* Give back exactly what InitResources took: the collider, then both files. */
int daObjCtMecha08_c::CleanupResources() {
    if (mMeshCollider.IsEnabled())
        mMeshCollider.Disable();
    gCtMechaObj08aModelFile.Release();
    gCtMechaObj08aCollisionFile.Release();
    return 1;
}

/* Static-init globals (was the handwritten __sinit_ov065_0211c9b8 shard).
 * Definition order is the retail initializer's construction order. */
ModelFile gCtMechaObj08aModelFile(ASSET_CT_MECHA_OBJ08A_BMD);
ModelFile gCtMechaObj08bModelFile(ASSET_CT_MECHA_OBJ08B_BMD);
ClsnFile gCtMechaObj08aCollisionFile(ASSET_CT_MECHA_OBJ08A_KCL);
ClsnFile gCtMechaObj08bCollisionFile(ASSET_CT_MECHA_OBJ08B_KCL);
