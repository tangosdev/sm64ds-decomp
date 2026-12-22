//cpp
/**
 * KM1 drifting platforms (`dorifu`).
 *
 * No fields of its own. InitResources / CleanupResources hand this
 * overlay's five-plank file table to daObjDorifu_c's shared
 * overloads. Each daObjDorifuResources row is modelFile, clsnFile,
 * clps: InitResources loads modelFile with dExtSimpleModel_c::LoadFile,
 * clsnFile with dBgW_Kc::LoadFile, clps as CLPS into SetFile.
 * ov043 sinit constructs those SharedFilePtrs as file IDs
 * 1609 / 1610, 1611 / 1612, 1613 / 1614, 1615 / 1616, 1617 / 1618.
 *
 * The five-entry table is defined in this TU (retail places it
 * after the profile, before the vtable).
 *
 * The ten file handles at 02112658..021126a8 are defined here too;
 * mwcc emits __sinit_d_a_obj_km1_dorifu.cpp from the definitions at the
 * bottom (retail initializer order, file IDs 0x649..0x652).
 *
 * daObjKm1_Dorifu_c_classInit is reconstructed (RTTI
 * daObjKm1_Dorifu_c, KM1_DORIFU registry). Retail does not
 * store that spelling.
 *
 * The CLPS names follow the km1_dorifu0..4 collision assets. Each
 * block has two entries, both used by that asset's KCL triangles.
 * These are inferred names; the file handles retain numeric names.
 */

/* Runtime asset handles resolved through the overlay 0 file table. */
enum d_a_obj_km1_dorifu_AssetId {
    ASSET_KM1_DORIFU0_BMD = 0x0649,
    ASSET_KM1_DORIFU0_KCL = 0x064a,
    ASSET_KM1_DORIFU1_BMD = 0x064b,
    ASSET_KM1_DORIFU1_KCL = 0x064c,
    ASSET_KM1_DORIFU2_BMD = 0x064d,
    ASSET_KM1_DORIFU2_KCL = 0x064e,
    ASSET_KM1_DORIFU3_BMD = 0x064f,
    ASSET_KM1_DORIFU3_KCL = 0x0650,
    ASSET_KM1_DORIFU4_BMD = 0x0651,
    ASSET_KM1_DORIFU4_KCL = 0x0652
};

#include "daObjKm1_Dorifu_c.h"
#include "SpawnInfo.h"
#include "CLPS.h"

extern ModelFile gKm1Dorifu0ModelFile;
extern ClsnFile gKm1Dorifu0CollisionFile;
extern CLPS_Block sKm1Dorifu0Clps;
extern ModelFile gKm1Dorifu1ModelFile;
extern ClsnFile gKm1Dorifu1CollisionFile;
extern CLPS_Block sKm1Dorifu1Clps;
extern ModelFile gKm1Dorifu2ModelFile;
extern ClsnFile gKm1Dorifu2CollisionFile;
extern CLPS_Block sKm1Dorifu2Clps;
extern ModelFile gKm1Dorifu3ModelFile;
extern ClsnFile gKm1Dorifu3CollisionFile;
extern CLPS_Block sKm1Dorifu3Clps;
extern ModelFile gKm1Dorifu4ModelFile;
extern ClsnFile gKm1Dorifu4CollisionFile;
extern CLPS_Block sKm1Dorifu4Clps;

daObjKm1_Dorifu_c *daObjKm1_Dorifu_c_classInit() {
    return new daObjKm1_Dorifu_c();
}

extern "C" SpawnInfo<daObjKm1_Dorifu_c> g_profile_KM1_DORIFU = {
    daObjKm1_Dorifu_c_classInit,
    0x0086, /* KM1_DORIFU registry id 134 */
    0x00af,
    0,
    0x00500000,
    0x01000000,
    0x02000000,
    0};

daObjDorifuResources data_ov043_02112518[5] = {
    {&gKm1Dorifu0ModelFile, &gKm1Dorifu0CollisionFile, &sKm1Dorifu0Clps},
    {&gKm1Dorifu1ModelFile, &gKm1Dorifu1CollisionFile, &sKm1Dorifu1Clps},
    {&gKm1Dorifu2ModelFile, &gKm1Dorifu2CollisionFile, &sKm1Dorifu2Clps},
    {&gKm1Dorifu3ModelFile, &gKm1Dorifu3CollisionFile, &sKm1Dorifu3Clps},
    {&gKm1Dorifu4ModelFile, &gKm1Dorifu4CollisionFile, &sKm1Dorifu4Clps}};

s32 daObjKm1_Dorifu_c::InitResources() {
    return daObjDorifu_c::InitResources(data_ov043_02112518);
}

s32 daObjKm1_Dorifu_c::CleanupResources() {
    return daObjDorifu_c::CleanupResources(data_ov043_02112518);
}

/* Order is the retail initializer: models 0x649/0x64b/0x64d/0x64f/0x651,
 * then collisions 0x64a/0x64c/0x64e/0x650/0x652. mwcc emits
 * __sinit_d_a_obj_km1_dorifu.cpp from these ten definitions. */
ModelFile gKm1Dorifu0ModelFile(ASSET_KM1_DORIFU0_BMD);
ModelFile gKm1Dorifu1ModelFile(ASSET_KM1_DORIFU1_BMD);
ModelFile gKm1Dorifu2ModelFile(ASSET_KM1_DORIFU2_BMD);
ModelFile gKm1Dorifu3ModelFile(ASSET_KM1_DORIFU3_BMD);
ModelFile gKm1Dorifu4ModelFile(ASSET_KM1_DORIFU4_BMD);
ClsnFile gKm1Dorifu0CollisionFile(ASSET_KM1_DORIFU0_KCL);
ClsnFile gKm1Dorifu1CollisionFile(ASSET_KM1_DORIFU1_KCL);
ClsnFile gKm1Dorifu2CollisionFile(ASSET_KM1_DORIFU2_KCL);
ClsnFile gKm1Dorifu3CollisionFile(ASSET_KM1_DORIFU3_KCL);
ClsnFile gKm1Dorifu4CollisionFile(ASSET_KM1_DORIFU4_KCL);
