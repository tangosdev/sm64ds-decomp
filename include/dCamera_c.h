/* dCamera_c's evidenced object layout and real dView_c inheritance.
 * Offsets and widths are observed from matched functions; gaps remain explicit.
 * Field names are descriptive and do not affect code generation. */
#ifndef DCAMERA_C_H
#define DCAMERA_C_H
#include "dView_c.h"

struct dActor_c;
struct CamMode;
struct CamViewObj;
struct dBgCh;
struct CutsceneSpline;

struct dCamera_c : dView_c {
    /* Nested, and only ever needed as a pointer -- dCamera_c::ChangeState is
       mangled `PNS_5StateE`, which IS the nesting, so the declaration is
       evidence rather than convention. Layout not recovered; nothing here
       dereferences one.

       The mangling is the evidence for the nesting. Layout is unnecessary:
       every use is through a pointer. */
    struct State;

    /* dView_c occupies 0x00..0x7f; its Matrix4x3 is at 0x50. */
    /* The camera proper: where it looks and where it is. Both are twelve-byte
       Vector3s -- dCamera_c::SetLookAt and dCamera_c::SetPos each write exactly three
       words, at 0x80 and 0x8c. */
    Vector3 lookAt;            /* 0x080 */
    Vector3 pos;            /* 0x08c */
    /* UpdateTargetPos copies mTargetPlayer's position here every frame and
       stores lookAt minus it in mLookAtOffset; UpdateFollowLookAt rebuilds lookAt
       as mTargetPos plus mLookAtOffset. */
    Vector3 mTargetPos;    /* 0x098 */
    Vector3 mLookAtOffset; /* 0x0a4 */
    /* The backup pair. SaveCameraStateBeforeTalk copies 0x80->0xb0 and
       0x8c->0xbc as six 4-byte words and then sets flag 0x4000 to mark the
       save taken, so these mirror the two above field for field.
       That copy is also what fixes the WIDTH: 0x094 and 0x0c4 were declared
       u8 and are read and written as full words at both ends, so both were
       too narrow -- they are the z of their respective vectors.
       The scripted states (the member-function table from 0x02086bc0) also
       use the pair as working vectors. CutsceneGrandStarFlyAppCvars rotates both by the
       target player's facing: savedLookAt gives pos its goal and savedPos
       gives lookAt its goal. CutscenePanCvar9 copies lookAt into savedLookAt
       to orbit around it. */
    Vector3 savedLookAt;            /* 0x0b0 */
    Vector3 savedPos;            /* 0x0bc */
    /* Last frame's pair: Behavior copies lookAt and pos here before it moves
       them, and Render keeps these instead when both have moved by less than
       0x1000. */
    Vector3 mPrevLookAt; /* 0x0c8 */
    Vector3 mPrevPos;    /* 0x0d4 */
    /* The wall UpdateDefaultCamera's line from above mTargetPos to pos last hit:
       the hit point, and the surface normal CopyNormalTo returns.
       KeepPosOutOfWalls ignores a later hit whose normal faces the same way as
       mWallNormal or which lies within 0x80000 of mWallPos. */
    Vector3 mWallPos;    /* 0x0e0 */
    Vector3 mWallNormal; /* 0x0ec */
    /* Render passes these three as G3i_PerspectiveW_'s aspect, near and far
       arguments; ResetCamera seeds them with 0x1555, 0x1000 and 0x1388000. */
    s32 mAspect; /* 0x0f8 */
    s32 mNear;   /* 0x0fc */
    s32 mFar;    /* 0x100 */
    /* SetFovAngle stores FX_Inv (the fixed-point reciprocal) of the
       sine and cosine table entries for the field-of-view angle it is given,
       beside the aspect/near/far it hands dClipper. Nothing in d_camera.cpp
       reads them back; the names follow the writer (medium confidence). */
    s32 mInvSinFov; /* 0x104 */
    s32 mInvCosFov; /* 0x108 */
    /* Render packs these four bytes into the VIEWPORT register (0x04000580). */
    u8 mViewport[4];              /* 0x10c */
    /* The actor the camera follows: InitResources stores the current
       player-list entry here. Readers test actorID == 0xbf before treating it
       as a daPly_c, so it is declared as the dActor_c it is checked as. */
    dActor_c *mTargetPlayer; /* 0x110 */
    /* King Bob-omb, King Whomp, Chief Chilly, Goomboss, Bowser and the
       mirror-room Luigi store themselves here every frame; Behavior clears it
       at the end of each frame. In a type-7 camera area ChooseModeForAreaType aims
       mLookTargetPos midway between it and mTargetPos. */
    dActor_c *mFramedActor; /* 0x114 */
    /* The Chain Chomp's release steps and the player's level-entry steps
       store themselves here. While it is set, UpdateDefaultCamera aims
       mLookTargetPos at it and drops mFramedActor; Behavior clears it and
       sets mFlags bit 4. */
    dActor_c *mFocusActor; /* 0x118 */
    /* LookAtExit points this at the actor's position and copies that
       position into mLookTargetPos. */
    Vector3 *mLookTarget;   /* 0x11c */
    Vector3 mLookTargetPos; /* 0x120 */
    /* The camera distance used while framing mLookTargetPos: half the
       player-to-mFramedActor distance (ChooseModeForAreaType, clamped), or 0xdfe60
       for mFocusActor. UpdateDefaultCamera eases mFocusBlend toward 0x1000 while
       framing and toward 0 otherwise, and blends the normal near distance
       toward mFocusDist by it. */
    s32 mFocusDist;  /* 0x12c */
    s32 mFocusBlend; /* 0x130 */
    /* Vertical shake: Render adds it to both lookAt.y and pos.y; Behavior
       eases it toward zero and flips its sign every frame. */
    s32 mShakeY; /* 0x134 */
    /* Current state. ChangeState compares its argument against this, and only
       swaps it -- and clears mTurningToTarget -- when they differ. */
    struct State* mState;            /* 0x138 */
    /* The current 0x28-byte mode record, entry N of the table at 0x02086fcc
       (SetMode stores table + N * 0x28). Its +0x10/+0x14/+0x20 are the
       distances PlaceBehindTargetPlayer places lookAt and pos by, +0x24 the
       field-of-view angle UpdateState eases mFovAngle toward, and +0x26 a
       flag halfword.
       The record is CamMode, defined in d_camera.cpp; consumers that never
       read it see only the tag. */
    struct CamMode *mMode; /* 0x13c */
    /* The mode record ChooseAreaMode last chose from the floor's camera
       behaviour and view object (it skips data_02087094); ResetCamera seeds
       it with entry 10. Behavior clears mFlags 0x60 unless it is
       data_0208733c, and ZoomOut tests its +0x26 bit 0. */
    struct CamMode *mAreaMode; /* 0x140 */
    /* The view object ChooseAreaMode last chose (GetViewObj's record).
       Mode8DirectionsCamera re-reads the base angle only when the object differs. */
    void *mViewObj; /* 0x144 */
    /* Owned; CleanupResources deletes it. */
    void* mFixedViewPos;            /* 0x148 */
    /* The paths MoveAlongPaths walks with MovePointAlongSpline: lookAt along
       mLookAtPath, pos along mPosPath. The FollowPaths script op sets
       both. */
    CutsceneSpline *mLookAtPath; /* 0x14c */
    CutsceneSpline *mPosPath;    /* 0x150 */
    /* Flag word. Bit 0 is under-water (dCamera_c::IsUnderwater returns it
       masked, not normalised); 0x10 vetoes a state change; 0x4000 records
       that the pre-talk save has been taken. */
    u32 mFlags;            /* 0x154 */
    /* The handle Sound_PlayIfNotActive returns for the turning sound
       (InsideCannonState_Main). */
    s32 mTurnSound; /* 0x158 */
    /* Behavior passes each back to Particle::System::NewWeather and keeps the
       handle it returns; the second is used only with weather 0x86. */
    u32 mWeather;  /* 0x15c */
    u32 mWeather2; /* 0x160 */
    /* Mode8DirectionsCamera latches the 0x100/0x200 turn buttons here; the latched
       bit picks which way mBaseAngleOffset steps. */
    u32 mTurnButtons; /* 0x164 */
    /* Behavior eases it toward 0x1000 while flag 0x2000 is set and toward 0
       otherwise; Render blends the field of view toward 0xaaa by it. */
    s32 mFovBlend; /* 0x168 */
    /* Progress within the current path segment (MovePointAlongSpline);
       ResetPathProgress clears it with mPathIndex. */
    s32 mPathProgress; /* 0x16c */
    /* Set (SetScriptParam) and eased (ApproachScriptParam) by script ops. The
       states read it differently: SetLookAtAboveDemoActor as a height, CutsceneGrandStarFlyAppCvars
       as a speed. */
    s32 mScriptParam; /* 0x170 */
    /* CutsceneGrandStarFlyStart zeroes it; CutsceneGrandStarFlyMarioOffscreen
       ramps it up to 0xf000 and moves savedLookAt and savedPos by it. */
    s32 mRampSpeed; /* 0x174 */
    /* Render feeds mAngleZ to Matrix4x3_FromRotationZ for the view roll, and
       looks mFovAngle up in the sine table for PerspectiveW_'s sin/cos. */
    s16 mAngleZ;   /* 0x178 */
    s16 mFovAngle; /* 0x17a */
    /* The camera's horizontal facing angle. Width is observed, not assumed:
     * every reader in the tree loads it with a 16-bit access --
     * daMugenBGM_c::Behavior and daObjPowerUpItem_c::BeginOpening read it plain,
     * WingFeather::Behavior and func_ov102_021492d4 add 0x4000 to turn it
     * into a billboard facing, and daTree_c::Render feeds it straight to
     * Matrix4x3_FromRotationY. Behavior and RestoreCameraStateAfterTalk write it from
     * Vec3_HorzAngle(lookAt, pos), and mAngleX beside it from
     * Vec3_VertAngle. */
    s16 mAngleY;            /* 0x17c */
    s16 mAngleX;            /* 0x17e */
    /* Yaw as base plus offset. Mode8DirectionsCamera eases mEasedAngleY toward
       mBaseAngleY + mBaseAngleOffset and copies it to mAngleY. mBaseAngleY
       comes from a type-2 view object's angle + 0x8000 (also ResetCamera),
       and the offset steps by 0x2000. GrabBowserTailState_Init seeds the offset with the
       yaw behind the player minus mAngleY; GrabBowserTailState_Main eases it to 0. */
    s16 mEasedAngleY;     /* 0x180 */
    s16 mBaseAngleY;      /* 0x182 */
    s16 mBaseAngleOffset; /* 0x184 */
    /* The yaw ApproachLookAtAndAngles and UpdateDefaultCamera turn mAngleY toward while
       mTurningToTarget is set. */
    s16 mTargetAngleY; /* 0x186 */
    /* Behavior hands mAngleY + mInputYawLag to SetLocalInputYaw, which stores it
       at +0x10 of the pad-input record data_020a1040, then eases the lag to 0
       by 0x400 a frame. UpdateDefaultCamera subtracts each orbit swing of mAngleY
       from it, so the yaw the input sees catches up instead of jumping. */
    s16 mInputYawLag; /* 0x188 */
    /* Phase of the roll shake: Behavior steps it by 0x3000 while mRollShake
       decays and zeroes it once mRollShake reaches 0. */
    s16 mRollShakePhase; /* 0x18a */
    /* Shake amplitudes. Render adds mRollShake times the sine of
       mRollShakePhase to the roll, and mFovShake times the cosine of
       mFovShakePhase to the field of view; Behavior decays both.
       StartRollShake sets mRollShake to 0x180; SetFovShake raises mFovShake
       and sets its decay step and phase step together. */
    s16 mRollShake; /* 0x18c */
    s16 mFovShake;  /* 0x18e */
    /* The fov shake's per-frame decay (Behavior's ApproachLinear2 step), its
       phase, and the phase step Behavior adds every frame. */
    s16 mFovShakeDecay;     /* 0x190 */
    s16 mFovShakePhase;     /* 0x192 */
    s16 mFovShakePhaseStep; /* 0x194 */
    /* Countdown. NoControlState_Init arms it (0x1c) and NoControlState_Main switches to
       state 0x14 when it runs out; Mode8DirectionsCamera reuses it as the repeat
       delay (0x14) between turn-button steps. */
    u16 mStateTimer; /* 0x196 */
    /* The path segment MovePointAlongSpline is in; ResetPathProgress clears it. */
    s16 mPathIndex; /* 0x198 */
    /* The yaw ApproachOrbitAroundPlayer orbits pos toward:
       CutsceneDanceCloseupFlyAbove always passes it, and ApproachOrbit
       passes it when the script's yaw is -1. Seeded from
       mFixedViewPos or per level (CutsceneDanceFlyAwayStart) and from mAngleY
       (StartDanceCutscene). */
    s16 mOrbitTargetYaw; /* 0x19a */
    /* UpdateInputScale eases it toward the active player's camera-input entry;
       GetScaledInputX and GetScaledInputY scale the input axes by it. */
    s16 mInputScale; /* 0x19c */
    /* The yaw behind the player (its facing + 0x8000), taken when turn
       button 0x4000 is pressed. mRecentering stays nonzero while
       ApproachAngle is still swinging the camera to it (UpdateDefaultCamera,
       Mode8DirectionsCamera). */
    s16 mBehindAngleY; /* 0x19e */
    u16 mRecentering;  /* 0x1a0 */
    /* Accumulated by the CutscenePanCvar9 script op and added to the pitch and
       yaw it orbits lookAt by; CutsceneDanceFlyAwayStart zeroes both. */
    s16 mPitchOffset; /* 0x1a2 */
    s16 mYawOffset;   /* 0x1a4 */
    /* Set when a new mTargetAngleY is chosen (CameraZoomState_Init on entry,
       UpdateDefaultCamera on a view-object yaw or a wall). While set, the camera
       turns toward it; it clears on arrival. ChangeState, turn input and
       KeepPosOutOfWalls's push-in also clear it. */
    u8 mTurningToTarget; /* 0x1a6 */
    /* The path node UpdateParallelTrackingCamera has passed: cleared while
       mFlags bit 4 is set, then stepped as lookAt nears the next or previous
       node. */
    u8 mPathNode; /* 0x1a7 */
    dCamera_c() {}
    virtual ~dCamera_c();

