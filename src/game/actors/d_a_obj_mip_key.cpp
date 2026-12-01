//cpp
/* The key Mip drops. It chases the player, then runs the save conversation.
 * The loose and carried states each have an entry and an update.
 */
// Notes:
// - unk_190 and unk_19c stay the header's names. The loose update
//   approaches through mSpeed.x/mSpeed.z, and 19c selects the entry.
// - CollectMinigameKey, StartMinigameMenu and Vec3_VertAngle are arm9
//   helpers no header declares yet.
// - The model handle data_ov085_021305d8 is constructed by daMip_c.
//   g_profile stays with the registry.

#include "daObj_Mip_Key_c.h"
#include "SpawnInfo.h"
#include "common.h"
#include "SharedFilePtr.h"
#include "daPly_c.h"
#include "dCamera_c.h"
#include "Message.h"
#include "Sound.h"
#include "math/Approach.h"
#include "math/CalcLib.h"
#include "math/MtxStack.h"
#include "SaveBlock.h"

void CollectMinigameKey(int t, int x);
void StartMinigameMenu(u8 a);

extern dCamera_c *gCamera;
extern u8 data_0209d660;
extern u8 data_0209d684;
/* MIPS's model-file handle, owned and constructed by d_a_mip.cpp's static
 * init. */
extern ModelFile data_ov085_021305d8;
extern MipKeyState data_ov085_0213071c;
extern MipKeyState data_ov085_0213072c;

/* PMF literals in unowned .data; the initializer copies them pairwise
 * into the two state records below. */
extern MipKeyPMF data_ov085_02130184;
extern MipKeyPMF data_ov085_0213018c;
extern MipKeyPMF data_ov085_0213017c;
extern MipKeyPMF data_ov085_02130174;

#pragma defer_codegen off


daObj_Mip_Key_c::~daObj_Mip_Key_c() {}

// End the conversation, restore control flags and retire the key.

void daObj_Mip_Key_c::FinishConversation() {
    Sound::PlaySub(0x28, 127, 0, 0x7444, 0);
    Message::EndTalk();
    gCamera->mFlags &= ~8;
    mPlayer->mStateFlags &= ~0x800;
    MarkForDestruction();
}

// Carried update: follow the player and advance the save conversation.

int daObj_Mip_Key_c::StateCarried() {
    daPly_c *other = mPlayer;
    unsigned char mode;
    Vector3 *playerPos;

    if (other == 0)
        return 1;

    playerPos = (&other->mPos);
    Vector3 v;
    v = *playerPos;
    v.y += 0xc8000;
    ApproachLinear(mPos.y, v.y, 0xa000);

    mPos.x = v.x;
    mPos.z = v.z;
    mode = data_0209d684;

    switch (mTalkState) {
    case 0:
        if (!Sound::PlaySub(0x28, 18, 127, 0x15ccc, 0))
            break;
        mTalkState = 1;
    case 1:
        if (data_0209d660 == 0) {
            if (mode == 1) {
                func_02012790(0x5e);
                Message::DisplaySaving(0x295);
                mTalkState = 2;
            } else if (mode == 2) {
                func_02012790(0x5e);
                Message::DisplaySaving(0x295);
                mTalkState = 3;
            } else if (mode == 3) {
                func_02012790(0x98);
                if (mWaitForTalk) {
                    mTalkState = 0xa;
                } else {
                    FinishConversation();
                }
            }
        }
        break;
    case 2:
        if (data_0209d660 == 0) {
            if (mWaitForTalk) {
                mTalkState = 0xa;
            } else {
                FinishConversation();
            }
        }
        break;
    case 3:
        if (data_0209d660 == 0) {
            Sound::PlaySub(0x28, 127, 0, 0x7444, 0);
            StartMinigameMenu(1);
            Message::EndTalk();
            MarkForDestruction();
        }
        break;
    case 4: {
        int shown;
        shown = mPlayer->ShowMessage(*this, 0x18b, 0, 1, 0);
        if (shown == 1) {
            mWaitForTalk = 1;
            mTalkState = 0;
        }
    } break;
    case 6:
        if (Sound::PlaySub(0x28, 18, 127, 0x15ccc, 0)) {
            if (data_0209d660 == 0) {
                if (mode == 1) {
                    func_02012790(0x5e);
                    Message::DisplaySaving(0x295);
                    mTalkState = 2;
                } else if (mode == 2) {
                    func_02012790(0x98);
                    FinishConversation();
                }
            }
        }
        break;
    case 10:
        if (mPlayer->HasFinishedTalking() == 1) {
            FinishConversation();
        }
        break;
    }
    return 1;
}

// Carried entry: stop moving and select the conversation.

int daObj_Mip_Key_c::StateCarriedEnter() {
    int kind;
    mSpeed.x = 0;
    mSpeed.y = 0;
    mSpeed.z = 0;
    mAngle.x = 0;
    kind = unk_19c;
    if (kind != 0x4d) {
        if (kind != 7) {
            CollectMinigameKey(kind, mPlayer->param1);
            mPlayer->SetNoControlState(2, 0x189, 1);
            mTalkState = 0;
        } else {
            gSaveBlock.file.flags1 |= 0x40;
            mPlayer->SetNoControlState(2, 0x18c, 1);
            mTalkState = 6;
        }
    } else {
        gSaveBlock.file.flags1 |= 0x80;
        mPlayer->SetNoControlState(2, 0x149, 1);
        mTalkState = 6;
    }
    return 1;
}

