//cpp
/* daObjWanwanShutter_c, the Bob-omb Battlefield Chain Chomp fence
 * (WANWAN_SHUTTER). This is the fence, not the chomp.
 *
 * NOTES:
 * - Break (0x02112ea8) is called by daWanwan_c when the chomp breaks out.
 * - The destructor stays inline in the header.
 */
/* Runtime asset handles resolved through the overlay 0 file table. */
enum d_a_obj_wanwan_shutter_AssetId {
    ASSET_B_WAN_SHUTTER_BMD = 0x05a7,
    ASSET_B_WAN_SHUTTER_KCL = 0x05a8
};

#include "daObjWanwanShutter_c.h"
#include "Sound.h"
#include "Particle__System.h"
#include "ParticleIds.h"
#include "SharedFilePtr.h"

/* This overlay's file handles and collision-parameter block. The two handles
   are constructed by this TU's static initializer. */
extern ModelFile gBWanShutterModelFile;    /* the BMD model */
extern ClsnFile gBWanShutterCollisionFile; /* the KCL collision mesh */
extern CLPS_Block data_ov014_02114558;

/* Reconstructed source-style name. Historical alias: ChainChompFence_Spawn.
 *
 * Every instruction the cartridge has here falls out of the one `new`.
 * 0x02113080 loads 800 = 0x320 -- the class's own size -- into the header's
 * inline operator new; 0x02113090 calls dBgActor_c's C2 and the store at
 * 0x0211309c lays down this class's vptr. The null check is the one `new`
 * itself emits. */
daObjWanwanShutter_c *daObjWanwanShutter_c_classInit(void) {
    return new daObjWanwanShutter_c();
}

/* Vtable slot 0. Loads the fence's model and collision mesh and plants both at
   the actor's position. Scale 0x1000 is 1.0. */
int daObjWanwanShutter_c::InitResources() {
    mModel.SetFile(dExtSimpleModel_c::LoadFile(gBWanShutterModelFile), 1, -1);
    UpdateModelPosAndRotY();
    UpdateClsnPosAndRot();
    {
        KCL_File *kcl = dBgW_Kc::LoadFile(gBWanShutterCollisionFile);
        mMeshCollider.SetFile(kcl, mClsnMat, 0x1000, mAngle.y, data_ov014_02114558);
    }
    return 1;
}

int daObjWanwanShutter_c::Behavior() {
    if (mDisabled != 0)
        return 1;
    IsClsnInRange(0, 0);
    return 1;
}

int daObjWanwanShutter_c::Render() {
    if (mDisabled != 0)
        return 1;
    mModel.Render(0);
    return 1;
}

int daObjWanwanShutter_c::CleanupResources() {
    if (mMeshCollider.IsEnabled())
        mMeshCollider.Disable();
    gBWanShutterModelFile.Release();
    gBWanShutterCollisionFile.Release();
    return 1;
}

/* The chomp's "break the fence" trigger, reached from daWanwan_c when the
   chomp finishes its lunge at the gate. Plays bank-3 sound 0xf at camera-space
   position, spawns particle 0x1e 300.0 above the fence, poofs, sets mDisabled
   so Behavior/Render go idle, and drops the collider out of the world. */
void daObjWanwanShutter_c::Break() {
    Vector3 v[2];
    Sound::PlayBank3(0xf, mCamSpacePos);
    {
        int ty = mPos.y;
        int tz = mPos.z;
        int tx = mPos.x;
        v[0].x = tx;
        v[0].y = ty + 0x12c000;
        v[0].z = tz;
    }
    Particle::System::NewSimple(kPtclChompGateBreak, v[0].x, v[0].y, v[0].z);
    v[1].x = v[0].x;
    v[1].y = v[0].y;
    v[1].z = v[0].z;
    PoofDustAt(v[1]);
    mDisabled = 1;
    if (mMeshCollider.IsEnabled())
        mMeshCollider.Disable();
}

/* NOT WRITTEN HERE ON PURPOSE. The inline `~daObjWanwanShutter_c() {}` in the
   header is the whole source of both variants: from an inline body mwcc emits
   D1 and then D0 -- the cartridge's own order -- and no D2. Writing the body
   out of line here instead flips them to D0-before-D1 and the isolation step
   rejects the object.

   Their bodies are two vptr stores and three destructor calls, every one a
   consequence of `daObjWanwanShutter_c : dBgActor_c`: this class's vptr, then
   dBgActor_c's -- inlined, because that destructor is defined in its class
   body -- then dBgActor_c's dBgW_KcMbg and dExtSimpleModel_c, then dActor_c. This class
   adds no member with a destructor of its own. */

/* Source order is construction order: model file 1447, then the collision
 * file 1448. The compiler registers each destructor beside the object. */
ModelFile gBWanShutterModelFile(ASSET_B_WAN_SHUTTER_BMD);
ClsnFile gBWanShutterCollisionFile(ASSET_B_WAN_SHUTTER_KCL);