    /* fBase_c virtual overrides, in their inherited slots. */
    virtual s32 InitResources();
    virtual s32 CleanupResources();
    virtual s32 Behavior();
    virtual s32 Render();
    virtual void OnPendingDestroy();

    /* Non-virtual camera operations. */
    int ChangeState(State * state);
    void GoBehindPlayer(u32 playerID);
    int IsUnderwater() const;
    void SaveCameraStateBeforeTalk();
    void LookAtExit(dActor_c &actor);
    void SetFlag_3();
    void SetLookAt(const Vector3 & lookAt_);
    void SetPos(const Vector3 & pos_);

    /* State changes. Parameter names stay off the declarations: a named
       parameter in this header renumbers @NNN in every includer. */
    void SetDefaultState(int);
    void SetCameraZoomState(int);
    void SetTalkState(u8);
    void SetWaterSurfaceState(unsigned char);
    void SetUnderwaterState(unsigned char);
    void SetFlyState(unsigned char);
    void SetCarriedState(unsigned char);
    void SetSpinState(unsigned char);
    void SetFloatState(unsigned char);
    void SetClimbLowState(int);
    void SetClimbState(unsigned char);
    void SetHeadstandState(int);
    void SetSlideState(unsigned char);
    void SetNoControlState(unsigned char);
    void SetEnterCannonState(unsigned char);
    void SetInsideCannonState(unsigned char);
    void SetLookTargetState(unsigned char, Vector3 *);
    void SetFocusPlayerState(unsigned char);
    void SetGrabBowserTailState(unsigned char);
    /* Follow, placement and state helpers. The follow modes are named for the
       Super Mario 64 camera functions they port and the placement helpers for
       what they do; the rest keep their address until a name is recovered. */
    void PrepareBgCh(dBgCh &);
    void ClampPosAboveTarget();
    void UpdateTargetPos();
    int KeepPosOutOfWalls();
    int ApproachDist(int);
    int ApproachLookAtAndAngles(Vector3 *, int, int);
    void UpdateAngles();
    int IsTargetNearStarMarker();
    unsigned int ScaleHeightByFov(int);
    unsigned int ScaleDistByFov(int);
    int ApproachFovAngle(u8 *);
    int ApproachOrbit(u8 *);
    int ApproachLookAtFromPlayer(u8 *);
    int ApproachPos(u8 *);
    int ApproachLookAt(u8 *);
    int ApproachScriptParam(u8 *);
    int SetScriptParam(u8 *);
    int FollowPathsAboveDemoActor();
    int AddDemoActorHeightToPos();
    int SetLookAtAboveDemoActor();
    int ApproachHeightsAboveDemoActor();
    int SetLookAtBehindScriptPlayer();
    int ClampLookAtAboveScriptPlayer(u8 *, int);
    int FollowPaths(u8 *, int);
    int ExpandViewport(u8 *, int, int);
    int ApproachFov(u8 *);
    int SetFovFromRecord(u8 *);
    int SetLookAtAndPosFromRecord(u8 *, int, int);
    s32 SetPosFromRecord(u8 *, int, int);
    int SetLookAtFromRecord(u8 *);
    short GetScaledInputY();
    short GetScaledInputX();
    int UpdateInputScale();
    int MoveAlongPaths();
    int ResetPathProgress();
    void FocusPlayerState_Main();
    int FocusPlayerState_Init();
    int LookAtExitState_Main();
    int LookAtExitState_Init();
    int InsideCannonState_Main();
    int InsideCannonState_Init();
    int EnterCannonState_Init();
    void NoControlState_Main();
    int NoControlState_Init();
    int TalkState_Main();
    int TalkState_Init();
    int CameraZoomState_Main();
    int CameraZoomState_Init();
    int SlideState_Init();
    int ClimbState_Init();
    int FloatState_Init();
    int SpinState_Init();
    int CarriedState_Init();
    int FlyState_Init();
    int UnderwaterState_Init();
    int WaterSurfaceState_Init();
    s32 UpdateDefaultCamera();
    int DefaultState_Init();
    void CalcPauseView(Vector3 *, Vector3 *, short *);
    void UpdateParallelTrackingCamera(CamViewObj *, int);
    void UpdateSpiralStairsCamera(CamViewObj *, int);
    void UpdateFixedCamera(CamViewObj *, int);
    void UpdateRadialCamera(CamViewObj *, int);
    void Mode8DirectionsCamera(CamViewObj *);
    int UpdateFollowLookAt(Vector3 *, int, char *, int);
    int ChooseModeForAreaType(int, void *, Vector3 *, void **, int *);
    int ChooseAreaMode(Vector3 *, int *, int *, int *);
    void ApplyRiseSlopeFlags(s32 *, s32 *);
    int UpdateState();
    int EnterState();
    void SetMode(int);
    void RestoreCameraStateAfterTalk();
    void PlaceBehindTargetPlayer();
    void ResetCamera();
    void SetRiseSlopeFlag(unsigned char, int);
    void ZoomIn(unsigned char);
    int ZoomOut(unsigned int);
    void SnapToPlayer();
    void StartDanceCutscene(unsigned int, int);
    void Warp(const Vector3 *);
    void StartRollShake();
    void ShakeFromPoint(const Vector3 *, int);
    void SetFovAngle(short);
    /* Super Mario 64's set_fov_shake. */
    void SetFovShake(int, int, int);
    void GrabBowserTailState_Main();
    int GrabBowserTailState_Init();
    int GoBehindPlayerState_Main();
    int GoBehindPlayerState_Init();
    int LookTargetState_Main();
    int LookTargetState_Init();
};

typedef char Camera_size_must_be_0x1a8[sizeof(struct dCamera_c) == 0x1a8 ? 1 : -1];

#endif
