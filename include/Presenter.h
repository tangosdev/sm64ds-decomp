#ifndef PRESENTER_H
#define PRESENTER_H

#include "types.h"
#include "SharedFilePtr.h"
#include "dExtBlendAnmModel_c.h"
#include "dExtAnmTexPat_c.h"
#include "dExtAnmTexSRT_c.h"

/* Presenter, the Mario face that reacts in the cup and sound games,
 * animated by the Presenter_* helpers in src/minigames/unit020bfec0.cpp. The
 * name is coined. Its model is data/DSMT/face_demo_mario.bmd in front of
 * MG/f_demo_back.bmd, and the eight animations resolve
 * (tools/asset_catalog.py) to MG/face_wait, face_mistake, face_win,
 * face_lose, face_lose_st, face_lose_ed, face_smile and face_surprised.bca,
 * each with its BTP. The constructor and destructor are the class's own
 * (ov006 0x020c33dc and 0x020c3288), so the cup and sound scenes hold a
 * typed Presenter member and the compiler tears it down. Its methods are the
 * face's reactions. The sixteen animation handles are named members, not
 * arrays: an array of a class with a destructor is torn down through
 * __cxa_vec_cleanup, and the cartridge's destructor is unrolled. */
struct Presenter {
    typedef void (Presenter::*StateFn)();

    Presenter();
    ~Presenter();

    int Load();
    void TrackStylus();
    void Update();
    void Draw();
    int IsIdle();
    int IsAnimDone();
    void ResetPose();
    void PlayIdle();
    void StateIdle();
    void PlayMatch();
    void StateWin();
    void PlayMiss();
    void StateMistake();
    void PlayCheer();
    void StateSurprisedThenSmile();
    void PlayLose();
    void StateLoseStart();
    void PlayCheerLoop();
    void StateSurprisedThenIdle();
    void UpdateMatrix();

    void (Presenter::*mState)(); /* 0x000 -- the current state */
    /* 0x70 bytes. UpdateMatrix sets its mat4x3; Draw hands its data to mTexSeq
       and mTexAnim and nudges two of its materials; IsAnimDone tests its
       dExtFrameCtrl_c base and ResetPose rewinds its currFrame. */
    dExtBlendAnmModel_c mFace; /* 0x008 */
    dExtSimpleModel_c mBack;   /* 0x078 -- 0x50 bytes; Load sets its mat4x3 */
    /* Draw hands mFace's data to both; ResetPose rewinds their currFrame. */
    dExtAnmTexPat_c mTexSeq;  /* 0x0c8 */
    dExtAnmTexSRT_c mTexAnim; /* 0x0dc */
    ModelFile mFaceModel;     /* 0x0f0 -- face_demo_mario.bmd (0x286) */
    ModelFile mBackModel;     /* 0x0f8 -- f_demo_back.bmd (0x200) */
    AnimFile mWaitAnim;       /* 0x100 -- face_wait (0x1fc) */
    AnimFile mMistakeAnim;    /* 0x108 -- face_mistake (0x1f6) */
    AnimFile mWinAnim;        /* 0x110 -- face_win (0x1fe) */
    AnimFile mLoseAnim;       /* 0x118 -- face_lose (0x1f0) */
    AnimFile mLoseStartAnim;  /* 0x120 -- face_lose_st (0x1f4) */
    AnimFile mLoseEndAnim;    /* 0x128 -- face_lose_ed (0x1f2) */
    AnimFile mSmileAnim;      /* 0x130 -- face_smile (0x1f8) */
    AnimFile mSurprisedAnim;  /* 0x138 -- face_surprised (0x1fa) */
    /* One BTP per animation, in the same order. */
    TexSeqFile mWaitTexSeq;      /* 0x140 (0x1fd) */
    TexSeqFile mMistakeTexSeq;   /* 0x148 (0x1f7) */
    TexSeqFile mWinTexSeq;       /* 0x150 (0x1ff) */
    TexSeqFile mLoseTexSeq;      /* 0x158 (0x1f1) */
    TexSeqFile mLoseStartTexSeq; /* 0x160 (0x1f5) */
    TexSeqFile mLoseEndTexSeq;   /* 0x168 (0x1f3) */
    TexSeqFile mSmileTexSeq;     /* 0x170 (0x1f9) */
    TexSeqFile mSurprisedTexSeq; /* 0x178 (0x1fb) */
    Vector3 mPos;                /* 0x180 */
    s32 mSway[4];                /* 0x18c -- damped by 0xe00 each frame */
    /* The point TrackStylus turns toward while mTouchLocked is set; the cup
       scene stores the touch it locks here. */
    s32 mTouchX;      /* 0x19c */
    s32 mTouchY;      /* 0x1a0 */
    s32 mTouchLocked; /* 0x1a4 -- set: turn toward mTouchX/mTouchY, not the live touch */
    s32 mQuiet; /* 0x1a8 -- while 0 the Play* calls play their sound (Sound_PlayCharVoice2D) */
};

typedef char Presenter_size_must_be_0x1ac[sizeof(Presenter) == 0x1ac ? 1 : -1];

#endif
