//cpp
/* The tilting platforms' shared base -- ov002/daObjGuragura_c.
 * Abstract: slots 0 (InitResources) and 3 (CleanupResources) are pure.
 * daObjKm2_Gura_c (ov045) and daObjFl_Gura_c (ov064) call
 * InitResourcesFrom / CleanupResourcesFrom with their own file tables.
 *
 * The slab tilts mTilt toward mTiltTarget, arms mSettleDelay on a landing,
 * and reloads the rest pose from gIdentityQuaternion when that countdown hits 0.
 *
 * What stays, and why:
 * - StoodOnCallback keeps #pragma long_calls -- the ROM veneer is the
 *   pooled `ldr ip,[pc,#8]; bx ip` absolute tail-call (size 0x14); a near
 *   `b` to TiltToward in this same TU is 0xc.
 * - Quaternion_SLerp / FromVector3 / Normalize stay untyped (mTilt
 *   is s32[4]).
 * - Rest-pose gIdentityQuaternion and scratch matrix gScratchMtx (arm9).
 *   math/MtxStack.h types MTX_Concat43 as const int *, so this file
 *   keeps its own Matrix4x3 * spellings of the matrix helpers.
 * - Toucher position is (Vector3 *)(arg + 0x5c); the callback arg
 *   is not a typed actor here.
 * - Abstract class -- no factory, no g_profile row (S14).
 */

#pragma defer_codegen off

#include "daObjGuragura_c.h"
#include "SharedFilePtr.h"
#include "math/CalcLib.h"
#include "math/Quaternion.h"

#include "ResourceDescriptor.h"
#include "math/MtxStack.h"

extern Quaternion gIdentityQuaternion; /* identity */

/* dActor_c::mFlags bit 0x08 is written by the framework while the actor is
 * off screen. This int-returning predicate is what makes the ROM
 * materialize 0/1 before testing it. */
static inline int IsOffScreen(dActor_c *actor) {
    return (actor->mFlags & 8) != 0;
}

/* ROM ordinals 0 and 1 -- ov002 0x020b5fd8 (D0, 0x58) and 0x020b6030 (D1,
 * 0x44). No source here: both destructor variants come from the ONE
 * inline body in include/daObjGuragura_c.h, which the class's descendants need
 * visible to inline its vptr store.
 *
 * The two calls below are never executed. Under `#pragma defer_codegen off`
 * the compiler emits ordinary functions at parse time in source order, so the
 * delete-expression pulls the deleting variant out of line first and the
 * explicit destructor call pulls the complete-object variant out second --
 * the cartridge's D0-then-D1 order, which no deferred form reaches without a
 * D2 the image does not contain. A delete-expression for D0 because
 * dBgActor_c declares Kill, a key function reachable from this class. */

/* Not called. Forces the out-of-line copy of the deleting destructor. */
void daObjGuragura_c_EmitDeletingDestructor(daObjGuragura_c *p) {
    delete p;
}

/* Not called. Forces the out-of-line copy of the inline destructor. */
void daObjGuragura_c_EmitDestructor(daObjGuragura_c *p) {
    p->~daObjGuragura_c();
}

/* ROM ordinal 2 -- 0x020b6074, size 0x88.
 * Per-frame tilt: live quaternion to a matrix, offset by position >> 3,
 * apply mAngle.y, publish as the model matrix. */
void daObjGuragura_c::UpdateModelMatrix() {
    Matrix4x3 q;
    Vector3 v;
    Matrix4x3_FromQuaternion(reinterpret_cast<const Quaternion *>(mTilt), &q);
    Vec3_Asr(&v, &mPos, 3);
    Matrix4x3_FromTranslation(&gScratchMtx, v.x, v.y, v.z);
    MTX_Concat43(&q, &gScratchMtx, &gScratchMtx);
    Matrix4x3_ApplyInPlaceToRotationY(&gScratchMtx, mAngle.y);
    mModel.mat4x3 = gScratchMtx;
}

