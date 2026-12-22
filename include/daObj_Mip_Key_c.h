#ifndef DAOBJ_MIP_KEY_C_H
#define DAOBJ_MIP_KEY_C_H

#include "types.h"

/* ROM RTTI at ov085:0x02130194 identifies dEnemyBase_c as the base.
 * Constructor/destructor calls place dExtSimpleModel_c at 0x110 and dExtShadowModel_c at 0x160;
 * the factory allocates 0x1a0 bytes. */

#include "dEnemyBase_c.h"
#include "dExtSimpleModel_c.h"
#include "dExtShadowModel_c.h"

struct daObj_Mip_Key_c;
typedef int (daObj_Mip_Key_c::*MipKeyPMF)();
// Inferred state shape: sinit copies two 8-byte PMFs into each 16-byte object.
// Field names describe their observed use, not recovered source spellings.
struct MipKeyState {
    MipKeyPMF enter;
    MipKeyPMF execute;
};

struct daObj_Mip_Key_c : dEnemyBase_c {
    dExtSimpleModel_c mModel;       /* 0x110 */
    dExtShadowModel_c mShadowModel; /* 0x160 */
    MipKeyState *mState;            /* 0x188 */
    daPly_c *mPlayer;               /* 0x18c */
    s32 mSpawnerID;                 /* 0x190 -- uniqueID of the daMip_c that spawned it */
    s32 mTalkState;                 /* 0x194 */
    s32 mWaitForTalk;               /* 0x198 */
    s32 mRabbitId;                  /* 0x19c -- param1 & 0xff: daMip_c::mRabbitId, or 0x4d */

    /* --- vtable --- */
    virtual ~daObj_Mip_Key_c();

    int Behavior();
    int CleanupResources();
    int InitResources();
    void OnPendingDestroy();
    int Render();

    /* State bodies: the loose key waits, then chases the player; once caught
       it is carried and runs the save conversation. */
    void FinishConversation();
    int StateCarried();
    int StateCarriedEnter();
    int StateLoose();
    int StateLooseEnter();
    int ChangeState(MipKeyState *);
    void UpdateModelAndShadow();
};

typedef char daObj_Mip_Key_c_size_must_be_0x1a0[sizeof(daObj_Mip_Key_c) == 0x1a0 ? 1 : -1];

#endif /* DAOBJ_MIP_KEY_C_H */
