//cpp
// Sphere collision query: a dM3dGSph probe sphere (secondary base) swept
// against the KCL collider registry, with a dBgPi base record for the best
// hit and mFloorResult / mWallResult / mUnderResult holding the rest.
// DetectClsn and the two registry scans live in d_bg_ch_sph_crr_query.cpp.
#include "dBgCh_SphCrr.h"

dBgCh_SphCrr::dBgCh_SphCrr() : mWallRejectHalfExtent(0) {}

dBgCh_SphCrr::~dBgCh_SphCrr()
{
}

void dBgCh_SphCrr::SetObjAndSphere(const Vector3 &pos, fx32 radius, dActor_c *actor) {
    /* through the REFERENCE: a pointer-level upcast makes mwcc emit the
       null-checked MI adjustment (movs/addne), the ROM's is unconditional */
    ((dM3dGSph &)*this).Set(pos, radius);
    SetActor(actor);
    ResetQuery();
    mMaxNormalY = 0x1000;
}

/* Reset the whole query state: bounds, every flag bit, the base record and
   all three result slots, then the floor normal (Y back to -0x1000). */
void dBgCh_SphCrr::ResetQuery() {
    ResetDisplacement();
    flags &= ~1;
    flags &= ~4;
    flags &= ~8;
    flags &= ~0x10;
    flags &= ~2;
    flags &= ~0x20;
    flags &= ~0x40;
    dBgPi::Reset();
    mFloorResult.Reset();
    mWallResult.Reset();
    mUnderResult.Reset();
    mFloorNormal.x = 0;
    mFloorNormal.y = -0x1000;
    mFloorNormal.z = 0;
}

/* Clear the displacement and the push-out range the scan accumulates. */
void dBgCh_SphCrr::ResetDisplacement() {
    disp.x = disp.y = disp.z = 0;
    mPushOutMin.x = mPushOutMax.x = 0;
    mPushOutMin.y = mPushOutMax.y = 0;
    mPushOutMin.z = mPushOutMax.z = 0;
}

/* Widen the push-out range to cover a scan's lowest and highest pushes. */
void dBgCh_SphCrr::ExpandPushOutBounds(s32 minX, s32 minY, s32 minZ, s32 maxX, s32 maxY, s32 maxZ) {
    if (mPushOutMin.x > minX)
        mPushOutMin.x = minX;
    if (mPushOutMax.x < minX)
        mPushOutMax.x = minX;
    if (mPushOutMin.x > maxX)
        mPushOutMin.x = maxX;
    if (mPushOutMax.x < maxX)
        mPushOutMax.x = maxX;
    if (mPushOutMin.y > minY)
        mPushOutMin.y = minY;
    if (mPushOutMax.y < minY)
        mPushOutMax.y = minY;
    if (mPushOutMin.y > maxY)
        mPushOutMin.y = maxY;
    if (mPushOutMax.y < maxY)
        mPushOutMax.y = maxY;
    if (mPushOutMin.z > minZ)
        mPushOutMin.z = minZ;
    if (mPushOutMax.z < minZ)
        mPushOutMax.z = minZ;
    if (mPushOutMin.z > maxZ)
        mPushOutMin.z = maxZ;
    if (mPushOutMax.z < maxZ)
        mPushOutMax.z = maxZ;
}

/* Commit the accumulated range into the displacement the actor moves by. */
void dBgCh_SphCrr::UpdateDisplacement() {
    disp.x = mPushOutMin.x + mPushOutMax.x;
    disp.y = mPushOutMin.y + mPushOutMax.y;
    disp.z = mPushOutMin.z + mPushOutMax.z;
}

void dBgCh_SphCrr::GetPushOutBounds(Vector3 *outMin, Vector3 *outMax) {
    outMin->x = mPushOutMin.x;
    outMin->y = mPushOutMin.y;
    outMin->z = mPushOutMin.z;
    outMax->x = mPushOutMax.x;
    outMax->y = mPushOutMax.y;
    outMax->z = mPushOutMax.z;
}

/* Hit-record forwarders for the three result slots (1 = floor, 2 = wall,
   3 = underneath): one copies the surface hit, one the collider identity. */
