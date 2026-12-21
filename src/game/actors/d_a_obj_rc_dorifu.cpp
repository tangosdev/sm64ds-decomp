//cpp
/**
 * Rainbow Ride's Tricky Triangles (`dorifu`). Twin of the BitDW
 * leaf (`daObjKm1_Dorifu_c`) and the BitS leaf (`daObjKm3_Dorifu_c`).
 *
 * No fields of its own. InitResources / CleanupResources hand this
 * overlay's five-plank file table to daObjDorifu_c's shared
 * overloads. InitResources loads each slot 0 with dExtSimpleModel_c::LoadFile,
 * slot 1 with dBgW_Kc::LoadFile, slot 2 as CLPS into SetFile.
 * ov036 sinit constructs those SharedFilePtrs as file IDs
 * 1690 / 1691, 1692 / 1693, 1694 / 1695, 1696 / 1697, 1698 / 1699.
 *
 * The five-entry table is defined in this TU. Retail .data
 * order is typeinfo, type-name, profile, table, vtable.
 *
 * daObjRc_Dorifu_c_classInit is reconstructed (RTTI
 * daObjRc_Dorifu_c, RC_DORIFU registry). Retail does not
 * store that spelling.
 *
 * Note: the BMD/KCL SharedFilePtrs and CLPS_Blocks keep their
 * data_ov036_* linker names. The CLPS words sit before this TU's claimed
 * .data (typeinfo at 0x02113e4c); the SharedFilePtrs are BSS.
 */

/* Runtime asset handles resolved through the overlay 0 file table. */
enum d_a_obj_rc_dorifu_AssetId {
    ASSET_RC_DORIFU0_BMD = 0x069a,
    ASSET_RC_DORIFU0_KCL = 0x069b,
    ASSET_RC_DORIFU1_BMD = 0x069c,
    ASSET_RC_DORIFU1_KCL = 0x069d,
    ASSET_RC_DORIFU2_BMD = 0x069e,
    ASSET_RC_DORIFU2_KCL = 0x069f,
    ASSET_RC_DORIFU3_BMD = 0x06a0,
    ASSET_RC_DORIFU3_KCL = 0x06a1,
    ASSET_RC_DORIFU4_BMD = 0x06a2,
    ASSET_RC_DORIFU4_KCL = 0x06a3
};

#include "daObjRc_Dorifu_c.h"
#include "SpawnInfo.h"

/* The five drifting-stair collision blocks; each pairs a floor entry with a
   wall entry under it. */
extern CLPS_Block data_ov036_02112a88;

extern CLPS_Block data_ov036_02112b88;

extern CLPS_Block data_ov036_02112c08;

extern CLPS_Block data_ov036_02112be8;

extern CLPS_Block data_ov036_02112ae8;

extern ModelFile gRcDorifu0ModelFile;
extern ClsnFile gRcDorifu0CollisionFile;
extern ModelFile gRcDorifu1ModelFile;
extern ClsnFile gRcDorifu1CollisionFile;
extern ModelFile gRcDorifu2ModelFile;
extern ClsnFile gRcDorifu2CollisionFile;
extern ModelFile gRcDorifu3ModelFile;
extern ClsnFile gRcDorifu3CollisionFile;
extern ModelFile gRcDorifu4ModelFile;
extern ClsnFile gRcDorifu4CollisionFile;

daObjRc_Dorifu_c *daObjRc_Dorifu_c_classInit() {
    return new daObjRc_Dorifu_c();
}

extern "C" SpawnInfo<daObjRc_Dorifu_c> g_profile_RC_DORIFU = {
    daObjRc_Dorifu_c_classInit,
    0x007b, /* RC_DORIFU registry id 123 */
    0x00fd,
    0,
    0x00500000,
    0x01000000,
    0x02000000,
    0};

daObjDorifuResources data_ov036_02113e88[5] = {
    {&gRcDorifu0ModelFile, &gRcDorifu0CollisionFile, &data_ov036_02112be8},
    {&gRcDorifu1ModelFile, &gRcDorifu1CollisionFile, &data_ov036_02112c08},
    {&gRcDorifu2ModelFile, &gRcDorifu2CollisionFile, &data_ov036_02112a88},
    {&gRcDorifu3ModelFile, &gRcDorifu3CollisionFile, &data_ov036_02112b88},
    {&gRcDorifu4ModelFile, &gRcDorifu4CollisionFile, &data_ov036_02112ae8}};

s32 daObjRc_Dorifu_c::InitResources() {
    return daObjDorifu_c::InitResources(data_ov036_02113e88);
}

s32 daObjRc_Dorifu_c::CleanupResources() {
    return daObjDorifu_c::CleanupResources(data_ov036_02113e88);
}

/* Static-init globals (was the handwritten __sinit_ov036_0211279c shard).
 * Definition order is the retail initializer's construction order: the five
 * model handles (files 1690/1692/1694/1696/1698), then the five collision
 * handles (files 1691/1693/1695/1697/1699). */
ModelFile gRcDorifu0ModelFile(ASSET_RC_DORIFU0_BMD);
ModelFile gRcDorifu1ModelFile(ASSET_RC_DORIFU1_BMD);
ModelFile gRcDorifu2ModelFile(ASSET_RC_DORIFU2_BMD);
ModelFile gRcDorifu3ModelFile(ASSET_RC_DORIFU3_BMD);
ModelFile gRcDorifu4ModelFile(ASSET_RC_DORIFU4_BMD);
ClsnFile gRcDorifu0CollisionFile(ASSET_RC_DORIFU0_KCL);
ClsnFile gRcDorifu1CollisionFile(ASSET_RC_DORIFU1_KCL);
ClsnFile gRcDorifu2CollisionFile(ASSET_RC_DORIFU2_KCL);
ClsnFile gRcDorifu3CollisionFile(ASSET_RC_DORIFU3_KCL);
ClsnFile gRcDorifu4CollisionFile(ASSET_RC_DORIFU4_KCL);
