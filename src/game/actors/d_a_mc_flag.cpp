//cpp
/* FLAG (342) -- ov009/daMcFlag_c, castle grounds flag.
 *
 * ov009 is mixed (DOCK_POLE / CASTLE_WATER / METAL_NET / FLAG / BIRD).
 * RTTI ov009:0x02113b60 names daMcFlag_c; the debug table names MC_FLAG.
 * This is the flag, not metalnet and not castle water.
 *
 * Factory is `return new daMcFlag_c()`, through the inherited fBase_c::operator
 * new (`_ZN7fBase_cnwEm`). Definitions run in reverse address
 * order for mwccarm 2004/b56. The inline destructor in the header emits the
 * required D1/D0 pair; `new` odr-uses the class so that pair is emitted here.
 */

/* Runtime asset handles resolved through the overlay 0 file table. */
enum d_a_mc_flag_AssetId { ASSET_MC_FLAG_BMD = 0x068d, ASSET_MC_FLAG_WAIT_BCA = 0x068e };

#include "daMcFlag_c.h"
#include "SharedFilePtr.h"
#include "math/MtxStack.h"
#include "SpawnInfo.h"

extern ModelFile gMcFlagModelFile;
extern AnimFile gMcFlagWaitAnimationFile;

/* -------------------------------------------------------------------------- */
/* -------------------------------------------------------------------------- */
daMcFlag_c *daMcFlag_c_classInit() {
    return new daMcFlag_c();
}

/* -------------------------------------------------------------------------- */
/* -------------------------------------------------------------------------- */
s32 daMcFlag_c::InitResources() {
    mAnmModel.SetFile(dExtSimpleModel_c::LoadFile(gMcFlagModelFile), 1, -1);
    mAnmModel.SetAnim(dExtFrameCtrl_c::LoadFile(gMcFlagWaitAnimationFile), 0, 0x1000, 0);
    return 1;
}

/* -------------------------------------------------------------------------- */
/* -------------------------------------------------------------------------- */
s32 daMcFlag_c::Behavior() {
    mAnmModel.Advance();
    Matrix4x3_FromRotationY(&mAnmModel.mat4x3, mAngle.y);
    mAnmModel.mat4x3.t.x = mPos.x >> 3;
    mAnmModel.mat4x3.t.y = mPos.y >> 3;
    mAnmModel.mat4x3.t.z = mPos.z >> 3;
    return 1;
}

/* -------------------------------------------------------------------------- */
/* -------------------------------------------------------------------------- */
s32 daMcFlag_c::Render() {
    mAnmModel.Render(0);
    return 1;
}

/* -------------------------------------------------------------------------- */
/* -------------------------------------------------------------------------- */
s32 daMcFlag_c::CleanupResources() {
    gMcFlagModelFile.Release();
    gMcFlagWaitAnimationFile.Release();
    return 1;
}

ModelFile gMcFlagModelFile(ASSET_MC_FLAG_BMD);
AnimFile gMcFlagWaitAnimationFile(ASSET_MC_FLAG_WAIT_BCA);

extern "C" {
u32 data_ov009_02113ed8[2];
}

extern "C" SpawnInfo<daMcFlag_c> g_profile_MC_FLAG = {
    daMcFlag_c_classInit, 342, 342, 0x20000003, 0x000c8000, 0x000c8000, 0x03000000, 0x00000000};

#pragma explicit_zero_data on
extern "C" u32 data_ov009_02113c1c[1] = {0};
#pragma explicit_zero_data off