// Loose update: turn toward the player and approach until caught.

int daObj_Mip_Key_c::StateLoose() {
    Vector3 v;
    Vector3 out;
    Vector3 pp;
    daPly_c *player;
    Vector3 *ppos;

    mAngle.x += 0x1000;
    if (mStateTimer != 0) {
        return 1;
    }
    player = ClosestPlayer();
    if (player == 0) {
        return 1;
    }

    ppos = &player->mPos;
    v.x = 0;
    v.y = 0;
    v.z = 0;
    out.x = 0;
    out.y = 0;
    out.z = 0;
    pp.x = ppos->x;
    pp.y = ppos->y;
    pp.z = ppos->z;
    mPrevAngle.y = Vec3_HorzAngle(&mPos, &pp);
    mPrevAngle.x = Vec3_VertAngle(&mPos, &pp);
    v.z = 0x14000;
    Matrix4x3_FromRotationY(&gScratchMtx, mPrevAngle.y);
    Matrix4x3_ApplyInPlaceToRotationX(&gScratchMtx, mPrevAngle.x);
    MTX_MultVec43(&v, &gScratchMtx, &out);
    ApproachLinear(mSpeed.x, out.x, 0x1000);
    ApproachLinear(mSpeed.y, out.y, 0x1000);
    ApproachLinear(mSpeed.z, out.z, 0x1000);
    if (pp.y + 0x64000 > mPos.y) {
        mPlayer = player;
        ChangeState(&data_ov085_0213072c);
    }
    return 1;
}

// Loose entry: wait ten frames before chasing.

int daObj_Mip_Key_c::StateLooseEnter() {
    mStateTimer = 10;
    mSpeed.y = 81920;
    return 1;
}

// Install a state and run its entry callback.

int daObj_Mip_Key_c::ChangeState(MipKeyState *p) {
    mState = p;
    if (mState->enter == 0)
        return 1;
    return (this->*mState->enter)();
}

// Build the render matrix and place the cylinder shadow.

void daObj_Mip_Key_c::UpdateModelAndShadow() {
    Vector3 v;
    Vec3_Asr(&v, &mPos, 3);
    Matrix4x3_FromTranslation(&gScratchMtx, v.x, v.y, v.z);
    Matrix4x3_ApplyInPlaceToRotationXYZExt(&gScratchMtx, mAngle.x, mAngle.y, mAngle.z);
    mModel.mat4x3 = gScratchMtx;
    Matrix4x3_FromTranslation(&gScratchMtx, mPos.x >> 3, (mPos.y - 0x32000) >> 3, mPos.z >> 3);
    DropShadowRadHeight(mShadowModel, mModel.mat4x3, 0x23000, 0x12c000, 15);
}


int daObj_Mip_Key_c::CleanupResources() {
    data_ov085_021305d8.Release();
    return 1;
}


void daObj_Mip_Key_c::OnPendingDestroy() {}


int daObj_Mip_Key_c::Render() {
    if (mState == &data_ov085_0213072c) {
        mAngle.y += 0x500;
    }
    UpdateModelAndShadow();
    mModel.Render(0);
    return 1;
}


int daObj_Mip_Key_c::Behavior() {
    DecIfAbove0_Short(&mStateTimer);
    if (mState->execute)
        (this->*mState->execute)();
    int nextSpeed = mSpeed.y + mVertAccel;
    int capped = mTerminalVelocity;
    if (nextSpeed >= capped)
        capped = nextSpeed;
    /* The read-back-and-store of mSpeed.z is what the ROM does; it is not dead. */
    int unk0acCopy = mSpeed.z;
    mSpeed.y = capped;
    mSpeed.z = unk0acCopy;
    UpdatePosWithOnlySpeed(0);
    return 1;
}


int daObj_Mip_Key_c::InitResources() {
    BMD_File *f = dExtSimpleModel_c::LoadFile(data_ov085_021305d8);
    if (mModel.SetFile(f, 1, -1) == 0)
        return 0;
    mShadowModel.InitCylinder();
    unk_19c = param1 & 0xff;
    mTerminalVelocity = -0x3c000;
    unk_190 = 0;
    ChangeState(&data_ov085_0213071c);
    return 1;
}

// classInit is a lineage-supported project spelling; ROM RTTI proves the class.
// The exact original factory spelling is unknown (old alias: RabbitKey_Spawn).

daObj_Mip_Key_c *daObj_Mip_Key_c_classInit(void) {
    return new daObj_Mip_Key_c();
}

/* OBJ_MIP_KEY registry row at 0x021301b4. */
extern "C" SpawnInfo<daObj_Mip_Key_c> g_profile_OBJ_MIP_KEY = {daObj_Mip_Key_c_classInit,
                                                               0x00e5,
                                                               0x0054,
                                                               0x00000002,
                                                               0x00064000,
                                                               0x00064000,
                                                               0x01000000,
                                                               0x01000000};

/* Static-init globals (was the handwritten __sinit_ov085_0212f9bc shard).
 * Each 16-byte state record takes its enter/execute PMFs from the .data
 * literals above. */
MipKeyState data_ov085_0213071c = {data_ov085_02130184, data_ov085_0213018c};
MipKeyState data_ov085_0213072c = {data_ov085_0213017c, data_ov085_02130174};