void dBgCh_SphCrr::RecordFloorHit(int triID, SurfaceInfo *src) {
    mFloorResult.RecordHit(triID, src);
}

void dBgCh_SphCrr::SetFloorCollider(int i, int clsnID, dActor_c *owner, dBgW *collider) {
    mFloorResult.SetCollider(i, clsnID, owner, collider);
}

void dBgCh_SphCrr::RecordWallHit(int triID, SurfaceInfo *src) {
    mWallResult.RecordHit(triID, src);
}

void dBgCh_SphCrr::SetWallCollider(int i, int clsnID, dActor_c *owner, dBgW *collider) {
    mWallResult.SetCollider(i, clsnID, owner, collider);
}

void dBgCh_SphCrr::RecordUnderHit(int triID, SurfaceInfo *src) {
    mUnderResult.RecordHit(triID, src);
}

void dBgCh_SphCrr::SetUnderCollider(int i, int clsnID, dActor_c *owner, dBgW *collider) {
    mUnderResult.SetCollider(i, clsnID, owner, collider);
}

/* Save the selected floor normal; the collision scan compares Y first. */
void dBgCh_SphCrr::SetFloorNormal(const s32 *normal) {
    mFloorNormal.x = normal[0];
    mFloorNormal.y = normal[1];
    mFloorNormal.z = normal[2];
}

/* Set the query flag byte, dropping the floor/wall/under contact bits (0x1c). */
void dBgCh_SphCrr::SetQueryFlags(u8 flags_) {
    flags = flags_ & ~0x1c;
}

dBgPi *dBgCh_SphCrr::GetFloorResult()
{
    return &mFloorResult;
}

/* Copy a whole hit record into one result slot. The CLPS is copied through
   a u64 view: a plain struct assignment interleaves its two words with the
   stores, the ROM loads both first. */
void dBgCh_SphCrr::SetFloorResult(const dBgPi &result) {
    *reinterpret_cast<u64 *>(&mFloorResult.surface.clps) =
        *reinterpret_cast<const u64 *>(&result.surface.clps);
    mFloorResult.surface.normal.x = result.surface.normal.x;
    mFloorResult.surface.normal.y = result.surface.normal.y;
    mFloorResult.surface.normal.z = result.surface.normal.z;
    mFloorResult.triangleID = result.triangleID;
    mFloorResult.colliderIdx = result.colliderIdx;
    mFloorResult.clsnID = result.clsnID;
    mFloorResult.owner = result.owner;
    mFloorResult.collider = result.collider;
}

dBgPi *dBgCh_SphCrr::GetWallResult()
{
    return &mWallResult;
}

void dBgCh_SphCrr::SetWallResult(const dBgPi &result) {
    *reinterpret_cast<u64 *>(&mWallResult.surface.clps) =
        *reinterpret_cast<const u64 *>(&result.surface.clps);
    mWallResult.surface.normal.x = result.surface.normal.x;
    mWallResult.surface.normal.y = result.surface.normal.y;
    mWallResult.surface.normal.z = result.surface.normal.z;
    mWallResult.triangleID = result.triangleID;
    mWallResult.colliderIdx = result.colliderIdx;
    mWallResult.clsnID = result.clsnID;
    mWallResult.owner = result.owner;
    mWallResult.collider = result.collider;
}

dBgPi *dBgCh_SphCrr::GetUnderResult()
{
    return &mUnderResult;
}

void dBgCh_SphCrr::SetUnderResult(const dBgPi &result) {
    *reinterpret_cast<u64 *>(&mUnderResult.surface.clps) =
        *reinterpret_cast<const u64 *>(&result.surface.clps);
    mUnderResult.surface.normal.x = result.surface.normal.x;
    mUnderResult.surface.normal.y = result.surface.normal.y;
    mUnderResult.surface.normal.z = result.surface.normal.z;
    mUnderResult.triangleID = result.triangleID;
    mUnderResult.colliderIdx = result.colliderIdx;
    mUnderResult.clsnID = result.clsnID;
    mUnderResult.owner = result.owner;
    mUnderResult.collider = result.collider;
}