/* ROM ordinal 3 -- 0x020b60fc, size 0x48.
 * Teardown half both leaves call: disable the mesh if live, then release
 * the leaf's two SharedFilePtrs. */
s32 daObjGuragura_c::CleanupResourcesFrom(ResourceDescriptor *descriptor) {
    if (mMeshCollider.IsEnabled())
        mMeshCollider.Disable();
    descriptor->model->Release();
    descriptor->collision->Release();
    return 1;
}

/* ROM ordinal 4 -- vtable slot 9, ov002 0x020b6144. Key function. */
s32 daObjGuragura_c::Render() {
    mModel.Render(0);
    return 1;
}

/* ROM ordinal 5 -- vtable slot 6, ov002 0x020b616c. */
s32 daObjGuragura_c::Behavior() {
    if (IsOffScreen(this)) {
        if (mMeshCollider.IsEnabled()) {
            mMeshCollider.Disable();
        }
        return 1;
    }
    if (DecIfAbove0_Byte(&mSettleDelay) == 0) {
        mTiltTarget[0] = gIdentityQuaternion.x;
        mTiltTarget[1] = gIdentityQuaternion.y;
        mTiltTarget[2] = gIdentityQuaternion.z;
        mTiltTarget[3] = gIdentityQuaternion.w;
    }
    Quaternion_SLerp(mTilt, mTiltTarget, 0x199, mTilt);
    UpdateModelMatrix();
    if (IsClsnInRange(0, 0)) {
        UpdateClsnPosAndRot();
    }
    mBumped = 0;
    return 1;
}

/* ROM ordinal 6 -- 0x020b6244, size 0x88.
 * Shared resource setup both leaves call. Slot 0 is dExtSimpleModel_c::LoadFile, slot 1
 * is dBgW_Kc::LoadFile, slot 2 is CLPS into SetFile; then install
 * StoodOnCallback as the collider callback. */
s32 daObjGuragura_c::InitResourcesFrom(ResourceDescriptor *descriptor) {
    mModel.SetFile(dExtSimpleModel_c::LoadFile(*descriptor->model), 1, -1);
    UpdateModelPosAndRotY();
    UpdateClsnPosAndRot();
    mMeshCollider.SetFile(dBgW_Kc::LoadFile(*descriptor->collision), mClsnMat, 0x1000, mAngle.y,
                          *descriptor->clps);
    mMeshCollider.SetStoodOnCallback((::StoodOnCallback)&StoodOnCallback);
    return 1;
}

/* ROM ordinal 7 -- 0x020b62cc, size 0xa8.
 * Landing on the slab: flag mBumped, invert mClsnMat through the arm9
 * scratch matrix, double the toucher's vertical component in slab space,
 * and make mTiltTarget the rotation that carries +Y onto it. Arms
 * mSettleDelay with 10 frames. */
void daObjGuragura_c::TiltToward(unsigned char *rider) {
    Vector3 v;
    Vector3 axis;
    mBumped = 1;
    gScratchMtx = mClsnMat;
    MTX_Inverse43(&gScratchMtx, &gScratchMtx);
    MTX_MultVec43(&((dActor_c *)rider)->mPos, &gScratchMtx, &v);
    v.y = v.y << 1;
    axis.x = 0;
    axis.z = 0;
    axis.y = 0x1000;
    Quaternion_FromVector3(mTiltTarget, &axis, &v);
    Quaternion_Normalize(mTiltTarget);
    mSettleDelay = 10;
}

/* ROM ordinal 8 -- 0x020b6374, size 0x14.
 * dBgW callback InitResourcesFrom installs: drops the collider and forwards
 * the other two into TiltToward. long_calls is the ROM's pooled absolute
 * tail-call. */
#pragma long_calls on
void daObjGuragura_c::StoodOnCallback(void *collider, daObjGuragura_c *self, unsigned char *rider) {
    self->TiltToward(rider);
}
#pragma long_calls off
