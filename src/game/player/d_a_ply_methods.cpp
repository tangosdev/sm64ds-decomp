//cpp
/* Mario, Luigi, Wario and Yoshi. ov002, 0x020bccfc..0x020e6a08, plus
 * the static initializer at 0x021019d0. ~daPly_c() is the key function, so this file
 * emits daPly_c's vtable, typeinfo and type name.
 * defer_codegen stays off, keeping .text in source order.
 * Local optimization pragmas and some copy/reload forms are load-bearing.
 * Evidence: config/tu_manifest.d/ov002/daPly_c.json, notes/data/class-facts/daPly_c.json; measured limits: notes/experiments/player-readability-1014.json.
 *
 * Leftover:
 * - Sound::PlayBank0(0xb9, c + 0x74) still passes the camera-space vector
 *   as a raw pointer. The following mStateArg store is an int-cast of the
 *   address; the member spelling of that store is short.
 * - One ChangeState passes (int)data_ov002_021101b4.
 * - __register_global_object (arm9 0x020731dc) is the C++ runtime's
 *   destructor registration. Five function-local Vector3 offsets are real statics;
 *   mwcc emits their guards, stores and ~Vector3() registration.
 * - Helpers whose r0 is the player are daPly_c members, still named by
 *   address, including the five other classes also call (the stage, the
 *   signs, the camera, the 1-up and Yoshi egg, Lakitu and Luigi).
 *   func_ov002_020c9de4, func_ov002_020e1e70 and func_ov002_020e200c stay
 *   free: each address is a static {ptr,0} slot, and the member form emits
 *   a dynamic initializer. func_ov002_020e3e00 takes a model, not the player.
 * - The byte at 0x6da is pad_6da. InitResources writes it and nothing reads
 *   it; it has no honest name.
 * - The eight `MTX_MultVec43(&bone->t, ...)` calls read a bone matrix's
 *   translation row t, which is the SDK's POD VecFx32 (math/Matrix.h), and
 *   write a Vector3 local. The file's own MTX_MultVec43 declaration takes
 *   the SDK's VecFx32 for both vectors, so the row passes as it is and the
 *   Vector3 destination converts to its VecFx32 base.
 * - daPly_c:: methods with no body-local externs carry no extern "C"
 *   wrapper (288 definitions); the remaining 212 keep it: the block gives C
 *   linkage to body-local externs. Externs declared once at file scope below
 *   take their definition's own prototype where src/ defines them, else the
 *   spelling every body copy agreed on. The ones left in bodies reproduce
 *   under no single declaration, or a header this file does not include
 *   declares them (S42 spelling drift); settling each is matching work.
 *   The wrapper never reaches the method itself -- [dcl.link]/4 makes a C
 *   language linkage ignored for a class member's name and for the function
 *   type of a member function -- so on a method that declares nothing in its
 *   body it is inert, and mwccarm 2.0/b56 emits the identical object without
 *   it (measured: whole-object SHA-256 unchanged over all 44 removals).
 */

#pragma defer_codegen off

#define VECTOR3_DECLARE_STRUCTORS
#include "KuppaScript.h"
#include "types.h"
#include "Vector3s.h"
#include "ParticleIds.h"
#include "common.h"
#include "daPly_c.h"
#include "EndingFlyPoint.h"
#include "SpawnInfo.h"
#include "dExtAnm2Model_c.h"
#include "PlayerInput.h"
#include "private/controller_input.h"
#include "dFdColor_c.h"
#include "SharedFilePtr.h"
#include "LevelRng.h"
#include "PathPtr.h"
#include "Particle__System.h"
#include "SurfaceInfo.h"
#include "dBgCh_Gnd.h"
#include "dBgCh_Lin.h"
#include "dBgCh_Actr.h"
#include "Sound.h"
#include "math/CalcLib.h"
#include "dCamera_c.h"
#include "SaveData.h"
#include "Timer.h"
#include "daObj1UpLogo_c.h"
#include "daOwl_c.h"
#include "daShl_c.h"
#include "daSoundObj_c.h"
#include "daTor_c.h"
#include "daYegg_c.h"
#include "daObjKey_c.h"
#include "daStar_c.h"
#include "dScene_c.h"
#include "nitro/fx/fx.h"
#include "nitro/gx/g2.h"
#include "nitro/gx/g3x.h"
#include "Memory.h"
#include "cstd.h"
#include "math/Approach.h"
#include "nitro/fx/fx_cp.h"
#include "nitro/fx/fx_mtx33.h"
#include "nitro/fx/fx_mtx43.h"
#include "nitro/fx/fx_trig.h"

/* mwccarm rejects a block-scope extern "C" (declarator expected). These four
 * stay at file scope so the calls emit the plain ROM names. The macro is
 * what the compiler sees as extern "C"; writing that keyword here would
 * raise MtxStack.h's src/ redeclaration count. Including the header fights
 * this TU's local gScratchMtx views. */
#define MTX_C_DECL extern "C"
MTX_C_DECL void Matrix4x3_FromTranslation(Matrix4x3 *, int, int, int);
MTX_C_DECL void Matrix4x3_ApplyInPlaceToRotationX(Matrix4x3 *, short);
MTX_C_DECL void Matrix4x3_ApplyInPlaceToRotationY(Matrix4x3 *, short);
MTX_C_DECL void Matrix4x3_ApplyInPlaceToRotationZ(Matrix4x3 *, short);
#undef MTX_C_DECL

extern "C" {
int func_01ffa344(int, int);
void UpdateMegaWaterSurfaceEffect(daPly_c *);
void func_ov002_020e25d4(daPly_c *);
void func_ov002_020e3e00(dExtSimpleModel_c *, Vector3 *, unsigned int);
void func_ov002_020d2e74(daPly_c *);
}

/* Engine and overlay symbols used here that no header declares yet. Each
 * used to be repeated inside every body that needed it; C linkage keeps
 * the names unmangled, as those body-local copies had it. */
extern "C" {
extern ControllerInput data_0209f498[];
extern PadData data_020a0e58[];
extern dFdColor_c gSceneColorFader;
extern int gSubSoundID;
extern signed char gNextSublevel;
extern signed char gCurrentAreaId;
extern signed char gLastCourseSublevel;
extern u8 data_02092128[];
extern int gLevelMaxY;
extern short gPlayerHealth[];
extern int gSubVolume;
extern Timer gRaceTimer;
extern unsigned char data_0209d660;
extern u8 gReturnEntranceId;
extern u8 data_0209f20c;
extern unsigned char gGameMode;
extern unsigned char gNumPlayers;
extern u8 gLocalPlayerId;
extern u8 data_0209f254;
extern u8 gCurrentEntranceId;
extern unsigned char data_0209f28c;
extern unsigned char gNewStarCollected;
extern ControllerInput data_0209f498[];
extern u8 data_0209f4ab[];
extern u8 data_0209fc5c[];
extern s32 data_0209fc68;
extern const u8 data_ov002_020ff0ec[4] = {40, 30, 36, 0};
extern const unsigned char data_ov002_020ff0f0[4] = {0x30, 0x31, 0x32, 0x33};
extern const unsigned char data_ov002_020ff0f4[4] = {0x34, 0x35, 0x36, 0x37};
extern const u8 data_ov002_020ff0f8[8] = {11, 10, 9, 8, 7, 0, 0, 0};
extern const int data_ov002_020ff100[2] = {14, 15};
extern const s16 data_ov002_020ff108[4] = {383, 384, 385, 383};
extern const u16 data_ov002_020ff110[4] = {40, 44, 55, 40};
extern const unsigned int data_ov002_020ff118[2] = {140, 141};
extern const int data_ov002_020ff120[2] = {6, 7};
extern const u16 data_ov002_020ff128[4] = {150, 150, 80, 200};
extern const int data_ov002_020ff130[2] = {14, 15};
extern const u16 data_ov002_020ff138[2] = {17, 11};
extern const u16 data_ov002_020ff13c[2] = {70, 34};
extern const unsigned short data_ov002_020ff140[6] = {0x1000, 0x1000, 0xd1e, 0xe66, 0x1000, 0x0};
extern const u8 data_ov002_020ff14c[12] = {20, 10, 30, 15, 15, 31, 21, 21, 21, 10, 0, 0};
extern const unsigned short data_ov002_020ff158[6] = {0x1000, 0x1800, 0xa66, 0xe66, 0x1000, 0x0};
extern const int data_ov002_020ff164[3] = {92, 93, 101};
extern const unsigned short data_ov002_020ff170[6] = {0xe66, 0xccc, 0xc00, 0xccc, 0xe66, 0x1333};
extern const int data_ov002_020ff17c[3] = {0x2d000, 0x3c000, 0x6e000};
extern const int data_ov002_020ff188[3] = {0x24000, 0x36000, 0x44000};
extern const int data_ov002_020ff194[3] = {8, 9, 10};
extern const short data_ov002_020ff1a0[8] = {376, 377, 378, 379, 380, 381, 382, 0};
extern const int data_ov002_020ff1b0[4] = {30, 31, 32, 31};
extern const int data_ov002_020ff1c0[4] = {0x11000, 0xc000, 0x1e000, 0x11000};
extern const int data_ov002_020ff1d0[4] = {0x4000, 0x2000, 0x18000, 0x4000};
extern const int data_ov002_020ff1e0[4] = {0x1000, 0xccc, 0x1800, 0xb33};
extern const int data_ov002_020ff1f0[4] = {0x1000, 0x1333, 0xb33, 0x1333};
extern const s32 data_ov002_020ff200[4] = {4, 8, 12, 28};
extern const s32 data_ov002_020ff210[4] = {0x400, 0x800, 0xc00, 0x1400};
extern const int data_ov002_020ff230[4] = {0x100, 0x200, 0x180, 0x300};
extern const unsigned char data_ov002_020ff240[20] = {0,  1,  2,  3,  4, 4, 4, 4,  8, 8,
                                                      10, 11, 11, 13, 0, 4, 8, 17, 0, 0};
extern const int data_ov002_020ff254[6] = {142, 47, 144, 51, 143, 72};
extern const short data_ov002_020ff26c[12] = {397, 398, 399, 400, 401, 403,
                                              352, 353, 355, 360, 369, 371};
extern const unsigned int data_ov002_020ff284[6] = {0, 1, 2, 3, 4, 5};
extern const unsigned short data_ov002_020ff29c[18] = {
    0x0,    0x1800, 0xccc,  0x2000, 0x1800, 0x0,   0xccc, 0x2000, 0x4000,
    0x4000, 0x0,    0x4000, 0xccc,  0xccc,  0xccc, 0x0,   0x4000, 0xa66};
extern const int data_ov002_020ff2c0[12] = {0x800, 0xd00, 0x880, 0xf00, 0x900, 0x1000,
                                            0x400, 0xc00, 0x600, 0xe00, 0x800, 0x1000};
extern TexSeqFile data_ov002_0210e458;
extern TexSeqFile gLTxWaitTextureSequenceFile;
extern TexSeqFile gWTxWaitTextureSequenceFile;
extern TexSeqFile gYTxWaitTextureSequenceFile;
extern TexSeqFile data_ov002_0210e270;
extern TexSeqFile data_ov002_0210e958;
extern TexSeqFile data_ov002_0210eb10;
extern TexSeqFile gTxFirejmpTextureSequenceFile;
extern TexSeqFile gLTxFirejmpTextureSequenceFile;
extern TexSeqFile gWTxFirejmpTextureSequenceFile;
extern TexSeqFile gYTxFirejmpTextureSequenceFile;
extern TexSeqFile data_ov002_0210e7e8;
extern TexSeqFile data_ov002_0210ea70;
extern TexSeqFile data_ov002_0210eb38;
extern TexSeqFile data_ov002_0210e708;
extern TexSeqFile data_ov002_0210e800;
extern TexSeqFile data_ov002_0210e460;
extern TexSeqFile data_ov002_0210eb58;
extern TexSeqFile data_ov002_0210ec00;
extern TexSeqFile data_ov002_0210e1d0;
extern TexSeqFile data_ov002_0210e910;
extern TexSeqFile data_ov002_0210e6a0;
extern TexSeqFile data_ov002_0210ec10;
extern TexSeqFile data_ov002_0210e4e8;
extern TexSeqFile data_ov002_0210ea88;
extern TexSeqFile data_ov002_0210e620;
extern TexSeqFile data_ov002_0210e250;
extern TexSeqFile data_ov002_0210e4d0;
extern TexSeqFile data_ov002_0210e600;
extern TexSeqFile data_ov002_0210e6b8;
extern TexSeqFile data_ov002_0210e738;
extern TexSeqFile data_ov002_0210e1e8;
extern TexSeqFile data_ov002_0210eca8;
extern TexSeqFile data_ov002_0210e3e8;
extern TexSeqFile gYTxSleepWaitTextureSequenceFile;
extern TexSeqFile data_ov002_0210e1e0;
extern TexSeqFile data_ov002_0210ec98;
extern TexSeqFile data_ov002_0210eb90;
extern TexSeqFile data_ov002_0210ec40;
extern TexSeqFile data_ov002_0210e788;
extern TexSeqFile data_ov002_0210e8e8;
extern TexSeqFile data_ov002_0210ea30;
extern TexSeqFile data_ov002_0210e6e0;
extern TexSeqFile data_ov002_0210e450;
extern TexSeqFile data_ov002_0210e540;
extern TexSeqFile data_ov002_0210e660;
extern TexSeqFile data_ov002_0210ebc8;
extern TexSeqFile data_ov002_0210e4b8;
extern TexSeqFile data_ov002_0210e2f0;
extern TexSeqFile data_ov002_0210e3e0;
extern TexSeqFile data_ov002_0210e728;
extern TexSeqFile gTxSdownTextureSequenceFile;
extern TexSeqFile gLTxSdownTextureSequenceFile;
extern TexSeqFile gWTxSdownTextureSequenceFile;
extern TexSeqFile gYTxSdownTextureSequenceFile;
extern TexSeqFile gTxBkdwnTextureSequenceFile;
extern TexSeqFile gLTxBkdwnTextureSequenceFile;
extern TexSeqFile gWTxBkdwnTextureSequenceFile;
extern TexSeqFile gYTxBkdwnTextureSequenceFile;
extern TexSeqFile gTxJfdwnTextureSequenceFile;
extern TexSeqFile gLTxJfdwnTextureSequenceFile;
extern TexSeqFile gWTxJfdwnTextureSequenceFile;
extern TexSeqFile gYTxJfdwnTextureSequenceFile;
extern TexSeqFile gTxFjpendTextureSequenceFile;
extern TexSeqFile gLTxFjpendTextureSequenceFile;
extern TexSeqFile gWTxFjpendTextureSequenceFile;
extern TexSeqFile gYTxFjpendTextureSequenceFile;
extern TexSeqFile gTxWaitTextureSequenceFile;
extern AnimFile gCarryPoseAnimationFile;
extern AnimFile gWCarryPoseAnimationFile;
extern AnimFile gCarryWalkAnimationFile;
extern AnimFile gCarryWaitAnimationFile;
extern AnimFile gWCarryWaitAnimationFile;
extern AnimFile gRideAnimationFile;
extern AnimFile gRideStartAnimationFile;
extern AnimFile gBrakeAnimationFile;
extern AnimFile gBrendAnimationFile;
extern AnimFile gAttack1AnimationFile;
extern AnimFile gAttack2AnimationFile;
extern AnimFile gAttack3AnimationFile;
extern AnimFile gHipsrAnimationFile;
extern AnimFile gHipatAnimationFile;
extern AnimFile gHipedAnimationFile;
extern AnimFile gLostAnimationFile;
extern AnimFile gRunAnimationFile;
extern AnimFile gLRunAnimationFile;
extern AnimFile gWRunAnimationFile;
extern AnimFile gYRunAnimationFile;
extern AnimFile gSldctAnimationFile;
extern AnimFile gSlipAnimationFile;
extern AnimFile gSlipedAnimationFile;
extern AnimFile gSlpbkAnimationFile;
extern AnimFile gSlplaAnimationFile;
extern AnimFile gTrnedAnimationFile;
extern AnimFile gTurnAnimationFile;
extern AnimFile gWaitAnimationFile;
extern AnimFile gLWaitAnimationFile;
extern AnimFile gWWaitAnimationFile;
extern AnimFile gYWaitAnimationFile;
extern AnimFile gWalkAnimationFile;
extern AnimFile gLWalkAnimationFile;
extern AnimFile gWWalkAnimationFile;
extern AnimFile gYWalkAnimationFile;
extern AnimFile gFlyPoseAnimationFile;
extern AnimFile gJumpToFlyAnimationFile;
extern AnimFile gRollJumpAnimationFile;
extern AnimFile gRollJumpEndAnimationFile;
extern AnimFile gTjmp1AnimationFile;
extern AnimFile gTjmp2AnimationFile;
extern AnimFile g2jmp1AnimationFile;
extern AnimFile g2jmp2AnimationFile;
extern AnimFile g2jmpedAnimationFile;
extern AnimFile gJmpedAnimationFile;
extern AnimFile gJumpAnimationFile;
extern AnimFile gLandAnimationFile;
extern AnimFile gLaendAnimationFile;
extern AnimFile gRollAnimationFile;
extern AnimFile gMonkeyWaitLAnimationFile;
extern AnimFile gMonkeyWaitRAnimationFile;
extern AnimFile gMonkeyLToRAnimationFile;
extern AnimFile gMonkeyRToLAnimationFile;
extern AnimFile gMonkeyStartAnimationFile;
extern AnimFile gWallWalkLAnimationFile;
extern AnimFile gWallWalkRAnimationFile;
extern AnimFile gWallWaitAnimationFile;
extern AnimFile gSpinJumpAnimationFile;
extern AnimFile gSpinJumpEndAnimationFile;
extern AnimFile gSoftStepAnimationFile;
extern AnimFile gCrawlEndAnimationFile;
extern AnimFile gCrawlAnimationFile;
extern AnimFile gCrawlStartAnimationFile;
extern AnimFile gPushAnimationFile;
extern AnimFile gSlidingKickEndAnimationFile;
extern AnimFile gSlidingKickAnimationFile;
extern AnimFile gRollKickAnimationFile;
extern AnimFile gSfbdnAnimationFile;
extern AnimFile gSffdnAnimationFile;
extern AnimFile gPutonCapAnimationFile;
extern AnimFile gYEatAnimationFile;
extern AnimFile gWGswingStartAnimationFile;
extern AnimFile gYEatOutAnimationFile;
extern AnimFile gWGswingPoseAnimationFile;
extern AnimFile gYEatFailAnimationFile;
extern AnimFile gWGswingThrowAnimationFile;
extern AnimFile gYEatSuccessAnimationFile;
extern AnimFile gWGswingEndAnimationFile;
extern AnimFile gYLayEggAnimationFile;
extern AnimFile gStruggleAnimationFile;
extern AnimFile gShootToFlyAnimationFile;
extern AnimFile gShootAnimationFile;
extern AnimFile gSdropLegAnimationFile;
extern AnimFile gSdropLegWaitAnimationFile;
extern AnimFile gSdropLegEndAnimationFile;
extern AnimFile gSdropHipEndAnimationFile;
extern AnimFile gSdropHipAnimationFile;
extern AnimFile gSdropHipWaitAnimationFile;
extern AnimFile gSdropHeadEndAnimationFile;
extern AnimFile gSdropHeadWaitAnimationFile;
extern AnimFile gSdropHeadAnimationFile;
extern AnimFile gSdropWaitAnimationFile;
extern AnimFile gSdropWalkAnimationFile;
extern AnimFile gPKoopaThrowAnimationFile;
extern AnimFile gPKoopaHWaitAnimationFile;
extern AnimFile gPKoopaHoldAnimationFile;
extern AnimFile gFallSandAnimationFile;
extern AnimFile gSwimDieAnimationFile;
extern AnimFile gDrownDieAnimationFile;
extern AnimFile gReturnStarAnimationFile;
extern AnimFile gNCarryStartAnimationFile;
extern AnimFile gNCarryWaitAnimationFile;
extern AnimFile gNCarryWalkAnimationFile;
extern AnimFile gNCarryPoseAnimationFile;
extern AnimFile gNCarryPutAnimationFile;
extern AnimFile gNCarryLostAnimationFile;
extern AnimFile gDoorPushAnimationFile;
extern AnimFile gDoorPullAnimationFile;
extern AnimFile gHCarryStartAnimationFile;
extern AnimFile gHCarryWalkAnimationFile;
extern AnimFile gHCarryWaitAnimationFile;
extern AnimFile gHCarryThrowAnimationFile;
extern AnimFile gStarOpenAnimationFile;
extern AnimFile gKeyOpenAnimationFile;
extern AnimFile gKeyGetAnimationFile;
extern AnimFile gWKeyGetAnimationFile;
extern AnimFile gColdWaitStartAnimationFile;
extern AnimFile gColdWaitAnimationFile;
extern AnimFile gColdWaitEndAnimationFile;
extern AnimFile gPutonTCapAnimationFile;
extern AnimFile gFirstChangeAnimationFile;
extern AnimFile gLFirstChangeAnimationFile;
extern AnimFile gWFirstChangeAnimationFile;
extern AnimFile gScaleUpAnimationFile;
extern AnimFile gSuJumpEndAnimationFile;
extern AnimFile gSuJumpAnimationFile;
extern AnimFile gSuWalkEndAnimationFile;
extern AnimFile gSuWalkAnimationFile;
extern AnimFile gSuWalkStartAnimationFile;
extern AnimFile gSuWaitAnimationFile;
extern AnimFile gSuHipedAnimationFile;
extern AnimFile gSuHipatAnimationFile;
extern AnimFile gSuHipsrAnimationFile;
extern AnimFile gSuRunAnimationFile;
extern AnimFile gReturnNocapAnimationFile;
extern AnimFile gSwimAnimationFile;
extern AnimFile gSwimInAnimationFile;
extern AnimFile gSwimWaitAnimationFile;
extern AnimFile gPaddle1AnimationFile;
extern AnimFile gPaddle2AnimationFile;
extern AnimFile gPaddleEndAnimationFile;
extern AnimFile gSwimStarGetAnimationFile;
extern AnimFile gSwimDamageAnimationFile;
extern AnimFile gSwimAttackAnimationFile;
extern AnimFile gSwimCarryAnimationFile;
extern AnimFile gPaddleCarryAnimationFile;
extern AnimFile gSwimThrowAnimationFile;
extern AnimFile gOpGoAnimationFile;
extern AnimFile gLOpNodAnimationFile;
extern AnimFile gWOpNodAnimationFile;
extern AnimFile gYOpLieToSitAnimationFile;
extern AnimFile gOpWaitAnimationFile;
extern AnimFile gYOpSitToStandAnimationFile;
extern AnimFile gYOpSitWaitAnimationFile;
extern AnimFile gLOpTurnAnimationFile;
extern AnimFile gWOpTurnAnimationFile;
extern AnimFile gYOpStandWaitAnimationFile;
extern AnimFile gLOpLookWarioAnimationFile;
extern AnimFile gWOpLookLuigiAnimationFile;
extern AnimFile gWOpPointAnimationFile;
extern AnimFile gEdWaitAnimationFile;
extern AnimFile gLEdWaitAnimationFile;
extern AnimFile gWEdWaitAnimationFile;
extern AnimFile gYEdWaitAnimationFile;
extern AnimFile gEdKissWaitAnimationFile;
extern AnimFile gEdKissToPoseAnimationFile;
extern AnimFile gLEdAmazedAnimationFile;
extern AnimFile gWEdAmazedWairAnimationFile;
extern AnimFile gYEdShyWaitAnimationFile;
extern AnimFile gEDownAnimationFile;
extern AnimFile gShfDieAnimationFile;
extern AnimFile gSDieAnimationFile;
extern AnimFile gGasWaitAnimationFile;
extern AnimFile gGasDieAnimationFile;
extern AnimFile gFallDieAnimationFile;
extern AnimFile gLieEndAnimationFile;
extern AnimFile gLLieEndAnimationFile;
extern AnimFile gWLieEndAnimationFile;
extern AnimFile gYLieEndAnimationFile;
extern AnimFile gLieWaitAnimationFile;
extern AnimFile gLLieWaitAnimationFile;
extern AnimFile gWLieWaitAnimationFile;
extern AnimFile gYLieWaitAnimationFile;
extern AnimFile gSleepToLieAnimationFile;
extern AnimFile gLSleepToLieAnimationFile;
extern AnimFile gWSleepToLieAnimationFile;
extern AnimFile gYSleepToLieAnimationFile;
extern AnimFile gSleepEndAnimationFile;
extern AnimFile gLSleepEndAnimationFile;
extern AnimFile gWSleepEndAnimationFile;
extern AnimFile gYSleepEndAnimationFile;
extern AnimFile gSleepWaitAnimationFile;
extern AnimFile gLSleepWaitAnimationFile;
extern AnimFile gWSleepWaitAnimationFile;
extern AnimFile gYSleepWaitAnimationFile;
extern AnimFile gSleepStartAnimationFile;
extern AnimFile gLSleepStartAnimationFile;
extern AnimFile gWSleepStartAnimationFile;
extern AnimFile gYSleepStartAnimationFile;
extern AnimFile gDamageStartAnimationFile;
extern AnimFile gDamageWaitAnimationFile;
extern AnimFile gReturnDownAnimationFile;
extern AnimFile gEShockAnimationFile;
extern AnimFile gSdownAnimationFile;
extern AnimFile gBkdwnAnimationFile;
extern AnimFile gShfdnAnimationFile;
extern AnimFile gJfdwnAnimationFile;
extern AnimFile gFirejmpAnimationFile;
extern AnimFile gFjpendAnimationFile;
extern AnimFile gCarryLostAnimationFile;
extern AnimFile gWCarryLostAnimationFile;
extern AnimFile gStarGetAnimationFile;
extern AnimFile gBroadJumpAnimationFile;
extern AnimFile gBroadJumpEndAnimationFile;
extern AnimFile gHandstandJumpAnimationFile;
extern AnimFile gHandstandWaitAnimationFile;
extern AnimFile gHandstandStartAnimationFile;
extern AnimFile gHandstandEndAnimationFile;
extern AnimFile gHangJumpUpAnimationFile;
extern AnimFile gHangWaitAnimationFile;
extern AnimFile gHangStartAnimationFile;
extern AnimFile gHangUpAnimationFile;
extern AnimFile gTreeClimbAnimationFile;
extern AnimFile gTreePoseAnimationFile;
extern AnimFile gTreeWaitAnimationFile;
extern AnimFile gTreeStartAnimationFile;
extern AnimFile gWjmpAnimationFile;
extern AnimFile gWsldAnimationFile;
extern AnimFile gBackJumpAnimationFile;
extern AnimFile gBackJumpEndAnimationFile;
extern AnimFile gSquatWaitAnimationFile;
extern AnimFile gSquatStartAnimationFile;
extern AnimFile gSquatEndAnimationFile;
extern AnimFile gCarryStartAnimationFile;
extern AnimFile gWCarryStartAnimationFile;
extern AnimFile gCarryThrowAnimationFile;
extern AnimFile gWCarryThrowAnimationFile;
extern SharedFilePtr *const data_ov002_020ff2f0[100] = {&data_ov002_0210e458,
                                                        &gLTxWaitTextureSequenceFile,
                                                        &gWTxWaitTextureSequenceFile,
                                                        &gYTxWaitTextureSequenceFile,
                                                        &data_ov002_0210e270,
                                                        &data_ov002_0210e958,
                                                        &data_ov002_0210eb10,
                                                        &gYTxWaitTextureSequenceFile,
                                                        &gTxFirejmpTextureSequenceFile,
                                                        &gLTxFirejmpTextureSequenceFile,
                                                        &gWTxFirejmpTextureSequenceFile,
                                                        &gYTxFirejmpTextureSequenceFile,
                                                        &gTxFirejmpTextureSequenceFile,
                                                        &gLTxFirejmpTextureSequenceFile,
                                                        &gWTxFirejmpTextureSequenceFile,
                                                        &gYTxFirejmpTextureSequenceFile,
                                                        &gTxFirejmpTextureSequenceFile,
                                                        &gLTxFirejmpTextureSequenceFile,
                                                        &gWTxFirejmpTextureSequenceFile,
                                                        &gYTxFirejmpTextureSequenceFile,
                                                        &data_ov002_0210e7e8,
                                                        &data_ov002_0210ea70,
                                                        &data_ov002_0210eb38,
                                                        &data_ov002_0210e708,
                                                        &gTxFirejmpTextureSequenceFile,
                                                        &gLTxFirejmpTextureSequenceFile,
                                                        &gWTxFirejmpTextureSequenceFile,
                                                        &gYTxFirejmpTextureSequenceFile,
                                                        &gTxFirejmpTextureSequenceFile,
                                                        &gLTxFirejmpTextureSequenceFile,
                                                        &gWTxFirejmpTextureSequenceFile,
                                                        &gYTxFirejmpTextureSequenceFile,
                                                        &data_ov002_0210e800,
                                                        &data_ov002_0210e460,
                                                        &data_ov002_0210eb58,
                                                        &data_ov002_0210ec00,
                                                        &data_ov002_0210e1d0,
                                                        &data_ov002_0210e910,
                                                        &data_ov002_0210e6a0,
                                                        &data_ov002_0210ec10,
                                                        &data_ov002_0210e4e8,
                                                        &data_ov002_0210ea88,
                                                        &data_ov002_0210e620,
                                                        &data_ov002_0210e250,
                                                        &data_ov002_0210e4d0,
                                                        &data_ov002_0210e600,
                                                        &data_ov002_0210e6b8,
                                                        &data_ov002_0210e738,
                                                        &data_ov002_0210e1e8,
                                                        &data_ov002_0210eca8,
                                                        &data_ov002_0210e3e8,
                                                        &gYTxSleepWaitTextureSequenceFile,
                                                        &data_ov002_0210e1e0,
                                                        &data_ov002_0210ec98,
                                                        &data_ov002_0210eb90,
                                                        &data_ov002_0210ec40,
                                                        &data_ov002_0210e788,
                                                        &data_ov002_0210e8e8,
                                                        &data_ov002_0210ea30,
                                                        &data_ov002_0210e6e0,
                                                        &data_ov002_0210e450,
                                                        &data_ov002_0210e540,
                                                        &data_ov002_0210e660,
                                                        &data_ov002_0210ebc8,
                                                        &data_ov002_0210e4b8,
                                                        &data_ov002_0210e2f0,
                                                        &data_ov002_0210e3e0,
                                                        &data_ov002_0210e728,
                                                        &gTxFirejmpTextureSequenceFile,
                                                        &gLTxFirejmpTextureSequenceFile,
                                                        &gWTxFirejmpTextureSequenceFile,
                                                        &gYTxFirejmpTextureSequenceFile,
                                                        &gTxSdownTextureSequenceFile,
                                                        &gLTxSdownTextureSequenceFile,
                                                        &gWTxSdownTextureSequenceFile,
                                                        &gYTxSdownTextureSequenceFile,
                                                        &gTxBkdwnTextureSequenceFile,
                                                        &gLTxBkdwnTextureSequenceFile,
                                                        &gWTxBkdwnTextureSequenceFile,
                                                        &gYTxBkdwnTextureSequenceFile,
                                                        &gTxSdownTextureSequenceFile,
                                                        &gLTxSdownTextureSequenceFile,
                                                        &gWTxSdownTextureSequenceFile,
                                                        &gYTxSdownTextureSequenceFile,
                                                        &gTxJfdwnTextureSequenceFile,
                                                        &gLTxJfdwnTextureSequenceFile,
                                                        &gWTxJfdwnTextureSequenceFile,
                                                        &gYTxJfdwnTextureSequenceFile,
                                                        &gTxFirejmpTextureSequenceFile,
                                                        &gLTxFirejmpTextureSequenceFile,
                                                        &gWTxFirejmpTextureSequenceFile,
                                                        &gYTxFirejmpTextureSequenceFile,
                                                        &gTxFjpendTextureSequenceFile,
                                                        &gLTxFjpendTextureSequenceFile,
                                                        &gWTxFjpendTextureSequenceFile,
                                                        &gYTxFjpendTextureSequenceFile,
                                                        &gTxWaitTextureSequenceFile,
                                                        &gLTxWaitTextureSequenceFile,
                                                        &gWTxWaitTextureSequenceFile,
                                                        &gYTxWaitTextureSequenceFile};
extern AnimFile *const data_ov002_020ff790[540] = {
    &gCarryPoseAnimationFile,      &gCarryPoseAnimationFile,      &gWCarryPoseAnimationFile,
    &gCarryPoseAnimationFile,      &gCarryWalkAnimationFile,      &gCarryWalkAnimationFile,
    &gCarryWalkAnimationFile,      &gCarryWalkAnimationFile,      &gCarryWaitAnimationFile,
    &gCarryWaitAnimationFile,      &gWCarryWaitAnimationFile,     &gCarryWaitAnimationFile,
    &gRideAnimationFile,           &gRideAnimationFile,           &gRideAnimationFile,
    &gRideAnimationFile,           &gRideStartAnimationFile,      &gRideStartAnimationFile,
    &gRideStartAnimationFile,      &gRideStartAnimationFile,      &gBrakeAnimationFile,
    &gBrakeAnimationFile,          &gBrakeAnimationFile,          &gBrakeAnimationFile,
    &gBrendAnimationFile,          &gBrendAnimationFile,          &gBrendAnimationFile,
    &gBrendAnimationFile,          &gAttack1AnimationFile,        &gAttack1AnimationFile,
    &gAttack1AnimationFile,        &gAttack1AnimationFile,        &gAttack2AnimationFile,
    &gAttack2AnimationFile,        &gAttack2AnimationFile,        &gAttack2AnimationFile,
    &gAttack3AnimationFile,        &gAttack3AnimationFile,        &gAttack3AnimationFile,
    &gAttack3AnimationFile,        &gHipsrAnimationFile,          &gHipsrAnimationFile,
    &gHipsrAnimationFile,          &gHipsrAnimationFile,          &gHipatAnimationFile,
    &gHipatAnimationFile,          &gHipatAnimationFile,          &gHipatAnimationFile,
    &gHipedAnimationFile,          &gHipedAnimationFile,          &gHipedAnimationFile,
    &gHipedAnimationFile,          &gLostAnimationFile,           &gLostAnimationFile,
    &gLostAnimationFile,           &gLostAnimationFile,           &gRunAnimationFile,
    &gLRunAnimationFile,           &gWRunAnimationFile,           &gYRunAnimationFile,
    &gSldctAnimationFile,          &gSldctAnimationFile,          &gSldctAnimationFile,
    &gSldctAnimationFile,          &gSlipAnimationFile,           &gSlipAnimationFile,
    &gSlipAnimationFile,           &gSlipAnimationFile,           &gSlipedAnimationFile,
    &gSlipedAnimationFile,         &gSlipedAnimationFile,         &gSlipedAnimationFile,
    &gSlpbkAnimationFile,          &gSlpbkAnimationFile,          &gSlpbkAnimationFile,
    &gSlpbkAnimationFile,          &gSlplaAnimationFile,          &gSlplaAnimationFile,
    &gSlplaAnimationFile,          &gSlplaAnimationFile,          &gTrnedAnimationFile,
    &gTrnedAnimationFile,          &gTrnedAnimationFile,          &gTrnedAnimationFile,
    &gTurnAnimationFile,           &gTurnAnimationFile,           &gTurnAnimationFile,
    &gTurnAnimationFile,           &gWaitAnimationFile,           &gLWaitAnimationFile,
    &gWWaitAnimationFile,          &gYWaitAnimationFile,          &gWalkAnimationFile,
    &gLWalkAnimationFile,          &gWWalkAnimationFile,          &gYWalkAnimationFile,
    &gFlyPoseAnimationFile,        &gFlyPoseAnimationFile,        &gFlyPoseAnimationFile,
    &gFlyPoseAnimationFile,        &gJumpToFlyAnimationFile,      &gJumpToFlyAnimationFile,
    &gJumpToFlyAnimationFile,      &gJumpToFlyAnimationFile,      &gRollJumpAnimationFile,
    &gRollJumpAnimationFile,       &gRollJumpAnimationFile,       &gRollJumpAnimationFile,
    &gRollJumpEndAnimationFile,    &gRollJumpEndAnimationFile,    &gRollJumpEndAnimationFile,
    &gRollJumpEndAnimationFile,    &gTjmp1AnimationFile,          &gTjmp1AnimationFile,
    &gTjmp1AnimationFile,          &gTjmp1AnimationFile,          &gTjmp2AnimationFile,
    &gTjmp2AnimationFile,          &gTjmp2AnimationFile,          &gTjmp2AnimationFile,
    &g2jmp1AnimationFile,          &g2jmp1AnimationFile,          &g2jmp1AnimationFile,
    &g2jmp1AnimationFile,          &g2jmp2AnimationFile,          &g2jmp2AnimationFile,
    &g2jmp2AnimationFile,          &g2jmp2AnimationFile,          &g2jmpedAnimationFile,
    &g2jmpedAnimationFile,         &g2jmpedAnimationFile,         &g2jmpedAnimationFile,
    &gJmpedAnimationFile,          &gJmpedAnimationFile,          &gJmpedAnimationFile,
    &gJmpedAnimationFile,          &gJumpAnimationFile,           &gJumpAnimationFile,
    &gJumpAnimationFile,           &gJumpAnimationFile,           &gLandAnimationFile,
    &gLandAnimationFile,           &gLandAnimationFile,           &gLandAnimationFile,
    &gLaendAnimationFile,          &gLaendAnimationFile,          &gLaendAnimationFile,
    &gLaendAnimationFile,          &gRollAnimationFile,           &gRollAnimationFile,
    &gRollAnimationFile,           &gRollAnimationFile,           &gMonkeyWaitLAnimationFile,
    &gMonkeyWaitLAnimationFile,    &gMonkeyWaitLAnimationFile,    &gMonkeyWaitLAnimationFile,
    &gMonkeyWaitRAnimationFile,    &gMonkeyWaitRAnimationFile,    &gMonkeyWaitRAnimationFile,
    &gMonkeyWaitRAnimationFile,    &gMonkeyLToRAnimationFile,     &gMonkeyLToRAnimationFile,
    &gMonkeyLToRAnimationFile,     &gMonkeyLToRAnimationFile,     &gMonkeyRToLAnimationFile,
    &gMonkeyRToLAnimationFile,     &gMonkeyRToLAnimationFile,     &gMonkeyRToLAnimationFile,
    &gMonkeyStartAnimationFile,    &gMonkeyStartAnimationFile,    &gMonkeyStartAnimationFile,
    &gMonkeyStartAnimationFile,    &gWallWalkLAnimationFile,      &gWallWalkLAnimationFile,
    &gWallWalkLAnimationFile,      &gWallWalkLAnimationFile,      &gWallWalkRAnimationFile,
    &gWallWalkRAnimationFile,      &gWallWalkRAnimationFile,      &gWallWalkRAnimationFile,
    &gWallWaitAnimationFile,       &gWallWaitAnimationFile,       &gWallWaitAnimationFile,
    &gWallWaitAnimationFile,       &gSpinJumpAnimationFile,       &gSpinJumpAnimationFile,
    &gSpinJumpAnimationFile,       &gSpinJumpAnimationFile,       &gSpinJumpEndAnimationFile,
    &gSpinJumpEndAnimationFile,    &gSpinJumpEndAnimationFile,    &gSpinJumpEndAnimationFile,
    &gSoftStepAnimationFile,       &gSoftStepAnimationFile,       &gSoftStepAnimationFile,
    &gSoftStepAnimationFile,       &gCrawlEndAnimationFile,       &gCrawlEndAnimationFile,
    &gCrawlEndAnimationFile,       &gCrawlEndAnimationFile,       &gCrawlAnimationFile,
    &gCrawlAnimationFile,          &gCrawlAnimationFile,          &gCrawlAnimationFile,
    &gCrawlStartAnimationFile,     &gCrawlStartAnimationFile,     &gCrawlStartAnimationFile,
    &gCrawlStartAnimationFile,     &gPushAnimationFile,           &gPushAnimationFile,
    &gPushAnimationFile,           &gPushAnimationFile,           &gSlidingKickEndAnimationFile,
    &gSlidingKickEndAnimationFile, &gSlidingKickEndAnimationFile, &gSlidingKickEndAnimationFile,
    &gSlidingKickAnimationFile,    &gSlidingKickAnimationFile,    &gSlidingKickAnimationFile,
    &gSlidingKickAnimationFile,    &gRollKickAnimationFile,       &gRollKickAnimationFile,
    &gRollKickAnimationFile,       &gRollKickAnimationFile,       &gSfbdnAnimationFile,
    &gSfbdnAnimationFile,          &gSfbdnAnimationFile,          &gSfbdnAnimationFile,
    &gSffdnAnimationFile,          &gSffdnAnimationFile,          &gSffdnAnimationFile,
    &gSffdnAnimationFile,          &gPutonCapAnimationFile,       &gPutonCapAnimationFile,
    &gPutonCapAnimationFile,       &gPutonCapAnimationFile,       &gYEatAnimationFile,
    &gYEatAnimationFile,           &gWGswingStartAnimationFile,   &gYEatAnimationFile,
    &gYEatOutAnimationFile,        &gYEatOutAnimationFile,        &gWGswingPoseAnimationFile,
    &gYEatOutAnimationFile,        &gYEatFailAnimationFile,       &gYEatFailAnimationFile,
    &gWGswingThrowAnimationFile,   &gYEatFailAnimationFile,       &gYEatSuccessAnimationFile,
    &gYEatSuccessAnimationFile,    &gWGswingEndAnimationFile,     &gYEatSuccessAnimationFile,
    &gYLayEggAnimationFile,        &gYLayEggAnimationFile,        &gYLayEggAnimationFile,
    &gYLayEggAnimationFile,        &gStruggleAnimationFile,       &gStruggleAnimationFile,
    &gStruggleAnimationFile,       &gStruggleAnimationFile,       &gShootToFlyAnimationFile,
    &gShootToFlyAnimationFile,     &gShootToFlyAnimationFile,     &gShootToFlyAnimationFile,
    &gShootAnimationFile,          &gShootAnimationFile,          &gShootAnimationFile,
    &gShootAnimationFile,          &gSdropLegAnimationFile,       &gSdropLegAnimationFile,
    &gSdropLegAnimationFile,       &gSdropLegAnimationFile,       &gSdropLegWaitAnimationFile,
    &gSdropLegWaitAnimationFile,   &gSdropLegWaitAnimationFile,   &gSdropLegWaitAnimationFile,
    &gSdropLegEndAnimationFile,    &gSdropLegEndAnimationFile,    &gSdropLegEndAnimationFile,
    &gSdropLegEndAnimationFile,    &gSdropHipEndAnimationFile,    &gSdropHipEndAnimationFile,
    &gSdropHipEndAnimationFile,    &gSdropHipEndAnimationFile,    &gSdropHipAnimationFile,
    &gSdropHipAnimationFile,       &gSdropHipAnimationFile,       &gSdropHipAnimationFile,
    &gSdropHipWaitAnimationFile,   &gSdropHipWaitAnimationFile,   &gSdropHipWaitAnimationFile,
    &gSdropHipWaitAnimationFile,   &gSdropHeadEndAnimationFile,   &gSdropHeadEndAnimationFile,
    &gSdropHeadEndAnimationFile,   &gSdropHeadEndAnimationFile,   &gSdropHeadWaitAnimationFile,
    &gSdropHeadWaitAnimationFile,  &gSdropHeadWaitAnimationFile,  &gSdropHeadWaitAnimationFile,
    &gSdropHeadAnimationFile,      &gSdropHeadAnimationFile,      &gSdropHeadAnimationFile,
    &gSdropHeadAnimationFile,      &gSdropWaitAnimationFile,      &gSdropWaitAnimationFile,
    &gSdropWaitAnimationFile,      &gSdropWaitAnimationFile,      &gSdropWalkAnimationFile,
    &gSdropWalkAnimationFile,      &gSdropWalkAnimationFile,      &gSdropWalkAnimationFile,
    &gPKoopaThrowAnimationFile,    &gPKoopaThrowAnimationFile,    &gPKoopaThrowAnimationFile,
    &gPKoopaThrowAnimationFile,    &gPKoopaHWaitAnimationFile,    &gPKoopaHWaitAnimationFile,
    &gPKoopaHWaitAnimationFile,    &gPKoopaHWaitAnimationFile,    &gPKoopaHoldAnimationFile,
    &gPKoopaHoldAnimationFile,     &gPKoopaHoldAnimationFile,     &gPKoopaHoldAnimationFile,
    &gFallSandAnimationFile,       &gFallSandAnimationFile,       &gFallSandAnimationFile,
    &gFallSandAnimationFile,       &gSwimDieAnimationFile,        &gSwimDieAnimationFile,
    &gSwimDieAnimationFile,        &gSwimDieAnimationFile,        &gDrownDieAnimationFile,
    &gDrownDieAnimationFile,       &gDrownDieAnimationFile,       &gDrownDieAnimationFile,
    &gReturnStarAnimationFile,     &gReturnStarAnimationFile,     &gReturnStarAnimationFile,
    &gReturnStarAnimationFile,     &gNCarryStartAnimationFile,    &gNCarryStartAnimationFile,
    &gNCarryStartAnimationFile,    &gNCarryStartAnimationFile,    &gNCarryWaitAnimationFile,
    &gNCarryWaitAnimationFile,     &gNCarryWaitAnimationFile,     &gNCarryWaitAnimationFile,
    &gNCarryWalkAnimationFile,     &gNCarryWalkAnimationFile,     &gNCarryWalkAnimationFile,
    &gNCarryWalkAnimationFile,     &gNCarryPoseAnimationFile,     &gNCarryPoseAnimationFile,
    &gNCarryPoseAnimationFile,     &gNCarryPoseAnimationFile,     &gNCarryPutAnimationFile,
    &gNCarryPutAnimationFile,      &gNCarryPutAnimationFile,      &gNCarryPutAnimationFile,
    &gNCarryLostAnimationFile,     &gNCarryLostAnimationFile,     &gNCarryLostAnimationFile,
    &gNCarryLostAnimationFile,     &gDoorPushAnimationFile,       &gDoorPushAnimationFile,
    &gDoorPushAnimationFile,       &gDoorPushAnimationFile,       &gDoorPullAnimationFile,
    &gDoorPullAnimationFile,       &gDoorPullAnimationFile,       &gDoorPullAnimationFile,
    &gHCarryStartAnimationFile,    &gHCarryStartAnimationFile,    &gHCarryStartAnimationFile,
    &gHCarryStartAnimationFile,    &gHCarryWalkAnimationFile,     &gHCarryWalkAnimationFile,
    &gHCarryWalkAnimationFile,     &gHCarryWalkAnimationFile,     &gHCarryWaitAnimationFile,
    &gHCarryWaitAnimationFile,     &gHCarryWaitAnimationFile,     &gHCarryWaitAnimationFile,
    &gHCarryThrowAnimationFile,    &gHCarryThrowAnimationFile,    &gHCarryThrowAnimationFile,
    &gHCarryThrowAnimationFile,    &gStarOpenAnimationFile,       &gStarOpenAnimationFile,
    &gStarOpenAnimationFile,       &gStarOpenAnimationFile,       &gKeyOpenAnimationFile,
    &gKeyOpenAnimationFile,        &gKeyOpenAnimationFile,        &gKeyOpenAnimationFile,
    &gKeyGetAnimationFile,         &gKeyGetAnimationFile,         &gKeyGetAnimationFile,
    &gWKeyGetAnimationFile,        &gColdWaitStartAnimationFile,  &gColdWaitStartAnimationFile,
    &gColdWaitStartAnimationFile,  &gColdWaitStartAnimationFile,  &gColdWaitAnimationFile,
    &gColdWaitAnimationFile,       &gColdWaitAnimationFile,       &gColdWaitAnimationFile,
    &gColdWaitEndAnimationFile,    &gColdWaitEndAnimationFile,    &gColdWaitEndAnimationFile,
    &gColdWaitEndAnimationFile,    &gPutonTCapAnimationFile,      &gPutonTCapAnimationFile,
    &gPutonTCapAnimationFile,      &gPutonTCapAnimationFile,      &gFirstChangeAnimationFile,
    &gLFirstChangeAnimationFile,   &gWFirstChangeAnimationFile,   &gFirstChangeAnimationFile,
    &gScaleUpAnimationFile,        &gScaleUpAnimationFile,        &gScaleUpAnimationFile,
    &gScaleUpAnimationFile,        &gSuJumpEndAnimationFile,      &gSuJumpEndAnimationFile,
    &gSuJumpEndAnimationFile,      &gSuJumpEndAnimationFile,      &gSuJumpAnimationFile,
    &gSuJumpAnimationFile,         &gSuJumpAnimationFile,         &gSuJumpAnimationFile,
    &gSuWalkEndAnimationFile,      &gSuWalkEndAnimationFile,      &gSuWalkEndAnimationFile,
    &gSuWalkEndAnimationFile,      &gSuWalkAnimationFile,         &gSuWalkAnimationFile,
    &gSuWalkAnimationFile,         &gSuWalkAnimationFile,         &gSuWalkStartAnimationFile,
    &gSuWalkStartAnimationFile,    &gSuWalkStartAnimationFile,    &gSuWalkStartAnimationFile,
    &gSuWaitAnimationFile,         &gSuWaitAnimationFile,         &gSuWaitAnimationFile,
    &gSuWaitAnimationFile,         &gSuHipedAnimationFile,        &gSuHipedAnimationFile,
    &gSuHipedAnimationFile,        &gSuHipedAnimationFile,        &gSuHipatAnimationFile,
    &gSuHipatAnimationFile,        &gSuHipatAnimationFile,        &gSuHipatAnimationFile,
    &gSuHipsrAnimationFile,        &gSuHipsrAnimationFile,        &gSuHipsrAnimationFile,
    &gSuHipsrAnimationFile,        &gSuRunAnimationFile,          &gSuRunAnimationFile,
    &gSuRunAnimationFile,          &gSuRunAnimationFile,          &gReturnNocapAnimationFile,
    &gReturnNocapAnimationFile,    &gReturnNocapAnimationFile,    &gReturnNocapAnimationFile,
    &gSwimAnimationFile,           &gSwimAnimationFile,           &gSwimAnimationFile,
    &gSwimAnimationFile,           &gSwimInAnimationFile,         &gSwimInAnimationFile,
    &gSwimInAnimationFile,         &gSwimInAnimationFile,         &gSwimWaitAnimationFile,
    &gSwimWaitAnimationFile,       &gSwimWaitAnimationFile,       &gSwimWaitAnimationFile,
    &gPaddle1AnimationFile,        &gPaddle1AnimationFile,        &gPaddle1AnimationFile,
    &gPaddle1AnimationFile,        &gPaddle2AnimationFile,        &gPaddle2AnimationFile,
    &gPaddle2AnimationFile,        &gPaddle2AnimationFile,        &gPaddleEndAnimationFile,
    &gPaddleEndAnimationFile,      &gPaddleEndAnimationFile,      &gPaddleEndAnimationFile,
    &gSwimStarGetAnimationFile,    &gSwimStarGetAnimationFile,    &gSwimStarGetAnimationFile,
    &gSwimStarGetAnimationFile,    &gSwimDamageAnimationFile,     &gSwimDamageAnimationFile,
    &gSwimDamageAnimationFile,     &gSwimDamageAnimationFile,     &gSwimAttackAnimationFile,
    &gSwimAttackAnimationFile,     &gSwimAttackAnimationFile,     &gSwimAttackAnimationFile,
    &gSwimCarryAnimationFile,      &gSwimCarryAnimationFile,      &gSwimCarryAnimationFile,
    &gSwimCarryAnimationFile,      &gPaddleCarryAnimationFile,    &gPaddleCarryAnimationFile,
    &gPaddleCarryAnimationFile,    &gPaddleCarryAnimationFile,    &gSwimThrowAnimationFile,
    &gSwimThrowAnimationFile,      &gSwimThrowAnimationFile,      &gSwimThrowAnimationFile,
    &gOpGoAnimationFile,           &gLOpNodAnimationFile,         &gWOpNodAnimationFile,
    &gYOpLieToSitAnimationFile,    &gOpWaitAnimationFile,         &gOpWaitAnimationFile,
    &gOpWaitAnimationFile,         &gYOpSitToStandAnimationFile,  &gYOpSitWaitAnimationFile,
    &gLOpTurnAnimationFile,        &gWOpTurnAnimationFile,        &gYOpSitWaitAnimationFile,
    &gYOpStandWaitAnimationFile,   &gLOpLookWarioAnimationFile,   &gWOpLookLuigiAnimationFile,
    &gYOpStandWaitAnimationFile,   &gWOpPointAnimationFile,       &gWOpPointAnimationFile,
    &gWOpPointAnimationFile,       &gWOpPointAnimationFile,       &gEdWaitAnimationFile,
    &gLEdWaitAnimationFile,        &gWEdWaitAnimationFile,        &gYEdWaitAnimationFile};
/* Frame windows ahead of the handler PMF band. */
u8 data_ov002_02109db8[] = {46, 20, 0, 0};
u16 data_ov002_02109dbc[] = {6, 9, 15, 0};
u8 data_ov002_02109dc4[] = {24, 24, 9, 10, 46, 18, 0, 0};
u8 data_ov002_02109dcc[] = {9, 10, 0, 0, 0, 0, 0, 0};
extern int data_ov002_02109fe4[];
extern u32 data_ov002_0210a07c[];
int data_ov002_0210a560[3] = {116, 124, 120};
u32 data_ov002_0210a578[3] = {117, 123, 121};
u32 data_ov002_0210a584[3] = {118, 122, 119};
}

static inline int IsHoldingObject(daPly_c *player) {
    return player->mHeldObj != 0;
}

static inline int IsRidingShell(daPly_c *player) {
    return player->mRidingShell != 0;
}

static inline int HasObjInMouth(daPly_c *player) {
    return player->mObjInMouth != 0;
}

static inline int IsPlayerActor(dActor_c *actor) {
    return actor->actorID == 0xbf;
}

static inline int IsVsMode(void) {
    return gGameMode == 1;
}

static inline int IsCastleFallCutsceneRunning(void) {
    return gGameMode == 2;
}

static inline int IsFlagSet(dActor_c *actor, u32 bit) {
    return (actor->mFlags & bit) != 0;
}

static inline int IsActorID(dActor_c *actor, int id) {
    return actor->actorID == id;
}

static inline int IsBeingEaten(dActor_c *actor) {
    return (actor->mFlags & 0x20000) != 0;
}

/* 20.12 offset added before the camera update: (0, -205.0, 410.0). The SDK's
 * POD VecFx32 keeps the literal in .data; Vector3's constructors would make
 * it dynamic. Kept (#821 r77): so LoopEndlessStairs's VEC_Add, whose
 * CalcLib.h overload takes the game's Vector3, casts it at the call. */
VecFx32 data_ov002_0210a590 = {0, -0xcd000, 0x19a000};
extern "C" {
extern ModelFile data_ov002_0210d9a0;
extern ModelFile data_ov002_0210d9a8;
extern ModelFile data_ov002_0210d9c0;
extern ModelFile data_ov002_0210da38;
extern ModelFile data_ov002_0210da40;
extern int data_ov002_0210f92c[];
extern int data_ov055_02111b64;
extern int data_ov055_02111b6c;
}

extern void EnterBigBoosHaunt(void);
extern void ExitLevel(void);
extern "C" void FUN_02029934(void);
extern "C" void FUN_02029980(void);
extern void FUN_020299f4(void);
extern "C" {
extern int func_01ff98f4(int a, int b);
extern int func_01ff99a4(int a, int b);
extern int func_01ffa4bc(int a);
}

#include "Message.h"
#include "BgChEvt.h"
#include "LinkSettings.h"

extern "C" int func_02035638(dBgCh_Actr *);
extern "C" void *func_0203564c(void *);
extern void func_02035798(dBgCh_Actr *, int);
extern "C" int func_02037e20(int *);
extern "C" void func_0203db0c(int idx, unsigned short val);
extern int FloorIsSlope(unsigned int sel, int r1);
#include "daDoor_c.h"
extern "C" int GiveHealth(int, int);
extern "C" void GiveLives(int);
extern "C" {
extern u16 gKuppaScriptFrame;
extern s32 gRunningKuppaScript;
}

static inline int IsKuppaScriptRunning() {
    return gRunningKuppaScript != 0;
}

extern void HitDeathPlane(int arg);
extern "C" void KillPlayer(void);
extern void LoadKeyModels(int idx);
extern void LoadSilverStarAndNumber(void);
extern "C" {
extern int Math_Function_0203b14c(void *, int a, int b, int c, int d);
}

extern "C" int SublevelToLevel(int);
extern int SurfaceInfo_TestFlag0x20(int *);
extern "C" {
extern signed char gCurrentSublevel;
extern const unsigned int data_ov002_020ff220[4] = {71, 72, 45, 100};
extern SharedFilePtr *const data_ov002_020ff480[196] = {
    &gEdKissWaitAnimationFile,     &gEdKissWaitAnimationFile,     &gEdKissWaitAnimationFile,
    &gEdKissWaitAnimationFile,     &gEdKissToPoseAnimationFile,   &gLEdAmazedAnimationFile,
    &gWEdAmazedWairAnimationFile,  &gYEdShyWaitAnimationFile,     &gEDownAnimationFile,
    &gEDownAnimationFile,          &gEDownAnimationFile,          &gEDownAnimationFile,
    &gShfDieAnimationFile,         &gShfDieAnimationFile,         &gShfDieAnimationFile,
    &gShfDieAnimationFile,         &gSDieAnimationFile,           &gSDieAnimationFile,
    &gSDieAnimationFile,           &gSDieAnimationFile,           &gGasWaitAnimationFile,
    &gGasWaitAnimationFile,        &gGasWaitAnimationFile,        &gGasWaitAnimationFile,
    &gGasDieAnimationFile,         &gGasDieAnimationFile,         &gGasDieAnimationFile,
    &gGasDieAnimationFile,         &gFallDieAnimationFile,        &gFallDieAnimationFile,
    &gFallDieAnimationFile,        &gFallDieAnimationFile,        &gLieEndAnimationFile,
    &gLLieEndAnimationFile,        &gWLieEndAnimationFile,        &gYLieEndAnimationFile,
    &gLieWaitAnimationFile,        &gLLieWaitAnimationFile,       &gWLieWaitAnimationFile,
    &gYLieWaitAnimationFile,       &gSleepToLieAnimationFile,     &gLSleepToLieAnimationFile,
    &gWSleepToLieAnimationFile,    &gYSleepToLieAnimationFile,    &gSleepEndAnimationFile,
    &gLSleepEndAnimationFile,      &gWSleepEndAnimationFile,      &gYSleepEndAnimationFile,
    &gSleepWaitAnimationFile,      &gLSleepWaitAnimationFile,     &gWSleepWaitAnimationFile,
    &gYSleepWaitAnimationFile,     &gSleepStartAnimationFile,     &gLSleepStartAnimationFile,
    &gWSleepStartAnimationFile,    &gYSleepStartAnimationFile,    &gDamageStartAnimationFile,
    &gDamageStartAnimationFile,    &gDamageStartAnimationFile,    &gDamageStartAnimationFile,
    &gDamageWaitAnimationFile,     &gDamageWaitAnimationFile,     &gDamageWaitAnimationFile,
    &gDamageWaitAnimationFile,     &gReturnDownAnimationFile,     &gReturnDownAnimationFile,
    &gReturnDownAnimationFile,     &gReturnDownAnimationFile,     &gEShockAnimationFile,
    &gEShockAnimationFile,         &gEShockAnimationFile,         &gEShockAnimationFile,
    &gSdownAnimationFile,          &gSdownAnimationFile,          &gSdownAnimationFile,
    &gSdownAnimationFile,          &gBkdwnAnimationFile,          &gBkdwnAnimationFile,
    &gBkdwnAnimationFile,          &gBkdwnAnimationFile,          &gShfdnAnimationFile,
    &gShfdnAnimationFile,          &gShfdnAnimationFile,          &gShfdnAnimationFile,
    &gJfdwnAnimationFile,          &gJfdwnAnimationFile,          &gJfdwnAnimationFile,
    &gJfdwnAnimationFile,          &gFirejmpAnimationFile,        &gFirejmpAnimationFile,
    &gFirejmpAnimationFile,        &gFirejmpAnimationFile,        &gFjpendAnimationFile,
    &gFjpendAnimationFile,         &gFjpendAnimationFile,         &gFjpendAnimationFile,
    &gCarryLostAnimationFile,      &gCarryLostAnimationFile,      &gWCarryLostAnimationFile,
    &gCarryLostAnimationFile,      &gStarGetAnimationFile,        &gStarGetAnimationFile,
    &gStarGetAnimationFile,        &gStarGetAnimationFile,        &gBroadJumpAnimationFile,
    &gBroadJumpAnimationFile,      &gBroadJumpAnimationFile,      &gBroadJumpAnimationFile,
    &gBroadJumpEndAnimationFile,   &gBroadJumpEndAnimationFile,   &gBroadJumpEndAnimationFile,
    &gBroadJumpEndAnimationFile,   &gHandstandJumpAnimationFile,  &gHandstandJumpAnimationFile,
    &gHandstandJumpAnimationFile,  &gHandstandJumpAnimationFile,  &gHandstandWaitAnimationFile,
    &gHandstandWaitAnimationFile,  &gHandstandWaitAnimationFile,  &gHandstandWaitAnimationFile,
    &gHandstandStartAnimationFile, &gHandstandStartAnimationFile, &gHandstandStartAnimationFile,
    &gHandstandStartAnimationFile, &gHandstandEndAnimationFile,   &gHandstandEndAnimationFile,
    &gHandstandEndAnimationFile,   &gHandstandEndAnimationFile,   &gHangJumpUpAnimationFile,
    &gHangJumpUpAnimationFile,     &gHangJumpUpAnimationFile,     &gHangJumpUpAnimationFile,
    &gHangWaitAnimationFile,       &gHangWaitAnimationFile,       &gHangWaitAnimationFile,
    &gHangWaitAnimationFile,       &gHangStartAnimationFile,      &gHangStartAnimationFile,
    &gHangStartAnimationFile,      &gHangStartAnimationFile,      &gHangUpAnimationFile,
    &gHangUpAnimationFile,         &gHangUpAnimationFile,         &gHangUpAnimationFile,
    &gTreeClimbAnimationFile,      &gTreeClimbAnimationFile,      &gTreeClimbAnimationFile,
    &gTreeClimbAnimationFile,      &gTreePoseAnimationFile,       &gTreePoseAnimationFile,
    &gTreePoseAnimationFile,       &gTreePoseAnimationFile,       &gTreeWaitAnimationFile,
    &gTreeWaitAnimationFile,       &gTreeWaitAnimationFile,       &gTreeWaitAnimationFile,
    &gTreeStartAnimationFile,      &gTreeStartAnimationFile,      &gTreeStartAnimationFile,
    &gTreeStartAnimationFile,      &gWjmpAnimationFile,           &gWjmpAnimationFile,
    &gWjmpAnimationFile,           &gWjmpAnimationFile,           &gWsldAnimationFile,
    &gWsldAnimationFile,           &gWsldAnimationFile,           &gWsldAnimationFile,
    &gBackJumpAnimationFile,       &gBackJumpAnimationFile,       &gBackJumpAnimationFile,
    &gBackJumpAnimationFile,       &gBackJumpEndAnimationFile,    &gBackJumpEndAnimationFile,
    &gBackJumpEndAnimationFile,    &gBackJumpEndAnimationFile,    &gSquatWaitAnimationFile,
    &gSquatWaitAnimationFile,      &gSquatWaitAnimationFile,      &gSquatWaitAnimationFile,
    &gSquatStartAnimationFile,     &gSquatStartAnimationFile,     &gSquatStartAnimationFile,
    &gSquatStartAnimationFile,     &gSquatEndAnimationFile,       &gSquatEndAnimationFile,
    &gSquatEndAnimationFile,       &gSquatEndAnimationFile,       &gCarryStartAnimationFile,
    &gCarryStartAnimationFile,     &gWCarryStartAnimationFile,    &gCarryStartAnimationFile,
    &gCarryThrowAnimationFile,     &gCarryThrowAnimationFile,     &gWCarryThrowAnimationFile,
    &gCarryThrowAnimationFile};
extern unsigned int data_ov002_0210e158;
extern TexSeqFile gTxSdownTextureSequenceFile;
extern TexSeqFile data_ov002_0210e1d0;
extern TexSeqFile data_ov002_0210e1e0;
extern TexSeqFile data_ov002_0210e1e8;
extern TexSeqFile gTxJfdwnTextureSequenceFile;
extern TexSeqFile data_ov002_0210e250;
extern TexSeqFile data_ov002_0210e270;
extern TexSeqFile gTxFirejmpTextureSequenceFile;
extern TexSeqFile data_ov002_0210e2f0;
extern TexSeqFile gYTxSdownTextureSequenceFile;
extern TexSeqFile gYTxBkdwnTextureSequenceFile;
extern TexSeqFile data_ov002_0210e3e0;
extern TexSeqFile data_ov002_0210e3e8;
extern TexSeqFile gYTxFirejmpTextureSequenceFile;
extern TexSeqFile gYTxJfdwnTextureSequenceFile;
extern TexSeqFile gYTxSleepWaitTextureSequenceFile;
extern TexSeqFile gYTxWaitTextureSequenceFile;
extern TexSeqFile data_ov002_0210e450;
extern TexSeqFile data_ov002_0210e458;
extern TexSeqFile data_ov002_0210e460;
extern TexSeqFile gTxFjpendTextureSequenceFile;
extern TexSeqFile data_ov002_0210e4b8;
extern AnimFile gWingFlutterAnimationFile;
extern TexSeqFile data_ov002_0210e4d0;
extern TexSeqFile data_ov002_0210e4e8;
extern AnimFile gWCarryPoseAnimationFile;
extern TexSeqFile gTxWaitTextureSequenceFile;
extern TexSeqFile gLTxBkdwnTextureSequenceFile;
extern TexSeqFile data_ov002_0210e540;
extern AnimFile gNCarryPoseAnimationFile;
extern TexSeqFile data_ov002_0210e600;
extern TexSeqFile data_ov002_0210e620;
extern TexSeqFile gWTxJfdwnTextureSequenceFile;
extern TexSeqFile data_ov002_0210e660;
extern TexSeqFile gWTxFirejmpTextureSequenceFile;
extern TexSeqFile gWTxFjpendTextureSequenceFile;
extern TexSeqFile data_ov002_0210e6a0;
extern TexSeqFile data_ov002_0210e6b8;
extern AnimFile gYHeadEatFailAnimationFile;
extern TexSeqFile data_ov002_0210e6e0;
extern ModelFile data_ov002_0210e6f8;
extern TexSeqFile data_ov002_0210e708;
extern TexSeqFile data_ov002_0210e728;
extern TexSeqFile data_ov002_0210e738;
extern TexSeqFile gTxBkdwnTextureSequenceFile;
extern ModelFile data_ov002_0210e780;
extern TexSeqFile data_ov002_0210e788;
extern AnimFile gCarryPoseAnimationFile;
extern ModelFile gWingModelModelFile;
extern TexSeqFile data_ov002_0210e7e8;
extern TexSeqFile data_ov002_0210e800;
extern TexSeqFile gLTxFirejmpTextureSequenceFile;
extern TexSeqFile gLTxBodytransTextureSequenceFile;
extern TexSeqFile data_ov002_0210e8e8;
extern TexSeqFile data_ov002_0210e910;
extern TexSeqFile data_ov002_0210e958;
extern TexSeqFile gLTxWaitTextureSequenceFile;
extern TexSeqFile gLTxFjpendTextureSequenceFile;
extern TexSeqFile gLTxSdownTextureSequenceFile;
extern TexSeqFile data_ov002_0210ea30;
extern TexSeqFile data_ov002_0210ea70;
extern TexSeqFile data_ov002_0210ea88;
extern TexSeqFile gLTxJfdwnTextureSequenceFile;
extern TexSeqFile gWTxBkdwnTextureSequenceFile;
extern TexSeqFile data_ov002_0210eb10;
extern TexSeqFile data_ov002_0210eb38;
extern TexSeqFile data_ov002_0210eb58;
extern TexSeqFile gWTxSdownTextureSequenceFile;
extern TexSeqFile data_ov002_0210eb90;
extern AnimFile gYHeadEatSuccessAnimationFile;
extern TexSeqFile gWTxWaitTextureSequenceFile;
extern TexSeqFile data_ov002_0210ebc8;
extern TexSeqFile gLTxHeadtransTextureSequenceFile;
extern TexSeqFile data_ov002_0210ec00;
extern TexSeqFile data_ov002_0210ec10;
extern TexSeqFile data_ov002_0210ec40;
extern TexSeqFile data_ov002_0210ec98;
extern TexSeqFile data_ov002_0210eca8;
extern TexSeqFile gYTxFjpendTextureSequenceFile;
}

extern int GetSlideLossFactor(int sel);
extern "C" {
extern void EatMouthObject(daPly_c &player);
extern void RestoreTexImageParams(void *model, int *saved);
extern int *SaveTexImageParams(void *model);
}

extern "C" short GetAngleToCamera(int i);
extern struct ObjTeleport *GetTeleportDestObj(int i);
extern "C" {
extern u8 gShowTouchScreenArrows;
}

extern void LoadLevel(int levelID, u32 entranceID, int starID, u32 arg3, s8 returnState);
extern u8 NumStars(void);

extern int GetSlideAccel(int sel);
extern "C" {
extern int AngleDiff(int a, int b);
extern struct S18a data_0209f4a4[];
extern void func_ov002_020dc09c(daPly_c *player);
extern void RotateToonTable(void *unused);
extern void BlendToonTable(void *ramp, int blend);
extern void ClearTexImageParams(void *model);
extern signed char data_02092114;
extern unsigned char data_0209f2bc;
extern int gWaterHeight;
}

extern void func_02035860(dBgCh_Actr *, const Vector3 *);
extern "C" {
extern u8 gMeterShownHealth;
extern unsigned char gShowRaceTimer;
extern struct P2 data_ov002_0210a084;
extern struct P2 data_ov002_0210a34c;
extern daPly_c *gPlayers[];
}

extern int func_02012120(unsigned int p0, unsigned int p1, unsigned int p2, const Vector3 *p3,
                         short p4);
extern "C" {
extern ModelFile data_ov002_02110aa4;
/* local extern: MtxStack's named parameters take an @NNN in every includer. */
extern void Matrix4x3_ApplyInPlaceToTranslation(union Matrix4x3 *mF, fx32 x, fx32 y, fx32 z);
/* local extern: MtxStack's named parameters take an @NNN in every includer. */
extern void Matrix4x3_ApplyInPlaceToRotationXYZExt(Matrix4x3 *m, int x, int y, int z);
extern s8 gReturnSublevel;
}

extern void func_02011f7c(void *a);
extern int func_02011ee4(void *x);


class dFdColor_c;
extern dFdColor_c gSceneColorFader;

/* ---------------------------------------------------------------------------
 * Shadow types and ABI stand-ins that cannot live inside a function body.
 *
 * Everything here is either hoisted for the C++ rule spelled out further down
 * or load-bearing for codegen.  It is NOT a parking lot for POD twins of real
 * types: Vector3 is usable directly, including its (x, y, z) constructor, as
 * long as the locals keep the ROM's declaration order.  The exception is the
 * one include/types.h records at Vector3's constructors: a whole-struct copy
 * can lower memberwise instead of as a block move, and there a twin can still
 * be load-bearing.
 * ------------------------------------------------------------------------- */
namespace Sound { void PlayBank0(unsigned int, const Vector3 &); }
/* Only ever an opaque pointer: the camera's extern, and UpdateWaterCamera's
 * parameter, which is a daPly_c (it reads mPos.y, mPlayerNo and mStateWork). */
struct CameraRaw;
/* The rest of this block is a hoist, and the tags are unique.  A body may not declare `extern` with a
 * function-local class type: a local class has no linkage, so the declaration
 * names an entity the type cannot describe.  mwccarm accepts it; the C++ rule
 * ([basic.link]) does not, and neither does the host front end.  Each shape
 * below is the body's own, moved out unchanged, and the body keeps its own
 * declaration of the object. */
struct Entry18 { s16 val; /* 0x0 */ char _pad[0x16]; };
extern EndingFlyPoint gJumboStarKeyframes[];
struct ObjTeleport { s16 x, y, z; u16 param; };
struct State2i { int a; int b; };
struct S18a { short f0; char pad[0x16]; };
struct S18b { u16 f0; char pad[0x16]; };
struct S18b2 { short a; short b; int c[5]; };
/* The Kuppa-script command table at the head of the file holds pointers to
 * members of one signature. */
typedef int (daPly_c::*ScriptCommand)(unsigned char *, int, int);

/* The player states: init, main and cleanup handlers, declared once. */
extern "C" {
extern daPly_c::State data_ov002_0210ffec;
extern daPly_c::State data_ov002_02110004;
extern daPly_c::State data_ov002_0211001c;
extern daPly_c::State data_ov002_02110034;
extern daPly_c::State data_ov002_0211004c;
extern daPly_c::State data_ov002_02110064;
extern daPly_c::State data_ov002_0211007c;
extern daPly_c::State data_ov002_02110094;
extern daPly_c::State data_ov002_021100ac;
extern daPly_c::State data_ov002_021100c4;
extern daPly_c::State data_ov002_021100dc;
extern daPly_c::State data_ov002_021100f4;
extern daPly_c::State data_ov002_0211010c;
extern daPly_c::State data_ov002_02110124;
extern daPly_c::State data_ov002_0211013c;
extern daPly_c::State data_ov002_0211016c;
extern daPly_c::State data_ov002_02110184;
extern daPly_c::State data_ov002_0211019c;
extern daPly_c::State data_ov002_021101b4;
extern daPly_c::State data_ov002_021101cc;
extern daPly_c::State data_ov002_021101e4;
extern daPly_c::State data_ov002_021101fc;
extern daPly_c::State data_ov002_02110214;
extern daPly_c::State data_ov002_0211022c;
extern daPly_c::State data_ov002_0211025c;
extern daPly_c::State data_ov002_02110274;
extern daPly_c::State data_ov002_0211028c;
extern daPly_c::State data_ov002_021102a4;
extern daPly_c::State data_ov002_021102bc;
extern daPly_c::State data_ov002_021102d4;
extern daPly_c::State data_ov002_021102ec;
extern daPly_c::State data_ov002_02110304;
extern daPly_c::State data_ov002_0211031c;
extern daPly_c::State data_ov002_02110334;
extern daPly_c::State data_ov002_0211034c;
extern daPly_c::State data_ov002_02110364;
extern daPly_c::State data_ov002_0211037c;
extern daPly_c::State data_ov002_02110394;
extern daPly_c::State data_ov002_021103ac;
extern daPly_c::State data_ov002_021103c4;
extern daPly_c::State data_ov002_021103dc;
extern daPly_c::State data_ov002_021103f4;
extern daPly_c::State data_ov002_0211040c;
extern daPly_c::State data_ov002_02110424;
extern daPly_c::State data_ov002_0211043c;
extern daPly_c::State data_ov002_02110454;
extern daPly_c::State data_ov002_0211046c;
extern daPly_c::State data_ov002_02110484;
extern daPly_c::State data_ov002_0211049c;
extern daPly_c::State data_ov002_021104b4;
extern daPly_c::State data_ov002_021104cc;
extern daPly_c::State data_ov002_021104e4;
extern daPly_c::State data_ov002_021104fc;
extern daPly_c::State data_ov002_02110514;
extern daPly_c::State data_ov002_0211052c;
extern daPly_c::State data_ov002_02110544;
extern daPly_c::State data_ov002_0211055c;
extern daPly_c::State data_ov002_02110574;
extern daPly_c::State data_ov002_0211058c;
extern daPly_c::State data_ov002_021105a4;
extern daPly_c::State data_ov002_021105bc;
extern daPly_c::State data_ov002_021105d4;
extern daPly_c::State data_ov002_021105ec;
extern daPly_c::State data_ov002_02110604;
extern daPly_c::State data_ov002_0211061c;
extern daPly_c::State data_ov002_02110634;
extern daPly_c::State data_ov002_0211064c;
extern daPly_c::State data_ov002_02110664;
extern daPly_c::State data_ov002_0211067c;
extern daPly_c::State data_ov002_02110694;
extern daPly_c::State data_ov002_021106ac;
extern daPly_c::State data_ov002_021106c4;
extern daPly_c::State data_ov002_021106dc;
extern daPly_c::State data_ov002_021106f4;
extern daPly_c::State data_ov002_0211070c;
extern daPly_c::State data_ov002_02110724;
extern ScriptCommand data_ov002_0210a054;
extern ScriptCommand data_ov002_0210a064;
extern ScriptCommand data_ov002_0210a094;
extern ScriptCommand data_ov002_0210a0b4;
extern ScriptCommand data_ov002_0210a0dc;
extern ScriptCommand data_ov002_0210a124;
extern ScriptCommand data_ov002_0210a14c;
extern ScriptCommand data_ov002_0210a36c;
extern ScriptCommand data_ov002_0210a3c4;
extern ScriptCommand data_ov002_0210a3fc;
extern ScriptCommand data_ov002_0210a40c;
extern ScriptCommand data_ov002_0210a44c;
extern ScriptCommand data_ov002_0210a474;
extern ScriptCommand data_ov002_0210a534;
extern ScriptCommand data_ov002_02110794[14];
}

int daPly_c::Despawn(unsigned char *params, int beginFrame, int endFrame) {
    this->MarkForDestruction();
    return 1;
}

/* Kuppa-script command 12 (RunCommand table): sets mHorzSpeed to
 * ScaleByCharFactor(0xa000), the per-frame step WalkToPos (command 1) advances by. */
int daPly_c::SetWalkSpeed(unsigned char *params, int beginFrame, int endFrame) {
    mHorzSpeed = ScaleByCharFactor(0xa000);
    return 1;
}

int daPly_c::TurnToAngle(unsigned char *params, int beginFrame, int endFrame) {
    s16 cur;

    if (beginFrame == gKuppaScriptFrame) {
        int dt = endFrame - beginFrame;
        this->mAngleYSpeed = (short)AngleDiff(this->mAngle.y, ReadUnalignedShort(params)) / dt;
        this->mStateWork = (u8)dt;
        this->mAnimScriptId = 0;
        this->mAnimScriptStep = 0;
        this->SetAnim(0x48, 0, 0x1000, 0);
    }

    cur = this->mAngleYSpeed;
    ApproachAngle(&this->mAngle.y, ReadUnalignedShort(params), this->mStateWork, cur, cur);
    this->mPrevAngle.y = this->mAngle.y;
    return 1;
}

/* Free C-linkage script-animation update on a daPly_c. The array-backed
 * AnimScriptStep retains the retail two-word stack snapshot under 2004/b56 C++.
 * Scalar SetAnim/particle ABI calls and the raw spawned-prop view remain. */

/* One step of a Player animation script: w[0] is the SetAnim id (0 ends the
 * script), w[1] its argument (0x40000000 or 0). An array, not two named
 * fields: named fields move UpdateAnimScript's stack copy of the step. */
extern "C" {
typedef struct {
    int w[2];
} AnimScriptStep;

/* The data records between the state-handler literals: animation steps,
 * two-id tables and the two-word P2 records. */
int data_ov002_02109fe4[2] = {0xad, 0xad};
AnimScriptStep data_ov002_02109ff4[1] = {{0xb3, 0}};
u32 data_ov002_0210a07c[2] = {4, 3};
}

struct P2 {
    void *w[2];
};
extern "C" {
extern AnimFile gYHeadEatFailAnimationFile;
extern AnimFile gYHeadEatSuccessAnimationFile;
}

struct P2 data_ov002_0210a084 = {{&gYHeadEatFailAnimationFile, &gYHeadEatSuccessAnimationFile}};
extern "C" {
AnimScriptStep data_ov002_0210a1d4[1] = {{0xb7, 0}};
}

struct P2 data_ov002_0210a34c = {{(void *)0x6e, (void *)0x6f}};

/* A 32-entry RGB555 ramp and the blended copy BlendToonTable builds
 * behind it. */
struct ColorRamp {
    unsigned short base[32];
    unsigned short blended[32]; /* 0x40 */

    ColorRamp();
};

/* Free handlers are stored as their actual function pointers; the union gives
 * them the PMF spelling the descriptor tables use. */
extern "C" void func_ov002_020c9de4(daPly_c *);
extern "C" void func_ov002_020e200c(daPly_c *);
extern "C" void func_ov002_020c72a4(daPly_c *);
union PlayerFreePmf {
    void (*free)(daPly_c *);
    void (daPly_c::*pmf)();
};
extern "C" {
PlayerFreePmf data_ov002_02109dfc = {func_ov002_020c9de4};
PlayerFreePmf data_ov002_02109f0c = {func_ov002_020e200c};
PlayerFreePmf data_ov002_0210a10c = {func_ov002_020e200c};
PlayerFreePmf data_ov002_0210a23c = {func_ov002_020c9de4};
PlayerFreePmf data_ov002_0210a244 = {func_ov002_020c9de4};
PlayerFreePmf data_ov002_0210a264 = {func_ov002_020c9de4};
PlayerFreePmf data_ov002_0210a334 = {func_ov002_020c72a4};
}

/* func_ov002_020e1e70 stays a free C-linkage body; the table slot is a PMF. */
extern "C" {
/* Non-PMF records in the descriptor band and the free cleanup handler's PMF
 * record. */
AnimScriptStep data_ov002_0210a3dc[] = {{1, 0}};
int data_ov002_0210a424[] = {19, 21};
AnimScriptStep data_ov002_0210a434[] = {{188, 0}};
void func_ov002_020e1e70(daPly_c *);
PlayerFreePmf data_ov002_0210a47c = {func_ov002_020e1e70};
AnimScriptStep data_ov002_0210a4bc[] = {{191, 0}};

/* Player animation scripts, frame windows, hurt tables, and body-model
 * pointer tables. All values and pointer targets are read by the state
 * handlers below; the three SharedFilePtr* arrays feed InitModels. */
extern ModelFile gMarioModelModelFile;
extern ModelFile gLuigiModelModelFile;
extern ModelFile gWarioModelModelFile;
extern ModelFile gYoshiModelModelFile;
extern ModelFile gMarioHeadCapModelFile;
extern ModelFile gLuigiHeadCapModelFile;
extern ModelFile gWarioHeadCapModelFile;
extern ModelFile gYoshiHeadModelFile;
extern ModelFile gMarioHeadNocapModelFile;
extern ModelFile gLuigiHeadNocapModelFile;
extern ModelFile gWarioHeadNocapModelFile;
extern ModelFile gYoshiHeadFillModelFile;

int data_ov002_0210a59c[3] = {0x2a000, 0x34000, 0x45000};
int data_ov002_0210a5a8[3] = {83, 79, 75};
int data_ov002_0210a5b4[3] = {82, 81, 76};
int data_ov002_0210a5c0[3] = {56, 57, 58};
u16 data_ov002_0210a5cc[8] = {5, 7, 6, 8, 2, 6, 3, 13};
u16 data_ov002_0210a5dc[8] = {5, 9, 6, 10, 2, 8, 0, 0};
AnimScriptStep data_ov002_0210a5ec[2] = {
    {192, 0x40000000},
    {0, 0},
};
AnimScriptStep data_ov002_0210a5fc[2] = {
    {193, 0x40000000},
    {0, 0},
};
u32 data_ov002_0210a60c[4] = {88, 87, 89, 90};
AnimScriptStep data_ov002_0210a61c[2] = {
    {178, 0x40000000},
    {0, 0},
};
AnimScriptStep data_ov002_0210a62c[2] = {
    {184, 0x40000000},
    {185, 0},
};
AnimScriptStep data_ov002_0210a63c[2] = {
    {182, 0x40000000},
    {0, 0},
};
AnimScriptStep data_ov002_0210a64c[2] = {
    {184, 0x40000000},
    {185, 0},
};
AnimScriptStep data_ov002_0210a65c[2] = {
    {190, 0x40000000},
    {188, 0},
};
AnimScriptStep data_ov002_0210a66c[2] = {
    {189, 0x40000000},
    {190, 0},
};
AnimScriptStep data_ov002_0210a67c[2] = {
    {1, 0x40000000},
    {0, 0},
};
SharedFilePtr *data_ov002_0210a68c[4] = {
    &gMarioModelModelFile,
    &gLuigiModelModelFile,
    &gWarioModelModelFile,
    &gYoshiModelModelFile,
};
SharedFilePtr *data_ov002_0210a69c[4] = {
    &gMarioHeadCapModelFile,
    &gLuigiHeadCapModelFile,
    &gWarioHeadCapModelFile,
    &gYoshiHeadModelFile,
};
SharedFilePtr *data_ov002_0210a6ac[4] = {
    &gMarioHeadNocapModelFile,
    &gLuigiHeadNocapModelFile,
    &gWarioHeadNocapModelFile,
    &gYoshiHeadFillModelFile,
};
AnimScriptStep data_ov002_0210a6bc[3] = {
    {54, 0x40000000},
    {55, 0x40000000},
    {183, 0},
};
u32 data_ov002_0210a6d4[6] = {105, 106, 18, 20, 19, 21};
int data_ov002_0210a6ec[6] = {18, 20, 0, 0, 0, 0};

/* PLAYER's registry descriptor: the factory and the draw/update priorities
 * the actor framework reads from data_020a4bb8[PLAYER]. */
SpawnInfo<daPly_c> g_profile_PLAYER = {
    daPly_c_classInit,
    191,        /* behavior priority */
    18,         /* render priority */
    0x00000002, /* actorFlags */
    0x000fa000,
    0x000fa000,
    0x02ee0000,
    0x02ee0000,
};

extern AnimScriptStep data_ov002_0210e7b8[];

AnimScriptStep data_ov002_0210a720[4] = {
    {181, 0x40000000},
    {180, 0x40000000},
    {178, 0x40000000},
    {179, 0},
};
AnimScriptStep data_ov002_0210a740[4] = {
    {186, 0x40000000},
    {71, 0x40000000},
    {187, 0x40000000},
    {188, 0},
};
/* The 32-colour RGB555 rainbow (red, orange, yellow, green, cyan, blue,
 * violet, magenta: four entries each) toon table: RotateToonTable rotates it two
 * entries per call and BlendToonTable blends the player ramp toward it
 * before passing it to G3X_SetToonTable. */
u16 gRainbowToonTable[32] = {
    0x3e1f, 0x3e1f, 0x3e1f, 0x3e1f, 0x3f1f, 0x3f1f, 0x3f1f, 0x3f1f, 0x43ff, 0x43ff, 0x43ff,
    0x43ff, 0x4bef, 0x4bef, 0x4bef, 0x4bef, 0x7fef, 0x7fef, 0x7fef, 0x7fef, 0x7df0, 0x7df0,
    0x7df0, 0x7df0, 0x7df8, 0x7df8, 0x7df8, 0x7df8, 0x69ff, 0x69ff, 0x69ff, 0x69ff,
};

AnimScriptStep *data_ov002_0210a7a0[] = {
    data_ov002_02109ff4, data_ov002_0210a61c, data_ov002_0210a720, data_ov002_0210a63c,
    data_ov002_0210a1d4, data_ov002_0210a64c, data_ov002_0210a740, data_ov002_0210a66c,
    data_ov002_0210e7b8, data_ov002_0210a67c, data_ov002_0210a4bc, data_ov002_0210a434,
    data_ov002_0210a3dc, data_ov002_0210a5ec, data_ov002_0210a5fc, data_ov002_0210a62c,
    data_ov002_0210a6bc, data_ov002_0210a65c,
};

/* Level-enter SetAnim ids, indexed by mStateStep. St_LevelEnter_Init
 * rewrites 133 to 165 when the cap is lost. The vtable storage begins
 * at the next word. */
u32 data_ov002_0210a7e8[] = {
    71, 168, 74, 86, 84, 16, 84, 84, 133, 16, 86, 133, 16, 83, 83, 133, 133, 83, 133,
};
}
void daPly_c::UpdateAnimScript() {
    AnimScriptStep *base;
    AnimScriptStep cur;
    int id;
    dExtFrameCtrl_c *anim;
    unsigned int frame;

    if (this->mAnimScriptId == 0)
        return;

    base = data_ov002_0210a7a0[this->mAnimScriptId - 1];
    cur = base[this->mAnimScriptStep];

    this->SetAnim(cur.w[0], cur.w[1], 0x1000, 0);

    if (cur.w[0] == 0xbd) {
        id = this->GetBodyModelID(this->param1 & 0xff, 0);
        anim = &static_cast<dExtFrameCtrl_c &>(*this->mModels.mBodyModels[id]);
        if (anim->WillHitFrame(0xc)) {
            this->mHasNoCap = 1;
        }
    } else if (cur.w[0] == 1) {
        id = this->GetBodyModelID(this->param1 & 0xff, 0);
        anim = &static_cast<dExtFrameCtrl_c &>(*this->mModels.mBodyModels[id]);
        if (anim->WillHitFrame(0x5d)) {
            this->mHasNoCap = 0;
        } else {
            id = this->GetBodyModelID(this->param1 & 0xff, 0);
            anim = &static_cast<dExtFrameCtrl_c &>(*this->mModels.mBodyModels[id]);
            if (anim->WillHitFrame(0x45)) {
                Vector3 ptclPos(this->mPos.x, this->mPos.y + 0x50000, this->mPos.z);
                Particle::System::NewSimple(0x37, ptclPos.x, ptclPos.y, ptclPos.z);

                Sound::PlayCharVoice(this->mCharacter, 0x33, this->mCamSpacePos);
            }
        }
    }

    if (this->param1 == 0) {
        if (cur.w[0] == 0xbb) {
            anim = &static_cast<dExtFrameCtrl_c &>(
                *this->mModels.mBodyModels[this->GetBodyModelID(this->param1 & 0xff, 0)]);
            frame = (unsigned int)(anim->currFrame << 4) >> 0x10;
            // a spawn flag grows the function 0x27c -> 0x288. Kept (#821 r93): the
            // frame test folded into one `(0xbb && frame >= 0x1e) || 0xbc` is 0x278.
            if (frame >= 0x1e)
                goto particle;
        }
        if (cur.w[0] == 0xbc) {
        particle:
            Vector3 ptclPos(this->mPos.x, this->mPos.y + 0x4b000, this->mPos.z);
            this->mParticle1 = Particle::System::New(this->mParticle1, 0x36, ptclPos.x, ptclPos.y,
                                                     ptclPos.z, 0, 0);
        }
    }

    if (this->mCapActor != 0) {
        dActor_c *actor = this->mCapActor;
        actor->mAngle.x = this->mAngle.x;
        actor->mAngle.y = this->mAngle.y;
        actor->mAngle.z = this->mAngle.z;
        actor = this->mCapActor;
        actor->mPos.x = this->mPos.x;
        actor->mPos.y = this->mPos.y;
        actor->mPos.z = this->mPos.z;
    }

    if (!this->FinishedAnim())
        return;

    cur.w[0] = base[this->mAnimScriptStep + 1].w[0];
    cur.w[1] = base[this->mAnimScriptStep + 1].w[1];
    if (cur.w[0] != 0) {
        this->mAnimScriptStep += 1;
    }
}

void daPly_c::ChangeAnimScript(unsigned int state2) {
    int flag;

    flag = 0;

    switch (this->mAnimScriptId) {
    case 8:
        if (this->param1 != 0) {
            this->mHasNoCap = 0;
        }
        /* fallthrough */
    case 9:
    case 10:
        if (this->mCapActor != 0) {
            this->mCapActor->MarkForDestruction();
            this->mCapActor = 0;
        }
        break;
    case 15:
        this->mRootMotionMode = 0;
        break;
    default:
        break;
    }

    switch (state2) {
    case 8:
        flag = 0x14;
        break;
    case 9:
        flag = 0x15;
        break;
    case 10:
        flag = 0x16;
        break;
    case 5:
        if (!this->IsState(daPly_c::ST_WAIT)) {
            this->ChangeState(daPly_c::ST_WAIT);
        }
        break;
    case 14:
        this->mRootMotionMode = 1;
        break;
    case 2:
        Sound::PlayBank0(0xdc, mCamSpacePos);
        break;
    case 4:
        Sound::PlayBank0(0xe1, mCamSpacePos);
        break;
    default:
        break;
    }

    if (flag == 0) return;
    if (this->mCapActor != 0)
        return;

    flag |= this->param1 << 8;
    this->mCapActor = Spawn(0x10d, flag, mPos, 0, this->mAreaId, -1);

    {
        dActor_c *p2 = this->mCapActor;
        p2->mAngle.x = this->mAngle.x;
        p2->mAngle.y = this->mAngle.y;
        p2->mAngle.z = this->mAngle.z;
    }
}

int daPly_c::SetAnimScript(unsigned char *params, int beginFrame, int endFrame) {
    if (mAnimScriptId != *params) {
        ChangeAnimScript(*params);
        mAnimScriptId = *params;
        mAnimScriptStep = 0;
    }
    return 1;
}

/* Kuppa-script command 9: faces the record's angle and Hurt()s the player from 0x50000 ahead,
 * kicking him up (mSpeed.y 0x20000). Luigi (param1 1) also spawns kPtclKnockAwayA/B. */
int daPly_c::KnockAway(unsigned char *params, int beginFrame, int endFrame) {
    Vector3 out1, off1, out2, off2, v;
    this->mAngle.y = ReadUnalignedShort(params);
    off1.x = 0;
    off1.y = 0;
    off1.z = 0x50000;
    Vec3_RotateYAndTranslate(&out1, &mPos, this->mAngle.y, &off1);
    this->mIsAirborne = 1;
    this->mLandSoundPlayed = 0;
    v.x = out1.x;
    v.y = out1.y;
    v.z = out1.z;
    this->Hurt(v, 0, 0xc000, 1, 0, 1);
    this->mSpeed.y = 0x20000;
    this->mHorzSpeed = 0xc000;
    if (param1 == 1) {
        off2.x = 0;
        off2.y = 0x64000;
        off2.z = 0x32000;
        Vec3_RotateYAndTranslate(&out2, &mPos, this->mAngle.y, &off2);
        Particle::System::NewSimple(kPtclKnockAwayA, out2.x, out2.y, out2.z);
        Particle::System::NewSimple(kPtclKnockAwayB, out2.x, out2.y, out2.z);
    }
    return 1;
}

int daPly_c::func_ov002_020bd354(unsigned char *params, int beginFrame, int endFrame) {

    if (beginFrame == gKuppaScriptFrame) {
        this->mHasWings = 1;
        if (this->mPowerupTimer == 0)
            this->mPowerupTimer = 408;
    }
    this->mSpeed.y = -0x20000;
    this->mPeakY = this->mPos.y;
    return 1;
}

int daPly_c::PressButtons(unsigned char *params, int beginFrame, int endFrame) {
    extern ControllerInput data_0209f498[];

    u16 val = ReadUnalignedUshort(params);
    if (beginFrame == gKuppaScriptFrame) {
        data_0209f498[this->mPlayerNo].pressed = val | data_0209f498[gActivePlayerSlot].pressed;
    }
    val |= data_0209f498[gActivePlayerSlot].held;
    data_0209f498[this->mPlayerNo].held = val;
    return 1;
}

int daPly_c::PlayBank3Sound(unsigned char *params, int beginFrame, int endFrame) {
    extern void func_02012694(unsigned int, const Vector3 *);
    unsigned int v = ReadUnalignedInt(params);
    func_02012694(v, &mCamSpacePos);
    return 1;
}

int daPly_c::PlayBank0Sound(unsigned char *params, int beginFrame, int endFrame) {
    unsigned int v = ReadUnalignedInt(params);
    Sound::PlayBank0(v, mCamSpacePos);
    return 1;
}

int daPly_c::PlayVoice(unsigned char *params, int beginFrame, int endFrame) {
    unsigned int v = ReadUnalignedInt(params);
    Sound::PlayCharVoice(mCharacter, v, mCamSpacePos);
    return 1;
}

/* Kuppa-script command 3: the whole body is FallAsleep(). */
int daPly_c::FallAsleepCommand(unsigned char *params, int beginFrame, int endFrame) {
    FallAsleep();
    return 1;
}

int daPly_c::func_ov002_020bd4c8(unsigned char *params, int beginFrame, int endFrame) {
    mFlags |= 0x24000000;
    return 1;
}

int daPly_c::WalkToPos(unsigned char *data, int beginFrame, int endFrame) {
    extern char data_0209f4a6[];
    extern char data_0209f4a0[];
    extern char data_0209f4ac[];
    extern char data_0209f49c[];
    Vector3 v;
    int y, z;
    int idx;

    func_0203db0c(0, 0);
    z = ReadUnalignedShort(data + 4) << 12;
    y = ReadUnalignedShort(data + 2) << 12;
    v.x = ReadUnalignedShort(data) << 12;
    v.y = y;
    v.z = z;

    if (Vec3_HorzDist(&mPos, &v) <= this->mHorzSpeed) {
        this->mPos.x = v.x;
        this->mPos.z = v.z;
        this->mHorzSpeed = 0;
        return 1;
    } else {
        s16 ang = Vec3_HorzAngle(&mPos, &v);
        idx = this->mPlayerNo;
        data_0209f498[idx].ang = ang;
        s16 v6 = ReadUnalignedShort(data + 6);
        data_0209f498[this->mPlayerNo].mag = v6;
        data_0209f498[this->mPlayerNo].touching = 1;
        data_0209f498[this->mPlayerNo].held = data_0209f498[gActivePlayerSlot].held | 0x800;
        return 1;
    }
}

int daPly_c::SetPoseFromRecord(unsigned char *data, int beginFrame, int endFrame) {

    s32 x, y, z;
    z = ReadUnalignedShort(data + 4) << 12;
    y = ReadUnalignedShort(data + 2) << 12;
    x = ReadUnalignedShort(data) << 12;
    this->mPos.x = x;
    this->mPos.y = y;
    this->mPos.z = z;
    this->mAngle.y = ReadUnalignedShort(data + 6);
    this->mPrevAngle.y = this->mAngle.y;
    return 1;
}

int daPly_c::RunCommand(unsigned char *cmd, int beginFrame, int endFrame) {
    if (!(data_ov002_0210e158 & 1)) {
        data_ov002_0210e158 |= 1;
        data_ov002_02110794[0] = &daPly_c::SetPoseFromRecord;
        data_ov002_02110794[1] = &daPly_c::WalkToPos;
        data_ov002_02110794[2] = &daPly_c::func_ov002_020bd4c8;
        data_ov002_02110794[3] = &daPly_c::FallAsleepCommand;
        data_ov002_02110794[4] = &daPly_c::PlayVoice;
        data_ov002_02110794[5] = &daPly_c::PlayBank0Sound;
        data_ov002_02110794[6] = &daPly_c::PlayBank3Sound;
        data_ov002_02110794[7] = &daPly_c::PressButtons;
        data_ov002_02110794[8] = &daPly_c::func_ov002_020bd354;
        data_ov002_02110794[9] = &daPly_c::KnockAway;
        data_ov002_02110794[10] = &daPly_c::SetAnimScript;
        data_ov002_02110794[11] = &daPly_c::TurnToAngle;
        data_ov002_02110794[12] = &daPly_c::SetWalkSpeed;
        data_ov002_02110794[13] = &daPly_c::Despawn;
    }
    return (this->*data_ov002_02110794[cmd[6]])(cmd + 7, beginFrame, endFrame);
}

extern "C" {
extern daPly_c::State data_ov002_0211067c;
extern daPly_c::State data_ov002_021106ac;
}

int daPly_c::CanPause() {

    if (mIsUnderwater) {
        if (this->IsState(data_ov002_0211067c) || this->IsState(data_ov002_021106ac))
            return 1;
    } else if (!mIsAirborne && !mIsTakingDamage && !mIsNoControl) {
        return 1;
    }
    return 0;
}

int daPly_c::HasControl() {
    return mIsNoControl == 0;
}

void daPly_c::EndStateMusic(u32 music) {
    u32 other = mPowerupMusic;
    if (other == 0) {
        Sound::EndMusic(mPlayerNo);
        mPlayingMusic = 0;
    } else if (mPlayingMusic == music && other != music) {
        Sound::EndMusic(mPlayerNo);
        Sound::SetMusic(mPlayerNo, mPowerupMusic);
        mPlayingMusic = mPowerupMusic;
    }
    mStateMusic = 0;
}

void daPly_c::StartStateMusic(u32 music) {
    u32 other = mPowerupMusic;
    if (other == music) {
        mStateMusic = music;
        return;
    }
    if ((other | mStateMusic) != 0) {
        Sound::EndMusic(mPlayerNo);
    }
    mStateMusic = music;
    mPlayingMusic = music;
    Sound::SetMusic(mPlayerNo, music);
}

void daPly_c::EndPowerupMusic(u32 music) {
    u32 other = mStateMusic;
    if (other == 0) {
        Sound::EndMusic(mPlayerNo);
        mPlayingMusic = 0;
    } else if (mPlayingMusic == music && other != music) {
        Sound::EndMusic(mPlayerNo);
        Sound::SetMusic(mPlayerNo, mStateMusic);
        mPlayingMusic = mStateMusic;
    }
    mPowerupMusic = 0;
}

void daPly_c::StartPowerupMusic(u32 music) {
    u32 other = mStateMusic;
    if (other == music) {
        mPowerupMusic = music;
        return;
    }
    if ((mPowerupMusic | other) != 0) {
        Sound::EndMusic(mPlayerNo);
    }
    mPowerupMusic = music;
    mPlayingMusic = music;
    Sound::SetMusic(mPlayerNo, music);
}

void daPly_c::EndAllPowerups() {
    mPowerupTimer = 0;
    EndWings();
    EndVanish();
    EndMetal();
    EndFire();
    EndMega();
    LeaveShellRide();
    EndBalloon();
}

int daPly_c::HasNoCap() {
    if (gCurrentSublevel == 0x1f)
        return 0;
    if (!IsCastleFallCutsceneRunning() && !this->IsState(data_ov002_0211058c) && !IsVsMode() &&
        SaveData::HasPlayerLostCap())
        return 1;
    if (param1 == 3)
        return 0;
    return mHasNoCap != 0;
}

/* Empties both hands: drops the held object (ClearHeldObjQueue, ReleaseHeldActor) and, with arg
 * 0, clears Yoshi's mouth: resets the mouth anim, spits a swallowed player out through
 * BeSpitOut, or hands any other object OnTurnIntoEgg (code 0 from OnYoshiTryEat leaves it in
 * place). Callers: SetNewHatCharacter, St_InYoshiMouth_Init, UpdateCharacterChange. */
void daPly_c::ReleaseHeldAndMouthObjs(int arg) {
    this->ClearHeldObjQueue();
    ReleaseHeldActor();
    if (arg != 0) return;
    if (this->mObjInMouth == 0) return;
    this->ResetYoshiMouthAnim();
    {
        int r = mObjInMouth->OnYoshiTryEat();
        if (r == 0) return;
    }
    {
        dActor_c *obj = mObjInMouth;
        if (IsPlayerActor(obj)) {
            ((daPly_c *)obj)->BeSpitOut();
            (this->mStateFlags) &= ~2;
        } else {
            obj->OnTurnIntoEgg(*this);
        }
    }
    this->mObjInMouth = 0;
}

void daPly_c::ClearHeldObjQueue() {
    int i;
    for (i = 0; i < 5; i++) {
        dActor_c **a = mHeldObjQueue;
        if (a[i] != 0) {
            ((daYegg_c *)a[i])->func_ov002_020edca4();
            a = mHeldObjQueue;
            a[i] = 0;
        }
    }
}

void daPly_c::IncMegaKillCount() {
    Vector3 v;
    daObj1UpLogo_c *logo;
    int y;
    if ((mIsMega) == 0) {
        return;
    }
    ++mMegaKillCount;
    if (mMegaKillCount >= 8) {
        mMegaKillCount = 8;
        Sound::PlayBank3(0x6e, mCamSpacePos);
        GiveLives(1);
    }
    v.x = mPos.x;
    y = mPos.y;
    v.y = y;
    v.z = mPos.z;
    v.y = y + 0x190000;
    logo = (daObj1UpLogo_c *)Spawn(0x14b, mMegaKillCount, v, 0, mAreaId, -1);
    if (logo == 0) {
        return;
    }
    logo->mDelay = 0;
    logo->SetFollowTarget(0);
}

void daPly_c::EndMega() {
    extern dCamera_c *gCamera;
    if (this->mIsMega == 1) {
        StartScaleAnim(3);
        {
            gCamera->mFlags &= ~0x80;
        }
        this->EndPowerupMusic(0x31);
        this->mWaterStillParticle = 0;
        this->mWaterMoveParticle = this->mWaterStillParticle;
        this->mParticle1 = 0;
        mMegaKillCount = 0;
    }
    this->mIsMega = 0;
}

void daPly_c::EndMetal() {
    if (mIsMetal != 1)
        return;
    mIsMetal = 0;
    unsigned int v = this->param1;
    int id = this->GetBodyModelID(v & 0xff, 0);
    SharedFilePtr *t = data_ov002_020ff480[mCharFileBase + v];
    mModels.mBodyModels[id]->Copy(*mModels.mBodyModels[4], (char *)t->filePtr, 0);
    EndPowerupMusic(0x34);
}

void daPly_c::InitMetalWario() {
    u32 v;
    u32 id;

    EndAllPowerups();
    if (IsChangingCap() != 0) {
        u32 b = mHatCharacter;
        if (b != 2)
            return;
        this->TurnOffToonShading(b);
        this->TurnOffToonShading(mPrevCharacter);
        mCapFlags = 0;
        param1 = mHatCharacter;
        mHasNoCap = 0;
    }

    mIsMetal = 1;

    v = param1;
    id = this->GetBodyModelID(v & 0xff, 0);
    mModels.mBodyModels[id]->Copy(*mModels.mBodyModels[v],
                                  (char *)data_ov002_020ff480[mCharFileBase + v]->filePtr, 0);

    mPowerupTimer = 600;
    StartPowerupMusic(0x34);
    StartEvent(4);
}

void daPly_c::EndVanish() {
    if (mIsVanish == 0)
        return;
    mModels.mTexSeqPlayer[0].Update(mModels.mBodyModels[1]->data);
    mModels.mTexSeqPlayer[1].Update(mModels.mHeadModels[1]->data);
    mModels.mTexSeqPlayer[0].currFrame = 0;
    mModels.mTexSeqPlayer[1].currFrame = 0;
    mIsVanish = 0;
    EndPowerupMusic(0x33);
}

/* Starts the vanish cap: sets the flag, arms mPowerupTimer to 0x258 (the same 600
 * frames mBalloonTimer uses), then the sound and effect calls.
 *
 * Note the original wrote mPowerupTimer as `c + 0x600 + 0xae` rather than 0x6ae --
 * the split is how the compiler addressed it, not a second field.
 */
void daPly_c::InitVanishLuigi() {
    EndAllPowerups();
    mIsVanish = 1;
    mPowerupTimer = 600;
    StartPowerupMusic(0x33);
    StartEvent(3);
}

void daPly_c::InitMega() {
    extern dCamera_c *gCamera;
    EndAllPowerups();
    mScaleAnimStep = 0;
    if (mIsMega == 0) {
        this->SetNoControlState(0xd, -1, 0);
        func_02012790(0x2e);
    }
    mIsMega = 1;
    mMegaTimer = 600;
    gCamera->mFlags |= 0x80;
    StartPowerupMusic(0x31);
}

/* Applies the character picked on the star-select screen: data_02092114 is written when a cap is
 * chosen there and cleared in InitResources. Outside VS, after leaving St_LevelEnter with a
 * different character than param1, it runs SetNewHatCharacter, SetNoControlState(8) and spawns
 * actor 0x10d for the cap, then clears the pick. Callers: CheckWaterEntry, FinishLevelEnter. */
void daPly_c::ApplyPendingHatCharacter() {
    if (IsVsMode())
        return;
    if (WasState(&data_ov002_021104b4) == 0)
        return;
    {
        int r5 = data_02092114;
        if (r5 < 0)
            return;
        if (r5 == param1)
            return;
        SetNewHatCharacter(r5 & 0xff, 0, 0);
        SetNoControlState(8, -1, 0);
        dActor_c::Spawn(0x10d, (r5 << 8) | 0xa, mPos, 0, mAreaId, -1);
        data_02092114 = -1;
    }
}

void daPly_c::SetNewHatCharacter(unsigned int p1, unsigned int p2, bool p3) {

  unsigned int old = param1;
  if (p1 == old) return;
  mPrevCharacter = (unsigned char)old;
  mHatCharacter = (unsigned char)p1;
  mCapFlags = 1;
  if (p1 != mCharacter) {
    this->mCapFlags |= 0x8000;
  }
  ReleaseHeldAndMouthObjs(p2);
  EndAllPowerups();
  if (this->IsState(data_ov002_02110604)) {
      ThrowSwungObj();
      func_ov002_020da95c();
      this->ChangeState(data_ov002_0211013c);
  }
  if (p3 == 0) {
    if (p1 != mCharacter) func_02012790(0xb);
    else func_02012790(0xc);
  }
  param1 = mHatCharacter;
  LoadCharacterBgmGroup();
  param1 = mPrevCharacter;
}

void daPly_c::SetRealCharacter(unsigned int chr_) {
    u32 chr = chr_;

    u32 cur = param1;
    u32 base = mCharFileBase;
    u32 m1, m2;

    ((data_ov002_020ff480[base + (cur & 3)]))->Release();
    this->SetNewHatCharacter(chr, 0, 1);
    param1 = chr;
    mCharacter = (u8)chr;
    data_02092128[mPlayerNo] = (u8)param1;
    gSaveBlock.file.mCharacter = (u8)param1;
    dExtFrameCtrl_c::LoadFile(*data_ov002_020ff480[mCharFileBase + (param1 & 3)]);
    LoadCharacterGroup();
    this->Heal(0x880);
    mCapFlags = 0;

    m1 = this->GetBodyModelID(chr, 0);
    m2 = this->GetBodyModelID(param1 & 0xff, 0);
    mModels.mBodyModels[m1]->Copy(*mModels.mBodyModels[m2],
                                  (char *)data_ov002_020ff480[mCharFileBase + chr]->filePtr, 0);
    m1 = this->GetBodyModelID(chr, 0);
    mModels.mBodyModels[m1]->Func_020162C4((BCA_File *)data_ov002_020ff480[chr + 0xc4]->filePtr, 0,
                                           0x1000, 0);
}

void daPly_c::TurnOffToonShading(unsigned int j) {
    dExtSimpleModel_c *m;
    m = mModels.mBodyModels[this->GetBodyModelID(j, 0)];
    m->SetPolygonMode(0);
    RestoreTexImageParams(m, mModels.mBodyTexParams[j]);
    m = mModels.mHeadModels[j];
    m->SetPolygonMode(0);
    RestoreTexImageParams(m, mModels.mHeadTexParams[j]);
    m = mModels.mHeadModels[j + 4];
    m->SetPolygonMode(0);
    RestoreTexImageParams(m, mModels.mHeadTexParams[j + 4]);
}

void daPly_c::UpdateCharacterChange() {
    extern ColorRamp data_ov002_02110804;
    void *bodyModel;
    void *headModel;
    int flickerPeriod;
    int timerRow;
    u16 capFlags;
    int phase;

    capFlags = mCapFlags;
    flickerPeriod = 3;
    timerRow = 0;
    if (capFlags & 0x8000) {
        flickerPeriod = 2;
        timerRow = 5;
    }
    phase = capFlags & 7;

    switch (phase) {
    case 0:
        return;
    case 1: {
        dExtSimpleModel_c *m1 = mModels.mBodyModels[this->GetBodyModelID((u8)(this->param1), 0)];
        m1->SetPolygonMode(2);
        {
            dExtSimpleModel_c *m2 = mModels.mHeadModels[GetHeadModelID((u8)(this->param1), 0)];
            m2->SetPolygonMode(2);
        }
        mCapPaletteBlend = 0;
        mCapTimer = data_ov002_020ff14c[timerRow];
        mCapFlags++;
        this->param1 = mPrevCharacter;
        break;
    }
    case 2:
        mCapPaletteBlend += 0x199;
        if ((u32)mCapPaletteBlend >= 0x1000) {
            mCapPaletteBlend = 0x1000;
        }
        if (mCapTimer == 0) {
            mCapFlags++;
            mCapTimer = data_ov002_020ff14c[timerRow + 1];
        }
        this->param1 = mPrevCharacter;
        break;
    case 3: {
        if ((mCapTimer % flickerPeriod) == 0) {
            bodyModel = mModels.mBodyModels[this->GetBodyModelID((u8)(this->param1), 0)];
            headModel = mModels.mHeadModels[GetHeadModelID((u8)(this->param1), 0)];
            if ((mCapTimer % (flickerPeriod * 2)) == 0) {
                RestoreTexImageParams(bodyModel, mModels.mBodyTexParams[this->param1]);
                RestoreTexImageParams(
                    headModel, mModels.mHeadTexParams[GetHeadModelID((u8)(this->param1), 0)]);
            } else {
                ClearTexImageParams(bodyModel);
                ClearTexImageParams(headModel);
            }
        }
        if (mCapTimer == 0) {
            dExtSimpleModel_c *t1;
            dExtSimpleModel_c *t2;
            ClearTexImageParams(bodyModel);
            ClearTexImageParams(headModel);
            mCapFlags++;
            mCapTimer = data_ov002_020ff14c[timerRow + 2];
            t1 = mModels.mBodyModels[this->GetBodyModelID(mHatCharacter, 0)];
            t1->SetPolygonMode(2);
            ClearTexImageParams(t1);
            t2 = mModels.mHeadModels[GetHeadModelID(mHatCharacter, 0)];
            t2->SetPolygonMode(2);
            ClearTexImageParams(t2);
            mQuicksandRunFlags = 0;
            mWaterRunLatch = mQuicksandRunFlags;
            mWaterRunTimer = mWaterRunLatch;
            mDetectWater = 0;
            EndFire();
            mFireBreaths = 0;
            mUseAltBodyModel = 0;
            dExtFrameCtrl_c::LoadFile(*data_ov002_020ff480[mCharFileBase + mHatCharacter]);
            {
                u32 mm1 = this->GetBodyModelID(mHatCharacter, 0);
                mModels.mBodyModels[mm1]->Copy(
                    *mModels.mBodyModels[this->GetBodyModelID(mPrevCharacter, 0)],
                    (char *)data_ov002_020ff480[mCharFileBase + mHatCharacter]->filePtr, 0);
            }
            mLoadedResourceFlags |= 0x40;
        }
        this->param1 = mPrevCharacter;
        break;
    }
    case 4:
        if ((mCapTimer % flickerPeriod) == 0) {
            if ((mCapTimer % (flickerPeriod * 2)) == 0) {
                this->param1 = mPrevCharacter;
            } else {
                this->param1 = mHatCharacter;
            }
        }
        if (mCapTimer == 0) {
            u32 mm;
            mCapFlags++;
            mCapTimer = data_ov002_020ff14c[timerRow + 3];
            this->param1 = mHatCharacter;
            data_02092128[mPlayerNo] = (u8)(this->param1);
            if (mHatCharacter == mCharacter) {
                mHasNoCap = 0;
            }
            {
                unsigned int hatId = this->GetBodyModelID(mHatCharacter, 0);
                RestoreTexImageParams(mModels.mBodyModels[hatId],
                                      mModels.mBodyTexParams[this->mHatCharacter]);
            }
            {
                unsigned int prevId = this->GetBodyModelID(mPrevCharacter, 0);
                RestoreTexImageParams(mModels.mBodyModels[prevId],
                                      mModels.mBodyTexParams[this->mPrevCharacter]);
            }
            {
                int h1 = GetHeadModelID(mHatCharacter, 0);
                RestoreTexImageParams(mModels.mHeadModels[h1], mModels.mHeadTexParams[h1]);
            }
            {
                int h2 = GetHeadModelID(mPrevCharacter, 0);
                RestoreTexImageParams(mModels.mHeadModels[h2], mModels.mHeadTexParams[h2]);
            }
            mm = this->param1;
            mModels.mBodyModels[this->GetBodyModelID((u8)mm, 0)]->Func_020162C4(
                (BCA_File *)data_ov002_020ff790[mm]->filePtr, 0, 0x1000, 0);
            data_ov002_020ff480[mCharFileBase + mPrevCharacter]->Release();
            mLoadedResourceFlags &= ~0x40;
            ReleaseHeldAndMouthObjs(0);
        } else {
            u8 a, b;
            u32 idxA;
            b = mPrevCharacter;
            if (b == this->param1) {
                a = mHatCharacter;
            } else {
                a = b;
                b = mHatCharacter;
            }
            idxA = this->GetBodyModelID(a, 0);
            mModels.mBodyModels[idxA]->Copy(*mModels.mBodyModels[this->GetBodyModelID(b, 0)],
                                            (char *)data_ov002_020ff480[mCharFileBase + a]->filePtr,
                                            0);
        }
        break;
    case 5:
        if (mCapTimer == 0) {
            mCapFlags++;
            mCapTimer = data_ov002_020ff14c[timerRow + 4];
            if (mHatCharacter != mCharacter && this->IsState(data_ov002_021104b4) == 0) {
                Sound::PlayCharVoice(mCharacter, 0x21, mCamSpacePos);
            }
        }
        break;
    case 6: {
        int divv = data_ov002_020ff14c[timerRow + 4];
        mCapPaletteBlend -= 0x1000 / divv;
        if ((s16)mCapPaletteBlend < 0) {
            mCapPaletteBlend = 0;
        }
        if (mCapTimer == 0) {
            mCapFlags++;
        }
        break;
    }
    case 7:
        this->TurnOffToonShading(mHatCharacter);
        this->TurnOffToonShading(mPrevCharacter);
        mCapFlags = 0;
        break;
    }

    if (mCapTimer != 0) {
        mCapTimer--;
    }
    RotateToonTable(&data_ov002_02110804);
    BlendToonTable(&data_ov002_02110804, mCapPaletteBlend);
}

int daPly_c::IsChangingCap() {
    return mCapFlags != 0;
}

int daPly_c::IsCollectingCap() {
    unsigned short v = mCapFlags;
    if (v != 0 && (v & 7) < 5)
        return 1;
    return 0;
}

/* Starts a cap change: sets mCapFlags 5, mCapTimer 47 and the palette blend, then puts the
 * body and head models into blink polygon mode (IsChangingCap is true while mCapFlags is
 * nonzero). Called from InitResources when the cap changed. */
void daPly_c::StartCapChange() {
    mCapFlags = 5;
    mCapTimer = 47;
    mCapPaletteBlend = 0x1000;
    this->mPrevCharacter = this->mCharacter;
    this->mHatCharacter = this->mPrevCharacter;
    unsigned int id = GetBodyModelID(this->mCharacter, 0);
    mModels.mBodyModels[id]->SetPolygonMode(2);
    unsigned int id2 = GetHeadModelID(param1 & 0xff, 0);
    mModels.mHeadModels[id2]->SetPolygonMode(2);
}

int daPly_c::CountMashInputs() {
    extern unsigned short data_0209f49e;
    extern unsigned short data_020a0e5a;
  unsigned char idx = gActivePlayerSlot;
  unsigned char count = 0;
  unsigned short f = data_0209f498[idx].pressed;
  if (f & 1) count++;
  if (f & 2) count++;
  if (f & 0x400) count++;
  if (f & 0x800) count++;
  if (data_020a0e58[idx].pressed & 0xf0)
      count++;
  if (AngleDiff(mPrevDesiredAngleY, mDesiredAngleY) >= 0x4000) count += 8;
  return count;
}

void daPly_c::ReleaseVsAnimFiles() {
    int i;
    for (i = 0x44; i < 0x1c8; i += 4) {
        ((data_ov002_020ff480[i]))->Release();
        ((data_ov002_020ff480[i + 1]))->Release();
        ((data_ov002_020ff480[i + 2]))->Release();
        ((data_ov002_020ff480[i + 3]))->Release();
    }
}

void daPly_c::LoadVsAnimFiles() {
    int i;
    for (i = 0x44; i < 0x1c8; i += 4) {
        dExtFrameCtrl_c::LoadFile(*data_ov002_020ff480[i]);
        dExtFrameCtrl_c::LoadFile(*data_ov002_020ff480[i + 1]);
        dExtFrameCtrl_c::LoadFile(*data_ov002_020ff480[i + 2]);
        dExtFrameCtrl_c::LoadFile(*data_ov002_020ff480[i + 3]);
    }
}

/* IsAnim on one of the four sign anims in data_ov002_020ff220 {71, 72, 45, 100}. Its only
 * caller is daObjTatefuda_c; SetSignAnim starts the same anims. */
int daPly_c::IsSignAnim(unsigned int i) {
    return this->IsAnim(data_ov002_020ff220[i]);
}

/* SetAnim on one of the four sign anims in data_ov002_020ff220; called by daObjKanban_c
 * and daObjTatefuda_c. */
void daPly_c::SetSignAnim(unsigned int a, int b, fx32 d, u16 e) {
    SetAnim(data_ov002_020ff220[a], b, d, e);
}

/* Metal cap overrides whichever body model the caller asked for. Which metal
 * flag is consulted depends on the second argument -- mIsMetal for the live
 * state, mDrawnIsMetal (UpdateModels's blinked copy) for drawing.
 *
 * const, and the K in the mangled name is what says so: declared without it
 * the compiler emits the non-const name, which names a symbol that does not
 * exist.
 */
unsigned int daPly_c::GetBodyModelID(unsigned int a, bool b_) const {
    if (b_ == 0) {
        if (mIsMetal) a = 4;
    } else {
        if (mDrawnIsMetal)
            a = 4;
    }
    return a;
}

int daPly_c::GetHeadModelID(int v, int arg2) {
    int cond;
    int r1;
    if (arg2 == 0) {
        if (this->mIsMetal) v = 9;
        if (this->mIsBalloon) v = 8;
        cond = this->HasNoCap();
    } else {
        if (this->mDrawnIsMetal)
            v = 9;
        if (this->mDrawnIsBalloon)
            v = 8;
        cond = this->mDrawnHasNoCap;
    }
    r1 = 0;
    if ((unsigned int)v >= 4) {
        if (cond) r1 = 1;
    } else if (v == 3) {
        if (this->mUseAltBodyModel) r1 = 4;
    } else {
        if (cond) r1 = 4;
    }
    return (r1 + v) & 0xff;
}

int daPly_c::FinishedAnim() {
    unsigned int modelID = GetBodyModelID(param1 & 0xff, 0);
    // GetBodyModelID can return 4; the shared array currently declares four slots.
    dExtAnmModel_c *model = mModels.mBodyModels[modelID];
    return model->Finished() != 0;
}

void daPly_c::AdvanceAnims() {
    unsigned int modelID = GetBodyModelID(param1 & 0xff, 0);
    dExtAnmModel_c *model = mModels.mBodyModels[modelID];
    model->Advance();

    if (IsAnim(0x9a) || IsAnim(0x19) || IsAnim(0xac) || IsAnim(0x6b) || IsAnim(0x85) ||
        IsAnim(0x94) || IsAnim(0x98) || IsAnim(0x99)) {
        mModels.mTexSeqBody[param1].currFrame = 0;
    }
    mModels.mTexSeqBody[param1].Advance();
}

int daPly_c::IsAnim(unsigned int a) {
  int ip = param1;
  SharedFilePtr *p = data_ov002_020ff480[ip + a * 4];
  BCA_File *v = (BCA_File *)p->filePtr;
  unsigned int id = this->GetBodyModelID(ip&0xff, 0);
  dExtAnmModel_c *model = mModels.mBodyModels[id];
  /* Kept (#821 r93): the ROM materializes the compare twice. `return model->file == v;`
     and if/return forms are 0x54 of 0x60; a file-local int predicate on the compare,
     returned `!= 0`, matches, but no name in the tree or the ROM backs one. */
  int matches = (model->file == v);
  return matches ? 1 : 0;
}

void daPly_c::SetAnim(u32 animId, int flags, fx32 speed, u16 startFrame) {
    u32 capChar;
    SharedFilePtr *capFile;
    s32 texIdx;
    int character;
    u32 fileBase;
    int texFlags;
    dExtAnmModel_c *body;

    if (IsVsMode()) {
        if ((int)animId < 0x11 || (int)animId >= 0x72) {
            mStateFlags |= 0x80;
            return;
        }
    }

    fileBase = animId << 2;
    if (fileBase != mCharFileBase) {
        data_ov002_020ff480[mCharFileBase + (param1 & 3)]->Release();
        dExtFrameCtrl_c::LoadFile(*data_ov002_020ff480[fileBase + (param1 & 3)]);

        body = mModels.mBodyModels[GetBodyModelID(param1 & 0xff, 0)];
        body->file = 0;

        if ((mCapFlags & 7) == 4) {
            capChar = mHatCharacter;
            if (capChar == param1)
                capChar = mPrevCharacter;

            data_ov002_020ff480[mCharFileBase + capChar]->Release();
            capFile = data_ov002_020ff480[fileBase + capChar];
            dExtFrameCtrl_c::LoadFile(*capFile);
            mModels.mBodyModels[GetBodyModelID(capChar & 0xff, 0)]->SetAnim(
                (BCA_File *)capFile->filePtr, flags, speed, startFrame);
            mCapTimer++;
        }
    }

    character = param1;
    texIdx = animId * 4;
    mModels.mBodyModels[GetBodyModelID(character & 0xff, 0)]->SetAnim(
        (BCA_File *)data_ov002_020ff480[(character & 3) + animId * 4]->filePtr, flags, speed,
        startFrame);

    character = param1;
    if (texIdx >= 0x60)
        texIdx = 0x60;
    texIdx += character & 3;
    texFlags = 0;
    if ((texIdx >> 2) == 1)
        texFlags = 0x40000000;
    mModels.mTexSeqBody[character].SetFile(*(BTP_File *)data_ov002_020ff2f0[texIdx]->filePtr,
                                           texFlags, 0x1000, 0);

    mCharFileBase = fileBase;
}

/* matched pure C — was HAND-ASM regperm floor; y-early preload cracks r4/r5 */
void daPly_c::func_ov002_020bf13c() {
    /* v is a Vector3: the ROM keeps all three components in registers, and
       the 0x10 frame it still reserves is v's stack home (Vector3 declares a
       destructor, so the object keeps an address it never uses). */
    int vel; int* dst; short s, cs; int ang; int r6, flags;
    Vector3 v;
    if (param1 != 3)
        return;
    dst = (int *)mTrailPos;
    if (dst == 0) return;
    vel = this->mHorzSpeed;
    ang = this->mAngle.y;
    {
        int idx = (unsigned short)(short)(ang + 0x8000) >> 4;
        s = FX_SinCosTable_[idx * 2];
        cs = FX_SinCosTable_[idx * 2 + 1];
    }
    v.x = this->mPos.x;
    v.y = this->mPos.y;
    v.z = this->mPos.z;
    v.x = s * 0x78 + v.x;
    v.z = cs * 0x78 + v.z;
    r6 = vel >> 5;
    if (r6 > 0x1000) r6 = 0x1000;
    if (r6 < 0) r6 = 0;
    {
        unsigned char f6de = mIsAirborne;
        int ip = (r6 + 0x1000) >> 8;
        flags = ip & 0xff;
        if (f6de != 0)
            flags = (flags | 0x80) & 0xff;
        if (vel != 0)
            flags = (flags | 0x40) & 0xff;
        dst[0] = v.x;
        dst[1] = v.y + 0xc000;
        dst[2] = v.z;
        *mTrailFlags = (unsigned char)flags;
    }
}

/* Scale speed by how far the stick is pushed, never below minSpeed.
 * data_0209f4a0 is the mag field (+8) of the active player's ControllerInput
 * record at data_0209f498, read here through its own symbol.
 */
int daPly_c::ScaleByStickMag(int speed, int minSpeed) {
    extern struct Entry18 data_0209f4a0[];
    speed = FX_MUL(speed, data_0209f4a0[gActivePlayerSlot].val);
    if (speed < minSpeed)
        speed = minSpeed;
    return speed;
}

/* Scales a gravity value per character: unchanged while Mega, Yoshi (param1 3) x0.9, param1 1
 * a quarter. Its callers store the result in mVertAccel. */
int daPly_c::ScaleGravityByCharFactor(int value) {
    int character = param1;
    int isYoshi;
    if (mIsMega != 0)
        return value;
    isYoshi = (character == 3);
    if (isYoshi != 0)
        return value * 0x5a / 100;
    if (character == 1)
        value >>= 2;
    return value;
}

void daPly_c::SetVertSpeedByCharFactor(fx32 speed) {
    void *c = this;
    fx32 factor = data_ov002_020ff140[param1];
    this->mSpeed.y = FX_MUL(speed, factor);
}

fx32 daPly_c::ScaleByCharFactor(fx32 a) {
    int idx = param1 & 0xff;
    fx32 t = data_ov002_020ff170[idx];
    return FX_MUL(a, t);
}

/* Add delta to *p and clamp it to [-limit, limit]. Does not read the player. */
void daPly_c::AddClamped(int *p, int delta, int limit) {
    int neg = -limit;
    *p = *p + delta;
    if (*p < neg) {
        *p = neg;
        return;
    }
    if (*p > limit) {
        *p = limit;
    }
}

/* Per-frame position update: runs ApplyCurrentFlow (unless no-control) and
 * ApplyFloorPathPush (on the floor or underwater), then UpdatePos(clsn) with the horizontal
 * speed scaled by the floor normal's y while on the floor. Called from Behavior. */
void daPly_c::UpdatePosWithSurfaceForces(dCc_c *clsn) {
    fx32 saved;
    unsigned char f = this->mIsNoControl;
    if (f == 0)
        this->ApplyCurrentFlow();
    if ((this->mClsnFlags & 1) || this->mIsUnderwater)
        this->ApplyFloorPathPush(1);
    if (mClimbClsn != 0)
        return;
    saved = this->mHorzSpeed;
    if (this->mClsnFlags & 1)
        this->mHorzSpeed = FX_MUL(saved, this->mFloorNormal.y);
    UpdatePos(clsn);
    this->mHorzSpeed = saved;
    ClampSwimHeight();
}

/* Surface type 18, tested from CheckGroundEvents: with fewer than 80 stars (or any character
 * but param1 0) shifts the player and the camera (dCamera_c::Warp, whose only caller this is)
 * by the constant data_ov002_0210a590, then re-probes the ground below. */
int daPly_c::LoopEndlessStairs() {
    extern dCamera_c *gCamera;
    Vector3 pos;
    Vector3 off;
    if (NumStars() < 0x50 || param1 != 0) {
        VEC_Add(&mPos, &data_ov002_0210a590, &mPos);
        off.x = data_ov002_0210a590.x;
        off.y = data_ov002_0210a590.y;
        off.z = data_ov002_0210a590.z;
        gCamera->Warp(&off);
        dBgCh_Gnd rg;
        {
            int py = this->mPos.y;
            int pz = this->mPos.z;
            pos.x = this->mPos.x;
            pos.y = py + 0xa0000;
            pos.z = pz;
        }
        rg.SetObjAndPos(pos, this);
        if (rg.DetectClsn()) {
            mGroundY = rg.clsnY;
        }
        return 1;
    }
    return 0;
}

int daPly_c::Heal(int amt) {

  int r = this->IsState(data_ov002_0211010c);
  if(r) return r;
  r = this->IsState(data_ov002_02110124);
  if(r) return r;
  return GiveHealth(mPlayerNo, amt);
}

int daPly_c::GetHealth() {
  unsigned char i = mPlayerNo;
  return (signed char)(gPlayerHealth[i] >> 8);
}

int daPly_c::GetSlopeDecel(int decelCoef) {
    int factor;
    switch (GetFloorClass()) {
    case 4:
    case 5:
        factor = 0x199;
        break;
    case 3:
        factor = 0x599;
        break;
    default:
    case 0:
        factor = 0x1000;
        break;
    case 1:
    case 2:
        factor = 0x1000;
        break;
    }
    return FX_MUL(decelCoef, factor);
}

/* While Mega on the walk anims 0x9e/0xa4, spawns the kPtclHeavyStep family at frames
 * 0xe/0x1c. Called from UpdateWalkAnim and St_MetalWaterGround_Main. */
void daPly_c::SpawnMegaFootstep() {
    int flag;
    int id;
    Vector3 out;
    Vector3 src;
    int target;
    int newId;
    int state;

    if (mIsMega == 0)
        return;

    flag = 0;
    if (this->IsAnim(0x9e) || this->IsAnim(0xa4)) {
        id = this->GetBodyModelID(param1 & 0xff, 0);
        if (mModels.mBodyModels[id]->WillHitFrame(0xe) ||
            mModels.mBodyModels[this->GetBodyModelID(param1 & 0xff, 0)]->WillHitFrame(0x1c))
            flag = 1;
    }
    if (!flag)
        return;

    id = this->GetBodyModelID(param1 & 0xff, 0);
    if (mModels.mBodyModels[id]->WillHitFrame(0x1c)) {
        src.x = 0x40000;
    } else {
        src.x = -0x40000;
    }
    src.y = 0x1b000;
    src.z = 0x40000;

    Vec3_RotateYAndTranslate(&out, &mPos, this->mAngle.y, &src);

    if (mIsInShallowWater != 0 || mIsUnderwater != 0) {
        Particle::System::NewSimple(kPtclHeavyStepWater, out.x, out.y, out.z);
    } else {
        Particle::System::NewSimple(kPtclHeavyStep, out.x, out.y, out.z);
    }

    Sound::PlayBank0(0xd0, mCamSpacePos);

    if (mIsInShallowWater != 0 && mIsUnderwater == 0) {
        newId = Particle::System::NewCheckWaterRipple(mParticle1, kPtclHeavyStepRipple,
                                                      this->mPos.x, gWaterHeight, this->mPos.z, 0);
        mParticle1 = newId;
    }

    state = mGroundSoundType;
    target = -1;
    if (state != 6) {
        if (state != 8) {
            if (state == 9)
                target = 0xe6;
        } else {
            target = 0xe4;
        }
    } else {
        target = 0xe5;
    }

    if (target == -1)
        return;

    src.y = 0;
    Particle::System::NewSimple(target, out.x, out.y, out.z);
}

/* Starts kPtclCurrentFlow 0x2bc behind the player along the flow direction. Called from
 * ApplyCurrentFlow and CheckVerticalWind. */
void daPly_c::SpawnCurrentFlowParticle(Vector3_16f v) {
    Vector3 pos(mPos.x - v.x * 0x2bc, mPos.y - v.y * 0x2bc, mPos.z - v.z * 0x2bc);
    mParticle1 = Particle::System::New(mParticle1, kPtclCurrentFlow, pos.x, pos.y, pos.z, &v, 0);
}

void daPly_c::SpawnGroundDust() {
    if (mIsInShallowWater) return;
    if (gSubSoundID == 0x2e)
        return;
    if (mIsMega)
        Particle::MegaRunningSlidingDustAt(this->mPos.x, this->mPos.y, this->mPos.z);
    else
        Particle::RunningSlidingDustAt(this->mPos.x, this->mPos.y, this->mPos.z);
}

void daPly_c::PlaySlideSoundAndDust() {
    if (this->mHorzSpeed == 0) return;
    if (mIsAirborne != 0) return;
    if (mIsInShallowWater != 0) return;
    if (gSubSoundID == 0x2e)
        return;

    if (mIsMega != 0)
        Particle::MegaRunningSlidingDustAt(this->mPos.x, this->mPos.y, this->mPos.z);
    else
        Particle::RunningSlidingDustAt(this->mPos.x, this->mPos.y, this->mPos.z);

    mLoopingSoundHandle = func_0201226c(mLoopingSoundHandle, 0, mGroundSoundType + 0xe2,
                                        &mCamSpacePos, this->mHorzSpeed, 0);
}

/* Mega: spawns kPtclMegaGroundPuff, or its water variant, at the feet; otherwise calls
 * dActor_c::func_0200fccc(0). Called from St_Land_Init, St_Hurt_Main, St_Thrown_Main and
 * St_PunchKick_Main. */
void daPly_c::SpawnMegaLandingPuff() {
    Vector3 v;
    if (gSubSoundID == 0x2e)
        return;
    if (mIsMega == 0) {
        func_0200fccc(0);
        return;
    }
    v.x = this->mPos.x;
    v.y = this->mPos.y;
    v.z = this->mPos.z;
    if (mIsInShallowWater != 0) {
        v.y += 0x19000;
        Particle::System::NewSimple(kPtclMegaGroundPuffWater, v.x, v.y, v.z);
    } else {
        v.y += 0x23000;
        Particle::System::NewSimple(kPtclMegaGroundPuff, v.x, v.y, v.z);
    }
}

#define SIN(a) FX_SinCosTable_[((u16)(a) >> 4) * 2]
#define COS(a) FX_SinCosTable_[((u16)(a) >> 4) * 2 + 1]

/* daPly_c on a CLPS surface of type 0xb (a current/conveyor tile): the tile's
 * CLPS word names a two-node path whose direction is the push vector. Spawns the
 * flow particle (SpawnCurrentFlowParticle), keeps the surface loop sound alive, and
 * unless the player is metal, uncontrolled or in a blocked state, pushes the
 * player along the path: grounded states get a position nudge scaled by
 * data_ov002_020ff210[def->unk_004], airborne states get their horizontal
 * velocity bent toward the path direction. Returns 1 when the push applied.
 * Called from UpdatePosWithSurfaceForces. */
int daPly_c::ApplyCurrentFlow() {
    s32 n;
    s32 i;
    u32 idx;
    s16 horz;
    s16 vert;
    s32 k;
    s32 scale;

    if (mSurfaceType != 0xb) return 0;
    if (mFloorPathID != 0xff) {
        PathPtr path;
        Vector3_16f dir;
        Vector3 nodes[2];
        Vector3 vel;
        path.FromID(mFloorPathID);
        n = path.NumNodes();
        for (i = 0; i < n; i++) {
            path.GetNode(nodes[i], i);
        }
        idx = (u8)path.GetUnk004();
        if (idx >= 4) idx = 1;
        horz = Vec3_HorzAngle(&nodes[0], &nodes[1]);
        vert = Vec3_VertAngle(&nodes[0], &nodes[1]);
        dir.y = SIN(vert);
        dir.x = FX_MUL(COS(vert), SIN(horz));
        dir.z = FX_MUL(COS(vert), COS(horz));
        SpawnCurrentFlowParticle(dir);
        mSurfaceSoundHandle = Sound::PlayLong(mSurfaceSoundHandle, 3, 0x90, mCamSpacePos, 0);
        if (mIsMetal != 0 || mIsNoControl != 0 || IsFlying() != 0)
            return 0;
        if (mIsAirborne == 0) {
            if (this->IsState(data_ov002_0211013c) || this->IsState(daPly_c::ST_WAIT) ||
                this->IsState(data_ov002_02110574) || this->IsState(data_ov002_02110184) ||
                this->IsState(data_ov002_02110514) || this->IsState(data_ov002_021104e4) ||
                this->IsState(data_ov002_02110364) || this->IsState(data_ov002_0211064c)) {
                if (mHorzSpeed <= 0) {
                    k = 0x8000;
                } else {
                    scale = data_ov002_020ff210[idx];
                    k = FX_MUL(scale, mHorzSpeed);
                }
                mPos.x += FX_MUL(k, dir.x);
                mPos.z += FX_MUL(k, dir.z);
            }
        } else {
            if (this->IsState(data_ov002_021101b4) || this->IsState(data_ov002_021102d4)) return 1;
            vel.x = FX_MUL(mHorzSpeed, SIN(mPrevAngle.y));
            vel.x += FX_MUL(dir.x, 0x2800);
            vel.z = FX_MUL(mHorzSpeed, COS(mPrevAngle.y));
            vel.z += FX_MUL(dir.z, 0x2800);
            mPrevAngle.y = cstd::atan2(vel.x, vel.z);
            mHorzSpeed = Vec3_HorzLen(&vel);
        }
        return 1;
    }
    return 0;
}

#undef SIN
#undef COS

int daPly_c::UpdateQuicksand() {
    int state = mSurfaceType;
    int inc;

    if (state == 1) {
        if (mIsMetal != 0) state = 8;
    }

    if (state < 6 || state > 9) {
        if (!this->IsState(data_ov002_02110124)) {
            mSinkDepth = 0;
        }
        return 0;
    }

    if (mIsAirborne != 0 || this->IsInAir() || mClimbClsn != 0 || mIsMega != 0 ||
        mIsNoControl != 0) {
        return 0;
    }

    mQuicksandRunFlags |= 1;

    if (IsRidingShell(this) || mQuicksandRunTimer != 0) {
        mSinkDepth = 0;
        return 0;
    }

    inc = 0x400;
    if (this->IsState(daPly_c::ST_WAIT) || this->IsState(data_ov002_0211049c)) {
        inc = 0x800;
    }

    if (this->IsState(data_ov002_02110424)) {
        if (WasState(&data_ov002_021104cc) == 0) {
            mQuicksandJumpTimer = 2;
        }
    }

    if (mSinkDepth < 0x1100) mSinkDepth = 0x1100;

    switch (state) {
    case 6:
        mSinkDepth += inc;
        if (mSinkDepth >= 0xa000) mSinkDepth = 0xa000;
        break;
    case 7:
        mSinkDepth += inc;
        if (mSinkDepth >= 0x3c000) mSinkDepth = 0x3c000;
        break;
    case 8:
        mSinkDepth += inc;
        if (mSinkDepth < 0xa0000)
            break;
        /* fallthrough */
    case 9:
        Die(3);
        return 1;
    default:
        mSinkDepth = 0;
        break;
    }
    return 0;
}

/* Any other floor that carries a path id: the same direction-from-path push as
 * ApplyCurrentFlow (speed class table data_ov002_020ff200). Skipped for metal, for no-control
 * when p1 is set, for two states and on surface type 0xb. Called from
 * UpdatePosWithSurfaceForces and St_DeadPit_Main. */
int daPly_c::ApplyFloorPathPush(int p1) {
    typedef unsigned char u8;
    typedef unsigned short u16;
    typedef short s16;
    typedef unsigned int u32;
    typedef int s32;
    if (this->mIsMetal != 0 || (this->mIsNoControl != 0 && p1 != 0) || this->IsState(data_ov002_02110304) || this->IsState(data_ov002_0211025c))
        return 0;

    if (this->mSurfaceType == 0xb)
        return 0;

    if (mFloorPathID != 0xff) {
        s32 s;
        s32 iX, iY;
        s32 w;
        u32 idx;
        int numNodes;
        int i;
        int aH, aV;
        Vector3 nodes[3];
        PathPtr path;

        path.FromID(mFloorPathID);
        numNodes = path.NumNodes();

        for (i = 0; i < numNodes; i++) {
            path.GetNode(nodes[i], i);
        }

        idx = path.GetUnk004() & 0xff;
        if (idx >= 4)
            idx = 1;

        aH = Vec3_HorzAngle(&nodes[0], &nodes[1]);
        aV = Vec3_VertAngle(&nodes[0], &nodes[1]);

        iY = (u16)aV >> 4;
        iX = (u16)aH >> 4;

        w = data_ov002_020ff200[idx] << 12;

        this->mPos.y += FX_MUL(w, FX_SinCosTable_[iY * 2]);
        s = FX_MUL(w, FX_SinCosTable_[iY * 2 + 1]);
        this->mPos.x += FX_MUL(s, FX_SinCosTable_[iX * 2]);
        this->mPos.z += FX_MUL(s, FX_SinCosTable_[iX * 2 + 1]);

        return 1;
    }

    return 0;
}

#undef AT

extern "C" {
extern daPly_c::State data_ov002_02110514;
}

int daPly_c::GetFloorClass() {

    int r4 = this->mFloorClass;
    if (this->IsState(data_ov002_02110514) && this->mFloorNormal.y > 0x800) {
        if (r4 == 0)
            r4 = 2;
    }
    return r4;
}

void daPly_c::BeginSliding(u32 arg) {
    int buttSlide;

    if (this->IsState(data_ov002_02110334)) return;
    if (this->IsState(data_ov002_0211031c)) return;

    buttSlide = 0;
    if (arg == 3) {
        if (AngleDiff(this->mFloorAngle, this->mAngle.y) < 0x4000)
            buttSlide = 1;
    } else {
        if (arg & 1)
            buttSlide = 1;
    }

    if (buttSlide) {
        this->ChangeState(data_ov002_02110334);
    } else {
        this->ChangeState(data_ov002_0211031c);
        this->SetAnim(0x43, 0x40000000, 0x1000, 0);
    }
}

int daPly_c::ShouldBeginSliding() {
    unsigned short aboveSlide = mStateFlags & 1;
    if (aboveSlide) {
        if (mFloorClass == 5)
            return 1;
        if (this->mHorzSpeed < 0)
            return 1;
        if (IsFacingDownhill())
            return 1;
    }
    return 0;
}

int daPly_c::IsFacingDownhill() {
    return AngleDiff(mFloorAngle, this->mAngle.y) <= 0x4000;
}

int daPly_c::ApplySlopeAccel() {
    int horzLen;
    int angDiff;
    int sel;
    int slopeAccel;
    int speed;
    int accel;
    int ret;

    horzLen = Vec3_HorzLen(&mFloorNormal);
    angDiff = AngleDiff(mFloorAngle, this->mPrevAngle.y);

    if (mWalkTimer != 0) {
        if (mFloorClass == 0)
            return mFloorClass;
    }

    sel = GetFloorClass();
    ret = FloorIsSlope(sel, mFloorNormal.y);
    if (ret == 0)
        return ret;

    sel = 0;
    if (!this->IsState(data_ov002_0211010c))
        sel = GetFloorClass();
    if (this->IsState(data_ov002_02110304)) {
        if (sel == 4)
            sel = 0;
    }

    switch (sel) {
    case 4:
    case 5:
        slopeAccel = 0x54cc;
        break;
    case 3:
        slopeAccel = 0x2b33;
        break;
    case 0:
    default:
        slopeAccel = 0x1b33;
        break;
    case 1:
    case 2:
        slopeAccel = 0;
        break;
    }

    speed = this->mHorzSpeed - 0x13000;
    if (speed < 0x1000)
        speed = 0x1000;
    if (speed >= 0x1800)
        speed = 0x1800;

    accel = FX_MUL(slopeAccel, speed);

    if (angDiff < 0x4000) {
        int *p = &this->mHorzSpeed;
        int v = *p + FX_MUL(accel, horzLen);
        *p = v;
        return v;
    } else {
        int *p = &this->mHorzSpeed;
        int v = *p - FX_MUL(accel, horzLen);
        *p = v;
        return v;
    }
}

/* Called each frame by the slide states (St_SlideKick, St_ButtSlide, St_StomachSlide): when
 * the player is within 0xb4000 of the floor (0x28000 while sliding on the ground) snaps mPos.y
 * to mGroundY and reports success. */
int daPly_c::SnapToSlideGround() {
    if (mIsAirborne == 0)
        return 1;
    if (mSlideType != 0) {
        int d = this->mPos.y - mGroundY;
        if (d < 0xb4000 && d >= 0) {
            this->mPos.y = mGroundY;
            return 1;
        }
    } else if (mIsSlidingOnGround != 0) {
        int d = this->mPos.y - mGroundY;
        if (d < 0x28000) {
            this->mPos.y = mGroundY;
            return 1;
        }
    }
    return 0;
}

/* Super Mario 64's update_sliding with update_sliding_angle folded in
 * (mario_actions_moving.c): the loss factor is the floor class's base
 * (GetSlideLossFactor) plus stick magnitude * cos(stick yaw - slide yaw) *
 * 0.02, the floor pushes by the class's accel (GetSlideAccel) times its
 * steepness along the downhill angle, the facing yaw turns toward the slide
 * yaw, and below the stop speed `arg` a floor that is not a slope
 * (FloorIsSlope) stops the slide. Unlike the N64 it returns 0 when the slide
 * stopped and 1 while it goes on; the slide-type steering is the DS's own. */
int daPly_c::UpdateSliding(int arg) {
    extern ControllerInput data_0209f498[];
    Vector3 slide;
    Vector3 rayStart;
    Vector3 rayEnd;
    Vector3 vel;
    int a;
    int t;
    int b;
    int v;
    int spd;
    int r5v;
    int r4v;
    int ang;

    if (this->mIsAirborne != 0)
        return 0;
    if ((this->mFloorNormal.y | this->mHorzSpeed) == 0)
        return 0;

    a = 0;
    b = a;
    if (data_0209f498[gActivePlayerSlot].mag >= 0x200) {
        s16 d = (s16)(this->mDesiredAngleY - this->mPrevAngle.y);
        int j = ((u16)d >> 4) * 2;
        a = FX_SinCosTable_[j + 1];
        b = FX_SinCosTable_[j];
    }

    t = GetSlideLossFactor(this->GetFloorClass());
    t = t + FX_MUL(data_0209f498[gActivePlayerSlot].mag, FX_MUL(a, 0x52));

    v = GetSlideAccel(this->GetFloorClass());
    {
        int j = ((u16)mPrevAngle.y >> 4) * 2;
        spd = this->mHorzSpeed;
        r5v = FX_MUL(spd, FX_SinCosTable_[j]);
        r4v = FX_MUL(spd, FX_SinCosTable_[j + 1]);
    }

    if (this->mSlideType != 0) {
        if (data_0209f498[gActivePlayerSlot].touching != 0) {
            int m = (b < 0) ? -b : b;
            s16 s2;
            if (m < 0x100)
                b = 0;
            s2 = data_0209f498[gActivePlayerSlot].mag;
            if (s2 < 0x400)
                mAngleYSpeed = FX_MUL(b, 0x64);
            else if (s2 < 0x800)
                mAngleYSpeed = FX_MUL(b, 0xC8);
            else if (s2 < 0xC00)
                mAngleYSpeed = FX_MUL(b, 0x190);
            else
                mAngleYSpeed = FX_MUL(b, 0x300);
        } else {
            mAngleYSpeed = FX_MUL(b, 0x220);
        }
    } else {
        mAngleYSpeed = (int)((((long long)b << 8) + 0x800) >> 12);
    }

    slide.x = FX_MUL(v, FX_SinCosTable_[((u16)mFloorAngle >> 4) * 2]);
    slide.z = FX_MUL(v, FX_SinCosTable_[((u16)mFloorAngle >> 4) * 2 + 1]);
    {
        int len = Vec3_HorzLen(&mFloorNormal);
        slide.x = FX_MUL(slide.x, len);
        slide.z = FX_MUL(slide.z, len);
    }

    if ((this->mClsnFlags & 2) != 0 && (u16)(this->mStateFlags & 1) == 0 && this->mHorzSpeed <= 0x10000) {
        int r6b = cstd::atan2(slide.x, slide.z);
        dBgCh_Lin ray;
        {
            int tz, ty, tx;
            int p5c = this->mPos.x;
            int p64 = this->mPos.z;
            int j = ((u16)r6b >> 4) * 2;
            int p60 = this->mPos.y;
            VecFx32 t;
            t.x = p5c;
            t.y = p60 + 0x32000;
            t.z = p64;
            rayStart.x = t.x;
            rayStart.y = t.y;
            rayStart.z = t.z;
            tx = FX_SinCosTable_[j] * 0x46 + this->mPos.x;
            tz = FX_SinCosTable_[j + 1] * 0x46 + this->mPos.z;
            ty = this->mPos.y + 0x32000;
            rayEnd.x = tx;
            rayEnd.y = ty;
            rayEnd.z = tz;
        }
        ray.SetObjAndLine(rayStart, rayEnd, this);
        if (ray.DetectClsn() != 0) {
            slide.x = 0;
            slide.z = 0;
        }
    }

    {
        int s1 = r5v + slide.x;
        int s2 = r4v + slide.z;
        int fx = FX_MUL(s1, t);
        int fz = FX_MUL(s2, t);
        vel.x = fx;
        vel.z = fz;
        ang = cstd::atan2(fx, fz);
    }
    this->mHorzSpeed = Vec3_HorzLen(&vel);
    if (this->mHorzSpeed > 0x64000)
        this->mHorzSpeed = 0x64000;
    this->mPrevAngle.y = (s16)(ang + this->mAngleYSpeed);
    {
        s16 cur = this->mPrevAngle.y;
        if (AngleDiff(cur, this->mAngle.y) >= 0x4000)
            cur = (s16)(this->mPrevAngle.y + 0x8000);
        ApproachAngle(&this->mAngle.y, cur, 8, 0x4000, 0x10);
    }
    {
        int s = this->mHorzSpeed;
        if (s < 0)
            s = -s;
        if (s < arg) {
            if (FloorIsSlope(this->GetFloorClass(), this->mFloorNormal.y) == 0) {
                this->mHorzSpeed = 0;
                return 0;
            }
            if (this->mSlideType != 0)
                this->mHorzSpeed = arg;
        }
    }
    return 1;
}

int daPly_c::FloorIsSlippery() {
    int t;
    int floorDist;
    if ((mClsnFlags & 1) == 0)
        return 0;
    floorDist = mGroundY - this->mPos.y;
    if (floorDist < 0)
        floorDist = -floorDist;
    if (floorDist >= 0x50000)
        return 0;
    switch (GetFloorClass()) {
    case 4: t = 0xfc1; break;
    case 5: t = 0xfff; break;
    case 3: t = 0xf04; break;
    default:
    case 0: t = 0xc9b; break;
    case 1:
    case 2: t = 0; break;
    }
    if (mFloorNormal.y <= t) {
        (this->mStateFlags) |= 1;
        return 1;
    }
  return 0;
}

/* Sets mIsInShallowWater from the water surface height y, splashes (or the Mega ripple) when
 * that changes while airborne, and once the player is 0x64000 below the surface enters
 * St_Swim (St_MetalWaterGround for metal or Mega). Called from CheckGroundEvents. */
int daPly_c::CheckWaterEntry(int y) {
    int flag = (this->mIsInShallowWater != 0);

    this->mIsInShallowWater = 0;
    if (y == (int)0x80000000) return 0;

    if (this->mIsUnderwater != 0) flag = 1;
    if (y >= this->mPos.y + 0xa000) {
        this->mIsInShallowWater = 1;
    }

    if (flag != (this->mIsInShallowWater != 0)) {
        if (this->mIsAirborne != 0) {
            if (this->mIsMega == 0) {
                Particle::System::NewSplash(this->mPos.x, y, this->mPos.z);
            } else {
                this->mParticle1 = Particle::System::NewCheckWaterRipple(
                    this->mParticle1, kPtclMegaSplash, this->mPos.x, gWaterHeight, this->mPos.z, 0);
            }
        }
    }

    if (((y - 0x64000) >> 12) < (this->mPos.y >> 12))
        return 0;
    if (this->mSpeed.y > 0)
        return 0;

    if (this->mIsBalloon != 0 || (this->IsState(data_ov002_021102d4) && this->mStateStep < 2) || this->mIsUnderwater != 0 || this->IsState(data_ov002_021106ac) || this->IsState(data_ov002_021106c4) || this->IsState(data_ov002_021102a4)) {
        return 0;
    }

    if (this->func_ov002_020c7f10()) return 1;

    this->mWalkTimer = 15;
    if (this->mIsMetal != 0 || this->mIsMega != 0) {
        this->ChangeState(data_ov002_021106ac);
    } else {
        this->ChangeState(data_ov002_0211067c);
        this->mJumpComboTimer = 20;
    }

    SpawnWaterSplash();
    ApplyPendingHatCharacter();
    return 1;
}

/* The per-frame floor check, called from UpdateGroundCollision: death barrier, endless
 * stairs, race timer start and finish lines, lava burn, quicksand, CheckWaterEntry, ledge
 * grab behind and slippery floor, each able to change the state. */
int daPly_c::CheckGroundEvents() {
    int r;
    switch (this->mSurfaceType) {
    case 4:

    case 5:
        if ((r = this->CheckDeathBarrier()) != 0) {
            return r;
        }
        break;

    case 19:
        if ((r = CheckVerticalWind()) != 0) {
            return r;
        }
        if ((r = this->CheckDeathBarrier()) != 0) {
            return r;
        }
        break;

    case 18:
        if ((r = this->LoopEndlessStairs()) != 0) {
            return r;
        }
        break;

    case 15:
        if (gShowRaceTimer != 0) {
            break;
        }
        gRaceTimer.ResetTimer();
        gShowRaceTimer = 1;
        gRaceTimer.StartTimer();
        break;

    case 16:
        if (gRaceTimer.mIsRunning == 0) {
            break;
        }
        gRaceTimer.StopTimer();
        {
            unsigned long long t = gRaceTimer.GetTime();
            if (((t << 6) / 0x1ff6210) > 0x14) {
                break;
            }
        }
        {
            Vector3 pos(mPos.x, mPos.y + 0x82000, mPos.z);
            Spawn(0xb2, 0x42, pos, 0, this->mAreaId, -1);
        }
        break;
    }

    if (gCurrentSublevel == 0x26) {
        if ((this->mPos.y) < (-0x3e8000)) {
            this->mPos.y = -0x3e8000;
            if ((r = this->TryEnterBurnLavaState()) != 0) {
                return r;
            }
        }
    }
    if (this->mMeshClsn.IsOnGround()) {
        if (this->mProbedSurfaceType == 1) {
            int d = (this->mPos.y) - (this->mProbedGroundY);
            if (d < 0) {
                d = -d;
            }
            if (d < 0x2000) {
                if ((r = this->TryEnterBurnLavaState()) != 0) {
                    return r;
                }
            }
        }
        if ((r = this->UpdateQuicksand()) != 0) {
            return r;
        }
    }
    if ((r = this->CheckWaterEntry(this->mWaterSurfaceY)) != 0) {
        return r;
    }
    if ((r = TryGrabLedgeBehind()) != 0) {
        return r;
    }
    return this->FloorIsSlippery();
}

/* In sublevels 0xc and 0x2e switches the sub sound by mGroundSoundType and sets
 * mGroundSubSoundActive. Called from UpdateGroundCollision. */
void daPly_c::UpdateGroundSubSound() {
    unsigned int a1, a2;
    int fx;
    if (gCurrentSublevel != 0xc && gCurrentSublevel != 0x2e)
        return;
    switch (mGroundSoundType) {
    case 0xa:
        a1 = 0x2d;
        a2 = 0x28;
        fx = (gSubVolume >> 12 > 0x28) ? 0x8b33 : 0xd1e;
        mGroundSubSoundActive = 1;
        break;
    case 0xb:
        mGroundSubSoundActive = 1;
        a1 = 0;
        a2 = 0x7f;
        fx = 0x8b33;
        break;
    default:
        fx = 0x1451;
        a1 = 0x7f;
        a2 = 0;
        break;
    }
    if (mGroundSubSoundActive == 0)
        return;
    if (Sound::PlaySub(0x35, a1, a2, fx, 0) == 0)
        return;
    if (mGroundSoundType == 0xa) return;
    if (mGroundSoundType != 0xb)
        mGroundSubSoundActive = 0;
}

/* While more than 0x64000 below mToxicSurfaceY, hurts the player on a timer and plays the
 * low-health warning loop at health 2 or less. Called from ProbeSurfaces. */
void daPly_c::UpdateToxicDamage() {
    typedef unsigned char u8;
    if (mIsMetal != 0) return;
    {
        int lim = mToxicSurfaceY;
        if (lim != (int)0x80000000 && this->mPos.y < lim - 0x64000) {
            if (!IsVulnerable())
                return;
            if (mIsAirborne != 0)
                return;
            if (this->GetHealth() <= 2)
                mSurfaceSoundHandle =
                    Sound::PlayLong(mSurfaceSoundHandle, 2, 0x27, mCamSpacePos, 0);
            if (mDamageTickTimer != 0) {
                mDamageTickTimer--;
                return;
            }
            {
                Vector3 v;
                v.x = this->mPos.x;
                v.y = this->mPos.y;
                v.z = this->mPos.z;
                if (!this->Hurt(v, 0, 0, 1, 0, 0))
                    return;
            }
            Sound::PlayCharVoice(mCharacter, 6, mCamSpacePos);
            if (TakeDamage(0x100, 0) != 0 && this->GetHealth() == 0)
                Die(5);
            mDamageTickTimer = 64;
            return;
        }
    }
    mDamageTickTimer = 0;
}

/* Resets mProbedGroundY, mGroundY and mWaterSurfaceY, casts the ground probe from 0xa0000
 * above the player and the water and toxic probe from 0x12c000 above, then runs
 * UpdateToxicDamage. Called from UpdateGroundCollision and SnapToFloor. */
void daPly_c::ProbeSurfaces() {
    dBgCh_Gnd rg;
    Vector3 pos;
    int savedY;

    savedY = 0x80000000;
    if (Unk_020c9e5c(7) || Unk_020c9e5c(0xa) || Unk_020c9e5c(0xb) || Unk_020c9e5c(0xe))
        savedY = mPos.y;
    mProbedGroundY = 0x80000000;
    mGroundY = mProbedGroundY;
    mWaterSurfaceY = 0x80000000;
    {
        int t = mPos.y + 0xa0000;
        if (t >= mToxicSurfaceY)
            mToxicSurfaceY = 0x80000000;
    }
    mProbedSurfaceType = 0;
    mSurfaceType = mProbedSurfaceType;
    mFloorClass = 0;
    {
        int z = mPos.z;
        int y = mPos.y + 0xa0000;
        int x = mPos.x;
        pos.x = x;
        pos.y = y;
        pos.z = z;
    }
    rg.SetObjAndPos(pos, this);
    if (rg.DetectClsn()) {
        {
            dBgPi floor(rg);
            SetFloorSurfaceInfo(floor);
        }
        mProbedGroundY = rg.clsnY;
        mGroundY = mProbedGroundY;
        mProbedSurfaceType = mSurfaceType;
    }

    pos.y = mPos.y + 0x12c000;
    rg.StartDetectingWater();
    rg.StartDetectingToxic();
    rg.StopDetectingOrdinary();
    rg.SetObjAndPos(pos, this);
    if (rg.DetectClsn()) {
        if (SurfaceInfo_TestFlag0x20((int *)&rg.surface) != 0) {
            mWaterSurfaceY = rg.clsnY;
            gWaterHeight = mWaterSurfaceY;
        }
        if (func_02037e20((int *)&rg.surface) != 0) {
            mToxicSurfaceY = rg.clsnY;
        }
    }

    mStateFlags &= ~1;
    mStateFlags &= ~0x10;
    UpdateToxicDamage();

    if (savedY != (int)0x80000000)
        mGroundY = savedY;
}

void daPly_c::SetFloorSurfaceInfo(const dBgPi &hit) {
    Vector3 v;
    mFloorPathID = hit.surface.clps.GetPathID();
    mSurfaceType = hit.surface.clps.GetSurfaceType();
    mFloorCameraBehavior = hit.surface.clps.GetCameraBehavior();
    mFloorViewID = hit.surface.clps.GetViewID();
    mGroundSoundType = hit.surface.clps.GetSoundType();
    if (mFloorClass == 1)
        return;
    mFloorClass = hit.surface.clps.GetFloorClass();
    hit.surface.CopyNormalTo(v);
    mFloorNormal.x = v.x;
    mFloorNormal.y = v.y;
    mFloorNormal.z = v.z;
    mFloorAngle = cstd::atan2(mFloorNormal.x, mFloorNormal.z);
}

/* Samples the ground 5 units ahead of and behind the player along mPrevAngle.y + angle and
 * returns the atan2 of the height difference over 0xa000. Called from TiltToFloor. */
int daPly_c::GetSlopeAngle(int angle) {
    Vector3 v1;
    Vector3 v2;
    int idx = (unsigned short)(short)(mPrevAngle.y + angle);
    int y1 = mPos.y;
    int y2 = y1;
    idx >>= 4;
    short dx = FX_SinCosTable_[idx * 2];
    short dy = FX_SinCosTable_[idx * 2 + 1];
    int ox = dx * 5;
    int oy = dy * 5;
    dBgCh_Gnd rg;
    {
        int z = mPos.z + oy;
        int y = mPos.y + 0x64000;
        int x = mPos.x + ox;
        v1.x = x;
        v1.y = y;
        v1.z = z;
    }
    rg.SetObjAndPos(v1, this);
    if (rg.DetectClsn()) y1 = rg.clsnY;
    {
        int z = mPos.z - oy;
        int x = mPos.x - ox;
        int y = mPos.y + 0x64000;
        v2.x = x;
        v2.y = y;
        v2.z = z;
    }
    rg.SetObjAndPos(v2, this);
    if (rg.DetectClsn()) y2 = rg.clsnY;
    {
        int r = cstd::atan2(y1 - y2, 0xa000);
        return r;
    }
}

/* On the ground, tilts mAngle.x/z to the floor normal through GetSlopeAngle, scaled by
 * speed when p1 is set. */
void daPly_c::TiltToFloor(int p1) {
    if (mIsAirborne != 0)
        return;
    if (mFloorNormal.y == 0)
        return;
    {
        int a = GetSlopeAngle(0);
        int idx = (unsigned short)a >> 4;
        int sinv = FX_SinCosTable_[idx * 2 + 1];
        int nx = mFloorNormal.x;
        int nz = mFloorNormal.z;
        Vector3 v;
        v.x = nx;
        v.y = sinv;
        v.z = nz;
        mAngle.x = func_02010844(&v, mAngle.y);
        mAngle.z = func_02010844(&v, (short)(mAngle.y - 0x4000));
    }
    if (p1 == 0) return;
    {
        int r0v = ScaleByCharFactor(0x28000);
        int divr = (mHorzSpeed << 12) / r0v;
        mAngle.x = (short)FX_MUL(mAngle.x, divr);
        mAngle.z = (short)FX_MUL(mAngle.z, divr);
    }
}

/* Casts a line dist ahead at the given height and returns 1 only for a vertical wall (normal
 * y 0). Called from TryEnterOnWall, TryEnterWallSlide, St_Jump_Init and St_Throw_Main. */
int daPly_c::IsWallAhead(int dist, int height) {
    int angle = (unsigned short)mAngle.y;
    dBgCh_Lin line;
    int k = angle >> 4;
    int cs = FX_SinCosTable_[k * 2];
    int sn = FX_SinCosTable_[k * 2 + 1];
    Vector3 v1(this->mPos.x, this->mPos.y + (height << 12), this->mPos.z);
    Vector3 v2(dist * cs + this->mPos.x, this->mPos.y + (height << 12), dist * sn + this->mPos.z);
    Vector3 nrm;
    line.SetObjAndLine(v1, v2, this);
    if (!line.DetectClsn()) {
        return 0;
    }
    line.surface.CopyNormalTo(nrm);
    if (nrm.y != 0) {
        return 0;
    }
    return 1;
}

/* On the ground, facing a wall within AngleDiff 0x4000, from St_Walk or St_OnWall: sets the
 * step from the angle and enters St_OnWall. Called from CheckWallHit. */
int daPly_c::TryEnterOnWall(int ang) {
    extern ControllerInput data_0209f498[];
    int d;
    int a = ang;

    if (this->mIsAirborne != 0) return 0;
    if (this->ShouldBeginSliding() != 0) {
        this->BeginSliding(3);
        return 0;
    }
    if (!this->IsState(data_ov002_0211013c)) {
        if (!this->IsState(data_ov002_0211043c)) return 0;
    }
    if (this->IsWallAhead(0x50, 0x32) == 0)
        return 0;

    a = (int)(a + 0x8000);
    d = AngleDiff(this->mDesiredAngleY, (s16)a);
    if (d < 0x4000) {
        if (d < 0x1555) {
            if (this->IsState(data_ov002_0211043c)) {
                if (this->mStateStep == 2) return 0;
            }
            if (data_0209f498[gActivePlayerSlot].mag == 0)
                return 0;
            this->mStateStep = 2;
        } else {
            if (this->IsState(data_ov002_0211043c)) {
                if (this->mStateStep != 2) return 0;
            }
            this->mStateStep = 0;
            if ((s16)a == (s16)(this->mAngle.y + d)) {
                this->mStateStep = 1;
            }
        }
        mAngle.y = a;
        this->ChangeState(data_ov002_0211043c);
        return 1;
    }
    return 0;
}

/* Airborne and moving horizontally at 0x3000 or more without rising: Mario (param1 0) enters
 * St_WallSlide when a wall is ahead, other characters bounce back into St_Fall. Called from
 * CheckWallHit. */
int daPly_c::TryEnterWallSlide(int arg) {
    int a;
    int p;

    if ((u16)(this->mStateFlags & 0x200) || !this->mIsAirborne || (this)->IsHangingFromCeiling() ||
        this->mIsMega || IsFlying() || this->mEatingPlayer || this->mIsUnderwater)
        return 0;

    if (AngleDiff(arg, this->mPrevAngle.y) < 0x6000)
        return 0;

    if (this->IsState(data_ov002_02110694) || mIsTakingDamage || this->mIsNoControl)
        return 0;

    if (this->mHorzSpeed < 0x3000)
        return 0;

    if (this->mSpeed.y > 0)
        return 0;

    a = arg + 0x8000;
    p = this->mPrevAngle.y;
    this->mAngleYSpeed = (s16)(p - (s16)(p - a) * 2);
    this->mAngle.y = (s16)a;
    this->mPrevAngle.y = this->mAngle.y;

    if (param1 == 0) {
        if (this->IsWallAhead(0x3c, 0x78))
            this->ChangeState(data_ov002_021103ac);
    } else {
        if (this->IsWallAhead(0x64, 0x96)) {
            this->mHorzSpeed = -0x12000;
            this->ChangeState(data_ov002_021101b4);
        } else {
            this->mHorzSpeed = 0;
        }
    }
    return 1;
}

extern "C" {
int ReflectOffWall(daPly_c *p, int x) {
    p->mPrevAngle.y = (short)((x << 1) - p->mPrevAngle.y + 0x8000);
    p->mHorzSpeed = FX_MUL(p->mHorzSpeed, 0xe00);
    if (p->mHorzSpeed < 0x4000)
        p->mHorzSpeed = 0x4000;
    return 1;
}
}

/* Flips the heading away from the wall, enters St_Hurt with no damage and spawns
 * kPtclWallBonk. Called from TryWallBonk, St_Shell_Main and St_Cannon_Main. */
void daPly_c::StartWallBonk(int dmg) {
    typedef int Fx12;
    Vector3 out;
    Vector3 offset;
    Vector3_16 vec;

    Sound::PlayBank0(0x13, mCamSpacePos);
    mAngle.y = mPrevAngle.y;
    mAngle.z = 0;
    mAngle.x = mAngle.z;
    mStateStep = 0;
    if (mIsAirborne) {
        mStateStep += 2;
    }
    mAngle.y = (short)(dmg * 2 - mAngle.y);
    mPrevAngle.y = (short)(mAngle.y + 0x8000);
    mHorzSpeed = 0xa000;
    mStateStep |= 0x20;
    mHurtDamage = 0;
    this->ChangeState(data_ov002_02110094);

    offset.x = 0;
    offset.y = 0x32000;
    offset.z = 0x28000;
    Vec3_RotateYAndTranslate(&out, &mPos, (short)(dmg + 0x8000), &offset);

    {
        int idx = ((unsigned short)dmg >> 4);
        vec.x = FX_SinCosTable_[idx * 2];
        vec.z = FX_SinCosTable_[idx * 2 + 1];
        vec.y = 0;
        Particle::System::New(0, kPtclWallBonk, out.x, out.y, out.z, (const Vector3_16f *)(&vec),
                              0);
    }
    TakeDamage(0, 1);
}

/* Dive, stomach slide, butt slide, long jump, fly and cannon-launch states hitting a wall
 * above speed 0x10000 call StartWallBonk; on a slide-type 1 floor it reflects the heading
 * instead (ReflectOffWall). Called from CheckWallHit. */
int daPly_c::TryWallBonk(int arg) {
    if (this->mSlideType == 1)
        return ReflectOffWall(this, arg);

    if (this->mIsNoControl)
        return 0;

    if (this->IsState(data_ov002_021105bc) || this->IsState(data_ov002_0211031c) ||
        this->IsState(data_ov002_02110334) || this->IsState(data_ov002_0211055c) ||
        this->IsBeingShotOutOfCannon() || this->IsState(data_ov002_02110214)) {
        if (this->mHorzSpeed <= 0x10000)
            return 0;

        if (this->IsBeingShotOutOfCannon())
            ((BgChEvt *)&mMeshClsn)->NotifyWallHitByCannonBlastedChar(this);
    } else {
        return 0;
    }

    this->StartWallBonk(arg);
    return 1;
}

/* The wall-contact dispatcher: TryWallBonk, then TryEnterWallSlide, then TryEnterOnWall.
 * Called from UpdateMeshCollision. */
int daPly_c::CheckWallHit() {
    int ang;
    if (this->mIsUnderwater || this->mIsBalloon)
        return 0;
    if (this->mWallNormal.y)
        return 0;
    if (mClimbClsn || mIsTakingDamage)
        return 0;
    ang = cstd::atan2(this->mWallNormal.x, this->mWallNormal.z);
    if (AngleDiff(ang, this->mPrevAngle.y) < 0x6000)
        return 0;
    if (this->TryWallBonk(ang))
        return 1;
    if (IsHoldingObject(this) || IsRidingShell(this))
        return 0;
    if (this->TryEnterWallSlide(ang))
        return 1;
    return this->TryEnterOnWall(ang);
}

/* Casts a line between the two points and, when it hits a floor of class 1, moves the player
 * to the hit and sets mSnapToFloor. Called from SnapToFloor. */
int daPly_c::SnapToFloorAlongLine(Vector3 *p1, Vector3 *p2) {
    dBgCh_Lin line;
    line.SetObjAndLine(*p1, *p2, this);
    if (line.DetectClsn()) {
        if (line.surface.clps.GetFloorClass() == 1) {
            ::Vector3 clsnPos = line.GetClsnPos();
            mPos.x = clsnPos.x;
            mPos.y = clsnPos.y;
            mPos.z = clsnPos.z;
            mSnapToFloor = 1;
            return 1;
        }
    }
    return 0;
}

/* Keeps the player glued to a class-1 floor as he walks over its edge: snaps within 0xc8000,
 * otherwise probes behind him with SnapToFloorAlongLine. Called from UpdateGroundCollision. */
int daPly_c::SnapToFloor() {
    Vector3 halfStep;
    Vector3 pos;
    u8 f70f;
    s32 p60;
    s32 d;
    s32 p644;
    s32 xx;
    s32 zz;
    int idx;

    f70f = mSnapToFloor;

    if (mGroundY == (s32)0x80000000) {
        if (f70f == 0)
            return 0;

        VEC_Subtract(&mPos, &mPreClsnPos, &halfStep);
        halfStep.x >>= 1;
        halfStep.y >>= 1;
        halfStep.z >>= 1;
        VEC_Add(&mPreClsnPos, &halfStep, &mPos);
        ProbeSurfaces();

        if (mGroundY == (s32)0x80000000)
            return 0;
    }

    if (mWaterSurfaceY != (s32)0x80000000)
        return 0;

    if (this->IsState(data_ov002_0211013c) || this->IsState(data_ov002_02110184) || this->IsState(data_ov002_02110304) || (this->IsState(data_ov002_02110364) && (this->IsAnim(0x33) | this->IsAnim(0x87)) == 0) || this->IsState(data_ov002_021104e4) || this->IsState(data_ov002_02110514) || this->IsState(data_ov002_021100dc))
    {
        if (mFloorClass == 1 && mFloorNormal.y < 0xfff) {
            p644 = mGroundY;
            p60 = this->mPos.y;
            d = p60 - p644;
            if (d < 0) d = -d;
            if (d < 0xc8000) {
                this->mPos.y = p644;
                mSnapToFloor = 1;
                return 1;
            }

            if (f70f == 0) {
                idx = (u16)(s16)(this->mPrevAngle.y + 0x8000) >> 4;
                zz = FX_SinCosTable_[idx * 2 + 1] * 0x50 + this->mPos.z;
                xx = FX_SinCosTable_[idx * 2] * 0x50 + this->mPos.x;
                pos.x = xx;
                pos.y = p60;
                pos.z = zz;
                if (SnapToFloorAlongLine(&mPos, &pos))
                    return 1;
            }
        }

        if (f70f == 1) {
            d = this->mPos.y - mGroundY;
            if (d < 0) d = -d;
            if (d < 0xc8000)
                this->mPos.y = mGroundY;
        }
    }

    mSnapToFloor = 0;
    return 0;
}

/* Runs the player's mMeshClsn (water detection, vanish-surface handling, floor results),
 * then TryGrabLedge and CheckWallHit. Called from UpdateGroundCollision. */
void daPly_c::UpdateMeshCollision(int arg1) {
    int ret;
    Vector3 v;
    Vector3 wn;
    dBgPi *fr;

    func_02037318(&mMeshClsn);
    mMeshClsn.StopDetectingWater();

    if (IsRidingShell(this) || mDetectWater || mIsBalloon)
        mMeshClsn.StartDetectingWater();

    mMeshClsn.StopIgnoringVanishSurfaces();

    if (mIsVanish)
        mMeshClsn.StartIgnoringVanishSurfaces();

    mMeshClsn.ClearFlag200();

    if (mIsMega)
        mMeshClsn.SetFlag200();

    mMeshClsn.StopIgnoringType14Walls();

    if (IsState(data_ov002_02110514))
        mMeshClsn.StartIgnoringType14Walls();

    mMeshClsn.ClearFlag400();

    if (IsRidingShell(this))
        mMeshClsn.SetFlag400();

    mMeshClsn.ClearLimMovFlag();

    if (IsState(data_ov002_021100f4) && mSpeed.y > 0)
        mMeshClsn.SetLimMovFlag();

    mMeshClsn.ClearFlag800();

    if (IsState(data_ov002_021102ec))
        mMeshClsn.SetFlag800();

    func_020383e4(&mMeshClsn);

    if (mIsMega)
        ((BgChEvt *)&mMeshClsn)->NotifyHitByMegaChar(this);

    if (mSpeed.y > 0x1e000)
        mMeshClsn.ClearGroundFlag();

    if (mMeshClsn.IsOnGround())
        mClsnFlags |= 1;

    if (mMeshClsn.IsOnWall())
        mClsnFlags |= 2;

    if (func_02035638(&mMeshClsn))
        mClsnFlags |= 4;

    if (mIsUnderwater == 0)
        mMeshClsn.func_020371fc();

    if (mClsnFlags & 1) {
        fr = mMeshClsn.GetFloorResult();
        {
            dBgPi floor(*fr);
            SetFloorSurfaceInfo(floor);
        }

        mGroundY = mPos.y;
        ret = fr->surface.clps.GetFloorClass();

        if (mIsUnderwater == 0 && ret != 1) {
            fr->surface.CopyNormalTo(v);
            if (v.y != 0) {
                int t = FX_Div(FX_MUL(v.x, mSpeed.x) + FX_MUL(v.z, mSpeed.z), v.y);
                t = -(t + 0x8000);
                if (t < 0)
                    mSpeed.y = t;
            }
        }
        mIsAirborne = 0;
        mIsInAirState = 0;
    } else {
        if (mMeshClsn.TestLeftGroundFlag())
            mPeakY = mPos.y;
        mIsAirborne = 1;
        mLandSoundPlayed = 0;
        if (func_02035638(&mMeshClsn) && mSpeed.y > 0)
            mSpeed.y = -0x1000;
        CheckCeilingHit();
    }

    if (arg1 != 0) {
        mClsnFlags |= 1;
        mIsAirborne = 0;
        mIsInAirState = 0;
    }

    if ((mClsnFlags & 2) == 0)
        return;

    mMeshClsn.GetWallResult()->surface.CopyNormalTo(wn);
    mWallNormal.x = wn.x;
    mWallNormal.y = wn.y;
    mWallNormal.z = wn.z;

    if (mIsUnderwater == 0) {
        mPos.x -= mWallNormal.x * 2;
        mPos.z -= mWallNormal.z * 2;
    }

    if (TryGrabLedge() != 0)
        return;
    if (CheckWallHit() != 0)
        return;
}

/* Luigi (param1 1), not Mega: at run speed in St_Walk, or in St_Fall within 0x64000 of the
 * peak, arms mQuicksandRunTimer 30, which makes UpdateQuicksand skip sinking. */
void daPly_c::ArmQuicksandRunTimer() {
    if (param1 != 1)
        return;
    if (this->mIsMega != 0) return;
    unsigned char flags = mQuicksandRunFlags;
    if ((flags & 1) && !(flags & 0x80)) {
        if (this->mHorzSpeed >= ScaleByCharFactor(0x28000)) {
            if (this->IsState(data_ov002_0211013c)) {
                mQuicksandRunTimer = 30;
            } else if (this->IsState(data_ov002_021101b4) && this->mSpeed.y < 0 &&
                       (this->mPeakY - this->mPos.y) < 0x64000) {
                mQuicksandRunTimer = 30;
            }
        }
        mQuicksandRunFlags = 0x80;
    } else if (flags & 0x80) {
        if (mMeshClsn.IsOnGround()) {
            int r = mMeshClsn.GetFloorResult()->surface.clps.GetSurfaceType();
            if (r >= 6 && r <= 9) return;
            mQuicksandRunFlags = 0;
            mQuicksandRunTimer = 0;
        } else {
            mQuicksandRunFlags = 0;
            mQuicksandRunTimer = 0;
        }
    }
}

/* Luigi (param1 1), not Mega: arms mWaterRunTimer (0x3c or 0x1e) while he runs on a water
 * floor and latches mWaterRunLatch. */
void daPly_c::ArmWaterRunTimer() {
    Vector3 v;

    if (param1 != 1)
        return;
    if (mIsMega != 0)
        return;

    if (mWaterRunLatch == 0) {
        int limit;

        if (!mMeshClsn.IsOnGround())
            return;
        if (!SurfaceInfo_TestFlag0x20((int *)&mMeshClsn.GetFloorResult()->surface.clps))
            return;

        limit = ScaleByCharFactor(0x20000);
        if (mHorzSpeed >= limit)
            mWaterRunTimer = 60;
        else
            mWaterRunTimer = 30;
        mWaterRunLatch = 1;
        return;
    }

    if (mWaterRunTimer != 0) {
        // combining the ground tests with || reorders 73 words from +0xd4
        if (!mMeshClsn.IsOnGround())
            goto clear_timer;
        if (!SurfaceInfo_TestFlag0x20((int *)&mMeshClsn.GetFloorResult()->surface.clps))
            goto clear_timer;

        mIsInShallowWater = 1;

        if (mWaterRunTimer == 0 || mHorzSpeed < 0x1000) {
            mWaterRunTimer = 0;
            mPos.y += mModelOffsetY;
            if (mPos.y < mGroundY)
                mPos.y = mGroundY;
            return;
        }

        int limit2 = ScaleByCharFactor(0x28000);

        if (mHorzSpeed < limit2) {
            if (mWaterRunTimer >= 30)
                mWaterRunTimer = 30;
        }

        mFloorNormal.z = 0;
        {
            int t = mFloorNormal.z;
            mFloorNormal.x = t;
            mFloorNormal.y = 0x1000;
        }

        {
            int yy = mPos.y;
            int zz = mPos.z;
            int xx = mPos.x;
            int yy2 = yy + 0x64000;
            v.x = xx;
            v.y = yy2;
            v.z = zz;
        }

        {
            dBgCh_Gnd rg;
            rg.SetObjAndPos(v, this);

            if (rg.DetectClsn() != 0) {
                mGroundY = rg.clsnY;
                if (mPos.y + mModelOffsetY < rg.clsnY)
                    mWaterRunTimer = 0;
            }
        }
        return;

    clear_timer:
        mWaterRunTimer = 0;
        return;
    }

    mDetectWater = 0;
    if (!mMeshClsn.IsOnGround())
        return;
    if (SurfaceInfo_TestFlag0x20((int *)&mMeshClsn.GetFloorResult()->surface.clps) != 0)
        return;
    if (mIsInShallowWater != 0)
        return;

    if (IsState(data_ov002_0211013c)) {
        mWaterRunLatch = 0;
        mDetectWater = 1;
    }
    return;
}

/* The whole ground step: ProbeSurfaces, slide type, SnapToFloor, UpdateMeshCollision,
 * UpdateGroundSubSound, CheckGroundEvents, CheckFellOutOfWorld, TryEnterSquishState,
 * CheckHazardSurfaces and the two run timers. */
void daPly_c::UpdateGroundCollision() {
    ProbeSurfaces();
    mClsnFlags = 0;
    if (mSkipGroundUpdate != 0)
        return;
    mSlideType = 0;
    if (mFloorClass == 5)
        mSlideType = 1;
    if (SnapToFloor() == 0) {
        func_02035798(&mMeshClsn, 0x1000);
        UpdateMeshCollision(0);
    } else {
        func_02035798(&mMeshClsn, 0);
        UpdateMeshCollision(1);
    }
    UpdateGroundSubSound();
    CheckGroundEvents();
    CheckFellOutOfWorld();
    TryEnterSquishState();
    ((BgChEvt *)&mMeshClsn)->CheckHazardSurfaces(this);
    ArmWaterRunTimer();
    ArmQuicksandRunTimer();
}

void daPly_c::CheckWarpRequest() {
    unsigned char w = IsPlayerWarping(mPlayerNo);
    if (w == 0)
        return;
    if (!this->IsState(daPly_c::ST_WAIT)) {
        ClearPlayerWarp(mPlayerNo);
        return;
    }
  mTeleportId = w;
  unsigned short *p = &this->mStateFlags;
  *p |= 8;
}

/* Warping is allowed from exactly two states. One of them is now spelt as the
 * static member it is -- daPly_c::ST_WAIT, which the compiler mangles for us --
 * instead of a hand-written extern. The other is
 * still reached by its ov002 address; it has no recovered name yet.
 *
 * The file's own `struct State;` stand-in is gone with it: IsState really
 * takes a daPly_c::State&, which is what its mangling says, and the local
 * forward declaration only ever existed to give the extern something to point
 * at.
 */
extern "C" {
extern daPly_c::State data_ov002_021102a4;
}

int daPly_c::CanWarp() {

    if (this->IsState(ST_WAIT) || this->IsState(data_ov002_021102a4))
        return 1;
    return 0;
}

int daPly_c::IsInAir() {
    if (mIsAirborne)
        return mIsInAirState != 0;
    return 0;
}

void daPly_c::PlayLandingSoundOnce() {
    if (this->mLandSoundPlayed)
        return;
    this->mLandSoundPlayed = 1;
    if (this->mIsMetal) {
        Sound::PlayBank0(0xa1, mCamSpacePos);
        return;
    }
    if (this->mIsMega) {
        Sound::PlayBank0(0xd2, mCamSpacePos);
        return;
    }
    Sound::PlayBank0(this->mGroundSoundType + 0x40, mCamSpacePos);
}

/* The states of Super Mario 64's spline animation. The ends of a path
   take clamped variants of the B-spline basis. */
#define CURVE_BEGIN_1 1
#define CURVE_BEGIN_2 2
#define CURVE_MIDDLE 3
#define CURVE_END_1 4
#define CURVE_END_2 5

/* SM64's anim_spline_poll: blend the current four keyframes into out,
   advance, and return 1 once the path has run out. */
int daPly_c::AnimSplinePoll(int *out) {
    fx32 weights[4];
    int i;
    int ret;
    EndingFlyPoint *row;

    ret = 0;
    out[0] = 0;
    out[1] = 0;
    out[2] = 0;
    SplineGetWeights(weights);

    row = &gJumboStarKeyframes[mSplineKeyframe];
    for (i = 0; i < 4; i++) {
        out[0] += weights[i] * row[i].x;
        out[1] += weights[i] * row[i].y;
        out[2] += weights[i] * row[i].z;
    }

    mSplineKeyframeFraction += (row[0].speed << 12) / 1000;
    if (mSplineKeyframeFraction >= 0x1000) {
        mSplineKeyframe++;
        mSplineKeyframeFraction -= 0x1000;
        switch (mSplineState) {
        case CURVE_END_2:
            ret = 1;
            break;
        case CURVE_MIDDLE:
            if (gJumboStarKeyframes[mSplineKeyframe + 2].speed == 0) {
                mSplineState = CURVE_END_1;
            }
            break;
        default:
            mSplineState++;
            break;
        }
    }
    return ret;
}

/* SM64's anim_spline_init. The keyframes are always gJumboStarKeyframes. */
void daPly_c::AnimSplineInit() {
    mSplineKeyframe = 0;
    mSplineKeyframeFraction = 0;
    mSplineState = CURVE_BEGIN_1;
}

extern "C" {
static inline int FX(int a, int b) {
    return FX_MUL((a), (b));
}
}

/* SM64's spline_get_weights: the uniform cubic B-spline basis at
   mSplineKeyframeFraction, four weights for the four keyframes
   AnimSplinePoll blends; mSplineState picks the clamped-end variant. The
   caller passes a fx32[4]. */
void daPly_c::SplineGetWeights(fx32 *out) {
    int t = mSplineKeyframeFraction;
    int u = 0x1000 - t;
    int u2 = FX(u, u);
    int u3 = FX(u2, u);
    int t2 = FX(t, t);
    int t3 = FX(t2, t);

    switch (mSplineState) {
    case 0: break;
    case CURVE_BEGIN_1: {
        int a = FX(t, 0x3000);
        int b = FX(t3, 0x1c00);
        int c = FX(t2, 0x4800);
        out[0] = u3;
        out[1] = a + (b - c);
        out[2] = FX(t2, 0x1800) - FX(t3, 0xeaa);
        out[3] = FX(t3, 0x2aa);
        break;
    }
    case CURVE_BEGIN_2: {
        out[0] = FX(u3, 0x400);
        out[1] = FX(t, 0x400) + (FX(t3, 0x955) - FX(t2, 0x1400)) + 0x955;
        out[2] = FX(t, 0x800) + (FX(t2, 0x800) - FX(t3, 0x800)) + 0x2aa;
        out[3] = FX(t3, 0x2aa);
        break;
    }
    case CURVE_MIDDLE: {
        out[0] = FX(u3, 0x2aa);
        out[1] = FX(t3, 0x800) - t2 + 0xaaa;
        out[2] = FX(t, 0x800) + (FX(t2, 0x800) - FX(t3, 0x800)) + 0x2aa;
        out[3] = FX(t3, 0x2aa);
        break;
    }
    case CURVE_END_1: {
        out[0] = FX(u3, 0x2aa);
        out[1] = FX(u, 0x800) + (FX(u2, 0x800) - FX(u3, 0x800)) + 0x2aa;
        out[2] = FX(u, 0x400) + (FX(u3, 0x955) - FX(u2, 0x1400)) + 0x955;
        out[3] = FX(t3, 0x400);
        break;
    }
    case CURVE_END_2: {
        out[0] = FX(u3, 0x2aa);
        out[1] = FX(u2, 0x1800) - FX(u3, 0xeaa);
        out[2] = FX(u, 0x3000) + (FX(u3, 0x1c00) - FX(u2, 0x4800));
        out[3] = t3;
        break;
    }
    }
}

/* Transforms body bone 8 by the offset and starts kPtclJumboStarFlyA/B there. Called from
 * JumboStarCutsceneFlying and JumboStarCutsceneTakingOff. */
void daPly_c::SpawnJumboStarFlyParticles(const Vector3 *offset) {
    unsigned int id = this->GetBodyModelID(param1 & 0xff, 0);
    Matrix4x3 *bone = &mModels.mBodyModels[id]->data.transforms[8];
    unsigned int id2 = this->GetBodyModelID(param1 & 0xff, 0);
    Vector3 v;
    Vector3 s;
    MTX_MultVec43(&bone->t, &mModels.mBodyModels[id2]->mat4x3, &v);
    Vec3_MulScalar(&s, &v, 0x8000);
    v = s;
    Vec3_RotateYAndTranslate(&v, &v, this->mAngle.y, offset);
    mParticle1 = Particle::System::New(mParticle1, kPtclJumboStarFlyA, v.x, v.y, v.z, 0, 0);
    mParticle2 = Particle::System::New(mParticle2, kPtclJumboStarFlyB, v.x, v.y, v.z, 0, 0);
}

void daPly_c::JumboStarCutsceneFlying() {
    Vector3 startOffset, splinePos, delta, particleOffset;
    int hlen;
    int ang;
    unsigned char *p;

    startOffset.x = 0;
    startOffset.y = 0;
    startOffset.z = 0x60000;
    particleOffset.x = 0;
    particleOffset.y = 0;
    particleOffset.z = 0x60000;
    SpawnJumboStarFlyParticles(&particleOffset);
    splinePos.x = 0;
    splinePos.y = 0;
    splinePos.z = 0;
    switch (mStateWork) {
    case 0:
        this->SetAnim(0xc1, 0, 0x1000, 0);
        mRootMotionMode = 0;
        AnimSplineInit();
        mModelOffsetY = -0x20000;
        p = &this->mStateWork;
        *p = *p + 1;
        /* fallthrough */
    case 1:
        if (AnimSplinePoll((int *)&splinePos) != 0) {
            p = &this->mStateWork;
            *p = *p + 1;
            return;
        }
        delta.x = splinePos.x - this->mPos.x;
        delta.y = splinePos.y - this->mPos.y;
        delta.z = splinePos.z - this->mPos.z;
        hlen = Vec3_HorzLen(&delta);
        ang = cstd::atan2(delta.x, delta.z);
        this->mPos.x = splinePos.x;
        this->mPos.y = splinePos.y;
        this->mPos.z = splinePos.z;
        if ((delta.x | delta.z) == 0) {
            this->mAngle.x = 0;
            this->mAngle.y = 0x7fff;
            return;
        }
        this->mAngle.x = -cstd::atan2(delta.y, hlen);
        ApproachLinear2(this->mAngle.z, 0x2000, 0x10);
        this->mAngle.y = ang;
        break;
    case 2:
        break;
    }
}

#undef LA

int daPly_c::JumboStarCutsceneTakingOff() {
    unsigned int r5;
    int id;

    if (mStateWork == 0) {
        mAttachOffsetY = 0;
        id = this->GetBodyModelID(param1 & 0xff, 0);
        if (mModels.mBodyModels[id]->WillHitFrame(0x5a)) {
            Particle::RunningSlidingDustAt(this->mPos.x, this->mPos.y, this->mPos.z);
            Sound::PlayCharVoice(mCharacter, 0, mCamSpacePos);
            mStateWork += 1;
        }
    } else {
        Vector3 startOffset, particleOffset;
        startOffset.x = 0;
        startOffset.y = 0;
        startOffset.z = 0;
        particleOffset.x = 0;
        particleOffset.y = 0;
        particleOffset.z = 0;
        SpawnJumboStarFlyParticles(&particleOffset);
        dExtFrameCtrl_c &anim = *mModels.mBodyModels[GetBodyModelID(param1 & 0xff, 0)];
        r5 = (unsigned int)(anim.currFrame << 4) >> 0x10;
        if (r5 == 0x6d || r5 == 0x8d) {
            Particle::RunningSlidingDustAt(this->mPos.x, this->mPos.y, this->mPos.z);
        }
        switch (r5) {
        case 0x77:
            Sound::PlayCharVoice(mCharacter, 2, mCamSpacePos);
            break;
        case 0x97:
            Sound::PlayCharVoice(mCharacter, 4, mCamSpacePos);
            break;
        }
        mAttachOffsetY -= 0x21000;
        if (this->FinishedAnim()) {
            AdvanceCutsceneStep();
            return 1;
        }
    }

    this->mPos.x = 0;
    this->mPos.z = mAttachOffsetY;
    AdvanceAnims();
    return 0;
}

void daPly_c::JumboStarCutsceneFalling() {
  if (mStateWork == 0){
    mHasWings = 1;
    mPowerupTimer = 1800;
    this->mPrevAngle.y = -0x8000;
    this->mAngle.y = this->mPrevAngle.y;
    this->mPos.z = 0;
    this->mPos.x = this->mPos.z;
    this->mHorzSpeed = 0;
    this->mVertAccel = -0x2000;
    if (mIsAirborne == 0){
        this->SetAnim(0x55, 0x40000000, 0x1000, 0);
        this->mStateWork += 1;
    }
  } else {
    if (this->FinishedAnim()){
        KuppaScript::StartEndingCutscene();
        AdvanceCutsceneStep();
        this->SetAnim(0xc0, 0x40000000, 0x1000, 0);
        mRootMotionMode = 3;
        mSkipGroundUpdate = 1;
        mIsBodyClsnEnabled = 0;
        this->mSpeed.y = 0;
        this->mVertAccel = 0;
        this->mPos.y = 0x15e000;
    }
  }
  AdvanceAnims();
}

void daPly_c::AdvanceCutsceneStep() {
    mStateStep = 0;
    mStateWork = mStateStep;
    (this->mStatePhase)++;
}

/* The per-tick handler for the ending flight,
 * dispatching on a phase counter at 0x6e6 to one of three ov002 workers.
 *
 * THE FALLTHROUGH IS DELIBERATE. Phase 1 runs its worker and, when that
 * returns non-zero, falls into phase 2's -- so the frame that finishes phase 1
 * also starts phase 2 rather than idling. Written as a `case 1:` with no
 * `break` on the non-zero path, which is what the ROM's branch structure does.
 *
 * St_EndingFly is Super Mario 64's ACT_JUMBO_STAR_CUTSCENE: the three
 * workers are the N64 decomp's jumbo_star_cutscene_falling, _taking_off and
 * _flying, and AdvanceCutsceneStep is its advance_cutscene_step. Their
 * bodies match statement for statement, in fixed point.
 *
 * This file carried the placeholder name func_ov002_020c3d1c until the symbol
 * was moved here from ov007, where it had been sitting on an unrelated 0x50
 * function that ov007 calls from 46 places. See the commit and daPly_c.h.
 */
int daPly_c::St_EndingFly_Main() {
    switch (mStatePhase) {
    case 0:
        JumboStarCutsceneFalling();
        break;
    case 1:
        if (JumboStarCutsceneTakingOff() == 0)
            break;
    case 2:
        JumboStarCutsceneFlying();
        break;
    }
    return 1;
}

int daPly_c::St_EndingFly_Init() {
    DisableInteraction();
    mIsControlDisabled = 1;
    mStatePhase = 0;
    mStateWork = mStatePhase;
    this->SetAnim(0x54, 0x40000000, 0x1000, 0);
    return 1;
}

void daPly_c::StartEndingFly() {
    this->ChangeState(data_ov002_0211058c);
}

int daPly_c::St_OpeningWakeUp_Main() {
    switch (mStateStep) {
    case 0:
        if (this->FinishedAnim()) {
            this->SetAnim(0xb4, 0, 0x1000, 0);
            mStateStep += 1;
        }
        break;
    case 1:
        break;
    case 2:
        if (this->FinishedAnim()) {
            this->SetAnim(0xb5, 0, 0x1000, 0);
            mStateStep += 1;
        }
        break;
    case 3:
        break;
    }
    AdvanceAnims();
    return 1;
}

void daPly_c::StartWalk() {
    this->ChangeState(data_ov002_0211013c);
}

int daPly_c::func_ov002_020c3ea0() {
    this->SetAnim(0xb3, 0x40000000, 0x1000, 0);
    mStateStep = 2;
    return 2;
}

int daPly_c::St_OpeningWakeUp_Init() {
    mSleepStage = 0;
    this->SetAnim(0xb2, 0x40000000, 0x1000, 0);
    mStateStep = 0;
    return 1;
}

extern "C" {
void func_ov002_020c3f18(daPly_c *player) {
    player->mStatePhase = 1;
    (player)->func_ov002_020d2e74();
}
}

void daPly_c::StartOpeningWakeUp() {
    this->ChangeState(data_ov002_02110544);
}

int daPly_c::St_Respawn_Main() {
    switch (mStateStep) {
    case 0: {
        u16 t = mStateTimer;
        if (t != 0) {
            if (t == 1) {
                mVertAccel = -0x4000;
                if (mPlayerNo == gLocalPlayerId) {
                    FUN_02029980();
                    mStateWaitTimer = 38;
                }
            }
        } else {
            if (mIsAirborne == 0) {
                this->SetAnim(0x55, 0x40000000, 0x1000, 0);
                mStateStep += 1;
            }
        }
        break;
    }
    case 1:
        if (this->FinishedAnim() != 0) {
            this->SetAnim(0x47, 0, 0x1000, 0);
            mStateStep += 1;
        }
        break;
    case 2:
        if (mStateWaitTimer == 0) {
            if (mPlayerNo == gLocalPlayerId) {
                FUN_02029934();
            }
            this->ChangeState(daPly_c::ST_WAIT);
        }
        break;
    }
    AdvanceAnims();
    return 1;
}

/* Restores the spawn point saved by daPly_c::InitResources, lifts the player
 * 0x3e8000 above it, re-seats the mesh collider at the new position, then
 * resets speed/angle state and starts the respawn animation.
 */

int daPly_c::St_Respawn_Init() {
    extern dCamera_c *gCamera;
    DisableInteraction();
    mPos = mSpawnPos;
    mPos.y += 0x3e8000;
    func_02035860(&mMeshClsn, &mPos);
    mPrevPos.x = mPos.x;
    mPrevPos.y = mPos.y;
    mPrevPos.z = mPos.z;
    mPrevAngle.y = mSpawnAngleY;
    mAngle.y = mPrevAngle.y;
    mIsBodyClsnEnabled = 1;
    mSkipGroundUpdate = 0;
    if (mPlayerNo == gLocalPlayerId) {
        gCamera->ResetCamera();
    }
    this->SetAnim(0x54, 0x40000000, 0x1000, 0);
    mStateStep = 0;
    mPeakY = mPos.y;
    mHorzSpeed = 0;
    mSpeed.y = mHorzSpeed;
    mVertAccel = 0;
    mStateTimer = 10;
    return 1;
}

int daPly_c::UpdateEvent() {
    extern dCamera_c *gCamera;
    extern int gNextActorUpdateMask;
    dCamera_c *p;

    if (mEventId == 0) {
        return 0;
    }

    p = gCamera;

    switch (mEventStep) {
    case 0:
        if (mEventId == 6) {
            mEventStep++;
        } else {
            if (mEventId < 7) {
                p->SetLookTargetState(mPlayerNo, 0);
            } else {
                p->SetFlag_3();
            }
            mEventStep++;
            if (mEventId >= 7) {
                break;
            }
            return 0;
        }
    case 1:
        mFlags |= 0x800000;
        gNextActorUpdateMask |= 0x800000;
        mEventWait = 10;
        mEventStep++;
        break;
    case 2:
        if (mEventWait != 0) {
            mEventWait--;
            break;
        }
        Message::OpenMessage(data_ov002_020ff26c[mEventId - 1]);
        if (mEventId == 6) {
            mAttachedActor = SpawnSoundObj(5);
        }
        mEventStep++;
        break;
    case 3:
        if (data_0209d660 != 0) {
            break;
        }
        mEventStep++;
        mFlags &= ~0x800000;
        gNextActorUpdateMask &= ~0x800000;
        if (mEventId >= 7) {
            p->mFlags &= ~8;
        }
        p->SetDefaultState(mPlayerNo);
        if (mEventId == 6) {
            daSoundObj_c *obj = (daSoundObj_c *)mAttachedActor;
            if (obj->mSoundID == 0x2a) {
                obj->mCounterLimit = 0;
            }
        }
        break;
    case 4:
        if (p->mFlags & 0x8000) {
            break;
        }
        mEventId = 0;
        mEventStep = 0;
        mFlags &= ~0x800000;
        gNextActorUpdateMask &= ~0x800000;
        break;
    }

    func_ov002_020e444c();
    return 1;
}

void daPly_c::StartEvent(unsigned int idx) {
    if (IsVsMode())
        return;
    switch (idx) {
    case 1:
        if (gSaveBlock.file.flags2 & 0x400)
            return;
        gSaveBlock.file.flags2 |= 0x400;
        break;
    case 2:
        if (gSaveBlock.file.flags2 & 0x800)
            return;
        gSaveBlock.file.flags2 |= 0x800;
        break;
    case 3:
        if (gSaveBlock.file.flags2 & 0x1000)
            return;
        gSaveBlock.file.flags2 |= 0x1000;
        break;
    case 4:
        if (gSaveBlock.file.flags2 & 0x2000)
            return;
        gSaveBlock.file.flags2 |= 0x2000;
        break;
    case 5:
        if (gSaveBlock.file.flags2 & 0x4000)
            return;
        gSaveBlock.file.flags2 |= 0x4000;
        break;
    case 6:
        if (gSaveBlock.file.flags2 & 0x10000000)
            return;
        gSaveBlock.file.flags2 |= 0x10000000;
        break;
    case 0:
        break;
    }
    mEventId = (unsigned char)idx;
    mEventStep = 0;
}

/* First-entry events of a level. Nothing outside VS before the intro is done, nothing once a
 * star of this level is collected; otherwise by sublevel it shows the one-time message 0x177
 * (with the Kuppa message BGM) or runs StartEvent(7..12). Returns 1 only when the message was
 * shown. Callers: FinishLevelEnter and the level-enter fly step. */
int daPly_c::TryStartLevelEntryEvent() {
    extern void func_02012694(unsigned int id, const Vector3 *v);
    Vector3 pos;
    int state;
    int r4val;

    r4val = -1;
    if (!IsVsMode() &&
        ((gSaveBlock.file.flags2 & FILE_FLAGS2_INTRO_DONE) == 0 || IsCastleFallCutsceneRunning()))
        return 0;

    if (SaveData::CountStarsCollectedInLevel(SublevelToLevel(gCurrentSublevel)) != 0) {
        return 0;
    }

    state = gCurrentSublevel;

    switch (state) {
    case 2:
        if ((gSaveBlock.file.flags2 & 0x200) == 0) {
            gSaveBlock.file.flags2 |= 0x200;
            /* First entry constructs it: guard, three stores, ~Vector3() registration. */
            static Vector3 sLevelIntroOff(0, 0x96000, 0x64000);
            Vec3_RotateYAndTranslate(&pos, &mPos, this->mAngle.y, &sLevelIntroOff);
            this->ShowMessage(*this, 0x177, &pos, 2, 2);
            daDoor_c::StartKuppaMsgBgm(0x1e);
            daDoor_c::UpdateKuppaMsgBgm();
            func_02012694(0xb8, &mCamSpacePos);
            mPlayMusicAfterTalk = 1;
            return 1;
        }
        break;
    case 6:
        r4val = 7;
        break;
    case 7:
        r4val = 8;
        break;
    case 10:
        if (gCurrentEntranceId == 0) {
            r4val = 9;
        }
        break;
    case 14:
        if (gCurrentEntranceId == 0) {
            r4val = 10;
        }
        break;
    case 35:
        if (gCurrentEntranceId == 0) {
            r4val = 11;
            func_02012790(0x18);
        }
        break;
    case 31:
        if (gSaveBlock.file.flags1 & 0x80000000) {
            return 0;
        }
        r4val = 12;
        break;
    }

    if (r4val == -1) {
        return 0;
    }

    this->SetAnim(0x47, 0, 0x1000, 0);
    StartEvent(r4val & 0xff);
    return 0;
}

/* Leaving the talk state: clear the "in conversation" bit (0x800000) on the
 * actor being talked to, on the player, and on the global at gNextActorUpdateMask;
 * clear bit 3 on gCamera+0x154; and restore music layer 1 if this state
 * had overridden it.
 *
 * mTalkActor is the actor being talked to; +0xb0 through it is dActor_c's
 * mFlags. The field is typed fBase_c * (StartTalk's argument type), so the
 * bit is cleared through a cast, the same way daPly_c::St_Talk_Main reaches it.
 */

int daPly_c::St_Talk_Cleanup() {
    extern u32 gNextActorUpdateMask;
    extern dCamera_c *gCamera;
    dActor_c *p = (dActor_c *)mTalkActor;
    if (p) {
        p->mFlags &= ~0x800000;
        mTalkActor = 0;
    }
    mFlags &= ~0x800000;
    gNextActorUpdateMask &= ~0x800000;
    gCamera->mFlags &= ~8;
    if (mPlayMusicAfterTalk) {
        Sound::LoadAndSetMusic_Layer1(0x39);
        mPlayMusicAfterTalk = 0;
    }
    return 1;
}

/* St_Talk_Main's turn toward mStateTarget: eases the head pitch (mAngleYSpeed into mHeadRot[0],
 * mHeadRotMode 3) to the target's vertical angle and mAngle.y to its horizontal angle; returns 1
 * once both have arrived. */
int daPly_c::TurnTowardStateTarget() {
    Vector3 vec;
    int r, a;
    fx32 y;
    vec.x = this->mPos.x;
    y = this->mPos.y;
    vec.y = y;
    vec.z = this->mPos.z;
    vec.y = y + 0x64000;
    mHeadRot[0] = 0;
    mHeadRot[1] = 0;
    r = ApproachLinear2(mAngleYSpeed, (short)(-Vec3_VertAngle(&mStateTarget, &vec)), 0x200);
    mHeadRot[0] = mAngleYSpeed;
    a = ApproachAngle(&this->mAngle.y, (short)(Vec3_HorzAngle(&mStateTarget, &vec) + 0x8000), 4,
                      0x1000, 0x200);
    mHeadRotMode = 3;
    if (r != 0 && a == 0)
        return 1;
    return 0;
}

int daPly_c::St_Talk_Main() {
    extern int gNextActorUpdateMask;
    extern dCamera_c *gCamera;
    if (mRestoreMusicVolume != 0) {
        if (Sound::ChangeMusicVolume(0x7f, 0x7222) != 0)
            mRestoreMusicVolume = 0;
    }

    if (mNoCtrlKind == 0) {
        dActor_c *p = (dActor_c *)mTalkActor;
        if (p != 0)
            p->mFlags |= 0x800000;
        mFlags |= 0x800000;
        gNextActorUpdateMask |= 0x800000;
        mNoCtrlKind = 1;
    }

    switch (mStateStep) {
    case 0:
        if (mStateWork != 0)
            TurnTowardStateTarget();
        break;
    case 1:
        if (!this->IsAnim(0x64)) {
            if (!TurnTowardStateTarget())
                break;
        }
        mStateStep = 2;
        if (mStateWork == 0)
            Message::OpenObjectMessage(mAttachOffsetY);
        else
            Message::OpenMessage((short)mAttachOffsetY);
        {
            dCamera_c *cam = gCamera;
            switch ((mStateArg >> 2) & 3) {
            case 0:
                cam->SetLookTargetState(mPlayerNo, &mStateTarget);
                break;
            case 1:
                cam->SetTalkState(mPlayerNo);
                break;
            }
        }
        break;
    case 2:
        if (data_0209d660 != 0)
            break;
        switch (mStateArg & 3) {
        case 0:
            mStateStep = 4;
            break;
        case 1:
            mStateStep = 3;
            break;
        case 2:
            mStateStep = 8;
            break;
        }
        break;
    case 8:
        if (daDoor_c::FadeOutKuppaMsgBgm() != 0)
            mStateStep = 4;
        break;
    case 4:
    case 5:
        if (ApproachLinear2(mHeadRot[0], 0, 0x200) != 0) {
            if (mStateStep != 5)
                mStateStep = 6;
            else
                mStateStep = 7;
            mStateWork = 0;
            mPrevAngle.y = mAngle.y;
            dCamera_c *cam = gCamera;
            cam->SetDefaultState(mPlayerNo);
            cam->mFlags &= ~8;
            mHeadRotMode = 4;
        }
        break;
    case 7:
        if (mStateWaitTimer != 0)
            break;
    case 6:
        if ((gCamera->mFlags & 0x8000) != 0)
            break;
        if (mIsOpeningBigDoor != 0) {
            mNoCtrlKind = 0x13;
            this->ChangeState(data_ov002_0211022c);
            mStateStep = 0x13;
        } else if (this->IsAnim(0x64)) {
            this->ChangeState(data_ov002_02110514);
        } else {
            this->ChangeState(data_ov002_0211013c);
        }
        break;
    }

    AdvanceAnims();
    return 1;
}

int daPly_c::St_Talk_Init() {
    mIsControlDisabled = 1;
    DisableInteraction();
    this->SetAnim(0x47, 0, 0x1000, 0);
    mAngleYSpeed = 0;
    mHorzSpeed = 0;
    mNoCtrlKind = 0;
    mSpeed.y = 0;
    mVertAccel = mSpeed.y;
    mSkipGroundUpdate = 1;
    mIsBodyClsnEnabled = 0;
    mPos = mPreClsnPos;
    mStateWork = 0;
    mIsOpeningBigDoor = 0;
    return 1;
}

/* Starts a message. Already talking is success only at sub-step 0 or 3;
 * otherwise a short list of states may be interrupted, plus the no-control
 * state for all but a handful of mNoCtrlKind values. The last two parameters
 * are unsigned char -- the ROM reads all three of their uses with ldrb, and
 * the symbol was corrected from jj to hh two commits ago.
 */

int daPly_c::ShowMessage2(fBase_c &actor_, unsigned int msg, const Vector3 *pos, unsigned char d,
                          unsigned char e) {
    extern dCamera_c *gCamera;
    fBase_c *actor = &actor_;
    int r7;

    if (IsState(data_ov002_0211046c)) {
        u8 sub = mStateStep;
        if (!(sub == 0 || sub == 3))
            return 0;
    } else {
        r7 = 0;
        if (IsState(data_ov002_0211013c) || IsState(data_ov002_02110364) ||
            IsState(data_ov002_0211043c) || IsState(daPly_c::ST_WAIT) ||
            IsState(data_ov002_02110424) || IsState(data_ov002_021104e4) ||
            IsState(data_ov002_02110514)) {
            r7 = 1;
        }

        if (IsState(data_ov002_0211022c)) {
            u8 v = mNoCtrlKind;
            if (!(v == 0 || v == 1 || v == 3 || v == 2 || v == 0xd)) {
                if (v != 8)
                    r7 = 1;
            }
        }

        if (!r7)
            return 0;

        this->ChangeState(*&data_ov002_0211046c);
        mTalkActor = actor;
    }
    mStateWork = 0;
    mStateArg = d & 3;
    *(&mStateArg) |= (e & 3) << 2;

    /* First entry constructs it: guard, three stores, ~Vector3() registration. */
    static Vector3 sTalkOff(0, 0x64000, 0x64000);

    Vec3_RotateYAndTranslate(&mStateTarget, &mPos, mAngle.y, &sTalkOff);

    if (pos) {
        mStateTarget = *pos;
    }

    mHorzSpeed = 0;
    mStateStep = 1;
    mAttachOffsetY = msg;

    if (e == 2) {
        gCamera->SetFlag_3();
    }

    return 1;
}

/* Thin wrapper: forwards to ShowMessage2 and, if that took, clears mStateWork
 * to 1.
 *
 * The last two parameters are unsigned char. That is what the ROM does -- both
 * are read with ldrb -- and now what the symbol says, since the preceding
 * commit corrected it from jj to hh. While it said jj this function could not
 * be a real method at all: the compiler mangles FROM the declared types.
 */
int daPly_c::ShowMessage(fBase_c &a_, unsigned int b, const Vector3 *v, unsigned char d_,
                         unsigned char e_) {
    if (this->ShowMessage2(a_, b, v, d_, e_)) {
        mStateWork = 1;
        return 1;
    }
    return 0;
}

extern "C" {
extern daPly_c::State data_ov002_0211046c;
}

int daPly_c::HasFinishedTalking() {

    if (this->IsState(data_ov002_0211046c) && mStateStep == 3) {
        mStateStep = 4;
        return 1;
    }
    return 0;
}

extern "C" {
extern daPly_c::State data_ov002_0211046c;
}

int daPly_c::Unk_020c4f40(unsigned short x) {

    if (this->IsState(data_ov002_0211046c) && mStateStep == 3) {
        mStateWaitTimer = x;
        mStateStep = 5;
        return 1;
    }
    return 0;
}

/* Entering conversation. Already talking to this actor with mStateStep 0 is
 * success; talking to anything else is refusal. Otherwise only a short list of
 * states may start a conversation, and when b_ is false the player must also
 * be pressing a button and be walking slowly, crouching or waiting.
 *
 * The third parameter is bool -- the ROM name ends in `b`, and a real method
 * is mangled FROM the declared types.
 */

int daPly_c::StartTalk(fBase_c &actor_, bool b_) {
    extern u8 data_0209f49e[];
    fBase_c *actor = &actor_;
    if (IsState(data_ov002_0211046c)) {
        if (actor == mTalkActor && mStateStep == 0)
            return 1;
        return 0;
    }

    if (!(IsState(data_ov002_0211013c) || IsState(daPly_c::ST_WAIT) ||
          IsState(data_ov002_021104e4) || IsState(data_ov002_02110514) ||
          IsState(data_ov002_02110364) || IsState(data_ov002_02110424) ||
          IsState(data_ov002_021105a4) || IsState(data_ov002_0211043c)))
        return 0;

    if (b_ == 0) {
        if (((data_0209f498[gActivePlayerSlot].pressed) & 3) &&
            ((IsState(data_ov002_0211013c) && mHorzSpeed < 0x8000) ||
             IsState(data_ov002_0211043c) || IsState(daPly_c::ST_WAIT))) {
            mStateStep = 0;
            ChangeState(data_ov002_0211046c);
            mTalkActor = actor;
            return 1;
        }
    } else {
        if (IsState(data_ov002_02110424) || IsState(data_ov002_021105a4)) {
            this->mStateFlags |= 0x40;
            return 0;
        }

        mStateStep = 0;
        ChangeState(data_ov002_0211046c);
        mTalkActor = actor;
        return 1;
    }
    return 0;
}

/* While in St_Talk at step 0, stores the look-at target *st in mStateTarget and sets
 * mStateWork 1. Called from daTrs_c, which passes its own mPos with x negated and y raised
 * by 0xc8000, and from daHanachan_c, which passes mSegmentPos[0] raised by 0x8c000. */
int daPly_c::SetTalkLookTarget(Vector3 *st) {
    if (!this->IsState(data_ov002_0211046c))
        return 0;
    if (this->mStateStep != 0)
        return 0;
    this->mStateTarget = *st;
    this->mStateWork = 1;
    return 1;
}

int daPly_c::func_ov002_020c5244() {
    return 0;
}

extern "C" {
extern daPly_c::State data_ov002_0211046c;
}

int daPly_c::GetTalkState() {

    if (!this->IsState(data_ov002_0211046c))
        return -1;
    unsigned char v = mStateStep;
    if (v == 0)
        return 0;
    if (v == 3)
        return 2;
    if (v == 5 || v == 7)
        return 3;
    return 1;
}

int daPly_c::St_StuckInGround_Main() {
    extern ControllerInput data_0209f498[];
    switch (mStateWork) {
    case 0:
        if (this->FinishedAnim()) {
            this->SetAnim(data_ov002_0210a578[mStateStep], 0x40000000, 0x1000, 0);
            mStateWork++;
            return 1;
        }
        break;
    case 1:
        if (this->FinishedAnim() == 0) {
            if ((data_0209f498[gActivePlayerSlot].pressed & 2) == 0)
                break;
        }
        this->SetAnim(data_ov002_0210a584[mStateStep], 0x40000000, 0x1000, 0);
        mStateWork++;
        break;
    case 2: {
        dExtAnmModel_c *anim = mModels.mBodyModels[this->GetBodyModelID(param1 & 0xff, 0)];
        if (anim->WillHitFrame(data_ov002_020ff0ec[mStateStep])) {
            SpawnStuckInGroundParticles();
            Sound::PlayBank0(0xb4, mCamSpacePos);
        }
    }
        if (this->FinishedAnim()) {
            mAngle.y = mPrevAngle.y;
            this->ChangeState(data_ov002_0211013c);
        }
        break;
    }

    AdvanceAnims();
    return 1;
}

/* Dust burst of St_StuckInGround, 0x14000 above the feet: mStateArg 0 and 1 pick the 0xdb/0xdc
 * and 0xd8/0xd9 effect pairs, anything else kPtclStuckInGround. */
void daPly_c::SpawnStuckInGroundParticles() {
    Vector3 v;
    v.x = this->mPos.x;
    v.y = this->mPos.y;
    v.z = this->mPos.z;
    v.y = this->mPos.y + 0x14000;
    unsigned char b = mStateArg;
    if (b == 0) {
        Particle::System::NewSimple(0xdb, v.x, v.y, v.z);
        Particle::System::NewSimple(0xdc, v.x, v.y, v.z);
        return;
    }
    if (b == 1) {
        Particle::System::NewSimple(0xd8, v.x, v.y, v.z);
        Particle::System::NewSimple(0xd9, v.x, v.y, v.z);
        return;
    }
    Particle::System::NewSimple(kPtclStuckInGround, v.x, v.y, v.z);
}

int daPly_c::St_StuckInGround_Init() {
    DisableInteraction();
    ReleaseHeldActor();
    unsigned char idx = mStateStep;
    this->SetAnim(data_ov002_0210a560[idx], 0x40000000, 0x1000, 0);
    Sound::PlayBank0(mGroundSoundType + 0x80, mCamSpacePos);
    SpawnStuckInGroundParticles();
    mSpeed.y = 0;
    mHorzSpeed = 0;
    mStateWork = 0;
    return 1;
}

int daPly_c::St_BowserEarthquake_Main() {
    if (mStateStep == 0) {
        ApproachLinear(mHorzSpeed, 0, 0x1800);
        if (this->FinishedAnim()) {
            this->ChangeState(data_ov002_0211013c);
        }
    } else {
        int t = mStateTimer;
        int m = t % 16;
        int idx = (unsigned short)(short)(m << 12) >> 4;

        mHorzSpeed = 0;

        int radius = 0x4000 + ((0x6000 - ((t << 12) / 8)) << 3);

        mSpeed.y = 0;

        int sinVal = FX_SinCosTable_[idx * 2];

        if (sinVal >= 0) {
            mPos.y = mGroundY + FX_MUL(radius, sinVal);
        } else {
            mPos.y = mGroundY - FX_MUL(radius, sinVal);
        }

        if (mStateTimer == 0) {
            this->ChangeState(data_ov002_0211013c);
        }
    }

    AdvanceAnims();
    return 1;
}

int daPly_c::St_BowserEarthquake_Init() {
    if (mStateStep == 0) {
        this->SetAnim(0x12, 0x40000000, 0x1000, 0);
    } else {
        this->SetAnim(0x47, 0, 0x1000, 0);
        mStateTimer = 48;
    }
    return 1;
}

/* Called from Bowser's landing (daKpa_c::BowserLand) with arg set when Bowser is 850 or more
 * units away. A vulnerable player at arg 0 takes 0x300 damage and, if TakeDamage returns
 * nonzero, enters St_DeadHit; every other case enters St_BowserEarthquake. */
int daPly_c::HitByBowserLanding(unsigned char arg) {
    if (this->IsVulnerable() == 0)
        return 0;
    this->mStateStep = arg;
    if (this->mStateStep == 0 && this->TakeDamage(0x300, 1) != 0) {
        this->ChangeState(data_ov002_0211010c);
        return 1;
    }
    this->ChangeState(data_ov002_021103c4);
    return 1;
}

/* The death state, per frame; mStateStep is Die's kind. Most kinds play
 * their animation and call KillPlayer once when it ends: knocked down (2)
 * and toxic gas (5) stop on the ground first, drowning (7, 8) sinks
 * slowly, and quicksand (3) sinks with a looping sound until 0xb4 deep.
 * Shock (4) waits out its 100-frame timer; being eaten (6) rides 0x64 in
 * front of the eater, turns invisible for the last 30 frames, then dies the
 * same way. Kind 1 in battle mode respawns after the wait timer; elsewhere
 * Init's HitDeathPlane has already handled it.
 */
int daPly_c::St_DeadPit_Main() {
    switch (mStateStep) {
    case 0:
        break;
    case 1: {
        if (IsVsMode()) {
            if (mStateWaitTimer == 0) {
                this->ChangeState(data_ov002_021104fc);
                return 1;
            }
        }
        return 1;
    }
    case 2:
    case 5:
        if (mIsAirborne == 0) {
            mHorzSpeed = 0;
            mSpeed.y = 0;
        }
        if (mStateWork == 0) {
            if (this->FinishedAnim() != 0) {
                mStateWork = 1;
                KillPlayer();
            }
        }
        break;
    case 3: {
        ApplyFloorPathPush(0);
        u32 snd = Sound::PlayLong(mLoopingSoundHandle, 0, 0x10a, mCamSpacePos, 0);
        int *p = &mSinkDepth;
        mLoopingSoundHandle = snd;
        *p += 0x5000;
        if (mStateWork == 0) {
            if (mSinkDepth >= 0xb4000) {
                mStateWork = 1;
                KillPlayer();
            } else {
                *p += 0x2000;
                if (mStateArg == 0) {
                    if (mSinkDepth >= 0x64) {
                        Sound::PlayCharVoice(mCharacter, 0x25, mCamSpacePos);
                        mStateArg = 1;
                    }
                }
            }
        }
        break;
    }
    case 6: {
        Vector3 src;
        src.x = 0;
        src.y = -0x1e000;
        src.z = 0x64000;
        dActor_c *q = mAttachedActor;
        s16 angle = q->mAngle.y;
        Vec3_RotateYAndTranslate(&mPos, &q->mPos, angle, &src);
        if (mStateTimer < 30) {
            mOpacity = 0;
        }
    }
    /* fallthrough */
    case 4:
        if (mStateTimer == 1) {
            KillPlayer();
            mOpacity = 0;
        }
        break;
    case 7:
    case 8:
        func_ov002_020c9718();
        if (mStateWork == 0) {
            if (this->FinishedAnim() != 0) {
                mStateWork = 1;
                KillPlayer();
                mIsUnderwater = 1;
            }
        }
        break;
    case 9:
        break;
    }

    AdvanceAnims();
    return 1;
}

int daPly_c::St_DeadPit_Init() {
    ReleaseHeldActor();
    if (mObjInMouth != 0) {
        if (IsPlayerActor(mObjInMouth)) {
            ((daPly_c *)mObjInMouth)->BeSpitOut();
            mStateFlags &= ~2;
            mObjInMouth->mEatingPlayer = 0;
        }
        mUseAltBodyModel = 0;
        mObjInMouth->mFlags |= 0x80000;
        mObjInMouth->mFlags &= ~0x40000;
        mObjInMouth->mFlags &= ~0x20000;
        mObjInMouth = 0;
    }
    DisableInteraction();
    {
        int t = 0;
        mIsBodyClsnEnabled = t;
        mStateWork = t;
        switch (mStateStep) {
        case 0:
            break;
        case 1:
            if (gGameMode == 1)
                t = 1;
            if (t == 0) {
                int a = 2;
                if (mSurfaceType == 5) a = 0;
                HitDeathPlane(a);
            } else {
                if (mPlayerNo == gLocalPlayerId)
                    FUN_020299f4();
                mStateWaitTimer = 30;
            }
            mSkipGroundUpdate = 1;
            break;
        case 2:
            this->SetAnim(7, 0x40000000, 0x1000, t);
            mSpeed.y = 0xa000;
            mHorzSpeed >>= 1;
            mIsAirborne = 1;
            mLandSoundPlayed = 0;
            Sound::PlayCharVoice(mCharacter, 0xb, mCamSpacePos);
            break;
        case 3:
            this->SetAnim(0x82, 0x40000000, 0x1000, t);
            mSpeed.y = 0;
            mHorzSpeed = 0;
            mStateArg = 0;
            break;
        case 4:
            this->SetAnim(2, 0x40000000, 0x1000, t);
            mStateTimer = 100;
            mSpeed.y = 0;
            mHorzSpeed = 0;
            Sound::PlayCharVoice(mCharacter, 0xb, mCamSpacePos);
            break;
        case 5:
            this->SetAnim(6, 0x40000000, 0x1000, t);
            mSpeed.y = 0;
            mHorzSpeed = 0;
            Sound::PlayCharVoice(mCharacter, 0xb, mCamSpacePos);
            break;
        case 6:
            mStateTimer = 60;
            mSpeed.y = t;
            mHorzSpeed = t;
            mVertAccel = t;
            break;
        case 7:
            this->SetAnim(0x84, 0x40000000, 0x1000, t);
            mVertAccel = 0;
            mTerminalVelocity = -0x1800;
            mSpeed.y = 0;
            mHorzSpeed = 0;
            Sound::PlayCharVoice(mCharacter, 0x34, mCamSpacePos);
            break;
        case 8:
            this->SetAnim(0x83, 0x40000000, 0x1000, t);
            mVertAccel = 0;
            mTerminalVelocity = -0x1800;
            break;
        case 9:
            Sound::PlayCharVoice(mCharacter, 0x36, mCamSpacePos);
            break;
        }
    }
    return 1;
}

/* Caught in a whirlpool: death kind 9. */
void daPly_c::EnterWhirlpool() {
    ((this))->Die(9);
}

/* Swallowed by Bubba: death kind 6, with Bubba kept as the attached actor. */
int daPly_c::EatenByBubba(dActor_c *bubba) {
    if (Die(6)) {
        mAttachedActor = bubba;
        return 1;
    }
    return 0;
}

int daPly_c::CheckDeathBarrier() {
    u16 *p;
    if (this->mPos.y - mGroundY >= 0x100000)
        return 0;
    p = &this->mStateFlags;
    *p |= 0x400;
    return Die(1);
}

extern "C" {
extern daPly_c::State data_ov002_02110124;
extern daPly_c::State data_ov002_02110064;
}

void daPly_c::CheckFellOutOfWorld() {
    void *c = this;

    if (this->IsState(data_ov002_02110124)) {
        if (this->mStateStep == 1)
            return;
    }
    if (this->mPos.y >= -0x7530000)
        return;
    if (this->IsState(data_ov002_02110064))
        return;
    (this->mStateFlags) |= 0x400;
    this->Die(1);
}

extern "C" {
extern daPly_c::State data_ov002_02110124;
}

/* Every death goes through here: the kind becomes the death state's
 * mStateStep, which St_DeadPit_Init and St_DeadPit_Main switch on.
 *   1  fell out of the level (a death plane, or below the world)
 *   2  knocked down by a burn or a fatal fall, landing on the back
 *   3  sank into quicksand
 *   4  electrocuted
 *   5  suffocated in toxic gas (mToxicSurfaceY)
 *   6  eaten by Bubba (EatenByBubba, from d_a_bakubaku.cpp)
 *   7  ran out of air
 *   8  out of health under water
 *   9  caught in a whirlpool
 * Only a fall out of the level overrides no-control; any other kind
 * returns 0 and leaves the player alive. */
int daPly_c::Die(int kind) {

    if (kind != 1) {
        if (this->mIsNoControl != 0)
            return 0;
    }
    this->mStateStep = (unsigned char)kind;
    this->ChangeState(data_ov002_02110124);
    return 1;
}

int daPly_c::St_DeadHit_Main() {
    u32 t;

    if (mIsAirborne == 0) {
        if (mStateArg == 0) {
            if (mPrevVertSpeed < 0) {
                mSpeed.y = -mPrevVertSpeed / 3;
                if (mSpeed.y <= 0x1000)
                    mSpeed.y = 0;
            }
            t = mStateStep & 0xf0;
            if (t == 0 || t == 0x10)
                DropStar();
            Sound::PlayBank0(mGroundSoundType + 0x50, mCamSpacePos);
            Sound::PlayCharVoice(mCharacter, 0x11, mCamSpacePos);
            mStateArg = 1;
        }
        ApproachLinear(mHorzSpeed, 0, 0x1800);
    }

    switch (mStateWork) {
    case 0:
        if (mModels.mBodyModels[this->GetBodyModelID(param1 & 0xff, 0)]->WillHitFrame(
                data_ov002_02109db8[mStateStep & 1]) != 0)
            mStateWork = 1;
        break;
    case 1:
        if (mIsAirborne != 0) break;
        if (mStateArg == 0) break;
        if (mHorzSpeed != 0) break;
        this->SetAnim(data_ov002_0210a07c[mStateStep & 1], 0x40000000, 0x1000, 0);
        Sound::PlayCharVoice(mCharacter, 0xb, mCamSpacePos);
        mStateWork = 2;
        break;
    case 2:
        if (this->FinishedAnim() != 0) {
            if (gMeterShownHealth == 0) {
                KillPlayer();
                mStateWork = 3;
            }
        }
        break;
    }

    if (mStateWork != 1)
        AdvanceAnims();
    mPrevVertSpeed = mSpeed.y;
    return 1;
}

int daPly_c::St_DeadHit_Init() {
    extern dCamera_c *gCamera;
    DisableInteraction();
    mIsBodyClsnEnabled = 0;
    int idx = mStateStep & 1;
    this->SetAnim(data_ov002_0210a424[idx], 0x40000000, 0x1000, 0);
    mStateArg = 0;
    mStateWork = 0;
    gCamera->StartRollShake();
    return 1;
}

int daPly_c::func_ov002_020c607c(int p1, int p2, int *outptr) {
    mLineClsnActor = 0;
    *outptr = (int)0x80000000;

    dBgCh_Lin rc;

    Vector3 a(this->mPos.x, p1, this->mPos.z);
    Vector3 b(this->mPos.x, p2, this->mPos.z);
    rc.SetObjAndLine(a, b, this);
    if (rc.DetectClsn() != 0) {
        Vector3 pos = rc.GetClsnPos();
        *outptr = pos.y;
        if (rc.GetClsnID() != -1) {
            dActor_c *found = dActor_c::FindWithID(rc.GetClsnID());
            mLineClsnActor = found;
            if (found != 0) {
                if (IsFlagSet(found, 0x1000000)) {
                    return 1;
                }
                if (IsFlagSet(found, 0x2000000)) {
                    return 2;
                }
            }
        }
    }
    return 0;
}

int daPly_c::TryEnterSquishState() {
    int outA;
    int outB;
    Vector3 v;
    dActor_c *saved;
    int a;
    int b;

    if ((mClsnFlags & 5) == 0)
        return 0;
    if (this->IsState(data_ov002_021102ec) || this->IsState(data_ov002_021106dc) || this->IsState(data_ov002_021106f4) || this->IsState(data_ov002_021102bc) || this->IsState(data_ov002_0210ffec) || this->IsState(data_ov002_0211001c) || mIsUnderwater != 0)
        return 0;
    if ((mClsnFlags & 5) == 5) {
        if (mIsBalloon != 0 || mIsMega != 0) {
            int d;
            int yv, zv, xv;
            zv = this->mPos.z;
            d = 0xc8000;
            if (mIsBalloon != 0)
                d = 0x96000;
            yv = this->mPos.y + d;
            xv = this->mPos.x;
            v.x = xv;
            v.y = yv;
            v.z = zv;
            dBgCh_Gnd obj;
            obj.StartDetectingWater();
            obj.SetObjAndPos(v, this);
            if (obj.DetectClsn()) {
                mGroundY = obj.clsnY;
                this->mPos.y = mGroundY;
            }
            if (mIsBalloon != 0) {
                EndBalloon();
                this->ChangeState(data_ov002_021101b4);
            } else {
                EndMega();
                this->ChangeState(data_ov002_021101b4);
                return 1;
            }
        }
    }
    a = func_ov002_020c607c(this->mPos.y - 0x20000, this->mPos.y + 0xa0000, &outA);
    saved = mLineClsnActor;
    if (outA == 0x80000000)
        return 0;
    b = func_ov002_020c607c(this->mPos.y + 0x1e000, this->mPos.y - 0x28000, &outB);
    if (outB == 0x80000000)
        return 0;
    if (saved == mLineClsnActor)
        return 0;
    if (outA + 0x20000 < outB)
        return 0;
    {
        int t = outA - outB;
        if (t < 0)
            t = -t;
        if (t >= 0xa0000)
            return 0;
    }
    if ((a | b) == 0)
        return 0;
    this->mPos.y = outB;
    mScaleAnimStep = 0;
    this->ChangeState(data_ov002_021102ec);
    if (a != 0) {
        mStateWork = 1;
        mStatePhase = (unsigned char)a;
    } else if (b != 0) {
        mStateWork = 2;
        mStatePhase = (unsigned char)b;
    }
    return 1;
}

int daPly_c::func_ov002_020c647c(int y) {
    Vector3 v1;
    Vector3 v2;
    dBgCh_Lin line;
    int z1 = this->mPos.z;
    int x1 = this->mPos.x;
    v1.x = x1;
    v1.y = y - 0x1e000;
    v1.z = z1;
    int x2 = this->mPos.x;
    int z2 = this->mPos.z;
    v2.x = x2;
    v2.z = z2;
    v2.y = y + 0xaa000;
    int r5 = -64;
    line.SetObjAndLine(v1, v2, this);
    if (line.DetectClsn()) {
        ::Vector3 clsnPos = line.GetClsnPos();
        int d = (clsnPos.y - this->mPos.y) / 0x1000;
        if (d > 0xa0) d = 0xa0;
        if (d < 0) d = 0;
        r5 = d;
    }
    return r5;
}

/* Probes down from 0x32000 above the feet; if the ground is within 0x64000 of the current height
 * it snaps mPos.y (and mAttachOffsetY) onto it and returns 1, else returns 0. Callers:
 * St_Squish_Main and the squish ground re-check. */
int daPly_c::TrySnapToGround() {
    dBgCh_Gnd rg;
    Vector3 v;
    int y;
    v.x = this->mPos.x;
    y = this->mPos.y;
    v.y = y;
    v.z = this->mPos.z;
    v.y = y + 0x32000;
    rg.SetObjAndPos(v, this);
    if (rg.DetectClsn() == 0) {
        return 0;
    }
    {
        int hit = rg.clsnY;
        int d = hit - this->mPos.y;
        if (d < 0) d = -d;
        if (d >= 0x64000) {
            return 0;
        }
        this->mPos.y = hit;
        mAttachOffsetY = this->mPos.y;
        return 1;
    }
}

int daPly_c::St_Squish_Cleanup() {
    int val = 0x1000;
    if (mIsMega != 0)
        val = 0x3000;

    mScale.x = val;
    mScale.y = val;
    mScale.z = val;

    mdCcAcPos_c.flags &= ~4;
    return 1;
}

int daPly_c::St_Squish_Main() {
    switch (mStateStep) {
    case 0:
        if (func_ov002_020c6908() != 0)
            return 1;
        {
            int r = func_ov002_020c647c(mAttachOffsetY);
            if (r >= 0) {
                mScale.y = (r << 12) / 160;
                if (r >= 0x20)
                    break;
                if (mStatePhase != 2)
                    break;
                Sound::PlayCharVoice(mCharacter, 7, mCamSpacePos);
                mScale.y = 0x100;
                mStateStep = 2;
                mStateArg = 1;
                if (mIsMetal == 0) {
                    if (TakeDamage(0x300, 1) != 0)
                        mStateArg = 2;
                }
                {
                    dActor_c *a = mAttachedActor;
                    if (a != 0) {
                        if (IsActorID(a, 0xa4) || IsActorID(a, 0xa5))
                            /* daBtn_c::unk_407: daBtn_c.h is not included here (it would
                               renumber this file's compiler-generated names). */
                            *((u8 *)a + 0x407) = 1;
                    }
                }
            } else {
                mStateTimer = 10;
                mStateStep++;
            }
        }
        break;
    case 1:
        if (mStateTimer != 0) {
            mScale.y += 0x100;
            if (mScale.y > 0x1000)
                mScale.y = 0x1000;
        } else {
            mScale.y = 0x1000;
            this->ChangeState(data_ov002_0211013c);
        }
        break;
    case 2:
        if (func_ov002_020c6908() != 0)
            return 1;
        if (func_ov002_020c647c(mAttachOffsetY) < 0) {
            if (mStateArg == 1) {
                StartScaleAnim(1);
                this->ChangeState(data_ov002_0211013c);
            } else {
                mStateStep++;
                mStateArg = 0;
            }
        }
        break;
    case 3:
        if (mStateWork == 2 && TrySnapToGround() == 0) {
            this->ChangeState(data_ov002_021101b4);
            return 1;
        }
        if (mStateArg != 0)
            break;
        if (this->GetHealth() != 0) {
            StartScaleAnim(1);
            this->ChangeState(data_ov002_0211013c);
        }
        if (gMeterShownHealth != 0)
            break;
        KillPlayer();
        mStateArg++;
        break;
    case 4:
        if (mStateTimer != 0)
            break;
        if (mStateArg != 1) {
            mStateStep = 3;
            break;
        }
        StartScaleAnim(1);
        this->ChangeState(data_ov002_0211013c);
        break;
    }
    return 1;
}

int daPly_c::func_ov002_020c6908() {

    if (mStateWork == 1) {
        int old;
        this->mPos.y = mAttachOffsetY;
        old = this->mPos.y;
        if (TrySnapToGround() == 0) {
            this->ChangeState(data_ov002_021101b4);
            return 1;
        }
        this->mPos.y = old;
    } else if (mStateWork == 2) {
        if (TrySnapToGround() == 0) {
            this->ChangeState(data_ov002_021101b4);
            return 1;
        }
    }
    return 0;
}

int daPly_c::St_Squish_Init() {
    ReleaseHeldActor();
    this->SetAnim(0x47, 0, 0x1000, 0);
    mStateWork = 0;
    mStatePhase = 0;
    mHorzSpeed = 0;
    mSpeed.y = 0;
    mVertAccel = 0;
    mStateStep = 0;
    mSkipGroundUpdate = 1;
    mAttachOffsetY = mPos.y;
    mdCcAcPos_c.flags |= 4;
    return 1;
}

int daPly_c::Unk_020c6a10(unsigned int arg_) {
    u32 arg = arg_;

    int flag;

    if (!(mClsnFlags & 1)) return 0;
    if (this->IsState(data_ov002_021102ec)) return 0;
    if (!IsVulnerable())
        return 0;

    flag = 1;
    if (mIsMetal == 0) {
        if (TakeDamage(arg << 8, 1))
            flag = 0;
    }

    Sound::PlayCharVoice(mCharacter, 7, mCamSpacePos);
    this->ChangeState(data_ov002_021102ec);
    mScale.y = 0x100;
    mStateStep = 4;
    mStateTimer = 30;
    mStateArg = flag;
    mScaleAnimStep = 0;
    return 1;
}

extern "C" {
extern daPly_c::State data_ov002_021102a4;
}

int daPly_c::TryEnterTeleportState() {

    unsigned short v = (unsigned short)(mStateFlags & 8);
    if (v == 0)
        return 0;
    mStateFlags &= ~8;
    this->ChangeState(data_ov002_021102a4);
    return 1;
}

/* Teleporting, per frame, in two phases.
 *   0  fade the player out, then the screen to white over 16 frames; move
 *      him to the destination teleporter (area and facing from its
 *      parameter) and re-seat the collider and camera there.
 *   1  bring the screen back and fade him in. At full opacity he swims if
 *      the water surface is at least 0x64 above him and a ground probe from
 *      there hits, otherwise he walks; the touch-screen arrows return and
 *      the next teleport waits 60 frames.
 * mStateWork is the white-out level, applied every frame.
 */
int daPly_c::St_Teleport_Main() {
    extern dCamera_c *gCamera;
    switch (mStateStep) {
    case 0:
        if (mOpacity > 1) {
            (this->mOpacity)--;
            break;
        }
        (this->mStateWork)++;
        if (mStateWork >= 0x10) {
            ObjTeleport* obj = GetTeleportDestObj((u8)(mTeleportId - 1));
            int tx = obj->x << 12;
            int tz = obj->z << 12;
            int ty = obj->y << 12;
            mPos.x = tx;
            mPos.y = ty;
            mPos.z = tz;
            mAreaId = obj->param & 0xf;
            mAngle.y = ((obj->param >> 4) & 0xf) << 12;
            mPrevAngle.y = mAngle.y;
            mGroundY = 0x80000000;
            mWaterSurfaceY = 0x80000000;
            func_02035860(&mMeshClsn, &mPos);
            mOpacity = 0;
            gCamera->SnapToPlayer();
            Sound::PlayCharVoice(mCharacter, 0x19, mCamSpacePos);
            Sound::PlayBank0(0x19, mCamSpacePos);
            mStateStep = 1;
        }
        break;
    case 1:
        if (mStateWork != 0) {
            if (mStateWork >= 0x10) {
                if (gWaterHeight > mPos.y + 0x64000)
                    mIsUnderwater = 1;
            }
            (this->mStateWork)--;
            break;
        }
        (this->mOpacity)++;
        ClearPlayerWarp(mPlayerNo);
        if (mOpacity >= 0x1f) {
            int hit = 0;
            mOpacity = 0x1f;
            if (gWaterHeight >= mPos.y + 0x64000) {
                Vector3 v;
                dBgCh_Gnd rc;
                {
                    int vz = mPos.z;
                    int vy = gWaterHeight + 0x64000;
                    int vx = mPos.x;
                    v.x = vx;
                    v.y = vy;
                    v.z = vz;
                }
                rc.SetObjAndPos(v, this);
                if (rc.DetectClsn())
                    hit = 1;
            }
            if (hit)
                this->ChangeState(data_ov002_0211067c);
            else
                this->ChangeState(data_ov002_0211013c);
            gShowTouchScreenArrows = 1;
            mTeleportTimer = 60;
            func_02012790(0x24);
        }
        break;
    }
    G2_SetBlendBrightness(0x3f, mStateWork);
    AdvanceAnims();
    return 1;
}

int daPly_c::St_Teleport_Init() {
    DisableInteraction();
    mStateWork = 0;
    mStateStep = 0;
    mHorzSpeed = 0;
    this->SetAnim(0x47, 0, 0x1000, 0);
    Sound::PlayBank0(0x19, mCamSpacePos);
    return 1;
}

int daPly_c::ShowStarCountMessage() {
    extern dCamera_c *gCamera;
    int idx;

    if (gNewStarCollected != 0) {
        idx = -1;
        switch (NumStars()) {
        case 1:
            idx = 0;
            break;
        case 3:
            idx = 1;
            break;
        case 8:
            idx = 2;
            break;
        case 12:
            idx = 3;
            break;
        case 30:
            idx = 4;
            break;
        case 50:
            idx = 5;
            break;
        case 80:
            idx = 6;
            break;
        }

        if (idx == -1)
            return 0;

        if (ShowMessage(*this, data_ov002_020ff1a0[idx], 0, 0, 2)) {
            gCamera->SetFlag_3();
            return 1;
        }
    }

    return 0;
}

/* Cleanup hook of the ST_LEVEL_ENTER player state-machine state; a no-op
 * that returns VS_FAIL (1). The implicit daPly_c* this is unused.
 */
s32 daPly_c::St_LevelEnter_Cleanup() {
    return 1;
}

/* Level-entry cutscene, per frame. mStateWork indexes a table of
 * POINTERS TO MEMBER FUNCTION -- the same ARM/Itanium pmf representation
 * daPly_c::State uses -- and the selected step runs against the player. Six of
 * the mStateStep values additionally make the player the camera's focus
 * actor (dCamera_c::mFocusActor, through the camera pointer gCamera).
 */

int daPly_c::St_LevelEnter_Main() {
    extern void (daPly_c::*data_ov002_0211075c[])();
    extern dCamera_c *gCamera;
    switch (mStateStep) {
    case 8: case 9: case 11: case 12: case 16: case 18:
        gCamera->mFocusActor = this;
        break;
    case 10: case 13: case 14: case 15: case 17:
    default:
        break;
    }
    (this->*data_ov002_0211075c[mStateWork])();
    if (mStateArg == 0)
        AdvanceAnims();
    return 1;
}

void daPly_c::func_ov002_020c6fe4() {
    int id;

    id = this->GetBodyModelID(this->param1 & 0xff, 0);
    if (mModels.mBodyModels[id]->WillHitFrame(0x58))
        Sound::PlayCharVoice(mCharacter, 0x35, mCamSpacePos);

    id = this->GetBodyModelID(this->param1 & 0xff, 0);
    if (mModels.mBodyModels[id]->WillHitFrame(0x75))
        data_0209f20c = 1;

    if (this->FinishedAnim()) {
        this->SetAnim(0x47, 0, 0x1000, 0);
        mStateWork = 2;
    }
}

void daPly_c::func_ov002_020c70ac() {
    if (mStateTimer != 0) {
        this->mSpeed.y = 0;
        this->mHorzSpeed = 0;
        return;
    }
    mStateWaitTimer = 0;
    mStateWork = 0;
    this->mVertAccel = -0x4000;
    switch (mStateStep) {
    case 12:
        this->mAngle.y = this->mAngle.y + 0x8000;
    case 11:
    case 18:
        this->mHorzSpeed = 0x20000;
        mStateWaitTimer = 6;
        break;
    case 9:
        this->mAngle.y = this->mAngle.y + 0x8000;
    case 8:
    case 16:
        this->mSpeed.y = 0x40000;
        this->mHorzSpeed = 0x18000;
        break;
    case 13:
        this->mSpeed.y = 0x36000;
        this->mHorzSpeed = 0xa000;
        mStateArg = 0;
        break;
    case 17:
        this->mSpeed.y = 0x3c000;
        this->mHorzSpeed = 0xa000;
        mStateArg = 0;
        break;
    }
}

extern "C" {
extern daPly_c::State data_ov002_02110214;
}

void daPly_c::func_ov002_020c7194() {

    if (this->FinishedAnim() == 0)
        return;
    mStateStep = 1;
    if (TryStartLevelEntryEvent() != 0)
        return;
    this->ChangeState(data_ov002_02110214);
}

/* Level-enter step 2, slot 2 of the 7-entry table St_LevelEnter_Main dispatches: sets
 * mLevelEntryDone and returns early while data_0209f2bc is set; when mStateWaitTimer is 0 it
 * goes to the swim state (entrance step 1) or the walk state, and for the walk state offers the
 * star-count message after a star return without a key (mKeyModelId < 0 and gPrevReturnState 1)
 * and then TryStartLevelEntryEvent; ends with ApplyPendingHatCharacter. */
void daPly_c::FinishLevelEnter() {
    extern unsigned char gPrevReturnState[];
    mLevelEntryDone = 1;
    if (data_0209f2bc != 0)
        return;
    if (mStateWaitTimer == 0) {
        this->mPrevAngle.y = this->mAngle.y;
        if (mStateStep == 1) {
            this->ChangeState(data_ov002_0211067c);
        } else {
            this->ChangeState(data_ov002_0211013c);
            if (mKeyModelId < 0 && gPrevReturnState[0] == 1) {
                if (ShowStarCountMessage() != 0)
                    return;
            }
            if (TryStartLevelEntryEvent() != 0)
                return;
        }
    }
    ApplyPendingHatCharacter();
}

extern "C" {
void func_ov002_020c72a4(daPly_c *player) {
    dBgCh_Gnd rg;
    Vector3 v;
    int z = player->mPos.z;
    int d = gLevelMaxY;
    int x = player->mPos.x;
    v.x = x;
    v.y = d;
    v.z = z;
    rg.mProbeHeight = d << 1;
    rg.SetObjAndPos(v, player);
    rg.StartDetectingWater();
    if (rg.DetectClsn()) {
        if (SurfaceInfo_TestFlag0x20((int *)&rg.surface) != 0) {
            player->mWaterSurfaceY = rg.clsnY;
            gWaterHeight = player->mWaterSurfaceY;
        }
    }
    rg.mProbeHeight = 0x1f4000;
    player->FinishLevelEnter();
}
}

/* Level-enter step 1 (mStateWork index 1 of the table St_LevelEnter_Main dispatches): once
 * grounded it plays the landing voices at their anim frames (anim 0x10 at 0x52, 0x85 at 0x20,
 * 0xa5 at 0x23) and, when the anim ends, either spawns the key actor 0x11a for entrance steps
 * 0x10/0x12 (work 6) or hands over to step 2, FinishLevelEnter. */
void daPly_c::UpdateLevelEnterLanding() {
    typedef unsigned char u8;
    typedef unsigned short u16;
    typedef unsigned int u32;
    typedef signed char s8;
    int id;

    if (mIsAirborne != 0)
        return;

    if (this->IsAnim(0x10)) {
        id = this->GetBodyModelID(param1 & 0xff, 0);
        if (mModels.mBodyModels[id]->WillHitFrame(0x52)) {
            Sound::PlayCharVoice(mCharacter, 0x27, mCamSpacePos);
        }
    }

    if (this->IsAnim(0x85)) {
        id = this->GetBodyModelID(param1 & 0xff, 0);
        if (mModels.mBodyModels[id]->WillHitFrame(0x20)) {
            Sound::PlayCharVoice(mCharacter, 0x35, mCamSpacePos);
        }
    }

    if (this->IsAnim(0xa5)) {
        id = this->GetBodyModelID(param1 & 0xff, 0);
        if (mModels.mBodyModels[id]->WillHitFrame(0x23)) {
            Sound::PlayCharVoice(mCharacter, 0x37, mCamSpacePos);
        }
    }

    id = this->GetBodyModelID(param1 & 0xff, 0);
    if (mModels.mBodyModels[id]->WillHitFrame(0x8e)) {
        if (this->IsAnim(0xa5)) {
            data_0209f20c = 1;
        }
    }

    if (!this->FinishedAnim())
        return;

    {
        u8 st = mStateStep;
        if (st == 0x10 || st == 0x12) {
            void *actor;
            this->SetAnim(0x94, 0x40000000, 0x1000, 0);
            actor = Spawn(0x11a, mKeyModelId, mPos, &mAngle, this->mAreaId, -1);
            if (param1 == 2) {
                ((daObjKey_c *)actor)->func_ov089_0213115c(4);
            } else {
                ((daObjKey_c *)actor)->func_ov089_0213115c(1);
            }
            mStateWork = 6;
            return;
        }
    }

    if (this->IsAnim(0x85)) {
        data_0209f20c = 1;
    }

    if (IsVsMode() ||
        ((gSaveBlock.file.flags2 & FILE_FLAGS2_INTRO_DONE) && !IsCastleFallCutsceneRunning()))
        this->SetAnim(0x47, 0, 0x1000, 0);

    mStateWork = 2;
}

/* Level-enter step 0: plays sound 6 at frame 0 of anim 0x56 (airborne or not); while still
 * airborne it also plays sound 0x28 (func_02012694, at mCamSpacePos) when mStateWaitTimer hits 1
 * for entrance steps 0xb, 0xc and 0x12; on landing it plays the landing sound, heals 0x880 after
 * a course return (gPrevReturnState 1 or 2), picks the landing anim by entrance step and moves
 * to step 1. */
void daPly_c::UpdateLevelEnterFall() {
    extern void func_02012694(unsigned int id, const Vector3 *);
    extern u8 gPrevReturnState;
    if (this->IsAnim(0x56))
    {
        int model = this->GetBodyModelID(param1 & 0xff, 0);
        if (mModels.mBodyModels[model]->WillHitFrame(0)) {
            Sound::PlayBank0(6, mCamSpacePos);
        }
    }

    if (mIsAirborne == 0)
    {
        PlayLandingSoundOnce();
        mStateArg = 0;
        mStateWork = 1;
        if (gPrevReturnState == 1 || gPrevReturnState == 2) {
            this->Heal(0x880);
        }
        switch (mStateStep)
        {
        case 3:
        case 10:
            this->SetAnim(0x51, 0x40000000, 0x1000, 0);
            break;
        case 4:
            this->mHorzSpeed = 0;
            this->SetAnim(0x55, 0x40000000, 0x1000, 0);
            break;
        case 6:
        case 7:
            mIsAirborne = 1;
            mLandSoundPlayed = 0;
            this->mHorzSpeed >>= 2;
            this->mSpeed.y = -(this->mSpeed.y >> 2);
            mStateArg = 0;
            this->SetAnim(0x13, 0x40000000, 0x1000, 0);
            break;
        case 5:
        case 8:
        case 9:
        case 11:
        case 12:
        case 15:
            this->mHorzSpeed = 0;
            break;
        case 13:
        case 16:
        case 17:
        case 18:
            this->mHorzSpeed = 0;
            this->SetAnim(0x52, 0x40000000, 0x1000, 0);
            break;
        }
        if (gPrevReturnState == 2) {
            Sound::PlayCharVoice(mCharacter, 0x24, mCamSpacePos);
        }
    }
    else
    {
        u8 t = mStateStep;
        if (t == 0xb || t == 0xc || t == 0x12)
        {
            if (mStateWaitTimer == 1)
            {
                func_02012694(0x28, &mCamSpacePos);
            }
        }
    }
}

int daPly_c::St_LevelEnter_Init() {
    extern u8 gPrevReturnState;

    u32 anim = data_ov002_0210a7e8[mStateStep];
    if (SaveData::HasPlayerLostCap() != 0) {
        if (anim == 0x85) anim = 0xa5;
    }
    this->SetAnim(anim, 0, 0x1000, 0);

    u8 st = mStateStep;
    if (st != 3 && st != 0xa && st != 0) {
        mModels.mBodyModels[this->GetBodyModelID((u8)param1, 0)]->SetFlags(0x40000000);
        if (mStateStep == 2) {
            dExtFrameCtrl_c *p =
                &(dExtFrameCtrl_c &)*mModels.mBodyModels[this->GetBodyModelID((u8)param1, 0)];
            p->currFrame = 0x14000;
        }
    }

    mKeyModelId = -1;
    DisableInteraction();
    mJumpComboStage = 0;
    mHorzSpeed = 0;
    mStateArg = 0;
    mPrevAngle.y = mAngle.y;
    mStateWork = 0;
    dBgCh_Gnd rg;

    switch (mStateStep) {
    case 0: {
        Vector3 pos;
        int hit;
        int y = mPos.y;
        int z = mPos.z;
        int x = mPos.x;
        int w = y + 0xc8000;
        pos.x = x;
        pos.y = w;
        pos.z = z;
        rg.SetObjAndPos(pos, this);
        hit = 0x80000000;
        if (rg.DetectClsn() != 0)
            hit = rg.clsnY;
        mPos.y = hit;
        mStateWork = 2;
        {
            if (!IsCastleFallCutsceneRunning())
                mStateWaitTimer = 30;
            else mStateWaitTimer = 0;
        }
        break;
    }
    case 1:
        mVertAccel = 0;
        mStateWork = 4;
        mIsUnderwater = 1;
        break;
    case 5:
    case 15:
        mStateArg = 1;
        break;
    case 11:
    case 12: {
        s32 idx;
        s16 cosv, sinv;
        if (TryLoadReturnedKeyModel() != 0)
            mStateStep = 0x12;
        mPos.y += 0x64000;
        idx = ((u16)(s16)(mAngle.y + 0x8000) >> 4) * 2;
        cosv = FX_SinCosTable_[idx];
        sinv = FX_SinCosTable_[idx + 1];
        mPos.x += FX_MUL(0xa0000, cosv);
        mPos.z += FX_MUL(0xa0000, sinv);
        mStateTimer = 32;
        mStateArg = 1;
        mVertAccel = 0;
        mStateWork = 5;
        break;
    }
    case 8:
    case 9:
        if (TryLoadReturnedKeyModel() != 0)
            mStateStep = 0x10;
        mStateTimer = 2;
        mStateArg = 1;
        mVertAccel = 0;
        mStateWork = 5;
        break;
    case 13:
    case 17: {
        u8 st2 = mStateStep;
        if (st2 == 0x11) mStateTimer = 2;
        else
            mStateTimer = 32;
        mStateArg = 1;
        mVertAccel = 0;
        mStateWork = 5;
        if (gCurrentSublevel == 0x18)
            func_02012790(0x16);
        else if (gCurrentSublevel == 0x19)
            func_02012790(0x17);
        break;
    }
    case 2:
        if (param1 != 0) {
            mStateStep = 0xa;
            this->SetAnim(data_ov002_0210a7e8[mStateStep], 0, 0x1000, 0);
        } else {
            this->InitWingFeathers(0);
            mStateWork = 3;
            mSpeed.y = 0;
            mVertAccel = 0;
        }
        break;
    default:
        break;
    }

    mIsAirborne = 1;
    mLandSoundPlayed = 0;
    {
        u8 c2 = gCurrentEntranceId;
        if (gCurrentSublevel == 2) {
            if (c2 == 0 || (c2 == 0xe && gPrevReturnState != 1)) {
                func_02012790(0x1d);
            }
        } else if (gCurrentSublevel == 1 && (c2 == 6 || c2 == 7 || (u32)(c2 - 9) <= 1)) {
            func_02012790(0x1d);
        }
    }

    return 1;
}

/* On returning from a key course (gPrevReturnState 1) maps gLastCourseSublevel
 * 0x24/0x26/0x2d/0x2f/0x31 to mKeyModelId 0..4, loads that key's models and starts anim 0x53;
 * returns 1 if a key was loaded. Called by St_LevelEnter_Init. */
int daPly_c::TryLoadReturnedKeyModel() {
    extern u8 gPrevReturnState;
    if (gPrevReturnState == 1) {
        switch (gLastCourseSublevel) {
        case 0x24: mKeyModelId = 0; break;
        case 0x26: mKeyModelId = 1; break;
        case 0x2d: mKeyModelId = 2; break;
        case 0x2f: mKeyModelId = 3; break;
        case 0x31: mKeyModelId = 4; break;
        }

        if (mKeyModelId >= 0) {
            LoadKeyModels(mKeyModelId);
            mLoadedResourceFlags |= 0x10;
            this->SetAnim(0x53, 0x40000000, 0x1000, 0);
            return 1;
        }
    }
    return 0;
}

void daPly_c::StartLevelEntry(int i) {
    extern unsigned char gPrevReturnState;
    unsigned char g;
    mStateStep = data_ov002_020ff240[i];
    g = gPrevReturnState;
    if (g == 2) {
        unsigned char s = mStateStep;
        switch (s) {
        case 4:
            mStateStep = 5;
            break;
        case 8:
            mStateStep = 9;
            break;
        case 0xb:
            mStateStep = 0xc;
            break;
        }
        Heal(-0x880);
        Heal(0x100);
    } else if (g == 1) {
        if (mStateStep == 4) {
            mStateStep = 0xf;
        }
    }
    ChangeState(data_ov002_021104b4);
}

int daPly_c::IsEnteringLevel() {
    if (this->IsStateEnteringLevel() == 0)
        return 0;
    unsigned char s = mStateStep;
    if (s == 8 || s == 9 || s == 0x10)
        return 1;
    return 0;
}

int daPly_c::IsStateEnteringLevel() {

    if (this->IsState(data_ov002_021104b4))
        return 1;
    return this->IsState(data_ov002_0211025c);
}

int daPly_c::func_ov002_020c7f10() {
    unsigned char v;
    if (this->IsState(data_ov002_0211022c) && mStateStep == 0) {
        v = mNoCtrlKind;
        if (v == 0 || v == 1 || v == 0x11 || (unsigned char)(v + 0xfe) <= 1) {
            if (mStateArg == 0) {
                SpawnWaterSplash();
                this->mVertAccel = 0;
                mIsUnderwater = 1;
                mStateArg = 1;
                StartNoControlCamera();
                return 1;
            }
        } else if (v == 8) {
            SpawnWaterSplash();
            this->mVertAccel = 0;
            mIsUnderwater = 1;
            this->SetAnim(0x6b, 0x40000000, 0x1000, 0);
            mStateStep = 9;
        }
    }
    return 0;
}

/* Picks the camera for a no-control kind: StartDanceCutscene(-1) for kinds 0, 1 and 0x11,
 * StartDanceCutscene(5) for kind 3, otherwise dCamera_c::SetNoControlState. Also starts
 * anim 0x19 (0xac underwater), zeroes the vertical speed and skips the ground update.
 * Called from func_ov002_020c7f10, func_ov002_020c8714 and WaitForNoControlLanding. */
void daPly_c::StartNoControlCamera() {
    extern dCamera_c *gCamera;
    u8 s = mNoCtrlKind;
    dCamera_c *g = gCamera;
    if (s == 0 || s == 1 || s == 0x11) {
        g->StartDanceCutscene(mPlayerNo, -1);
    } else if (s == 3) {
        g->StartDanceCutscene(mPlayerNo, 5);
    } else {
        g->SetNoControlState(mPlayerNo);
    }
    if (mIsUnderwater != 0) {
        this->SetAnim(0xac, 0x40000000, 0x1000, 0);
        this->mVertAccel = 0;
    } else {
        this->SetAnim(0x19, 0x40000000, 0x1000, 0);
    }
    {
        u8 t = mNoCtrlKind;
        if (t == 0 || t == 3) {
            mStateStep = 1;
        } else {
            mStateStep = 2;
        }
    }
    this->mSpeed.y = 0;
    this->mVertAccel = this->mSpeed.y;
    mSkipGroundUpdate = 1;
    mIsBodyClsnEnabled = 0;
    Sound::PlayCharVoice(mCharacter, 0x1c, mCamSpacePos);
    if (mStatePhase != 0) return;
    func_02012790(0x2d);
}

int daPly_c::St_NoControl_Cleanup() {
    int v = 0x1000;
    if (mIsMega)
        v = 0x3000;
    mScale.x = v;
    mScale.y = v;
    mScale.z = v;
    if (mNoCtrlKind == 0x11)
        KuppaScript::End();
    return 1;
}

int daPly_c::St_NoControl_Main() {
    u8 mode = mNoCtrlKind;
    if (mode == 0 || mode == 1 || (mode == 0x11 && mStateStep != 0x18)) {
        if (KuppaScript::IsDanceRotateCutsceneRunning() == 0) {
            mAngle.y = GetAngleToCamera(mPlayerNo);
            mPrevAngle.y = mAngle.y;
        }
    }

    switch (mStateStep) {
    case 0:
        WaitForNoControlLanding();
        break;
    case 1:
        if (func_ov002_020c94a4() != 0)
            return 1;
        break;
    case 2:
    case 9:
        func_ov002_020c92fc();
        break;
    case 10:
        func_ov002_020c9288();
        break;
    case 20:
        OpenNoControlMessage();
        return 1;
    case 21:
        if (WaitNoControlMessage() != 0)
            return 1;
        break;
    case 3:
    case 6:
        if (mStateWaitTimer == 0)
            mHorzSpeed = 0;
        if (mNoCtrlKind == 6 && mIsUnderwater != 0) {
            mVertAccel = 0;
            mSpeed.y = 0;
        } else {
            func_ov002_020c9718();
        }
        if (mNoCtrlKind == 0 || mNoCtrlKind == 3)
            return 1;
        break;
    case 4:
    case 5:
        if (func_ov002_020c9128() != 0)
            return 1;
        break;
    case 7:
    case 8:
        UpdateEnterDoor();
        break;
    case 11:
        UpdateBooCageRise();
        break;
    case 12:
        UpdateBooCageShrink();
        break;
    case 13:
        UpdateBooCageFall();
        break;
    case 14:
        UpdateWaitBeforeWalk();
        break;
    case 15:
        UpdateWalkIntoStarDoor();
        break;
    case 16:
        UpdateUnlockKeyDoor();
        break;
    case 17:
        UpdateMegaGrow();
        break;
    case 18:
        UpdateUnlockStarDoor();
        break;
    case 19:
        if (mIsOpeningBigDoor == 0)
            this->ChangeState(data_ov002_0211013c);
        break;
    case 22:
        if (mIsAirborne == 0) {
            this->SetAnim(0x98, 0x40000000, 0x1000, 0);
            mStateStep = 0x17;
        }
        break;
    case 23: {
        int id = this->GetBodyModelID(param1 & 0xff, 0);
        if (mModels.mBodyModels[id]->WillHitFrame(0x1c))
            mHasNoCap = 0;
        if (this->FinishedAnim())
            this->ChangeState(data_ov002_0211013c);
        break;
    }
    case 24:
        func_ov002_020c8714();
        break;
    case 25:
        if (func_ov002_020c8540() != 0)
            return 1;
        break;
    case 26:
        if (UpdateHeadTrackTarget() != 0)
            return 1;
        break;
    }

    AdvanceAnims();
    return 1;
}

/* St_NoControl step 26: eases mAngleYSpeed toward the vertical angle to mStateTarget
 * (measured from 0x64000 above the player) and turns the head with it. */
unsigned char daPly_c::UpdateHeadTrackTarget() {
    Vector3 v;
    short ang;
    v.x = this->mPos.x;
    v.y = this->mPos.y;
    v.z = this->mPos.z;
    v.y += 0x64000;
    ang = Vec3_VertAngle(&mStateTarget, &v);
    ApproachLinear2(this->mAngleYSpeed, -ang, 0x400);
    mHeadRot[0] = 0;
    mHeadRot[1] = 0;
    mHeadRot[0] = this->mAngleYSpeed;
    mHeadRotMode = 3;
    return 0;
}

int daPly_c::func_ov002_020c8540() {
    extern int gNextActorUpdateMask;
    u32 s8;
    int id;

    s8 = this->param1;
    if (s8 <= 1) {
        id = this->GetBodyModelID(s8 & 0xff, 0);
        if (mModels.mBodyModels[id]->WillHitFrame(data_ov002_020ff138[s8])) {
            mHasNoCap = 1;
        }
        s8 = this->param1;
        id = this->GetBodyModelID(s8 & 0xff, 0);
        if (mModels.mBodyModels[id]->WillHitFrame(data_ov002_020ff13c[s8])) {
            mHasNoCap = 0;
        }
    }
    if (mStateArg == 0) {
        s8 = this->param1;
        id = this->GetBodyModelID(s8 & 0xff, 0);
        if (mModels.mBodyModels[id]->WillHitFrame(data_ov002_020ff110[s8])) {
            char* o;
            mFlags |= 0x800000;
            o = (char *)mTalkActor;
            if (o != 0) {
                ((dActor_c *)o)->mFlags &= ~0x800000;
            }
            gNextActorUpdateMask |= 0x800000;
            Message::OpenMessage(data_ov002_020ff108[this->param1]);
            mStateArg = 1;
            return 1;
        }
    } else {
        char* o;
        if (data_0209d660 != 0) return 1;
        gNextActorUpdateMask &= ~0x800000;
        mFlags &= ~0x800000;
        o = (char *)mTalkActor;
        if (o != 0) {
            ((dActor_c *)o)->mFlags |= 0x800000;
            mTalkActor = 0;
        }
        if (this->FinishedAnim()) {
            this->ChangeState(data_ov002_0211013c);
        }
    }
    return 0;
}

/* func_ov002_020c8714 @ 0x020c8714 (ov002, size 0x268)
 * daPly_c cap-power ending update: while active, ducks the music, damps the
 * forward speed (or launches on variant 1), and streams the sparkle trail;
 * when the anim finishes either spawns the cap-return actor with the level
 * fanfare (mode 0x10) or spawns the star and hands the player to it.
 */
int daPly_c::func_ov002_020c8714() {
    if (mStateArg == 0) {
        Sound::ChangeMusicVolume(0x14, 0x15666);
        if (mStateTimer == 0) {
            this->mHorzSpeed = FX_MUL(this->mHorzSpeed, 0xf60);
            if (mIsAirborne == 0) {
                this->mHorzSpeed = 0;
                this->mSpeed.y = 0;
                this->SetAnim(0x51, 0x40000000, 0x1000, 0);
                mStateArg = 1;
            }
        } else if (mStateTimer == 1) {
            this->SetAnim(0x56, 0, 0x1000, 0);
            this->mHorzSpeed = 0x1a000;
            this->mSpeed.y = 0x38000;
            mIsAirborne = 1;
            mLandSoundPlayed = 0;
        }
        Vector3 v = mPos;
        v.y = mPos.y + 0x3c000;
        mParticle1 = Particle::System::New(mParticle1, 0x27, v.x, v.y, v.z, 0, 0);
    } else if (this->FinishedAnim() != 0) {
        if (mNoCtrlKind == 0x10) {
            mStateStep = 0x19;
            this->SetAnim(0x99, 0x40000000, 0x1000, 0);
            mTalkActor = 0;
            if (this->param1 <= 1) {
                mTalkActor = Spawn(0x10d, (this->param1 << 8) | 0xf, mPos, 0, this->mAreaId, -1);
            }
            switch (this->param1) {
            case 0:
                Sound::PlayBank0(0xd9, mCamSpacePos);
                break;
            case 1:
                Sound::PlayBank0(0xda, mCamSpacePos);
                break;
            case 2:
                Sound::PlayBank0(0xdb, mCamSpacePos);
                break;
            }
        } else {
            daStar_c *st;
            this->mSpeed.y = 0;
            mAttachOffsetY = 0x187;
            StartNoControlCamera();
            st = (daStar_c *)Spawn(0xb2, 0x6f, mPos, &mAngle, this->mAreaId, -1);
            if (st != 0)
                st->CollectNoPose(this);
        }
        mStateArg = 0;
    }
    return 0;
}

/* NoControl step 0x10 of kind 0xb (TryTalkToKeyDoor, started by StartUnlockKeyDoor; daDoor_c's
 * St_UnlockingWithKey): plays sound 0x3b at frame 0x5f and 0x42 at 0x3c of the animation, and
 * when it ends runs FinishDoorSequence and goes back to anim 0x47. */
int daPly_c::UpdateUnlockKeyDoor() {
    extern void func_02012694(unsigned int a, const Vector3 *);
    int id;

    id = this->GetBodyModelID(this->param1 & 0xff, 0);
    if (mModels.mBodyModels[id]->WillHitFrame(0x5f)) {
        func_02012694(0x3b, &mCamSpacePos);
    } else {
        id = this->GetBodyModelID(this->param1 & 0xff, 0);
        if (mModels.mBodyModels[id]->WillHitFrame(0x3c)) {
            func_02012694(0x42, &mCamSpacePos);
        } else if (this->FinishedAnim()) {
            FinishDoorSequence();
            this->SetAnim(0x47, 0, 0x1000, 0);
            mRootMotionMode = 0;
        }
    }
    return 0;
}

/* NoControl step 0xf of kind 0xa (TryEnterStarDoor): walks toward mStateTarget in anim 0x48; on
 * the first arrival it re-aims mStateTarget 0x12c000 past mStateAnchor along the door angle in
 * mAngleXSpeed, on the second it runs FinishDoorSequence. */
int daPly_c::UpdateWalkIntoStarDoor() {
    int spd = this->mHorzSpeed >> 3;
    if (spd < 0x400) spd = 0x400;
    this->SetAnim(0x48, 0, spd, 0);
    this->mPrevAngle.y = Vec3_HorzAngle(&mPos, &mStateTarget);
    this->mAngle.y = this->mPrevAngle.y;
    if (VEC_Distance(&mPos, &mStateTarget) < 0xa000) {
        if (mStateArg == 0) {
            mStateArg = 1;
            /* First entry constructs it: guard, three stores, ~Vector3() registration. */
            static Vector3 sAnchorOff(0, 0, 0x12c000);
            Vec3_RotateYAndTranslate(&mStateTarget, &mStateAnchor, mAngleXSpeed, &sAnchorOff);
        } else {
            FinishDoorSequence();
        }
    }
    return 0;
}

/* NoControl step 0xe: when the 20 frame mStateTimer set by StartWaitBeforeWalk runs out, sets
 * the walking speed 0xa000 and moves to step 0xf. */
int daPly_c::UpdateWaitBeforeWalk() {
    if (mStateTimer == 0) {
        this->mHorzSpeed = 0xa000;
        mStateStep = 0xf;
    }
    return 0;
}

/* NoControl step 0x12 of kind 0xe (TryTalkToDoor, started by StartUnlockStarDoor; daDoor_c's
 * St_UnlockingWithStar): dims the music to volume 0x14, plays sound 0x3a at frame 0x40, and when
 * the anim ends shows the door message (0x188, or 0x29 when mStateArg is set) in front of the
 * player. */
int daPly_c::UpdateUnlockStarDoor() {
    Vector3 v;
    Sound::ChangeMusicVolume(0x14, 0x15666);
    {
        int id = GetBodyModelID(param1 & 0xff, false);
        dExtAnmModel_c *model = mModels.mBodyModels[id];
        dExtFrameCtrl_c *a = &static_cast<dExtFrameCtrl_c &>(*model);
        if (a->WillHitFrame(0x40))
            func_02012790(0x3a);
    }
    if (FinishedAnim() != 0) {
        /* First entry constructs it: guard, three stores, ~Vector3() registration. */
        static Vector3 sDoorMsgOff(0, 0x96000, 0x64000);
        Vec3_RotateYAndTranslate(&v, &mPos, this->mAngle.y, &sDoorMsgOff);
        mRestoreMusicVolume = 1;
        {
            u16 *fl = &this->mStateFlags;
            *fl |= 0x400;
        }
        {
            u8 saved = mIsOpeningBigDoor;
            unsigned int msg = 0x188;
            if (mStateArg)
                msg = 0x29;
            ShowMessage(*this, msg, &v, 0, 2);
            mIsOpeningBigDoor = saved;
        }
    }
    return 0;
}

/* NoControl steps 7 and 8 of kind 7 (CanEnterDoor, started by StartEnterDoor): when the door
 * anim ends, marks mIsOpeningBigDoor if a level change is queued (gNextSublevel >= 0), then
 * FinishDoorSequence and back to anim 0x47. */
int daPly_c::UpdateEnterDoor() {
    if (this->FinishedAnim()) {
        if (gNextSublevel >= 0)
            mIsOpeningBigDoor = 1;
        FinishDoorSequence();
        mRootMotionMode = 0;
        this->SetAnim(0x47, 0, 0x1000, 0);
    }
    return 0;
}

/* NoControl step 0x11 (started by StartMegaGrow): grows mScale by 0xf0 a frame up to 0x3000,
 * sparkles at anim frames 4 and 2 (kPtclMegaGrowA/B) and at frame 0x2f calls ClearNoControl
 * (only mIsNoControl and collider flag 4) and starts the 600 frame Mega timer; from that frame a
 * player not underwater may leave through CheckWaitCancels, and when the anim ends it returns to
 * the walk state, or to MetalWaterGround underwater. */
int daPly_c::UpdateMegaGrow() {
    Vector3 v;
    int val;
    int id;

    val = this->mScale.y + 0xf0;
    if (val >= 0x3000) val = 0x3000;
    this->mScale.x = val;
    this->mScale.y = val;
    this->mScale.z = val;

    v.x = this->mPos.x;
    v.y = this->mPos.y;
    v.z = this->mPos.z;
    v.y = this->mPos.y + FX_MUL(this->mScale.y, 0x50000);

    id = this->GetBodyModelID(param1 & 0xff, 0);
    if (mModels.mBodyModels[id]->WillHitFrame(4)) {
        Particle::System::NewSimple(kPtclMegaGrowA, v.x, v.y, v.z);
    } else {
        id = this->GetBodyModelID(param1 & 0xff, 0);
        if (mModels.mBodyModels[id]->WillHitFrame(2)) {
            Particle::System::NewSimple(kPtclMegaGrowB, v.x, v.y, v.z);
        }
    }

    id = this->GetBodyModelID(param1 & 0xff, 0);
    if (mModels.mBodyModels[id]->WillHitFrame(0x2f)) {
        ClearNoControl();
        mMegaTimer = 600;
    }

    dExtFrameCtrl_c &anim = *mModels.mBodyModels[GetBodyModelID(param1 & 0xff, 0)];
    if ((unsigned int)(anim.currFrame << 4) >> 0x10 >= 0x2f) {
        if (mIsUnderwater == 0) {
            if (CheckWaitCancels(0))
                return 0;
        }
    }

    if (this->FinishedAnim()) {
        if (mIsUnderwater != 0)
            this->ChangeState(data_ov002_021106ac);
        else
            this->ChangeState(data_ov002_0211013c);
    }
    return 0;
}

/* NoControl step 0xd of kind 9 (JumpIntoBooCage): keeps shrinking mScale by 0x80 a frame (floor
 * 0) while falling; on landing it calls EnterBigBoosHaunt and moves to step 6. */
int daPly_c::UpdateBooCageFall() {
    int *p0 = &this->mScale.x;
    int *p1 = &this->mScale.y;
    int *p2 = &this->mScale.z;
    *p0 -= 0x80;
    *p1 -= 0x80;
    *p2 -= 0x80;
    if (this->mScale.x < 0) {
        this->mScale.x = 0;
        this->mScale.y = 0;
        this->mScale.z = 0;
    }
    if (mIsAirborne == 0) {
        EnterBigBoosHaunt();
        mStateStep = 6;
    }
    return 0;
}

/* NoControl step 0xc of kind 9: shrinks mScale by 0x80 a frame; at anim frame 1 the first pass
 * only sets mStateArg, the next starts anim 0x43 head down (mAngle.x 0x4000, falling gravity,
 * sound 0x1a) and moves to step 0xd, UpdateBooCageFall. */
int daPly_c::UpdateBooCageShrink() {

    this->mScale.x -= 0x80;
    this->mScale.y -= 0x80;
    this->mScale.z -= 0x80;

    unsigned int id = GetBodyModelID(param1 & 0xff, false);
    if (mModels.mBodyModels[id]->WillHitFrame(1)) {
        if (this->mStateArg == 0) {
            this->mStateArg = 1;
        } else {
            this->SetAnim(0x43, 0x40000000, 0x1000, 0);
            this->mStateStep = 0xd;
            this->mVertAccel = -0x4000;
            mAngle.x = 0x4000;
            Sound::PlayBank0(0x1a, mCamSpacePos);
        }
    }
    return 0;
}

/* NoControl step 0xb of kind 9, after StartBooCageJump: slides x and z toward the cage in
 * mStateTarget at 0x8000 a frame and lifts y toward 0x190000 above mGroundY; when the lift
 * finishes it plays anim 0x56 and moves to step 0xc, UpdateBooCageShrink. */
int daPly_c::UpdateBooCageRise() {
    typedef unsigned int u32;
    typedef int s32;
    typedef unsigned char u8;
    int mid;
    ApproachLinear(this->mPos.x, this->mStateTarget.x, 0x8000);
    ApproachLinear(this->mPos.z, this->mStateTarget.z, 0x8000);
    if (Math_Function_0203b14c(&mPos.y, (this->mGroundY) + 0x190000, 0x200, 0x64000, 0x10000) ==
        0) {
        this->mStateStep = 0xc;
        this->SetAnim(0x56, 0, 0x1000, 0);
        this->mStateArg = 0;
    }
    if (this->IsAnim(0x56) != 0) {
        mid = this->GetBodyModelID((param1) & 0xff, 0);
        if (mModels.mBodyModels[mid]->WillHitFrame(0) != 0) {
            Sound::PlayBank0(6, mCamSpacePos);
        }
    }
    return 0;
}

int daPly_c::func_ov002_020c9128() {

    if (mStateStep == 4) {
        ApproachLinear2(mAngleYSpeed, 0x1000, 0x400);
    } else {
        if (ApproachLinear2(mAngleYSpeed, 0x4000, 0x100)) {
            this->ChangeState(data_ov002_0211013c);
            return 1;
        }
    }
    mHeadRot[0] = 0;
    mHeadRot[1] = 0;
    mHeadRot[2] = mAngleYSpeed;
    mHeadRotMode = 2;
    return 0;
}

/* NoControl step 0x15: holds while a message is up (data_0209d660), then clears the actor-update
 * flag 0x800000 and, when the anim ends, returns to the swim or walk state. */
int daPly_c::WaitNoControlMessage() {
    extern int gNextActorUpdateMask;
    if (data_0209d660 != 0) return 1;
    mFlags &= ~0x800000;
    gNextActorUpdateMask &= ~0x800000;
    if (this->FinishedAnim()) {
        if (mIsUnderwater != 0)
            this->ChangeState(data_ov002_0211067c);
        else
            this->ChangeState(data_ov002_0211013c);
    }
    return 0;
}

/* NoControl step 0x14: once mStateTimer runs out it opens the message whose id SetNoControlState
 * stored in mAttachOffsetY and moves to step 0x15, WaitNoControlMessage. */
int daPly_c::OpenNoControlMessage() {
    if (mStateTimer == 0) {
        Message::OpenMessage((short)mAttachOffsetY);
        mStateStep = 0x15;
    }
    return 0;
}

int daPly_c::func_ov002_020c9288() {

    if (!IsChangingCap()) {
        if (mStatePhase == 0) {
            StartEvent(6);
            mStatePhase = 1;
        } else if (mIsUnderwater != 0) {
            this->ChangeState(data_ov002_0211067c);
        } else {
            this->ChangeState(data_ov002_0211013c);
        }
    }
    return 0;
}

int daPly_c::func_ov002_020c92fc() {
    extern int gNextActorUpdateMask;
    extern dCamera_c *gCamera;
    int flag = 0;
    this->mSpeed.y = 0;

    if (mAttachOffsetY != -1) {
        if (mIsUnderwater == 0) {
            int id = this->GetBodyModelID(param1 & 0xff, flag);
            if (mModels.mBodyModels[id]->WillHitFrame(0x20))
                flag = 1;
        } else {
            if (this->FinishedAnim()) flag = 1;
        }
    }

    if (flag != 0) {
        mStateTimer = 20;
        mStateStep = 0x14;
        this->mSpeed.y = 0;
        mFlags |= 0x800000;
        gNextActorUpdateMask |= 0x800000;
        return 0;
    }

    if (this->FinishedAnim()) {
        if (mStateStep == 9) {
            if (!IsVsMode()) {
                if ((gSaveBlock.file.flags2 & 0x10000000) == 0 &&
                    SaveData::IsCharacterUnlocked(0) == 0 && mHatCharacter == 0 &&
                    mPrevCharacter == 3) {
                    mStateStep = 0xa;
                    mStatePhase = 0;
                    gCamera->SetLookTargetState(mPlayerNo, 0);
                    return 0;
                }
            }
        }
        if (mIsUnderwater != 0)
            this->ChangeState(data_ov002_0211067c);
        else
            this->ChangeState(data_ov002_0211013c);
    }
    return 0;
}

int daPly_c::func_ov002_020c94a4() {
    extern s8 gReturnSublevel;
    unsigned short st;

    this->mSpeed.y = 0;

    st = mStateTimer;
    if (st != 0) {
        unsigned char sub;
        if (st == 1) {
            sub = mNoCtrlKind;
            if (sub == 0) {
                if (gCurrentSublevel == 0x21) {
                    gReturnSublevel = 4;
                    gReturnEntranceId = 7;
                }
                ExitLevel();
                mStateStep = 6;
            } else if (sub == 3) {
                switch (gCurrentSublevel) {
                case 0x24:
                    gReturnSublevel = 2;
                    gReturnEntranceId = 0xa;
                    break;
                case 0x26:
                    gReturnSublevel = 4;
                    gReturnEntranceId = 9;
                    break;
                case 0x2d:
                    gReturnSublevel = 0x32;
                    gReturnEntranceId = 3;
                    break;
                case 0x2f:
                    gReturnSublevel = 3;
                    gReturnEntranceId = 0;
                    break;
                case 0x31:
                    gReturnSublevel = 5;
                    gReturnEntranceId = 0xb;
                    break;
                }
                ExitLevel();
                mStateStep = 6;
            }
        }
        return 1;
    }

    {
        int id = this->GetBodyModelID(param1 & 0xff, 0);
        if (mModels.mBodyModels[id]->WillHitFrame(0x20))
            mStateTimer = 60;
    }
    return 0;
}

/* NoControl step 0: waits until the player is on the ground or underwater, then starts the no-
 * control camera for kinds 0, 1, 2, 3 and 0x11, plays anim 0x6b at step 9 for kind 8, and for
 * every other kind stands still in anim 0x47 at step 3. */
int daPly_c::WaitForNoControlLanding() {
    u8 st;

    if (mIsAirborne == 0 || mIsUnderwater != 0) {
        this->mSpeed.y = 0;
        st = mNoCtrlKind;
        if (st == 0 || st == 1 || st == 0x11 || (u8)(st + 0xfe) <= 1) {
            StartNoControlCamera();
        } else if (st == 8) {
            this->SetAnim(0x6b, 0x40000000, 0x1000, 0);
            mStateStep = 9;
        } else {
            this->SetAnim(0x47, 0, 0x1000, 0);
            mStateStep = 3;
        }
    }
    return 0;
}

void daPly_c::func_ov002_020c9718() {
    int r2;
    if (mIsUnderwater == 0)
        return;
    mSpeed.y = GetWaterIdleVertSpeed();
    r2 = gWaterHeight - 0x50000;
    if (mPos.y < r2)
        return;
    if (mSpeed.y >= 0)
        mPos.y = r2;
}

int daPly_c::St_NoControl_Init() {
    extern void (daPly_c::*data_ov002_02110884[])();
    mIsControlDisabled = 1;
    mStatePhase = 0;
    DisableInteraction();
    ReleaseHeldActor();
    mRidingShell = 0;
    mHeldObj = 0;
    mGrabbedByActor = 0;
    mIsOpeningBigDoor = 0;
    (this->*data_ov002_02110884[mNoCtrlKind])();
    return 1;
}

/* NoControl kind 0x13 init: step 0x13 with speed zero. CanEnterDoor and TryExitWhiteDoorWithStar
 * accept that step while mIsOpeningBigDoor is set, and St_NoControl_Main returns to the walk
 * state once the flag clears. FinishDoorSequence parks at the same step. */
void daPly_c::StartWaitForBigDoor() {
    mStateStep = 19;
    this->mHorzSpeed = 0;
    this->mSpeed.y = 0;
}

/* The no-control kind 18 init (daC_Jugem_c asks for SetNoControlState(0x12)): sets step
 * 0x1a and stands the player still in anim 0x47 so UpdateHeadTrackTarget can follow
 * mStateTarget. */
void daPly_c::StartHeadTrackTarget() {
    mStateStep = 0x1a;
    mAngleYSpeed = 0;
    this->SetAnim(0x47, 0, 0x1000, 0);
    this->mHorzSpeed = 0;
    this->mSpeed.y = 0;
}

void daPly_c::func_ov002_020c9840() {
    mHasNoCap = 0;
    mStateStep = 0x18;
    this->SetAnim(0x47, 0, 0x1000, 0);
    mStateTimer = 2;
    this->mHorzSpeed = 0;
    this->mSpeed.y = 0;
    mStateArg = 0;
    Sound::PlayCharVoice(mCharacter, 4, mCamSpacePos);
}

void daPly_c::func_ov002_020c98a4() {
    extern dCamera_c *gCamera;
    mHasNoCap = 0;
    mStateStep = 0x18;
    this->SetAnim(0x47, 0, 0x1000, 0);
    mStateTimer = 2;
    this->mHorzSpeed = 0;
    this->mSpeed.y = 0;
    mStateArg = 0;
    gCamera->SetFocusPlayerState(mPlayerNo);
}

/* NoControl kind 0xf init: daObjMarioCap_c::Taken asks for it (SetNoControlState(0xf), then
 * SetNewHatCharacter). Sets mHasNoCap; airborne goes to step 0x16 with anim 0x54, otherwise step
 * 0x17 with anim 0x98, which clears mHasNoCap again at frame 0x1c, so the player puts the cap
 * on; plays voice 0x29. */
void daPly_c::StartPutOnCap() {
    this->mHasNoCap = 1;
    if (this->mIsAirborne) {
        this->mStateStep = 0x16;
        this->SetAnim(0x54, 0x40000000, 0x1000, 0);
    } else {
        this->mStateStep = 0x17;
        this->SetAnim(0x98, 0x40000000, 0x1000, 0);
    }
    this->mHorzSpeed = 0;
    this->mSpeed.y = 0;
    Sound::PlayCharVoice(this->mCharacter, 0x29, this->mCamSpacePos);
}

/* NoControl kind 0xe init (TryTalkToDoor, daDoor_c's St_UnlockingWithStar): step 0x12, anim
 * 0x92, spawns actor 0xb2 (daStar_c) at the player and stands still; UpdateUnlockStarDoor runs
 * from there. */
void daPly_c::StartUnlockStarDoor() {
    this->mStateStep = 0x12;
    this->SetAnim(0x92, 0x40000000, 0x1000, 0);
    dActor_c::Spawn(0xb2, 0xffff, this->mPos, &this->mAngle, this->mAreaId, -1);
    this->mHorzSpeed = 0;
    this->mSpeed.y = 0;
}

/* NoControl kind 0xd init (the Mega Mushroom grab): step 0x11, anim 0x9a and the two start
 * sparkles kPtclMegaGrowStartA/B; UpdateMegaGrow does the growing. */
void daPly_c::StartMegaGrow() {
    Vector3 v;

    mStateStep = 0x11;
    this->SetAnim(0x9a, 0x40000000, 0x1000, 0);

    this->mHorzSpeed = 0;
    this->mSpeed.y = 0;

    v.x = this->mPos.x;
    v.y = this->mPos.y;
    v.z = this->mPos.z;
    v.y = this->mPos.y + 0x28000;
    Particle::System::NewSimple(kPtclMegaGrowStartA, v.x, v.y, v.z);

    v.y = this->mPos.y + FX_MUL(this->mScale.y, 0x50000);
    Particle::System::NewSimple(kPtclMegaGrowStartB, v.x, v.y, v.z);
}

/* NoControl kind 0xb init (TryTalkToKeyDoor, daDoor_c's St_UnlockingWithKey): root motion on,
 * ground update and body collision off, no gravity, step 0x10, anim 0x93. */
void daPly_c::StartUnlockKeyDoor() {
    mRootMotionMode = 1;
    mSkipGroundUpdate = 1;
    mIsBodyClsnEnabled = 0;
    this->mVertAccel = 0;
    this->mHorzSpeed = 0;
    this->mSpeed.y = 0;
    mStateStep = 0x10;
    this->SetAnim(0x93, 0x40000000, 0x1000, 0);
}

/* NoControl kind 0xc init and the tail of StartEnterStarDoor: step 0xe, anim 0x47, mStateTimer
 * 20, standing still; UpdateWaitBeforeWalk starts the walk when the timer runs out. */
void daPly_c::StartWaitBeforeWalk() {
    mStateStep=0xe;
    this->SetAnim(0x47, 0, 0x1000, 0);
    mStateTimer = 20;
    this->mHorzSpeed=0;
    this->mSpeed.y = 0;
}

/* NoControl kind 0xa init (TryEnterStarDoor): ground update and body collision off, no gravity,
 * then StartWaitBeforeWalk. */
void daPly_c::StartEnterStarDoor() {
    mSkipGroundUpdate = 1;
    mIsBodyClsnEnabled = 0;
    this->mVertAccel = 0;
    StartWaitBeforeWalk();
}

/* NoControl kind 9 init (JumpIntoBooCage): step 0xb with body collision off; airborne it plays
 * anim 0x56 and sound 6, otherwise anim 0x4f and PlayJumpSound. */
void daPly_c::StartBooCageJump() {
    this->mStateStep = 0xb;
    this->mIsBodyClsnEnabled = 0;
    if (this->mIsAirborne) {
        this->SetAnim(0x56, 0, 0x1000, 0);
        Sound::PlayBank0(6, this->mCamSpacePos);
    } else {
        this->SetAnim(0x4f, 0x40000000, 0x1000, 0);
        this->PlayJumpSound(0);
    }
    this->mVertAccel = 0;
    this->mHorzSpeed = 0;
    this->mSpeed.y = 0;
}

void daPly_c::func_ov002_020c9c00() {
    if(mIsAirborne!=0){
        this->SetAnim(0x54, 0x40000000, 0x1000, 0);
    }
    mStateStep=0;
    this->mHorzSpeed=0;
    this->mSpeed.y = 0;
}

/* NoControl kind 7 init (CanEnterDoor leaves the door side 0 or 1 in mStateStep): starts the
 * door anim data_ov002_020ff118[side] and moves to step 7 + side, UpdateEnterDoor, with root
 * motion on and ground update and body collision off. */
void daPly_c::StartEnterDoor() {
    this->SetAnim(data_ov002_020ff118[mStateStep], 0x40000000, 0x1000, 0);
    this->mStateStep += 7;
    mRootMotionMode = 1;
    mSkipGroundUpdate = 1;
    mIsBodyClsnEnabled = 0;
    this->mVertAccel = 0;
    this->mHorzSpeed = 0;
    this->mSpeed.y = 0;
}

void daPly_c::func_ov002_020c9cc0() {
    mStateWaitTimer = 3;
    mStateStep = 6;
    mSkipGroundUpdate = 1;
    mIsBodyClsnEnabled = 0;
    if (this->mSpeed.y >= 0x14000)
        this->mSpeed.y = 0x14000;
    if (gNextSublevel == 0x26 || gNextSublevel == 0x12)
        mOpacity = 0;
}

void daPly_c::func_ov002_020c9d1c() {
    mStateStep=4;
    mAngleYSpeed=0x4000;
    this->SetAnim(0x47, 0, 0x1000, 0);
    this->mHorzSpeed=0;
    this->mSpeed.y = 0;
}

/* NoControl kind 4 init (daWanwan's stump asks for it; func_ov002_020c9de4 calls it too): turns
 * the player to face the camera (GetAngleToCamera), clears step and mStateArg and stands still,
 * starting anim 0x54 first if airborne or riding a shell. */
void daPly_c::StartNoControlFacingCamera() {
    if (mIsAirborne != 0 || IsRidingShell(this)) {
        this->SetAnim(0x54, 0x40000000, 0x1000, 0);
    }
    this->mAngle.y = GetAngleToCamera(mPlayerNo);
    this->mPrevAngle.y = this->mAngle.y;
    mStateStep = 0;
    mStateArg = 0;
    this->mHorzSpeed = 0;
}

// leftover: member form DIFFs
extern "C" {
void func_ov002_020c9de4(daPly_c *player) {
    player->EndMetal();
    player->EndVanish();
    player->EndMega();
    player->EndFire();
    player->StartNoControlFacingCamera();
}
}

void daPly_c::ClearNoControl() {
    if (mIsNoControl != 1) return;
    mIsNoControl = 0;
    this->mdCcAcPos_c.flags &= ~4;
}

void daPly_c::DisableInteraction() {

    mIsNoControl = 1;
    mdCcAcPos_c.flags |= 4u;
}

int daPly_c::Unk_020c9e5c(unsigned char h) {
    if (!IsState(data_ov002_0211022c))
        return 0;
    if (mNoCtrlKind != h)
        return 0;
    switch (h) {
    case 0:
    case 3: {
        unsigned char s = mStateStep;
        if (s == 1)
            return 1;
    } break;
    case 0x11: {
        unsigned char s = mStateStep;
        if (s == 0x18)
            return 1;
    }
        /* fallthrough */
    case 1:
    case 2: {
        unsigned char s = mStateStep;
        if (s == 2 || (unsigned char)(s + 0xec) <= 1)
            return 1;
    } break;
    case 4: {
        unsigned char s = mStateStep;
        if (s == 3)
            return 1;
    } break;
    case 5: {
        unsigned char s = mStateStep;
        if ((unsigned char)(s + 0xfc) <= 1)
            return 1;
    } break;
    case 6: {
        unsigned char s = mStateStep;
        if (s == 6)
            return 1;
    } break;
    case 7: {
        unsigned char s = mStateStep;
        if ((unsigned char)(s + 0xf9) <= 1)
            return 1;
    } break;
    case 8: {
        unsigned char s = mStateStep;
        if (s == 9 || (unsigned char)(s + 0xec) <= 1)
            return 1;
    } break;
    case 9: {
        unsigned char s = mStateStep;
        if ((unsigned char)(s + 0xf5) <= 2)
            return 1;
    } break;
    case 0xa:
    case 0xc: {
        unsigned char s = mStateStep;
        if ((unsigned char)(s + 0xf2) <= 1)
            return 1;
    } break;
    case 0xb: {
        unsigned char s = mStateStep;
        if (s == 0x10)
            return 1;
    } break;
    case 0xd: {
        unsigned char s = mStateStep;
        if (s == 0x11)
            return 1;
    } break;
    case 0xe: {
        unsigned char s = mStateStep;
        if (s == 0x12)
            return 1;
    } break;
    case 0xf: {
        unsigned char s = mStateStep;
        if ((unsigned char)(s + 0xea) <= 1)
            return 1;
    } break;
    case 0x10: {
        unsigned char s = mStateStep;
        if ((unsigned char)(s + 0xe8) <= 1)
            return 1;
    } break;
    }
    return 0;
}

int daPly_c::IsStateNoControl() {
    return this->IsState(data_ov002_0211022c);
}

/* Common end of the door steps: with mIsOpeningBigDoor set it parks at step 0x13 (see
 * StartWaitForBigDoor), otherwise it returns to the walk state. */
void daPly_c::FinishDoorSequence() {

    if (mIsOpeningBigDoor) {
        mStateStep = 0x13;
        return;
    }
    this->ChangeState(data_ov002_0211013c);
}

/* Flags the player as opening a big door. */
void daPly_c::OpenBigDoor() {
    mIsOpeningBigDoor = 1; /* +0x70b */
}

int daPly_c::Unk_020ca150(unsigned char a) {
    if (IsState(data_ov002_0211022c)) {
        if (a == 4) {
            this->ChangeState(data_ov002_0211013c);
            return 1;
        }
        if (a == 5)
            mStateStep = 5;
    }
    return 0;
}

int daPly_c::SetNoControlState(unsigned char a_, int b, unsigned char c_) {

    int a = a_;
    u8 c = c_;

    u8 flag;

    if (this->IsState(data_ov002_0211010c) || this->IsState(data_ov002_02110124)) return 0;

    flag = 0;
    if (a <= 3) {
        if (mIsNoControl != 0) return 0;
        flag = c;
    } else {
        if (mIsNoControl != 0) {
            if (c == 0) return 0;
        }
    }

    mNoCtrlKind = a;
    mAttachOffsetY = b;
    this->ChangeState(data_ov002_0211022c);
    mStatePhase = flag;
    return 1;
}

int daPly_c::IsFallingOutOfLevel() {
    if (IsState(data_ov002_02110124)) {
        if (mStateStep == 1)
            return 1;
    }
    return 0;
}

/* Refuses while airborne and still rising, then takes control, records the
 * cage position in mStateTarget and turns the player to face away from it.
 */

int daPly_c::JumpIntoBooCage(Vector3 &v_) {
    Vector3 *v = &v_;
    if (mIsAirborne) {
        if (mSpeed.y < 0)
            return 0;
    }
    if (!this->SetNoControlState(9, -1, 0))
        return 0;
    mStateTarget = *v;
    mAngle.y = Vec3_HorzAngle(v, &mPos) + 0x8000;
    return 1;
}

int daPly_c::TryTalkToDoor(unsigned char a) {
    if (this->IsState(data_ov002_0211013c) || this->IsState(ST_WAIT) ||
        this->IsState(data_ov002_0211043c)) {
        mStateArg = a;
        this->SetNoControlState(0xe, -1, 0);
        return 1;
    }
    return 0;
}

int daPly_c::IsOpeningDoorWithStar() {
    return this->Unk_020c9e5c(0xe) || this->GetTalkState() > 0;
}

int daPly_c::TryTalkToKeyDoor() {
    if (this->IsState(data_ov002_0211013c) || this->IsState(ST_WAIT) ||
        this->IsState(data_ov002_0211043c)) {
        this->SetNoControlState(0xb, -1, 0);
        return 1;
    }
    return 0;
}

/* daPly_c::Unk_020ca488() @ 0x20ca488 (ov002) -- tail-call veneer to daPly_c::Unk_020c9e5c(unsigned char) (0x20c9e5c) with r1=11.
 */
int daPly_c::Unk_020ca488() {
    return this->Unk_020c9e5c(11);
}

/* Only from the walking, waiting or crouching states. Takes control, records
 * the door position in mStateAnchor and derives the approach point in
 * mStateTarget from it, and turns the player to face the door.
 */

int daPly_c::TryEnterStarDoor(Vector3 &pos_, short kind) {
    if (IsState(data_ov002_0211013c) || IsState(daPly_c::ST_WAIT) || IsState(data_ov002_0211043c)) {
        if (this->SetNoControlState(0xa, -1, 0)) {
            mStateAnchor = pos_;
            mAngleXSpeed = kind;
            mStateArg = 0;
            /* First entry constructs it: guard, three stores, ~Vector3() registration. */
            static Vector3 sStarDoorOff(0, 0, 0x64000);
            Vec3_RotateYAndTranslate(&mStateTarget, &mStateAnchor, mAngleXSpeed, &sStarDoorOff);
            mAngle.y = Vec3_HorzAngle(&pos_, &mPos) + 0x8000;
            return 1;
        }
    }
    return 0;
}

// daPly_c::CanEnterDoor(unsigned char door)
// The +0x48 vcall on the held actor is dActor_c::OnYoshiTryEat (slot 18), and
// it must be spelled as a real C++ virtual call: the C function-pointer cast
// perturbs callee-saved homing rank to this=r4/door=r5, while virtual dispatch
// keeps the natural reverse-arg homing (door=r4, this=r5) the ROM has. See
// notes/mwccarm-codegen.md 6bc.
int daPly_c::CanEnterDoor(unsigned char door) {
    if (IsState(data_ov002_0211022c)) {
        if (!(mStateStep == 0x13 && mIsOpeningBigDoor != 0))
            return 0;
    }
    if (IsState(data_ov002_0211013c) || IsState(daPly_c::ST_WAIT) || IsState(data_ov002_0211022c) ||
        IsState(data_ov002_0211043c)) {
        /* Yoshi with something in his mouth cannot take a door. If its
           OnYoshiTryEat() code is 6 (enemies such as daKrb_c and daSpd_c,
           and the small crate daObjBlockS_c) or 1 (daBttBk_c, or another
           daPly_c), he spits it out first; any other code (4 for a coin, a
           cap, a key or a star; 5; ...) just refuses the door. */
        if (mObjInMouth != 0) {
            if (mObjInMouth->OnYoshiTryEat() == 6 || mObjInMouth->OnYoshiTryEat() == 1) {
                this->ChangeState(data_ov002_0211004c);
            }
            return 0;
        }
        mStateStep = door;
        if (this->SetNoControlState(7, -1, 1) != 0)
            return 1;
    }
    return 0;
}

void daPly_c::PlayMammaMiaSound() {
    Sound::PlayCharVoice(mCharacter, 0x27, mCamSpacePos);
}

int daPly_c::TryExitWhiteDoorWithStar() {
    if (IsState(data_ov002_0211022c)) {
        if (mStateStep != 0x13 || mIsOpeningBigDoor == 0)
            return 0;
    }
    return this->SetNoControlState(0x11, -1, 1) != 0;
}

int daPly_c::func_ov002_020ca78c() {
    if (this->IsState(data_ov002_0211022c)) {
        if (this->mStateStep != 0x13 || this->mIsOpeningBigDoor == 0)
            return 0;
    }
    return this->SetNoControlState(0x10, -1, 1) != 0;
}

int daPly_c::St_DebugFly_Main() {
    extern ControllerInput data_0209f498[];
    extern PadData data_020a0e58[];
    u32 idx;
    u16 flags;

    mHorzSpeed = 0;
    mSpeed.y = 0;
    mClsnFlags = 0;

    if (data_0209f498[gActivePlayerSlot].mag != 0) {
        mPrevAngle.y = mDesiredAngleY;
        mHorzSpeed = ScaleByStickMag(0x50000, 0);
    }

    idx = gActivePlayerSlot;
    flags = data_0209f498[idx].held;
    if (flags & 2) {
        mPos.y += 0x28000;
    } else if (flags & 1) {
        mPos.y -= 0x28000;
    }

    if (data_020a0e58[idx].pressed & 0x400) {
        this->ChangeState(data_ov002_0211013c);
    }

    AdvanceAnims();
    return 1;
}

int daPly_c::St_DebugFly_Init() {
    DisableInteraction();
    mHorzSpeed = 0;
    mSpeed.y = 0;
    mVertAccel = 0;
    return 1;
}

extern "C" {
extern daPly_c::State data_ov002_0211064c;
extern daPly_c::State data_ov002_02110664;
}

int daPly_c::Unk_020ca8f8() {
    if (IsState(data_ov002_0211064c))
        return 1;
    if (IsState(data_ov002_02110664))
        return 2;
    return 0;
}

void daPly_c::UpdateCameraMode() {
    extern u8 data_0209f49e[];
    extern dCamera_c *gCamera;
    u8 old;
    dCamera_c *h;

    if (mIsNoControl != 0)
        return;

    if (!IsVsMode() && !(gSaveBlock.file.flags2 & FILE_FLAGS2_INTRO_DONE))
        return;

    if (data_0209f498[gActivePlayerSlot].pressed & 0x8000) {
        old = mUseFarCamera;
        h = gCamera;
        (mUseFarCamera)++;

        if (mUseFarCamera > 2) {
            mUseFarCamera = 0;
        }

        switch (mUseFarCamera) {
        case 1:
            if (h->ZoomOut(mPlayerNo) != 0)
                break;
            mUseFarCamera = 2;
        case 2:
            if (mIsMega == 0) {
                if (!IsVsMode()) {
                    if (IsState(data_ov002_0211013c) || IsState(data_ov002_0211043c) ||
                        IsState(daPly_c::ST_WAIT)) {
                        mStateFlags |= 4;
                        break;
                    }
                }
            }
            if (old == 0) {
                func_02012790(0xe);
                mUseFarCamera = old;
                break;
            }
            mUseFarCamera = 0;
        case 0:
            h->ZoomIn(mPlayerNo);
            if ((u16)(mStateFlags & 4) || IsState(data_ov002_0211064c)) {
                mUseFarCamera = 2;
            }
            break;
        default:
            mUseFarCamera = 0;
            h->ZoomIn(mPlayerNo);
            break;
        }
    }

    if (IsState(data_ov002_0211013c))
        return;
    if (IsState(daPly_c::ST_WAIT))
        return;
    if (IsState(data_ov002_0211043c))
        return;
    if (IsState(data_ov002_0211064c))
        return;
    if (IsState(data_ov002_02110664))
        return;

    if ((u16)(mStateFlags & 4)) {
        mStateFlags &= ~4;
    }
}

void daPly_c::TryEnterCameraZoomState() {

    unsigned short v = (unsigned short)(mStateFlags & 4);
    if (v == 0)
        return;
    ChangeState(data_ov002_0211064c);
}

/* Cleanup hook of the ST_NULL do-nothing player state; returns VS_FAIL (1).
 * The implicit daPly_c* this is unused.
 */
s32 daPly_c::St_Null_Cleanup() {
    return 1;
}

/* Main hook of the ST_NULL do-nothing player state; returns VS_FAIL (1).
 * (All ST_NULL state functions are "return 1;" per daPly_c.h.)
 */
s32 daPly_c::St_Null_Main() {
    return 1;
}

/* `mov r0, #1; bx lr` and nothing else.
 *
 * The whole body IS the evidence for the name. daPly_c::State holds three
 * `int (daPly_c::*)()` members, ChangeState calls mInit last on the state
 * being entered, and a handler returns 1 for success. A state called Null
 * whose Init does nothing but succeed is exactly eight bytes. ov002 reaches
 * this address by `kind:load ... module:overlay(2)` from 0x0210a17c, which
 * sits in the eight-byte-stride pointer-to-member run that holds those
 * State objects.
 *
 * This file carried the placeholder name func_ov002_020cac30 until the symbol
 * was moved here from ov006, where it had been sitting on an unrelated 0x6c
 * function at the same shared address. See the commit and include/daPly_c.h.
 */
int daPly_c::St_Null_Init() {
    return 1;
}

int daPly_c::St_CameraZoom_Cleanup() {
    mStateFlags &= ~4;
    mUseFarCamera = 0;
    return 1;
}

int daPly_c::CheckLookUpWarp() {
    short ang;
    short angle;
    if (mSurfaceType == 0xd && NumStars() >= 0xe) {
        ang = mHeadRot[2];
        angle = GetAngleToCamera(mPlayerNo);
        if (ang <= 0x1c00 && angle >= -0x1000 && angle <= 0x1000) {
            LoadLevel(0x1f, 0, 1, 0, 0xe);
            dScene_c::SetAndStopColorFader();
            gSceneColorFader.color = 0x7fff;
            func_02012790(0x1e);
            return 1;
        }
    }
    return 0;
}

/* The zoomed-in camera pose. Runs only while gNextSublevel is negative. Losing
 * the 0x4 state flag ends it: back to walking, the body model's animation
 * rewinds to frame 0, and the facing angle is latched. Landing, or
 * any of the 0x8f03 input bits, clears that flag.
 */

int daPly_c::St_CameraZoom_Main() {
    extern unsigned short data_0209f49e;
    if (gNextSublevel < 0) {
        if ((unsigned short)(mStateFlags & 4) == 0) {
            this->ChangeState(data_ov002_0211013c);
            dExtFrameCtrl_c &anim = *mModels.mBodyModels[GetBodyModelID(param1 & 0xff, 0)];
            anim.currFrame = 0;
            mPrevAngle.y = mAngle.y;
            return 1;
        }
        if (mIsAirborne) {
            mStateFlags &= ~4;
        }
        LookAtCamera();
        if (data_0209f498[gActivePlayerSlot].pressed & 0x8f03) {
            mStateFlags &= ~4;
        }
        CheckLookUpWarp();
    }
    AdvanceAnims();
    return 1;
}

void daPly_c::LookAtCamera() {
    extern dCamera_c *gCamera;
    s16 r4 = 0x4000;
    int ang;
    int r8;
    if (mPlayerNo == gLocalPlayerId) {
        r4 -= gCamera->mAngleX;
    }
    ang = (short)((mAngle.y - GetAngleToCamera(mPlayerNo)) + 0x8000);
    r8 = ang;
    if (r8 < -0x2aaa)
        r8 = -0x2aaa;
    if (r8 > 0x2aaa)
        r8 = 0x2aaa;
    mHeadRot[1] = (short)FX_MUL(r8, 0xc00);
    mHeadRot[2] = (short)FX_MUL(r4, 0xc00);
    mHeadRotMode = 2;
}

int daPly_c::St_CameraZoom_Init() {
    extern dCamera_c *gCamera;
    mHorzSpeed = 0;
    mSpeed.y = 0;
    dCamera_c *cam = gCamera;
    int pid = mPlayerNo;
    cam->ZoomIn(pid);
    cam->SetCameraZoomState(mPlayerNo);
    this->SetAnim(0x47, 0, 0x1000, 0);
    data_0209f28c = 0;
    return 1;
}

void daPly_c::ClearClimbCollider() {
    mClimbClsn = 0;
    mdCcAcPos_c.flags &= ~4u;
    mdCcAcPos_c.flags |= 8u;
    InitBodyClsn();
}

/* dCc_c's player-hit callback (func_02014f5c) offers the player the collider
 * it touched. Refuse while the climb cooldown runs or the player is riding a
 * shell, already climbing, holding something, taking damage, out of control,
 * underwater or mega, and refuse a collider carrying flag 0x400000. Otherwise
 * store it in mClimbClsn and enter the climb state, first lifting a player
 * more than 100 units below the collider's base to 100 below it. The name is
 * coined. */

int daPly_c::StartClimb(dCc_c *clsn) {
    if (IsState(data_ov002_0211013c) != 0 || mClimbCooldown != 0 || IsRidingShell(this) ||
        mClimbClsn != 0 || IsHoldingObject(this) || mIsTakingDamage != 0 || mIsNoControl != 0 ||
        mIsUnderwater != 0 || mIsMega != 0)
        return 0;

    if (IsInAir() != 0 || IsBeingShotOutOfCannon() != 0 || IsState(data_ov002_021105bc) != 0 ||
        IsState(data_ov002_0211031c) != 0 || IsFlying() != 0) {
        if (IsState(data_ov002_021101b4) != 0) {
            if (WasState(&data_ov002_021106dc) != 0)
                return 0;
        }

        if (clsn->flags & 0x400000)
            return 0;

        {
            Vector3 &pos = clsn->GetPos();
            if (mPos.y - pos.y < -0x64000)
                mPos.y = pos.y - 0x64000;
        }

        mClimbClsn = clsn;
        ChangeState(data_ov002_021106dc);
        return 1;
    }
    return 0;
}

int daPly_c::St_Headstand_Main() {
    extern ControllerInput data_0209f498[];
    Vector3 &r = mClimbClsn->GetPos();
    mPos.x = r.x;
    mPos.z = r.z;
    mPos.y = r.y + mClimbClsn->height;

    u8 st = mStateStep;
    switch (st) {
    case 2:
        if (this->FinishedAnim()) {
            this->SetAnim(0x1d, 0, 0x1000, 0);
            mStateStep = 3;
        }
        break;
    case 3: {
        s16 val = data_0209f498[gActivePlayerSlot].ny;
        u16 mag = data_0209f498[gActivePlayerSlot].held;
        if (val > 0x200) {
            this->SetAnim(0x1f, 0x40000000, 0x1000, 0);
            mStateStep = 4;
        }
        func_ov002_020cc05c(mag);
        mAngle.y += mAngleYSpeed;
        if (data_0209f498[gActivePlayerSlot].pressed & 2) {
            mPrevAngle.y = mAngle.y;
            this->ChangeState(data_ov002_02110724);
            return 1;
        }
        break;
    }
    case 4:
        if (this->FinishedAnim()) {
            this->ChangeState(data_ov002_021106dc);
        }
        break;
    }

    AdvanceAnims();
    return 1;
}

int daPly_c::St_Headstand_Init() {
    extern dCamera_c *gCamera;
    this->SetAnim(0x1e, 0x40000000, 0x1000, 0);
    mStateStep = 2;
    mVertAccel = 0;
    mHorzSpeed = 0;
    mSpeed.y = 0;
    gCamera->SetHeadstandState(mPlayerNo);
    mHideShadow = 1;
    return 1;
}

/* The climbing-up half of Super Mario 64's play_climbing_sounds
 * (mario_actions_automatic.c): once per cycle of the climb-up anim (0x24),
 * early in the cycle, play the tree sound when the pole is a tree (bit
 * 0x1000000 of mClimbClsn->flags) and the pole sound otherwise. */
int daPly_c::PlayClimbUpSound() {
    int a = IsAnim(0x24);
    if (a == 0) return a;
    dExtFrameCtrl_c &anim = *mModels.mBodyModels[GetBodyModelID(param1 & 0xff, 0)];
    if ((int)((unsigned int)(anim.currFrame << 4) >> 0x10) < 8) {
        unsigned char f = mStateArg;
        if (f != 0) return f;
        if (mClimbClsn->flags & 0x1000000)
            Sound::PlayBank0(0xd, mCamSpacePos);
        else
            Sound::PlayBank0(0xb0, mCamSpacePos);
        mStateArg = 1;
        return 1;
    }
    mStateArg = 0;
    return 0;
}

/* The sliding-down half of play_climbing_sounds: the looping slide sound,
 * the tree one on a tree, its volume from the yaw speed. */
int daPly_c::PlaySlideDownSound() {
    int v = mAngleYSpeed / 16;
    if (v >= 0x100)
        v = 0x100;
    int code = 0x107;
    if (mClimbClsn->flags & 0x1000000)
        code = 0x105;
    int r = func_02012194(mLoopingSoundHandle, 0, code, 3, v, &mCamSpacePos, 0);
    mLoopingSoundHandle = r;
    return r;
}

/* Super Mario 64's add_tree_leaf_particles (mario_actions_automatic.c):
 * only on a tree, and only once the player is high enough up it, spawn the
 * level's leaf (or snow) particle at the player. */
void daPly_c::AddTreeLeafParticles() {
    dCc_c *r1 = mClimbClsn;
    if ((r1->flags & 0x1000000) == 0)
        return;
    if ((r1->height >> 2) > mAttachOffsetY)
        return;
    Vector3 v(mPos.x, mPos.y + 0x32000, mPos.z);
    unsigned int id;
    switch (gCurrentSublevel) {
    case 0x13:
    case 0xa:
        id = 0xba;
        break;
    case 6:
        id = 0xb8;
        break;
    case 0x10:
        return;
    default:
        id = 0xb9;
        break;
    }
    mParticle1 = Particle::System::New(mParticle1, id, v.x, v.y, v.z, 0, 0);
}

int daPly_c::St_Climb_Cleanup() {
    if (mRequestedState != &data_ov002_021106dc && mRequestedState != &data_ov002_021106f4) {
        ClearClimbCollider();
        mClimbCooldown = 8;
    }
  mJumpComboTimer = 0;
  return 1;
}

/* daPly_c::St_Climb_Main (ov002:0x020cb5bc, 0x778).
 *
 * func_ov002_020cc05c takes the pad-held halfword as an argument it never
 * reads (the matched St_Headstand_Main passes it too). Dropping it recolors the whole
 * case-1/tail scratch web down one register (r2 -> r1, 9 words); passing it
 * keeps the data_0209f49c load live in r1 through both call sites, which is
 * the ROM's coloring.
 *
 * The climbed object's position comes from mClimbClsn->GetPos() (dCc_c's
 * slot 2). daPly_c fields and state changes use the shared class interface
 * where their types are established.
 */

int daPly_c::St_Climb_Main() {
    extern dCamera_c *gCamera;
    extern ControllerInput data_0209f498[];
    Vector3 pos;
    Vector3 off;

    mPeakY = mPos.y;

    {
        Vector3 &p = mClimbClsn->GetPos();
        pos.x = p.x;
        pos.y = p.y;
        pos.z = p.z;
    }
    if (param1 == 2) {
        off.y = 0;
        off.x = 0;
        off.z = -0x10000;
        Vec3_RotateYAndTranslate(&pos, &mClimbClsn->GetPos(), mAngle.y, &off);
    }
    mPos.x = pos.x;
    mPos.z = pos.z;

    {
        dCamera_c *cam = gCamera;
        if (mClimbClsn->flags & 0x1000000) {
            cam->SetClimbState(mPlayerNo);
        } else {
            s32 v = FX_MUL(mClimbClsn->height, 0xb33);
            if (v <= mAttachOffsetY) {
                cam->SetClimbState(mPlayerNo);
            } else {
                cam->SetClimbLowState(mPlayerNo);
            }
        }
    }

    switch (mStateStep) {
    case 0:
        ApproachAngle(&this->mAngleYSpeed, 0, 8, 0x2000, 0x200);
        if (FinishedAnim()) {
            this->SetAnim(0x26, 0, 0x1000, 0);
            mStateStep = 1;
        }
        break;

    case 1: {
        s16 v;
        u16 flagsE = data_0209f498[gActivePlayerSlot].pressed;
        u16 flagsC = data_0209f498[gActivePlayerSlot].held;
        if (flagsE & 0x400) {
            s16 ang = (s16)(mAngle.y + 0x8000);
            s32 t = (u16)ang;
            s32 ti = (t >> 4) * 2;
            s16 cosv = FX_SinCosTable_[ti];
            mPos.x += FX_MUL(cosv, 0x64000);
            s16 sinv = FX_SinCosTable_[ti + 1];
            mPos.z += FX_MUL(sinv, 0x64000);
            this->ChangeState(data_ov002_021101b4);
            return 1;
        }

        {
            v = data_0209f498[gActivePlayerSlot].ny;
            if (v < -0x400) {
                PlayClimbUpSound();
                mAngleYSpeed = 0;
                ApproachLinear(this->mAngle.y, GetAngleToCamera(mPlayerNo), 0x200);
                if (mClimbClsn->height <= mAttachOffsetY) {
                    if ((mClimbClsn->flags & 0x2000000) && mSpeed.y == 0 &&
                        data_0209f498[gActivePlayerSlot].ny < -0xc00 && mStateWork == 1) {
                        this->ChangeState(data_ov002_021106f4);
                    }
                    mAttachOffsetY = mClimbClsn->height;
                    mSpeed.y = 0;
                } else {
                    s32 mag;
                    if (data_0209f498[gActivePlayerSlot].touching == 0) {
                        mag = (data_0209f498[gActivePlayerSlot].held & 0x800) ? 0xc000 : 0x6660;
                    } else {
                        mag = 0xc000;
                    }
                    s16 av = data_0209f498[gActivePlayerSlot].ny;
                    if (av < 0)
                        av = -av;
                    s32 fx = FX_MUL(mag, av);
                    AddClamped(&this->mSpeed.y, 0x800, fx);
                    this->SetAnim(0x24, 0, 0x1000, 0);
                    s32 fx2 = FX_MUL(fx, 0x500);
                    if (fx2 >= 0x4000)
                        fx2 = 0x4000;
                    {
                        dExtFrameCtrl_c &anim = *mModels.mBodyModels[GetBodyModelID((u8)param1, 0)];
                        anim.speed = fx2;
                    }
                    mStateWork = 0;
                }
            } else if (v > 0x200) {
                PlaySlideDownSound();
                mStateTimer = 30;
                {
                    s32 mag;
                    if (data_0209f498[gActivePlayerSlot].touching == 0) {
                        mag = (data_0209f498[gActivePlayerSlot].held & 0x800) ? 0x1e000 : 0xfff0;
                    } else {
                        mag = 0x1e000;
                    }
                    s16 val = data_0209f498[gActivePlayerSlot].ny;
                    s32 fx = FX_MUL(mag, val);
                    AddClamped(&this->mSpeed.y, -0x800, fx);
                }
                mAngleYSpeed -= 0x40;
                {
                    s16 av = data_0209f498[gActivePlayerSlot].ny;
                    if (av < 0)
                        av = -av;
                    if (mAngleYSpeed <= av)
                        av = mAngleYSpeed;
                    mAngleYSpeed = av;
                }
                if (!IsAnim(0x25)) {
                    this->SetAnim(0x25, 0, 0x1000, 0);
                }
                if (mAttachOffsetY < -0x64000) {
                    this->ChangeState(data_ov002_021101b4);
                    return 1;
                }
            } else {
                mStateTimer = 30;
                mSpeed.y = 0;
                func_ov002_020cc05c(flagsC);
                if (!IsAnim(0x26)) {
                    this->SetAnim(0x26, 0, 0x1000, 0);
                }
            }
        }
        if (mIsAirborne == 0) {
            this->ChangeState(data_ov002_0211013c);
            return 1;
        }
        if (data_0209f498[gActivePlayerSlot].pressed & 2) {
            mPrevAngle.y = mAngle.y;
            this->ChangeState(data_ov002_0211070c);
            return 1;
        }
        break;
    }

    default:
        break;
    }

    {
        s32 y = mClimbClsn->GetPos().y;
        if ((mPos.y - y) < -0x64000) {
            mPos.y = y - 0x64000;
        }
    }
    if (mAttachOffsetY < -0x64000) {
        mAttachOffsetY = -0x64000;
    }
    {
        s32 t2 = mClimbClsn->height;
        if (t2 <= mAttachOffsetY) {
            mAttachOffsetY = t2;
        }
    }
    if (mJumpComboTimer != 0 || (mSpeed.y != 0 && mStateStep == 1)) {
        AddTreeLeafParticles();
    }
    {
        s16 *p8e = &this->mAngle.y;
        *p8e = (s16)(*p8e + mAngleYSpeed);
    }
    {
        s32* p688 = &this->mAttachOffsetY;
        *p688 += mSpeed.y;
    }
    if (func_ov002_020cbea8()) {
        return 1;
    }
    {
        mPos.y = mAttachOffsetY + mClimbClsn->GetPos().y;
    }
    if (data_0209f498[gActivePlayerSlot].ny == 0) {
        mStateWork = 1;
    }
    AdvanceAnims();
    return 1;
}

int daPly_c::St_Climb_Init() {
    ReleaseHeldActor();

    mdCcAcPos_c.flags |= 4;
    mdCcAcPos_c.flags &= ~8;

    if (mHorzSpeed <= 0xa000) {
        mAngleYSpeed = 0;
        this->SetAnim(0x26, 0, 0x1000, 0);
        mStateStep = 1;
    } else {
        int val = mHorzSpeed / 16;
        mAngleYSpeed = (short)val;
        if (mAngleYSpeed >= 0x3000)
            mAngleYSpeed = 0x3000;
        this->SetAnim(0x27, 0x40000000, 0x1000, 0);
        mStateStep = 0;
    }

    Vector3 &res = mClimbClsn->GetPos();

    mPos.x = res.x;
    mPos.z = res.z;
    mAttachOffsetY = mPos.y - res.y;
    mVertAccel = 0;
    mHorzSpeed = 0;
    mSpeed.y = 0;

    Sound::PlayCharVoice(mCharacter, 0xd, mCamSpacePos);

    mStateWork = 0;
    mWalkTimer = 3;
    this->mdCcAcPos_c.height = 0x5a000;
    mHideShadow = 1;

    {
        dCc_c *b = mClimbClsn;
        if (b->flags & 0x1000000) {
            if ((b->height >> 2) <= this->mAttachOffsetY) {
                if (WasState(&data_ov002_021106f4) == 0) {
                    mJumpComboTimer = 15;
                }
            }
        }
    }
    return 1;
}

#define LA(p) ((int)(p))

int daPly_c::func_ov002_020cbea8() {
    daPly_c *o;
    int amt;
    int ca8;
    int *p;
    int t;

    if (mdCcAcPos_c.otherOwner == 0)
        return 0;
    if ((mdCcAcPos_c.hitFlags & 0x400000) == 0)
        return 0;
    o = (daPly_c *)dActor_c::FindWithID(mdCcAcPos_c.otherOwner);
    if (o == 0 || o == this)
        return 0;
    if (!IsPlayerActor(o))
        return 0;
    if (mClimbClsn == 0 || o->mClimbClsn == 0)
        return 0;
    if (func_ov002_020cc01c() != 0 || o->func_ov002_020cc01c() != 0)
        return 1;
    ca8 = mSpeed.y;
    amt = mdCcAcPos_c.pushback.y;
    if (ca8 == 0 || o->mSpeed.y == 0)
        amt = amt * 2;
    if (ca8 != 0) {
        p = &mAttachOffsetY;
        *p += amt * 2;
        mAngleYSpeed = 0;
        mSpeed.y = 0;
    }
    if (o->mSpeed.y != 0) {
        p = (int *)LA(&o->mAttachOffsetY);
        *p -= amt * 2;
        o->mAngleYSpeed = 0;
        t = o->mSpeed.z;
        o->mSpeed.y = 0;
        o->mSpeed.z = t;
    }
    return 0;
}

#undef LA

int daPly_c::func_ov002_020cc01c() {
    if (mWalkTimer == 0)
        return 0;
    ChangeState(data_ov002_021101b4);
    return 1;
}

/* Both stick reads stay byte offsets from &data_0209f498[0].nx. The ROM
 * loads .nx twice, once on each side of the mAngleYSpeed store; mwcc reloads
 * only an indirect read. Measured (fdiff): data_0209f498[gActivePlayerSlot].nx
 * at both reads, with or without the (int) store and with or without idx, is
 * CSE'd to one load: 0xe0 against 0xe4. A ControllerInput * or s16 * local
 * keeps both loads but adds the slot with mla and reads [p, #0xa]: 25/57 off. */
void daPly_c::func_ov002_020cc05c(unsigned short) {
    int idx = gActivePlayerSlot * 0x18;
    /* Through (int): plain player->mAngleYSpeed reschedules the 0x69c add and moves bytes. */
    s16 curval = *(s16 *)((int)&mAngleYSpeed);
    *(s16 *)((int)&mAngleYSpeed) =
        curval + (s16)FX_MUL(*(s16 *)((char *)&data_0209f498[0].nx + idx), 0x80);
    {
        s16 tv2 = *(s16 *)((char *)&data_0209f498[0].nx + idx);
        {
            s16 av = tv2;
            if (av < 0)
                av = (s16)(-av);
            {
                int mag32 = FX_MUL(av, 0x480);
                s16 mag = (s16)mag32;
                s16 nmag = (s16)(-mag);
                s16 cur2 = mAngleYSpeed;
                s16 result;
                if (cur2 < nmag)
                    result = nmag;
                else {
                    if (cur2 <= mag)
                        mag = cur2;
                    result = mag;
                }
                mAngleYSpeed = result;
            }
        }
    }
}

extern "C" {
extern daPly_c::State data_ov002_02110304;
}

int daPly_c::IsOnShell() {
    if (IsState(data_ov002_02110304))
        return 1;
    mRidingShell = 0;
    return 0;
}

int daPly_c::StartShellRide(daShl_c *shell) {
    if (this->mRidingShell != 0)
        return 0;
    if (this->mIsMetal != 0 || this->mIsVanish != 0) {
        this->EndVanish();
        this->EndMetal();
    }
    if (this->mIsFire != 0)
        this->EndFire();
    this->mRidingShell = shell;
    this->ChangeState(data_ov002_02110304);
    return 1;
}

void daPly_c::LeaveShellRide() {
    if (mRidingShell == 0)
        return;
    St_Shell_Cleanup();
    ChangeState(data_ov002_0211013c);
}

int daPly_c::St_Shell_Cleanup() {
    daShl_c *p = mRidingShell;
    if (p != 0) {
        p->mCarrier = 0;
        mRidingShell = 0;
        mPos.y += 0x46000;
        mIsAirborne = 1;
        mLandSoundPlayed = 0;
        EndStateMusic(0x33);
    }
    return 1;
}

int daPly_c::St_Shell_Main() {
    extern ControllerInput data_0209f498[];
    int flag = 0;
    dBgPi *res;

    if (func_02035638(&mMeshClsn)) {
        flag = 1;
        res = (dBgPi *)func_0203564c(&mMeshClsn);
        if (res->GetClsnID() != -1) {
            dActor_c *a = dActor_c::FindWithID(res->GetClsnID());
            if (a) {
                if (IsActorID(a, 0x14) || IsActorID(a, 0x15)) {
                    ((BgChEvt *)&mMeshClsn)->NotifyCeilingHitFromUnderneath(this);
                    flag = 0;
                }
            }
        }
    }

    if (mMeshClsn.IsOnWall()) {
        int ang = cstd::atan2(mWallNormal.x, mWallNormal.z);
        if (AngleDiff(ang, mPrevAngle.y) > 0x6000) {
            if (mMeshClsn.GetWallResult()->surface.clps.GetFloorClass() != 1) {
                flag = 1;
            }
        }
    }

    if (flag) {
        StartWallBonk((s16)(mAngle.y + 0x8000));
        return 1;
    }

    if (mStateStep == 0) {
        s16 target;
        int accel;
        if (data_0209f498[gActivePlayerSlot].mag != 0) {
            target = mDesiredAngleY;
            accel = 0x40000;
        } else {
            target = mAngle.y;
            accel = 0x18000;
        }
        s16 angleSave = mPrevAngle.y;
        ApproachAngle(&mPrevAngle.y, target, 8, 0x800, 0x100);
        mAngle.y = mPrevAngle.y;
        TiltBodyGroundShell(angleSave);
        {
            int spd = mHorzSpeed;
            int step = 0x1100;
            if (spd > 0) step = 0x600;
            ApproachLinear(mHorzSpeed, accel, step);
        }
        ApplySlopeAccel();
        if (mIsAirborne != 0) {
            mStateStep++;
            mIsAirborne = 1;
            mLandSoundPlayed = 0;
        }
        {
            if (data_0209f498[gActivePlayerSlot].pressed & 2) {
                mStateStep++;
                mSpeed.y = (mHorzSpeed >> 2) + 0x2a000;
                mIsAirborne = 1;
                mLandSoundPlayed = 0;
                PlayJumpSound(0);
                return 1;
            } else if (data_0209f498[gActivePlayerSlot].held & 0x400) {
                if (HasSwallowableMouthObj()) {
                    this->ChangeState(data_ov002_0211004c);
                } else {
                    mStateStep = 0;
                    this->ChangeState(data_ov002_021104e4);
                }
                return 1;
            }
        }
    } else {
        if (mIsAirborne == 0) {
            mStateStep = 0;
            mHeadRot[2] = 0x1000;
            mSpineRot[2] = mHeadRot[2];
        } else {
            mHeadRot[2] = 0;
            mSpineRot[2] = mHeadRot[2];
            UpdateAirMovement(0x1800, 0x800);
            mVertAccel = -0x4000;
            mTerminalVelocity = -0x4b000;
            if (mSpeed.y >= 0) {
                mVertAccel = -0x8000;
                if (data_0209f498[gActivePlayerSlot].held & 2) {
                    mVertAccel = -0x3400;
                }
            } else {
                if ((data_0209f498[gActivePlayerSlot].held & 2) && mHasWings != 0) {
                    mVertAccel = -0x2000;
                    mTerminalVelocity = -0x25800;
                }
            }
        }
    }

    if (this->FinishedAnim() && this->IsAnim(0x35)) {
        this->SetAnim(0x34, 0, 0x1000, 0);
    }
    AdvanceAnims();
    return 1;
}

/* Super Mario 64's tilt_body_ground_shell (mario_actions_moving.c): the
 * torso leans by -(yaw turned this frame * speed / 12), clamped to +-0x1800,
 * and pitches by speed * 170, clamped to 0..0x1000, both approached by
 * 0x200; the head counter-rolls and the body roll follows the torso, and
 * the model is raised. St_Shell_Main passes the yaw from before its turn. */
void daPly_c::TiltBodyGroundShell(int angle) {
    s16 v, w;
    int delta;
    int third;
    delta = angle - mPrevAngle.y;
    third = mHorzSpeed / 12;
    v = (s16)FX_MUL(delta, third);
    if (v < -0x1800)
        v = -0x1800;
    else if (v > 0x1800)
        v = 0x1800;
    ApproachAngle(&mSpineRot[1], v, 8, 0x200, 0x20);
    mHeadRot[0] = -mSpineRot[1];
    mAngle.z = mSpineRot[1];
    w = (s16)FX_MUL(mHorzSpeed, 0xaa);
    if (w < 0)
        w = 0;
    else if (w > 0x1000)
        w = 0x1000;
    ApproachAngle(&mSpineRot[2], w, 8, 0x200, 0x20);
    mHeadRotMode = 1;
    mModelOffsetY = 0x46000;
}

int daPly_c::St_Shell_Init() {
    ReleaseHeldActor();
    this->SetAnim(0x35, 0x40000000, 0x1000, 0);
    mStateStep = 0;
    StartStateMusic(0x33);
    return 1;
}

int daPly_c::St_HurtWater_Main() {
    if (UpdateSwimHealth())
        return 1;
    ApproachLinear(mHorzSpeed, 0, 0x800);
    int t = GetWaterIdleVertSpeed();
    ApproachLinear(mSpeed.y, t, 0x800);
    if (this->FinishedAnim()) {
        if ((mStateStep & 1) == 0) {
            mPrevAngle.y = mPrevAngle.y + 0x8000;
            mAngle.y = mPrevAngle.y;
        }
        if (this->GetHealth()) {
            if (mIsMetal == 0)
                this->ChangeState(data_ov002_0211067c);
            else
                this->ChangeState(data_ov002_021106ac);
            mIsTakingDamage = 0;
            if (mHurtDamage)
                mInvincibleTimer = 36;
        } else {
            Die(8);
            return 1;
        }
    }
    int lim = gWaterHeight - 0x50000;
    if (mPos.y >= lim && (mClsnFlags & 1) == 0) {
        if (mSpeed.y >= 0) {
            mPos.y = lim;
            mSpeed.y = 0;
        }
    }
    UpdateWaterCamera();
    AdvanceAnims();
    return 1;
}

int daPly_c::St_HurtWater_Init() {
    extern dCamera_c *gCamera;
    unsigned a = data_ov002_02109fe4[mStateStep & 1];
    this->SetAnim(a, 0x40000000, 0x1000, 0);
    mStateWork = 0;
    mStateArg = 0;
    mVertAccel = 0;
    mTerminalVelocity = -0xc000;
    mSpeed.y = 0x10000;
    mIsTakingDamage = 1;
    if (mHurtDamage) {
        int b = mStateStep & 0xf0;
        if (b == 0 || b == 0x10) {
            BlowOffCap();
            DropStar();
        }
    }
    gCamera->StartRollShake();
    return 1;
}

/* Metal Mario walking along the bottom underwater. Losing both the metal and
 * mega caps drops back to the swim state. While mStateWork is 0 the player
 * walks and sinks -- gravity and terminal velocity depend on whether the water
 * surface (gWaterHeight) is more than 0x46000 above (0xd2000 when mega).
 * Landing plays a thud, spawns a splash particle, and either returns to the
 * ground state or starts the landing animation.
 */

int daPly_c::St_MetalWaterWater_Main() {
    extern struct S18b2 data_0209f4a0[];
    u32 f;
    int v;
    int lim;
    int py;

    if (UpdateSwimHealth() != 0)
        return 1;
    f = mIsMetal;
    if (f == 0 && mIsMega == 0) {
        this->ChangeState(data_ov002_0211067c);
        return 1;
    }
    if (f != 0)
        ((BgChEvt *)&mMeshClsn)->NotifyCeilingHitFromUnderneath(this);

    if (mStateWork == 0) {
        v = 0;
        if (data_0209f4a0[gActivePlayerSlot].a != 0) {
            v = ScaleByStickMag(0x14000, 0x1000);
            ApproachAngle(&mPrevAngle.y, mDesiredAngleY, 0x20, 0x1000, 0x10);
        }
        mAngle.y = mPrevAngle.y;
        ApproachLinear(mHorzSpeed, v, 0x400);
        py = mPos.y;
        lim = py + 0x46000;
        if (mIsMega != 0)
            lim = py + 0xd2000;
        if (gWaterHeight > lim) {
            mVertAccel = -0x1800;
            mTerminalVelocity = -0x14000;
        } else {
            mVertAccel = -0x4000;
            mTerminalVelocity = -0x4b000;
        }
        if (mIsAirborne == 0) {
            Sound::PlayBank0(0xa9, mCamSpacePos);
            Vector3 pos = mPos;
            if (mIsMega != 0) {
                pos.y += 0x19000;
                Particle::System::NewSimple(kPtclMegaGroundPuffWater, pos.x, pos.y, pos.z);
            } else {
                pos.y += 0x32000;
                Particle::System::NewSimple(0xd7, pos.x, pos.y, pos.z);
            }
            if (data_0209f4a0[gActivePlayerSlot].a != 0) {
                this->ChangeState(data_ov002_021106ac);
            } else {
                mHorzSpeed = 0;
                if (mStateStep != 0)
                    this->SetAnim(0x52, 0x40000000, 0x1000, 0);
                else
                    this->SetAnim(0x55, 0x40000000, 0x1000, 0);
                mStateWork = 1;
            }
        }
    } else {
        if (FinishedAnim() != 0) {
            this->ChangeState(data_ov002_021106ac);
            return 1;
        }
    }
    AdvanceAnims();
    return 1;
}

int daPly_c::St_MetalWaterWater_Init() {
    mIsInAirState = 1;
    mIsUnderwater = 1;
    mIsAirborne = 1;
    mLandSoundPlayed = 0;
    if (mStateStep == 0) {
        SetVertSpeedByCharFactor(0x20000);
        this->SetAnim(0x53, 0x40000000, 0x1000, 0);
    } else {
        this->SetAnim(0x54, 0x40000000, 0x1000, 0);
    }
    Sound::PlayBank0(0xa8, mCamSpacePos);
    mStateWork = 0;
    return 1;
}

int daPly_c::St_MetalWaterGround_Main() {
    extern ControllerInput data_0209f498[];
    if (UpdateSwimHealth())
        return 1;
    int u703 = mIsMega;
    if ((gWaterHeight - 0x50000) < (mPos.y - 0xa000)) {
        mIsUnderwater = 0;
        this->ChangeState(data_ov002_0211013c);
        return 1;
    }
    if (data_0209f498[gActivePlayerSlot].pressed & 2) {
        mStateStep = 0;
        this->ChangeState(data_ov002_021106c4);
        return 1;
    }
    if (mIsAirborne != 0 && (mPos.y - mGroundY) >= 0x32000) {
        mStateStep = 1;
        this->ChangeState(data_ov002_021106c4);
        return 1;
    }
    if(mIsMetal == 0 && u703 == 0){
        this->ChangeState(data_ov002_0211067c);
        return 1;
    }
    (this)->UpdateMegaWaterSurfaceEffect();
    int approach = 0;
    if (data_0209f498[gActivePlayerSlot].mag != 0) {
        ApproachAngle(&mPrevAngle.y, mDesiredAngleY, 8, 0x1000, 0x80);
        approach = ScaleByStickMag(0x14000, 0x1000);
    }
    ApproachLinear(mHorzSpeed, approach, 0x1000);
    mAngle.y = mPrevAngle.y;
    if(mIsMega != 0){
        if(mHorzSpeed == 0){
            this->SetAnim(0xa0, 0, 0x1000, 0);
        }else if(this->IsAnim(0xa0) != 0){
            this->SetAnim(0x9f, 0x40000000, 0x1000, 0);
        }else if(this->IsAnim(0x9f) != 0){
            if(this->FinishedAnim() != 0){
                this->SetAnim(0x9e, 0, data_0209f498[gActivePlayerSlot].mag * 2, 0);
            }
        }else if(this->IsAnim(0x9f) == 0){
            int v = data_0209f498[gActivePlayerSlot].mag;
            if(v != 0){
                this->SetAnim(0x9e, 0, v * 2, 0);
                SpawnMegaFootstep();
            }else{
                this->SetAnim(0x9d, 0x40000000, 0x1000, 0);
            }
        }
    }else if(mHorzSpeed == 0){
        this->SetAnim(0x47, 0, 0x1000, 0);
    }else{
        this->SetAnim(0x48, 0, 0x1000, 0);
        int r5 = (int)((((long long)mHorzSpeed << 9) + 0x800) >> 12);
        if(r5 < 0x400) r5 = 0x400;
        dExtFrameCtrl_c &anim =
            *mModels.mBodyModels[this->GetBodyModelID((unsigned char)param1, 0)];
        anim.speed = r5;
        if (mModels.mBodyModels[this->GetBodyModelID((unsigned char)param1, 0)]->WillHitFrame(4) !=
                0 ||
            mModels.mBodyModels[this->GetBodyModelID((unsigned char)param1, 0)]->WillHitFrame(
                0x13) != 0) {
            func_0201251c(0, 0xaa, &mCamSpacePos, mHorzSpeed);
        }
    }
    AdvanceAnims();
    return 1;
}

int daPly_c::St_MetalWaterGround_Init() {
    dActor_c *p = mHeldObj;
    if (IsHoldingObject(this)) {
        if (IsActorID(p, 0x10c) || IsActorID(p, 0x10b)) {
            p->mFlags &= ~0x4000;
            mHeldObj->mFlags &= ~0x100;
            mHeldObj = 0;
        }
    }
    Sound::PlayCharVoice(mCharacter, 0x2e, mCamSpacePos);
    mVertAccel = -0x1800;
    mTerminalVelocity = -0x14000;
    if (mHorzSpeed >= 0x14000) mHorzSpeed = 0x14000;
    mIsUnderwater = 1;
    return 1;
}

/* While Mega is less than 0x180000 below the water height, spawns the water surface effect
 * at the current speed. Called from St_MetalWaterGround_Main. */
void daPly_c::UpdateMegaWaterSurfaceEffect() {
    if (this->mIsMega == 0)
        return;
    if (this->mPos.y + 0x180000 <= gWaterHeight)
        return;
    this->SpawnWaterSurfaceEffect(this->mHorzSpeed);
}

int daPly_c::St_Swim_Cleanup() {
    if (mSwimMusicPushed != 0) {
        mSwimMusicPushed = 0;
        EndStateMusic(0x33);
    }
    return 1;
}

/* Splits a speed along the swim pitch mPrevAngle.x: *out1 = v * cos, *out2 = -(v * sin), through
 * FX_SinCosTable_. Called by St_Swim_Main. */
void daPly_c::SplitSpeedByPitch(int v, int *out1, int *out2) {
    *out1 = FX_MUL(v, FX_SinCosTable_[((unsigned short)mPrevAngle.x >> 4) * 2 + 1]);
    *out2 = -FX_MUL(v, FX_SinCosTable_[((unsigned short)mPrevAngle.x >> 4) * 2]);
}

int daPly_c::func_ov002_020cd28c() {
    this->SetAnim(0xaf, 0x40000000, 0x1000, 0);
    this->mStateStep = 7;
    return 7;
}

void daPly_c::StartAnim0xAB() {
    SetAnim(0xab, 0x40000000, 0x1000, 0);
    mStateStep = 1;
    mStateTimer = 0;
}

void daPly_c::StartAnim0xAE() {
    SetAnim(0xae, 0x40000000, 0x1000, 0);
    mStateStep = 6;
    mStateTimer = 16;
    mStateWork &= 0xa;
}

void daPly_c::func_ov002_020cd364() {
    SetGrabAttackClsn();
    mAttackClsn.Clear();
    mAttackClsn.Update();
    mStateTimer = 2;
    mStateStep = 5;
}

void daPly_c::StartAnim0xAA() {
    SetAnim(0xaa, 0x40000000, 0x1000, 0);
    mStateStep = 4;
    mStateTimer = 7;
}

void daPly_c::StartAnim0xA9() {
    SetAnim(0xa9, 0x40000000, 0x1000, 0);
    mStateStep = 2;
    mStateTimer = 15;
    mStateWork &= 0xfe;
    Sound::PlayBank0(0x14, mCamSpacePos);
}

void daPly_c::func_ov002_020cd448() {
    extern ControllerInput data_0209f498[];
    unsigned char fl;
    if (mStateStep >= 2) {
        fl = mClsnFlags;
        if (fl & 1) {
            short before;
            mAngle.x = mPrevAngle.x;
            before = mAngle.x;
            TiltToFloor(0);
            if (before >= mAngle.x)
                ApproachLinear2(mPrevAngle.x, mAngle.x, 0x200);
        } else if (fl & 2) {
            if (data_0209f498[gActivePlayerSlot].ny == 0) {
                if (mPrevAngle.x > 0) {
                    short *q = &mPrevAngle.x;
                    *q += 0x200;
                    if (mPrevAngle.x > 0x3f00)
                        mPrevAngle.x = 0x3f00;
                } else {
                    short *q = &mPrevAngle.x;
                    *q -= 0x200;
                    if (mPrevAngle.x < -0x3f00)
                        mPrevAngle.x = -0x3f00;
                }
            }
        }
    }
    ApproachLinear2(mAngleXSpeed, mAngle.z, 0x200);
    mAngle.z = mAngleXSpeed;
}

/* St_Swim_Main: eases the pitch mPrevAngle.x toward the stick-scaled target (steps of 0x100
 * while positive, 0x200 otherwise), settles it against floors and walls, then derives the body
 * tilt mAngle.x (6/10 diving, 10/8 rising) and the model offsets from it. */
void daPly_c::UpdateSwimPitch() {
    short lim, v, w, a;
    int step, idx;

    lim = (short)FX_MUL(data_0209f4a4[gActivePlayerSlot].f0, -0x3f00);
    lim &= 0xfff0;

    step = mPrevAngle.x > 0 ? 0x100 : 0x200;
    if (mPrevAngle.x < lim) {
        mPrevAngle.x += step;
        if (mPrevAngle.x > lim)
            mPrevAngle.x = lim;
    } else if (mPrevAngle.x > lim) {
        mPrevAngle.x -= step;
        if (mPrevAngle.x < lim)
            mPrevAngle.x = lim;
    }

    func_ov002_020cd448();

    v = mPrevAngle.x;
    if (v < 0)
        mAngle.x = v * 6 / 10;
    else
        mAngle.x = v * 10 / 8;

    mModelOffsetY = 0;
    w = mAngle.x;
    if (w >= 0)
        mModelOffsetY = FX_MUL(w, 0xc000);

    a = (short)(mAngle.x - 0x2000);
    if (a < -0x2000) a = -0x2000;
    if (a > 0) a = 0;
    idx = (u16)(short)(a * 2) >> 4;
    mModelOffsetZ = FX_SinCosTable_[idx * 2 + 1] * -0x30;
}

/* Super Mario 64's update_swimming_yaw (mario_actions_submerged.c): the
 * target yaw speed is minus the stick x; turning against the current yaw
 * speed first unwinds it by 0x40 a frame, no stick approaches 0 by 0x40,
 * then the yaw moves by the yaw speed and the roll is -8 times it. */
void daPly_c::UpdateSwimmingYaw() {
    extern ControllerInput data_0209f498[];
    typedef short s16;
    int ip = data_ov002_020ff1f0[param1];
    int a = FX_MUL(ip, 0x320);
    int c = (int)((((long long)ip << 7) + 0x800) >> 12);
    s16 step = (s16)((((long long)ip << 5) + 0x800) >> 12);
    int b = FX_MUL(ip, 0x240);
    int e = data_0209f498[gActivePlayerSlot].nx;
    s16 target = (s16)FX_MUL(-b, e);

    if (mPrevVertSpeed == 0) {
        step = (s16)((((long long)ip << 6) + 0x800) >> 12);
        target = (s16)FX_MUL(-a, e);
    }

    if (target > 0) {
        if (mAngleYSpeed < 0) {
            s16 *q = &mAngleYSpeed;
            *q = *q + 0x40;
            if (mAngleYSpeed > c)
                mAngleYSpeed = c;
        } else {
            ApproachLinear2(mAngleYSpeed, target, step);
        }
    } else if (target < 0) {
        if (mAngleYSpeed > 0) {
            s16 *q = &mAngleYSpeed;
            *q = *q - 0x40;
            if (mAngleYSpeed < -c)
                mAngleYSpeed = -c;
        } else {
            ApproachLinear2(mAngleYSpeed, target, step);
        }
    } else {
        ApproachLinear2(mAngleYSpeed, 0, 0x40);
    }

    {
        s16 *q = &mAngle.y;
        *q = *q + mAngleYSpeed;
    }
    mAngle.z = -(mAngleYSpeed << 3);
    mPrevAngle.y = mAngle.y;
}

/* Swimming, per frame. The metal cap sends the player to the metal
 * underwater state, zero health drowns him (Die(8)), and leaving the water
 * drops him into Fall. mStateStep is the stroke phase:
 *   0  just dived in: brake to a stop, then idle with a 30-frame grace
 *   1  idle paddle; the anim speeds up with pitch and turning. B starts a
 *      grab, A or the dash button (0x800) a stroke
 *   2  breaststroke toward full swim speed; let go early and it ends in a
 *      glide, hold on and it becomes a flutter kick
 *   3  flutter kick while the button stays down
 *   4  glide out of the stroke, then back to 1
 *   5  two frames, then the grab
 *   6  grab: the attack collider is live on frames 5-7; holding something
 *      when the anim ends goes to 8
 *   7  picked something up (func_ov002_020cd28c); 8 when the anim ends
 *   8  swimming with it: faster, music 0x33, at most 240 frames; B throws
 *   9  throw: let go on frame 13
 * The stroke speed then becomes the horizontal and vertical speeds.
 */
int daPly_c::St_Swim_Main() {
    extern int *func_02037dc4(int);
    extern ControllerInput data_0209f498[];
    /* Raw on purpose: data_0209ee90 (untyped arm9 .bss, 8 TUs) has no recovered layout. */
    extern char data_0209ee90[];
    int t4;
    Vector3 pos;
    int* fr;
    int ang;
    Vector3 out;
    Vector3 vec;
    short yaw;
    int speedStep;
    unsigned short a4;
    int strokeStep;
    int targetSpeed;
    s32 t5;

    if (mIsMetal != 0) {
        this->ChangeState(data_ov002_021106ac);
        return 1;
    }
    if (this->GetHealth() == 0) {
        Die(8);
        return 1;
    }
    if (this->func_ov002_020cede0() == 0) {
        mIsUnderwater = 0;
        this->ChangeState(data_ov002_021101b4);
        return 1;
    }
    mPeakY = mPos.y;
    if (UpdateSwimHealth() != 0)
        return 1;

    t4 = (data_0209f498[gActivePlayerSlot].held) & 0x802;
    mAngleXSpeed = mAngle.z;
    UpdateSwimmingYaw();
    UpdateSwimPitch();

    if (mJumpComboTimer != 0) {
        pos = mPos;
        pos.y += 0x32000;
        mParticle3 = Particle::System::NewCheckWater(mParticle3, 0xcd, pos.x, pos.y, pos.z, 0);
    }

    if (mPrevVertSpeed == 0 && mMeshClsn.IsOnGround() != 0) {
        fr = func_02037dc4((int)&mMeshClsn.GetFloorResult()->surface);
        ang = fr[1];
        if (ang < 0x720 && ang > 0x400 && mPos.y >= mWaterSurfaceY - 0xc8000) {
            int at;
            mPos.y = mPreClsnPos.y - 0x8000;
            at = cstd::atan2(fr[0], fr[2]);
            vec.x = 0;
            vec.y = 0;
            at = at + 0x8000;
            yaw = (short)at;
            vec.z = (*(int *)((char *)data_0209ee90 + 0x244)) << 0xc;
            Vec3_RotateYAndTranslate(&out, &mPos, yaw, &vec);
            mPos.x = out.x;
            mPos.y = out.y;
            mPos.z = out.z;
        }
    }

    switch (mStateStep) {
    case 0:
        mPrevAngle.x = -0x4000;
        mPrevAngle.z = 0;
        mAngle.x = 0;
        mAngle.z = 0;
        mAngleYSpeed = 0;
        ApproachLinear(mPrevVertSpeed, 0, 0x5000);
        if (this->IsAnim(0xa8) == 0 && this->FinishedAnim() != 0) {
            this->SetAnim(0xa8, 0, 0x1000, 0);
        }
        if (mPrevVertSpeed == 0) {
            mStateStep = 1;
            mPrevAngle.x = 0;
            mStateTimer = 30;
        }
        break;
    case 1:
        speedStep = 0x800;
        if (mStateTimer != 0)
            speedStep = 0x200;
        ApproachLinear(mPrevVertSpeed, 0, speedStep);
        if (this->IsAnim(0xa8) == 0) {
            if (this->FinishedAnim() != 0) {
                this->SetAnim(0xa8, 0, 0x1000, 0);
            }
        } else if (mAngle.x >= 0x1000) {
            dExtFrameCtrl_c &anim =
                *mModels.mBodyModels[this->GetBodyModelID((unsigned char)param1, 0)];
            if (anim.speed != 0x3000) {
                dExtFrameCtrl_c &again =
                    *mModels.mBodyModels[this->GetBodyModelID((unsigned char)param1, 0)];
                again.speed = 0x3000;
            }
        } else if (mAngleYSpeed != 0) {
            dExtFrameCtrl_c &anim =
                *mModels.mBodyModels[this->GetBodyModelID((unsigned char)param1, 0)];
            if (anim.speed != 0x2000) {
                dExtFrameCtrl_c &again =
                    *mModels.mBodyModels[this->GetBodyModelID((unsigned char)param1, 0)];
                again.speed = 0x2000;
            }
        } else {
            dExtFrameCtrl_c &anim =
                *mModels.mBodyModels[this->GetBodyModelID((unsigned char)param1, 0)];
            if (anim.speed != 0x1000) {
                dExtFrameCtrl_c &again =
                    *mModels.mBodyModels[this->GetBodyModelID((unsigned char)param1, 0)];
                again.speed = 0x1000;
            }
        }
        if (TryEnterWaterJumpState() != 0)
            return 1;
        if ((data_0209f498[gActivePlayerSlot].pressed) & 1) {
            func_ov002_020cd364();
        } else if (t4 != 0) {
            StartAnim0xA9();
        }
        break;
    case 2:
        a4 = mStateTimer;
        if (a4 >= 0xa)
            strokeStep = 0x800;
        else if (a4 <= 4)
            strokeStep = 0x1800;
        else
            strokeStep = 0;
        ApproachLinear(mPrevVertSpeed, ScaleSwimSpeed(0x10000), strokeStep);
        if (mStateTimer < 10 && t4 == 0) {
            mStateWork |= 1;
        }
        if (mStateTimer == 0 && this->IsAnim(0xa9) != 0 && this->FinishedAnim() != 0) {
            if (!(mStateWork & 1)) {
                mStateStep = 3;
            } else {
                StartAnim0xAA();
            }
        }
        break;
    case 3:
        ApproachLinear(mPrevVertSpeed, ScaleSwimSpeed(0xc000), 0x200);
        if (TryEnterWaterJumpState() != 0)
            return 1;
        if (t4 != 0) {
            this->SetAnim(0xa6, 0, 0x1000, 0);
            if (mModels.mBodyModels[this->GetBodyModelID((unsigned char)param1, 0)]->WillHitFrame(
                    0) != 0) {
                Sound::PlayBank0(0x15, mCamSpacePos);
            }
        } else {
            StartAnim0xAA();
        }
        break;
    case 4:
        ApproachLinear(mPrevVertSpeed, 0, 0x400);
        if (TryEnterWaterJumpState() != 0)
            return 1;
        if (mStateTimer == 0 && t4 != 0) {
            StartAnim0xA9();
        }
        if (this->FinishedAnim() != 0 && this->IsAnim(0xaa) != 0) {
            StartAnim0xAB();
        }
        break;
    case 5:
        if (mStateTimer == 0) {
            StartAnim0xAE();
        }
        break;
    case 6:
        SetFirstPunchAttackClsn();
        targetSpeed = ScaleSwimSpeed(0x10000);
        a4 = mStateTimer;
        if (a4 >= 5)
            speedStep = 0x1000;
        else if (a4 == 0) {
            speedStep = 0x800;
            targetSpeed = 0;
        } else
            speedStep = 0;
        ApproachLinear(mPrevVertSpeed, targetSpeed, speedStep);
        if (this->FinishedAnim() != 0) {
            if (IsHoldingObject(this)) {
                mStateStep = 8;
                mStateTimer = 240;
                mHeldObj->mFlags |= 0x4000;
                this->SetAnim(0xb0, 0, 0x1000, 0);
            } else {
                StartAnim0xAB();
            }
        }
        mAttackClsn.Clear();
        {
            dExtFrameCtrl_c &anim =
                *mModels.mBodyModels[this->GetBodyModelID((unsigned char)param1, 0)];
            t5 = ((unsigned int)anim.currFrame << 4) >> 0x10;
        }
        if (t5 >= 5 && t5 <= 7) {
            mAttackClsn.Update();
        }
        break;
    case 7:
        if (this->FinishedAnim() != 0) {
            mStateStep = 8;
            mStateTimer = 240;
            this->SetAnim(0xb0, 0, 0x1000, 0);
            mHeldObj->mFlags |= 0x4000;
            StartStateMusic(0x33);
            mSwimMusicPushed = 1;
        }
        break;
    case 8:
        ApproachLinear(mPrevVertSpeed, ScaleSwimSpeed(0x1e000), 0x400);
        if ((data_0209f498[gActivePlayerSlot].pressed) & 1) {
            this->SetAnim(0xb1, 0x40000000, 0x1000, 0);
            mStateStep = 9;
            EndStateMusic(0x33);
        }
        if (mStateTimer == 0 || !IsHoldingObject(this)) {
            ReleaseHeldActor();
            StartAnim0xAB();
            EndStateMusic(0x33);
            mSwimMusicPushed = 0;
        }
        if (mModels.mBodyModels[this->GetBodyModelID((unsigned char)param1, 0)]->WillHitFrame(0) !=
            0) {
            Sound::PlayBank0(0x15, mCamSpacePos);
        }
        break;
    case 9:
        if (mModels.mBodyModels[this->GetBodyModelID((unsigned char)param1, 0)]->WillHitFrame(
                0xd) != 0) {
            ThrowHeldObj();
        }
        if (this->FinishedAnim() != 0) {
            StartAnim0xAB();
        }
        break;
    }

    SplitSpeedByPitch(mPrevVertSpeed, &mHorzSpeed, &mSpeed.y);
    {
        int *pa8 = (int *)((unsigned int)(&mSpeed.y));
        *pa8 = *pa8 + GetWaterIdleVertSpeed();
    }
    if (UpdateSwimWaterSurface() != 0)
        return 1;
    AdvanceAnims();
    return 1;
}

int daPly_c::TryEnterWaterJumpState() {
    typedef unsigned char u8;
    typedef unsigned short u16;
    extern struct S18b data_0209f49e[];
    Vector3 a1, a2, b1, b2, nrm;
    int ok;

    if (!(data_0209f49e[gActivePlayerSlot].f0 & 2)) return 0;
    if (IsHeadUnderwater())
        return 0;

    dBgCh_Lin rl1;
    a1.x = mPos.x;
    a1.y = mPos.y;
    a1.z = mPos.z;
    a2.x = mPos.x;
    a2.y = mPos.y;
    a2.z = mPos.z;
    a1.y += 0x50000;
    a2.y += 0x96000;
    rl1.SetObjAndLine(a1, a2, this);
    if (rl1.DetectClsn()) {
        return 0;
    }

    ok = 0;
    if (data_0209f4a4[gActivePlayerSlot].f0 >= 0xa00) {
        ok = 1;
    } else {
        int ax, bz, bx, az, by, ay;
        u16 ang = mAngle.y;

        dBgCh_Lin rl2;
        ax = mPos.x;
        az = mPos.z;
        ay = mPos.y + 0x32000;
        b1.x = ax;
        b1.y = ay;
        b1.z = az;
        bz = mPos.z + FX_SinCosTable_[(ang >> 4) * 2 + 1] * 0x64;
        bx = mPos.x + FX_SinCosTable_[(ang >> 4) * 2] * 0x64;
        by = mPos.y + 0x32000;
        b2.x = bx;
        b2.y = by;
        b2.z = bz;
        rl2.SetObjAndLine(b1, b2, this);
        if (rl2.DetectClsn()) {
            rl2.surface.CopyNormalTo(nrm);
            if (nrm.y == 0) {
                if (AngleDiff(cstd::atan2(nrm.x, nrm.z), mAngle.y) >= 0x5000)
                    ok = 1;
            }
        }
    }

    if (ok == 1) {
        mIsUnderwater = 0;
        ChangeState(data_ov002_02110694);
        return 1;
    }
    return 0;
}

int daPly_c::St_Swim_Init() {
    extern dCamera_c *gCamera;
    ReleaseHeldActor();
    Sound::PlayCharVoice(mCharacter, 0x2e, mCamSpacePos);
    this->SetAnim(0xa7, 0x40000000, 0x1000, 0);
    mStateStep = 0;
    mVertAccel = 0;
    mTerminalVelocity = -0xc000;
    mIsUnderwater = 1;
    gCamera->SetWaterSurfaceState(mPlayerNo);
    mPrevVertSpeed = mSpeed.y;
    mHorzSpeed = 0;
    mSpeed.y = 0;
    mAngleYSpeed = 0;
    mStateWork = 0;
    mStateArg = 0;
    mJumpComboTimer = 0;
    return 1;
}

/* recovered: shared common types */

inline u32 Particle::System::NewBubble(const Vector3 &pos) {
    return NewBubble(pos.x, pos.y, pos.z);
}

/* St_Swim_Main: holds the player at gWaterHeight - 0x50000 (clamps a rising player to it, and
 * leaves the water for the walk state when standing on the floor above it), plays sound 0x17 and
 * the surface effect while the head is out, and drips bubbles with sound 0xb while body
 * transform 15 is under water. */
int daPly_c::UpdateSwimWaterSurface() {
    int y, threshold;
    Vector3 pos;

    threshold = gWaterHeight - 0x50000;
    y = mPos.y;
    if (y >= threshold) {
        if ((mClsnFlags & 1) == 0) {
            if (mSpeed.y >= 0) {
                mPos.y = threshold;
                mSpeed.y = 0;
            }
        } else {
            if (threshold < y - 0xa000) {
                mIsUnderwater = 0;
                ChangeState(data_ov002_0211013c);
                return 1;
            }
        }
    }

    if (IsHeadUnderwater() == 0) {
        if (mStateArg == 0) {
            mStateArg |= 1;
            Sound::PlayBank0(0x17, mCamSpacePos);
            mParticle1 = 0;
        }
        SpawnWaterSurfaceEffect(mPrevVertSpeed);
    } else {
        mStateArg = 0;
    }
    UpdateWaterCamera();

    {
        u32 idx = GetBodyModelID(param1 & 0xff, 0);
        dExtAnmModel_c *m1 = mModels.mBodyModels[idx];
        Matrix4x3 *base;
        u32 idx2;
        dExtAnmModel_c *m2;
        base = &m1->data.transforms[15];
        idx2 = GetBodyModelID(param1 & 0xff, 0);
        m2 = mModels.mBodyModels[idx2];
        MTX_MultVec43(&base->t, &m2->mat4x3, &pos);
    }
    Vec3_LslInPlace(&pos, 3);

    if (pos.y < gWaterHeight - 0x1e000) {
        Particle::System::NewBubble(pos);
        if (mStateWaitTimer == 0) {
            Sound::PlayBank3(0xb, mCamSpacePos);
            mStateWaitTimer = 10;
        }
    }
    return 0;
}

/* Swim state only: pins mPos.y to at most gWaterHeight - 0x50000 unless standing on ground, and
 * pushes the player down 0x4000 a frame when the ceiling line above (0x50000 to 0x96000) leaves
 * less than 0x82000 of headroom. Caller: UpdatePosWithSurfaceForces. */
void daPly_c::ClampSwimHeight() {
    Vector3 v1, v2;

    if (!IsState(data_ov002_0211067c))
        return;

    if (mPos.y >= gWaterHeight - 0x50000) {
        if (!mMeshClsn.IsOnGround())
            mPos.y = gWaterHeight - 0x50000;
    }

    dBgCh_Lin rl;
    v1.x = mPos.x;
    v1.y = mPos.y;
    v1.z = mPos.z;
    v2.x = mPos.x;
    v2.y = mPos.y;
    v2.z = mPos.z;
    v1.y += 0x50000;
    v2.y += 0x96000;
    rl.SetObjAndLine(v1, v2, this);
    if (rl.DetectClsn()) {
        ::Vector3 cp = rl.GetClsnPos();
        if (mPos.y >= cp.y - 0x82000) {
            mPos.y -= 0x4000;
            if (mPos.y < cp.y - 0x82000)
                mPos.y = cp.y - 0x82000;
        }
    }
}

void daPly_c::SpawnWaterSurfaceEffect(int moving) {
    Vector3 pos(mPos.x, gWaterHeight + 0x3000, mPos.z);

    if (mIsMega != 0) {
        if (moving != 0) {
            mWaterMoveParticle = Particle::System::NewFitWater(
                mWaterMoveParticle, kPtclMegaWaterSurfaceMove, pos.x, pos.y, pos.z, 0);
        } else {
            mWaterStillParticle = Particle::System::NewFitWater(
                mWaterStillParticle, kPtclMegaWaterSurfaceStill, pos.x, pos.y, pos.z, 0);
        }
    } else {
        if (moving != 0) {
            mWaterMoveParticle = Particle::System::NewFitWater(
                mWaterMoveParticle, kPtclWaterSurfaceMove, pos.x, pos.y, pos.z, 0);
        } else {
            mWaterStillParticle = Particle::System::NewFitWater(
                mWaterStillParticle, kPtclWaterSurfaceStill, pos.x, pos.y, pos.z, 0);
        }
    }
}

void daPly_c::SpawnWaterSplash() {
    Vector3 v = mPos;
    int effectID;

    v.y = gWaterHeight + 0x4b000;
    effectID = 0xce;
    if (mIsMega)
        effectID = 0x54;
    Particle::System::NewFitWaterRaised(0, effectID, v.x, v.y, v.z, 0);

    v.y = gWaterHeight + 0x3000;
    effectID = 0xcf;
    if (mIsMega)
        effectID = 0x55;
    Particle::System::NewFitWater(0, effectID, v.x, v.y, v.z, 0);

    if (mIsMega)
        mParticle1 = Particle::System::NewCheckWaterRipple(mParticle1, kPtclMegaSplash, mPos.x,
                                                           gWaterHeight, mPos.z, 0);
    else
        Particle::System::NewBigSplash(mPos.x, gWaterHeight, mPos.z);

    if (mIsMega)
        Sound::PlayBank0(0xd4, mCamSpacePos);
    else
        Sound::PlayBank0(0x16, mCamSpacePos);
}

/* Vertical speed while treading water: 0x1800 (up) when less than 0x1f4000 below the surface
 * level, otherwise a sink rate scaled from data_ov002_020ff1e0[param1]. Used by St_Swim_Main,
 * St_HurtWater_Main, St_Swallow_Main and the no-control underwater idle. */
int daPly_c::GetWaterIdleVertSpeed() {
    int v;
    if (gWaterHeight - 0x50000 - mPos.y < 0x1f4000)
        return 0x1800;
    v = data_ov002_020ff1e0[param1];
    return -(int)((((long long)v << 13) + 0x800) >> 12);
}

/* Deeper than 0x8c below the water surface: N64's update_mario_health
 * recovers health only above waterLevel - 140. */
int daPly_c::IsHeadUnderwater() {
    return gWaterHeight - 0x50000 >= mPos.y + 0x3c000;
}

/* Hysteresis for the swim camera, toggling mStateWork bit 2: SetWaterSurfaceState when
 * less than 0x64000 below gWaterHeight - 0x50000, SetUnderwaterState past 0x12c000. */
void daPly_c::UpdateWaterCamera() {
    extern dCamera_c *gCamera;
    dCamera_c *g = gCamera;

    if (mStateWork & 2) {
        if (gWaterHeight - 0x50000 - mPos.y >= 0x64000)
            return;
        g->SetWaterSurfaceState(mPlayerNo);
        mStateWork ^= 2;
    } else {
        if (gWaterHeight - 0x50000 - mPos.y <= 0x12c000)
            return;
        g->SetUnderwaterState(mPlayerNo);
        mStateWork |= 2;
    }
}

/* Health while swimming, as N64's update_mario_health does it: near the
 * surface it comes back (0x100 every 15 frames); deeper, or anywhere in
 * sublevels 0x13, 0x14 and 0x30, the air counter runs and every 240 frames
 * costs 0x100. Those three sublevels follow N64's snow-terrain rule: no
 * recovery and a drain three times as fast (80 frames). Running out of
 * health this way drowns the player, Die(7), and returns 1. Metal, Mega,
 * no-control and an ongoing hit are exempt. */
int daPly_c::UpdateSwimHealth() {
    int snowWater;
    int drainPeriod;

    if (mIsNoControl != 0 || mIsMetal != 0 || mIsMega != 0 || mIsTakingDamage != 0)
        return 0;

    snowWater = 0;
    if (gCurrentSublevel == 0x13 || gCurrentSublevel == 0x14 || gCurrentSublevel == 0x30)
        snowWater = 1;

    if (IsHeadUnderwater() == 0 && snowWater == 0) {
        mAirDrainCounter = 0;
        if (mWalkTimer == 0) {
            Heal(0x100);
            mWalkTimer = 15;
        }
        return 0;
    }

    drainPeriod = 240;
    if (snowWater != 0)
        drainPeriod = 80;

    if (GetHealth() <= 2) {
        mSurfaceSoundHandle = Sound::PlayLong(mSurfaceSoundHandle, 2, 0x27, mCamSpacePos, 0);
    }

    {
        u16 *p = &mAirDrainCounter;
        *p = *p + 1;
    }

    if (mAirDrainCounter >= drainPeriod) {
        mAirDrainCounter = 0;
        if (TakeDamage(0x100, 0) != 0) {
            DropHeldObj();
            Die(7);
            return 1;
        }
    }
    return 0;
}

/* FX_MUL(speed, data_ov002_020ff158[param1]), the per-character swim speed factor. Every
 * caller is a St_Swim_Main speed target. */
fx32 daPly_c::ScaleSwimSpeed(fx32 a) {
    fx32 t = data_ov002_020ff158[param1];
    return FX_MUL(a, t);
}

int daPly_c::func_ov002_020cede0() {
    Vector3 v;
    int y = mPos.y;
    int g = gWaterHeight;
    if (g < y - 0x64000)
        return 0;
    {
        int d = g - y;
        if (d < 0)
            d = -d;
        if (d >= 0xc8000)
            return 1;
    }
    dBgCh_Gnd rg;
    {
        int z = mPos.z;
        int yy = gWaterHeight + 0xc8000;
        int x = mPos.x;
        v.x = x;
        v.y = yy;
        v.z = z;
    }
    rg.StartDetectingWater();
    rg.StopDetectingOrdinary();
    rg.SetObjAndPos(v, this);
    if (rg.DetectClsn() != 0 && SurfaceInfo_TestFlag0x20((int *)&rg.surface) != 0) {
        return 1;
    }
    v.y = gLevelMaxY;
    rg.StartDetectingWater();
    rg.StopDetectingOrdinary();
    rg.SetObjAndPos(v, this);
    if (rg.DetectClsn() != 0 && SurfaceInfo_TestFlag0x20((int *)&rg.surface) != 0) {
        mWaterSurfaceY = rg.clsnY;
        gWaterHeight = mWaterSurfaceY;
        return 1;
    }
    if (gCurrentSublevel == 0x21) {
        mWaterSurfaceY = 0x80000000;
        gWaterHeight = mWaterSurfaceY;
        return 0;
    }
    return 1;
}

int daPly_c::CheckCeilingHit() {
    Vector3 v1, v2;
    int lim;

    dBgCh_Lin line;
    if (!IsInAir() || mIsUnderwater != 0 || mSpeed.y <= 0 || IsState(data_ov002_0211001c) ||
        mIsMega != 0 || mIsTakingDamage != 0 || mIsNoControl != 0) {
        return 0;
    }

    v1.x = mPos.x;
    int y1 = mPos.y;
    v1.y = y1;
    v1.z = mPos.z;
    v2.x = mPos.x;
    int y2 = mPos.y;
    v2.y = y2;
    v2.z = mPos.z;
    v1.y = y1 + 0x64000;
    v2.y = y2 + 0x96000;
    lim = 0x8c000;
    if (IsHoldingObject(this)) {
        if (param1 == 2) {
            v2.y += 0x32000;
            lim = 0xb4000;
        }
    }
    line.StopIgnoringVanishSurfaces();
    if (mIsVanish != 0)
        line.StartIgnoringVanishSurfaces();
    line.SetObjAndLine(v1, v2, this);
    if (line.DetectClsn()) {
        ::Vector3 cp = line.GetClsnPos();
        if (line.surface.clps.GetSurfaceType() == 3) {
            if (!IsHoldingObject(this)) {
                ChangeState(data_ov002_0211001c);
                mPos.y = cp.y - 0x78000;
                return 1;
            }
        }
        {
            int d = cp.y - mPos.y;
            if (d < 0) d = -d;
            if (d < lim) {
                mSpeed.y = -0x1000;
                mClsnFlags |= 8;
                dBgPi hit(line);
                dActor_c *a = dActor_c::FindWithID(hit.GetClsnID());
                if (a)
                    a->OnHitFromUnderneath(*this);
            }
        }
    }
    return 0;
}

int daPly_c::GetCeilingGrateY() {
    extern dCamera_c *gCamera;
    Vector3 v1;
    Vector3 v2;
    dBgCh_Lin line;
    v1.x = mPos.x;
    int y1 = mPos.y;
    v1.y = y1;
    v1.z = mPos.z;
    v2.x = mPos.x;
    int y2 = mPos.y;
    v2.y = y2;
    v2.z = mPos.z;
    v1.y = y1 + 0x64000;
    v2.y = y2 + 0xb4000;
    line.SetObjAndLine(v1, v2, this);
    if (line.DetectClsn()) {
        if (line.surface.clps.GetSurfaceType() == 3) {
            ::Vector3 clsnPos = line.GetClsnPos();
            dCamera_c *cam = gCamera;
            int t = line.surface.clps.GetCameraBehavior();
            cam->SetRiseSlopeFlag(mPlayerNo, t);
            int ret = clsnPos.y;
            return ret;
        }
    }
    return (int)0x80000000;
}

/* St_CeilingGrate_Main: while the stick is held, accelerates mHorzSpeed toward a stick-scaled
 * speed (up to 0x8000) and turns mAngle.y toward the stick direction. */
void daPly_c::UpdateCeilingGrateMove() {
    extern ControllerInput data_0209f498[];
    if (data_0209f498[gActivePlayerSlot].mag == 0)
        return;
    ApproachLinear(mHorzSpeed, ScaleByStickMag(0x8000, 0x2000), 0x1000);
    ApproachAngle(&mPrevAngle.y, mDesiredAngleY, 0x10, 0x1000, 0x200);
    mAngle.y = mPrevAngle.y;
}

void daPly_c::StopMoving() {
    mVertAccel = 0;
    mSpeed.y = 0;
    mHorzSpeed = 0;
}

int daPly_c::St_CeilingGrate_Main() {
    extern ControllerInput data_0209f498[];
    int r4;
    int spd;

    r4 = GetCeilingGrateY();
    if (r4 == 0x80000000) {
        mPos = mPreClsnPos;
        r4 = mPos.y + 0x90000;
    }

    {
        if ((data_0209f498[gActivePlayerSlot].held & 2) == 0) {
            this->ChangeState(data_ov002_0211013c);
            return 1;
        }
        if (data_0209f498[gActivePlayerSlot].pressed & 0x400) {
            if (HasSwallowableMouthObj() != 0)
                this->ChangeState(data_ov002_0211004c);
            else
                this->ChangeState(data_ov002_021105a4);
            return 1;
        }
        if (data_0209f498[gActivePlayerSlot].cnt != 0)
            data_0209f498[gActivePlayerSlot].cnt = 5;
    }

    switch (mStateStep) {
    case 0:
        StopMoving();
        if (this->FinishedAnim() != 0) {
            mStateStep = 1;
            this->SetAnim(data_ov002_0210a60c[mStateWork & 1], 0, 0x1000, 0);
        }
        {
            dExtFrameCtrl_c &anim = *mModels.mBodyModels[this->GetBodyModelID(param1 & 0xff, 0)];
            if ((u32)(anim.currFrame << 4) >> 0x10 < 0x21)
                break;
        }
    case 1:
        StopMoving();
        if (data_0209f498[gActivePlayerSlot].mag != 0) {
            mStateWork ^= 1;
            mStateStep = 2;
            spd = mHorzSpeed >> 3;
            if (spd < 0x800)
                spd = 0x800;
            this->SetAnim(data_ov002_0210a60c[(mStateWork & 1) + 2], 0x40000000, spd, 0);
        }
        break;
    case 2:
        UpdateCeilingGrateMove();
        spd = mHorzSpeed >> 3;
        if (spd < 0x800)
            spd = 0x800;
        {
            dExtFrameCtrl_c &anim = *mModels.mBodyModels[this->GetBodyModelID(param1 & 0xff, 0)];
            anim.speed = spd;
        }
        if (this->FinishedAnim() != 0) {
            Sound::PlayBank0(0xb2, mCamSpacePos);
            if (data_0209f498[gActivePlayerSlot].mag != 0) {
                mStateWork ^= 1;
                this->SetAnim(data_ov002_0210a60c[(mStateWork & 1) + 2], 0x40000000, 0x1000, 0);
            } else {
                mStateStep = 1;
                this->SetAnim(data_ov002_0210a60c[mStateWork & 1], 0, 0x1000, 0);
            }
        }
        break;
    }

    mPos.y = r4 - 0x90000;
    AdvanceAnims();
    return 1;
}

int daPly_c::St_CeilingGrate_Init() {
    StopMoving();
    mStateStep = 0;
    mStateWork = 0;
    this->SetAnim(0x5b, 0x40000000, 0x1000, 0);
    return 1;
}

int daPly_c::IsHangingFromCeiling() {
    return this->IsState(data_ov002_0211001c);
}

int daPly_c::St_OnWall_Main() {
    extern ControllerInput data_0209f498[];
    u16 f = mStateFlags;
    u16 b0 = f & 1;
    if (b0 != 0) {
        BeginSliding(3);
        return 1;
    }
    u16 b1 = f & 4;
    if (b1 != 0) {
        TryEnterCameraZoomState();
        return 1;
    }
    if (func_ov002_020c5244() != 0)
        return 1;
    if (CheckGroundCancels(0) != 0) {
        mPrevAngle.y = mAngle.y;
        return 1;
    }
    if ((mClsnFlags & 2) == 0) {
        this->ChangeState(data_ov002_0211013c);
        return 1;
    }
    if (mStateStep == 2) {
        if (data_0209f498[gActivePlayerSlot].mag == 0) {
            this->ChangeState(data_ov002_0211013c);
            return 1;
        }
        int a = cstd::atan2(mWallNormal.x, mWallNormal.z) + 0x8000;
        int d = AngleDiff((s16)a, mDesiredAngleY);
        if (d >= 0x4000) {
            this->ChangeState(data_ov002_0211013c);
            return 1;
        }
        if (d >= 0x1555) {
            mStateStep = 0;
            if ((s16)a == (s16)(mDesiredAngleY + d))
                mStateStep = 1;
            this->St_OnWall_Init();
            return 1;
        }
        ApproachLinear(mAngle.y, (s16)a, 0x800);
        mPrevAngle.y = a;
        mHorzSpeed = ScaleByStickMag(0xa000, 0x2000);
        ((BgChEvt *)&mMeshClsn)->NotifyWallPushed(this);
    } else {
        if (data_0209f498[gActivePlayerSlot].mag != 0) {
            int ang = cstd::atan2(mWallNormal.x, mWallNormal.z);
            int d = AngleDiff((s16)(ang + 0x8000), mDesiredAngleY);
            if (d >= 0x4000) {
                this->ChangeState(data_ov002_0211013c);
                return 1;
            }
            if (d < 0x1555) {
                mStateStep = 2;
                this->St_OnWall_Init();
                return 1;
            }
            int a2 = ang + 0x8000;
            ApproachLinear(mAngle.y, (s16)a2, 0x800);
            u32 anim;
            if ((s16)a2 == (s16)(mDesiredAngleY + d)) {
                mPrevAngle.y = ang + 0x4000;
                anim = 0x5d;
            } else {
                mPrevAngle.y = ang - 0x4000;
                anim = 0x5c;
            }
            fx32 spd = FX_MUL(mHorzSpeed, 0x600);
            if (spd < 0x400)
                spd = 0x400;
            this->SetAnim(anim, 0, spd, 0);
            UpdateGroundSpeed(ScaleByStickMag(0x6000, 0x1000), 0x1000);
        } else {
            mHorzSpeed = 0;
            this->SetAnim(0x5e, 0, 0x1000, 0);
        }
    }
    AdvanceAnims();
    return 1;
}

int daPly_c::St_OnWall_Init() {
  int r3=0x1000;
  if(param1==2){
    if(mStateStep==2) r3=0x2000;
  }
  this->SetAnim(data_ov002_020ff164[mStateStep], 0, r3, 0);
  mHorzSpeed=0;
  return 1;
}

int daPly_c::func_ov002_020cfaf0() {
    dBgCh_Lin line;
    Vector3 v1;
    Vector3 v2;
    {
        int ang = mAngle.y;
        int j = 2 * (((unsigned short)(short)(ang + 0x8000)) >> 4);
        int s = FX_SinCosTable_[j] * 32;
        int t = FX_SinCosTable_[j + 1] * 32;
        int ax = mPos.x + s;
        int az = mPos.z + t;
        int ay = mPos.y - 0x20000;
        v1.x = ax;
        v1.y = ay;
        v1.z = az;
        int bx = mPos.x + s;
        int bz = mPos.z + t;
        int by = mPos.y + 0x20000;
        v2.x = bx;
        v2.y = by;
        v2.z = bz;
    }
    line.SetObjAndLine(v1, v2, this);
    if (line.DetectClsn()) {
        return 1;
    }
    return 0;
}

int daPly_c::func_ov002_020cfbdc() {
    Vector3 pts[3];
    int idx = (unsigned short)(short)(mAngle.y + 0x8000) >> 4;
    int r6 = FX_SinCosTable_[idx * 2];
    int r5 = FX_SinCosTable_[idx * 2 + 1];

    if (mStateWaitTimer == 0) {
        if ((mClsnFlags & 2) != 0) {
            if (mMeshClsn.IsOnGround() != 0) {
                dBgPi *fr = mMeshClsn.GetFloorResult();
                if (fr->GetClsnID() != -1) {
                    if (dActor_c::FindWithID(fr->GetClsnID()) != 0) {
                        DropFromLedge();
                        return 1;
                    }
                }
            }
        }
    }

    {
        int az = mPos.z + (r5 << 5);
        int ay = mPos.y - 0xa000;
        int ax = mPos.x + (r6 << 5);
        pts[1].x = ax;
        pts[1].y = ay;
        pts[1].z = az;
    }
    {
        int bx = mPos.x + r6 * 0x60;
        int bz = mPos.z + r5 * 0x60;
        int by = mPos.y - 0xa000;
        pts[2].x = bx;
        pts[2].y = by;
        pts[2].z = bz;
    }

    dBgCh_Lin line;
    line.SetObjAndLine(pts[1], pts[2], this);
    if (line.DetectClsn()) {
        mPos.x += r5 * 0x60;
        mPos.y -= 0x80000;
        mPos.z += r5 * 0x60;
        ChangeState(data_ov002_021101b4);
        return 1;
    }
    return 0;
}

int daPly_c::func_ov002_020cfd84(Vector3 *a, Vector3 *b) {
    dBgCh_Lin line;
    dBgPi result;
    line.SetObjAndLine(*a, *b, this);
    if (line.DetectClsn()) {
        result.surface = line.surface;
        result.triangleID = line.triangleID;
        result.colliderIdx = line.colliderIdx;
        result.clsnID = line.clsnID;
        result.owner = line.owner;
        result.collider = line.collider;
        if (result.GetClsnID() != -1) {
            void *act = dActor_c::FindWithID(result.GetClsnID());
            if (act != 0) {
                if (!IsActorID((dActor_c *)act, 0x12a)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* Ground/edge probe used while carrying or standing on another actor.
 *
 * With mStateWaitTimer at zero and bit 1 of mClsnFlags set, the player first
 * asks its dBgCh_Actr (mMeshClsn) whether it stands on, or presses against, a
 * collider that belongs to another actor: standing on one that faces more
 * than 90 degrees away, or touching one as a wall, ends the probe with 1.
 * Otherwise a dBgCh_Gnd is built 32 units ahead of the player along its
 * facing angle (sin/cos from FX_SinCosTable_, 1.19.12 units shifted up by 5)
 * and 0x14000 above it; ground within 0x50000 below the player's own height
 * ends the probe with 1. The remaining two checks hand func_ov002_020cfd84 a
 * pair of points 0xa000 below that probe: the point itself, and the point
 * moved 60 units to the player's right (angle + 0x4000), then 60 units to
 * its left. pts[] holds the eight Vector3 slots of the ROM's frame: pts[1]
 * is the ground probe, pts[2]/pts[3] the base pair, pts[4]/pts[5] and
 * pts[6]/pts[7] the copies handed to each call.
 *
 * Two spellings are load-bearing for the register colouring of the tail
 * (the 6bs/6ct receiver lever): the sideways offsets are kept in `dx`/`dz`,
 * the locals that already cross the first func_ov002_020cfd84 guard, as the
 * finished products tbl[t] * 60 (the ROM keeps exactly those products live
 * across the call); and the lowered y is computed before pts[1].x/.z are
 * reloaded, with the second lowered y computed after the two products. With
 * both in place 2004/b56 gives pts[1].x ip, pts[1].z r3, the lowered y lr,
 * the two sums r8/r7 and the second lowered y sb, which is the ROM's tail.
 */
int daPly_c::func_ov002_020cfea4() {

    Vector3 pts[8];
    dBgPi *fr;
    void *other;
    int idx, dx, dz;
    if (mStateWaitTimer == 0 && (mClsnFlags & 2) != 0) {
        if (mMeshClsn.IsOnGround() != 0) {
            fr = mMeshClsn.GetFloorResult();
            if (fr->GetClsnID() != -1) {
                other = dActor_c::FindWithID(fr->GetClsnID());
                if (other != 0) {
                    if (AngleDiff(mAngle.y, ((dActor_c *)other)->mAngle.y) >= 0x4000)
                        return 1;
                }
            }
        }
        if (mMeshClsn.IsOnWall() != 0) {
            fr = mMeshClsn.GetWallResult();
            if (fr->GetClsnID() != -1) {
                other = dActor_c::FindWithID(fr->GetClsnID());
                if (other != 0)
                    return 1;
            }
        }
    }
    dBgCh_Gnd rg;
    {
        int y;
        const short *tbl;
        int ang = mAngle.y;
        tbl = FX_SinCosTable_;
        y = mPos.y;
        idx = (unsigned short)(short)(ang + 0x8000) >> 4;
        dz = tbl[(idx << 1) + 1];
        dx = tbl[idx << 1];
        {
            int z = mPos.z;
            int x = mPos.x;
            int pz = z + (dz << 5);
            int px = x + (dx << 5);
            int py = y + 0x14000;
            pts[1].x = px;
            pts[1].y = py;
            pts[1].z = pz;
        }
    }
    rg.SetObjAndPos(pts[1], this);
    if (rg.DetectClsn() != 0) {
        if (rg.clsnY >= mPos.y - 0x50000) {
            return 1;
        }
    }
    {
        int y = mPos.y;
        int yl = y - 0xa000;
        int px = pts[1].x;
        int pz = pts[1].z;
        pts[2].x = px;
        pts[2].y = yl;
        pts[2].z = pz;
        {
            const short *tbl;
            int y2;
            int ang = mAngle.y;
            y2 = mPos.y;
            tbl = FX_SinCosTable_;
            idx = (unsigned short)(short)(ang + 0x4000) >> 4;
            {
                int t = idx << 1;
                int yl2;
                dx = tbl[t] * 60;
                dz = tbl[t + 1] * 60;
                yl2 = y2 - 0xa000;
                pts[3].x = px + dx;
                pts[3].y = yl2;
                pts[3].z = pz + dz;
            }
        }
    }
    pts[4] = pts[2];
    pts[5] = pts[3];
    if (func_ov002_020cfd84(&pts[4], &pts[5]) != 0) {
        return 1;
    }
    pts[3].x = pts[1].x - dx;
    pts[3].z = pts[1].z - dz;
    pts[6] = pts[2];
    pts[7] = pts[3];
    if (func_ov002_020cfd84(&pts[6], &pts[7]) != 0) {
        return 1;
    }
    return 0;
}

int daPly_c::FindLedge(int y, int flag) {

    Vector3 normal;
    Vector3 pos1;
    Vector3 lineStart;
    dBgCh_Gnd rg;
    int ang;
    int gy;
    int res;

    if (flag != 0)
        ang = (s16)(mAngle.y + 0x8000);
    else
        ang = mAngle.y;
    {
        u8 b7 = mIsMega;
        int d = 0x40;
        int i;
        int s, csn;
        int xoff, zoff;
        int h;
        if (b7 != 0)
            d = 0xd0;
        i = (((u16)ang) >> 4) * 2;
        d <<= 12;
        s = FX_SinCosTable_[i];
        csn = FX_SinCosTable_[i + 1];
        xoff = FX_MUL(d, s);
        zoff = FX_MUL(d, csn);
        h = 0xc8;
        if (b7 != 0)
            h = 0x1f4;
        {
            int tz = mPos.z + zoff;
            int ty = mPos.y + (h << 12);
            int tx = mPos.x + xoff;
            pos1.x = tx;
            pos1.y = ty;
            pos1.z = tz;
        }
    }
    rg.SetObjAndPos(pos1, this);
    if (!rg.DetectClsn()) {
        return 0;
    }
    gy = rg.clsnY;
    if (flag != 0) {
        if (gy > mPos.y + 0x64000 || gy < mPos.y) {
            return 0;
        }
    } else {
        int lo = 0x64;
        if (mIsMega != 0)
            lo = 0x190;
        if (gy > mPos.y + ((lo + 0x64) << 12) || gy < mPos.y + (lo << 12)) {
            return 0;
        }
    }
    rg.surface.CopyNormalTo(normal);
    if (normal.y < 0xf04) {
        return 0;
    }
    dBgCh_Lin rl;
    pos1.y = gy;
    {
        int tz = mPos.z;
        int tx = mPos.x;
        lineStart.x = tx;
        lineStart.y = y;
        lineStart.z = tz;
    }
    rl.SetObjAndLine(lineStart, pos1, this);
    if (!rl.DetectClsn()) {
        return 0;
    }
    rl.surface.CopyNormalTo(normal);
    if (normal.y >= 0x2c7) {
        return 0;
    }
    res = cstd::atan2(normal.x, normal.z);
    {
        int diff = AngleDiff(res, mAngle.y);
        if (flag != 0) {
            if (diff < 0)
                diff = -diff;
            if (diff > 0x4000) {
                return 0;
            }
        } else {
            if (diff < 0)
                diff = -diff;
            if (diff < 0x4000) {
                return 0;
            }
        }
    }
    ::Vector3 clsnPos = rl.GetClsnPos();
    lineStart.y += 0x64000;
    pos1.y += 0x64000;
    rl.SetObjAndLine(lineStart, pos1, this);
    if (rl.DetectClsn()) {
        return 0;
    }
    lineStart.y = mPos.y;
    Vector3 line2;
    line2.x = mPos.x;
    line2.y = mPos.y;
    line2.z = mPos.z;
    line2.y = gy + 0xa000;
    rl.SetObjAndLine(lineStart, line2, this);
    if (rl.DetectClsn()) {
        return 0;
    }
    mPos.x = clsnPos.x - normal.x;
    mPos.z = clsnPos.z - normal.z;
    mPos.y = gy;
    mAngle.y = (u16)(res + 0x8000);
    return 1;
}

int daPly_c::TryGrabLedge() {
    if (GetHealth() == 0 || mIsNoControl != 0 || mIsUnderwater != 0 || IsRidingShell(this) ||
        mClimbClsn != 0 || IsHoldingObject(this) || mIsTakingDamage != 0 || mIsBalloon != 0 ||
        IsInAir() == 0 || IsHangingFromLedge() != 0)
        return 0;

    if (IsState(data_ov002_021105a4)) {
        if (mStateStep != 0)
            return 0;
    }
    if (mIsAirborne == 0 || mSpeed.y > 0)
        return 0;
    if (FindLedge(mPos.y, 0) == 0)
        return 0;
    mStateStep = 1;
    ChangeState(data_ov002_0210ffec);
    return 1;
}

int daPly_c::TryGrabLedgeBehind() {

    int thresh;

    if (!IsState(data_ov002_021101b4))
        return 0;

    if (GetHealth() == 0 || mHoldHeavyTimer != 0 || mIsUnderwater != 0 || IsRidingShell(this) ||
        mClimbClsn != 0 || IsHoldingObject(this) || mIsTakingDamage != 0 || mIsBalloon != 0 ||
        IsState(data_ov002_0211001c) != 0 || mIsAirborne == 0)
        return 0;

    if (mHorzSpeed > ScaleByCharFactor(0x14000))
        return 0;

    thresh = 0xa0;
    if (mIsMega != 0)
        thresh = 0x1c2;

    if (mGroundY > mPos.y - thresh * 0x1000)
        return 0;

    if (FindLedge(mPos.y, 1) == 0)
        return 0;

    mStateStep = 0;
    ChangeState(data_ov002_0210ffec);
    return 1;
}

int daPly_c::St_LedgeGrab_Main() {
    if (this->FinishedAnim())
        this->ChangeState(data_ov002_0211013c);
    if (this->IsAnim(0x20)) {
        int id = this->GetBodyModelID(param1 & 0xff, 0);
        dExtAnmModel_c *anim = mModels.mBodyModels[id];
        if (anim->WillHitFrame(0x1e))
            Sound::PlayBank0(mGroundSoundType + 0x40, mCamSpacePos);
    }
    AdvanceAnims();
    return 1;
}

int daPly_c::St_LedgeGrab_Init() {

    if (mStateStep) {
        this->SetAnim(0x20, 0x40000000, 0x1000, 0);
        Sound::PlayCharVoice(mCharacter, 0x1a, mCamSpacePos);
    } else {
        this->SetAnim(0x23, 0x40000000, 0x1000, 0);
        Sound::PlayCharVoice(mCharacter, 0x17, mCamSpacePos);
    }
    return 1;
}

int daPly_c::St_LedgeHang_Cleanup() {

    InitBodyClsn();
    return 1;
}

void daPly_c::DropFromLedge() {
    int base = (short)(mAngle.y + 0x8000);
    if (mIsMega != 0) {
        int idx = (unsigned short)base >> 4;
        int *p0 = (&mPos.x);
        int *p1 = (&mPos.y);
        int *p2 = (&mPos.z);
        *p0 = FX_SinCosTable_[idx * 2] * 0x110 + *p0;
        *p1 = *p1 - 0x12c000;
        *p2 = FX_SinCosTable_[idx * 2 + 1] * 0x110 + *p2;
    } else {
        int idx = (unsigned short)base >> 4;
        int *p0 = (&mPos.x);
        int *p1 = (&mPos.y);
        int *p2 = (&mPos.z);
        *p0 = *p0 + (FX_SinCosTable_[idx * 2] << 6);
        *p1 = *p1 - 0x64000;
        *p2 = *p2 + (FX_SinCosTable_[idx * 2 + 1] << 6);
    }
    mHorzSpeed = -0x8000;
    ChangeState(data_ov002_021101b4);
}

int daPly_c::St_LedgeHang_Main() {

    extern ControllerInput data_0209f498[];

    int v = mGroundY;
    if (v != (int)0x80000000) {
        int d = v - mPos.y;
        if (d < 0) d = -d;
        if (d < 0x28000) {
            mPos.y = v;
            mIsAirborne = 0;
            if (mFloorNormal.y < 0xddb) {
                DropFromLedge();
                return 1;
            }
        }
    }

    if (mIsAirborne != 0) {
        DropFromLedge();
        return 1;
    }

    if (mStateStep == 0) {
        if (this->FinishedAnim()) {
            this->SetAnim(0x21, 0, 0x1000, 0);
            mStateStep++;
        }
    } else {
        if ((!func_ov002_020cfaf0() && (data_0209f498[gActivePlayerSlot].pressed & 2)) ||
            func_ov002_020cfea4()) {
            mStateStep = 1;
            this->ChangeState(data_ov002_02110004);
        } else {
            if (func_ov002_020cfbdc())
                return 1;
            if (data_0209f498[gActivePlayerSlot].pressed & 0x400) {
                DropFromLedge();
                return 1;
            }
            {
                if (mStateTimer == 0 && data_0209f498[gActivePlayerSlot].mag != 0) {
                    if (AngleDiff(mDesiredAngleY, mAngle.y) >= 0x4000) {
                        DropFromLedge();
                    } else if (!func_ov002_020cfaf0()) {
                        mStateStep = 0;
                        this->ChangeState(data_ov002_02110004);
                    }
                }
            }
        }
    }

    AdvanceAnims();
    return 1;
}

int daPly_c::St_LedgeHang_Init() {
    /* The POD VecFx32, not Vector3, measured: `VecFx32 z3 = {0, 0, 0}` on a POD
       lowers to `add r1, sp, #4` plus three stores through that pointer and
       two reloads, which is what the ROM does. Vector3 has a constructor, so every
       non-POD spelling constant-folds the zeros into the later stores and the
       function loses 12 bytes. Tested as Vector3(0,0,0), default plus three
       stores, copy-assignment, member-wise construction, Vector3(), and stores
       through a plain and a volatile pointer -- none reproduce it. */

    mStateWaitTimer = 0;
    if (mStateStep == 0) {
        this->SetAnim(0x22, 0x40000000, 0x1000, 0);
    } else {
        this->SetAnim(0x21, 0, 0x1000, 0);
    }
    mStateWaitTimer = 2;
    mPrevAngle.y = mAngle.y;
    mSpeed.y = 0;
    mHorzSpeed = 0;
    mIsAirborne = 0;
    Sound::PlayCharVoice(mCharacter, 0x16, mCamSpacePos);
    {
        VecFx32 z3 = {0, 0, 0};
        Vector3 off;
        z3.y = -0x64000;
        off.x = z3.x;
        off.y = z3.y;
        off.z = z3.z;
        mdCcAcPos_c.SetPosRelativeToActor(off);
    }
    mStatePhase = 0;
    return 1;
}

int daPly_c::IsHangingFromLedge() {
    if (IsState(data_ov002_0210ffec) || IsState(data_ov002_02110004))
        return 1;
    return 0;
}

int daPly_c::St_WallSlide_Main() {
    extern unsigned char data_0209f49e[];

    mPeakY = mPos.y;
    if ((mIsAirborne) == 0) {
        PlayLandingSoundOnce();
        this->ChangeState(data_ov002_0211013c);
    } else {
        if ((mIsMega) != 0) {
            Particle::MegaRunningSlidingDustAt(mPos.x, mPos.y, mPos.z);
        } else {
            Particle::RunningSlidingDustAt(mPos.x, mPos.y, mPos.z);
        }
        mLoopingSoundHandle = func_0201226c(mLoopingSoundHandle, 0, mGroundSoundType + 0xe2,
                                            &mCamSpacePos, mHorzSpeed, 0);
        if ((data_0209f498[gActivePlayerSlot].pressed) & 2) {
            if (mStateTimer) {
                mAngle.y = mAngleYSpeed;
            }
            this->ChangeState(data_ov002_021103dc);
        } else {
            if (((mClsnFlags) & 2) == 0) {
                this->ChangeState(data_ov002_021101b4);
            }
        }
    }
    AdvanceAnims();
    return 1;
}

int daPly_c::St_WallSlide_Init() {

    this->SetAnim(0x29, 0x40000000, 0x1000, 0);
    mHorzSpeed = 0;
    if (mSpeed.y >= 0)
        mSpeed.y = 0;
    mStateTimer = 7;
    return 1;
}

int daPly_c::St_Crawl_Main() {
    extern ControllerInput data_0209f498[];

    int a = 0;
    int b = 0;

    switch (mStateStep) {
    case 3:
        if (this->FinishedAnim()) {
            mStateStep = 4;
            this->SetAnim(0x63, 0, 0x1000, 0);
        }
        break;
    case 4: {
        s16 val1 = data_0209f498[gActivePlayerSlot].mag;
        if (val1 >= 0x200 &&
            ((data_0209f498[gActivePlayerSlot].held & 0x400) != 0 || HasLowCeiling() != 0)) {
            int id = this->GetBodyModelID(param1 & 0xff, 0);
            dExtAnmModel_c *anim = mModels.mBodyModels[id];
            if (anim->WillHitFrame(0xe) ||
                mModels.mBodyModels[this->GetBodyModelID(param1 & 0xff, 0)]->WillHitFrame(0x1c)) {
                Sound::PlayBank0(mGroundSoundType + 0xc0, mCamSpacePos);
            }
            int shifted = mHorzSpeed >> 2;
            dExtFrameCtrl_c &anim3 = *mModels.mBodyModels[GetBodyModelID(param1 & 0xff, 0)];
            anim3.speed = shifted;
            if (CheckGroundCancels(1))
                return 1;
            int r4v = ScaleByCharFactor(0x8000);
            int r2v = ScaleByCharFactor(0x1000);
            a = ScaleByStickMag(r4v, r2v);
            b = 0x1000;
            ApproachAngle(&mPrevAngle.y, mDesiredAngleY, 0x10, 0x2000, 0x100);
            mAngle.y = mPrevAngle.y;
            TiltToFloor(0);
        } else {
            mHorzSpeed = 0;
            mStateStep = 5;
            this->SetAnim(0x62, 0x40000000, 0x1000, 0);
        }
        break;
    }
    case 5:
        if (this->FinishedAnim()) {
            mStateStep = 1;
            this->ChangeState(data_ov002_021104e4);
        }
        break;
    }

    UpdateGroundSpeed(a, b);
    AdvanceAnims();
    return 1;
}

int daPly_c::St_Crawl_Init() {

    mStateStep = 3;
    this->SetAnim(0x64, 0x40000000, 0x1000, 0);
    return 1;
}

int daPly_c::HasLowCeiling() {
    dBgCh_Lin ray;
    Vector3 from;
    Vector3 to;
    int y;
    from.x = mPos.x;
    from.y = mPos.y;
    from.z = mPos.z;
    to.x = mPos.x;
    y = mPos.y;
    to.y = y;
    to.z = mPos.z;
    to.y = y + 0x96000;
    ray.SetObjAndLine(from, to, this);
    if (ray.DetectClsn()) {
        return 1;
    }
    return 0;
}

int daPly_c::CheckCrouchJump() {
    extern unsigned char data_0209f49e[];

    if (data_0209f498[gActivePlayerSlot].pressed & 2) {
        int speed = mHorzSpeed;
        if (speed == 0) {
            ChangeState(data_ov002_0211052c);
        } else if (mStateTimer != 0 && speed > 0xa000) {
            ChangeState(data_ov002_0211055c);
            return 1;
        } else {
            ChangeState(data_ov002_0211019c);
        }
        return 1;
    }
    return 0;
}

int daPly_c::TryCrouchAttack() {
    extern u8 data_0209f49e[];

    if ((data_0209f498[gActivePlayerSlot].pressed & 1) != 0) {
        if (mIsMega != 0) {
            mPunchKickStep = 2;
            ChangeState(data_ov002_02110574);
        } else {
            if (mHorzSpeed >= ScaleByCharFactor(0xa000)) {
                ChangeState(data_ov002_02110634);
            } else {
                ChangeState(data_ov002_0211061c);
            }
        }
        return 1;
    }
    return 0;
}

int daPly_c::St_Crouch_Main() {
    extern ControllerInput data_0209f498[];
    PlaySlideSoundAndDust();

    if (mIsAirborne != 0) {
        int d = mPos.y - mGroundY;
        if (d >= 0x32000) {
            this->ChangeState(data_ov002_021101b4);
            return 1;
        }
    }

    switch (mStateStep) {
    case 0:
        if (this->IsAnim(0x2d) && this->FinishedAnim()) {
            this->SetAnim(0x2c, 0, 0x1000, 0);
            mStateStep = 1;
        }
        if (TryCrouchAttack())
            return 1;
        CheckCrouchJump();
        break;
    case 1:
        if ((data_0209f498[gActivePlayerSlot].held & 0x400) != 0 || mHorzSpeed != 0 ||
            HasLowCeiling() != 0) {
            if (mHorzSpeed != 0) {
                UpdateSliding(0x4000);
                DeflectSlideOffWall();
            } else {
                if (mIsMega == 0) {
                    if (data_0209f498[gActivePlayerSlot].mag >= 0x200) {
                        this->ChangeState(data_ov002_02110514);
                        return 1;
                    }
                }
            }
            u16 bit = mStateFlags & 1;
            if (bit != 0) {
                BeginSliding(1);
                return 1;
            }
        } else {
            this->SetAnim(0x2e, 0x40000000, 0x1000, 0);
            mStateStep = 2;
        }
        if (TryCrouchAttack())
            return 1;
        if (CheckCrouchJump() != 0)
            return 1;
        break;
    case 2:
        if (this->IsAnim(0x2e) && this->FinishedAnim()) {
            this->ChangeState(data_ov002_0211013c);
            mCrouchTimer = 10;
        } else {
            CheckCrouchJump();
        }
        break;
    }

    AdvanceAnims();
    return 1;
}

int daPly_c::St_Crouch_Init() {
    extern unsigned char data_0209f49c[];

    if (mDashBoostTimer) {
        Sound::PlayCharVoice(mCharacter, 0x2e, mCamSpacePos);
    }
    mStateTimer = 30;
    if (data_0209f498[gActivePlayerSlot].held & 2) {
        if (CheckCrouchJump())
            return 1;
    }
    if (mStateStep == 0) {
        this->SetAnim(0x2d, 0x40000000, 0x1000, 0);
        mPrevAngle.y = mAngle.y;
    } else if (mStateStep == 1) {
        this->SetAnim(0x2c, 0, 0x1000, 0);
    }
    return 1;
}

int daPly_c::St_HoldHeavy_Main() {
    extern u16 data_0209f49e[];
    extern s16 data_0209f4a0[];
    extern u8 data_0209f4ac[];
    extern u16 data_0209f49c[];

    int targetSpeed = 0;

    if (mHeldObj == 0) {
        this->ChangeState(data_ov002_0211013c);
        return 1;
    }

    if (mStateStep == 0) {
        u32 anim = data_ov002_020ff254[mStateWork];
        if (this->IsAnim(anim)) {
            if (this->FinishedAnim()) {
                mStateStep = 1;
            } else {
                u32 arg = (u8)param1;
                int modelIdx = this->GetBodyModelID(arg, 0);
                if (mModels.mBodyModels[modelIdx]->WillHitFrame(6)) {
                    dActor_c *heavy = mHeldObj;
                    if (heavy != 0) {
                        heavy->mFlags |= 0x4000;
                    }
                }
            }
        }
        ApproachLinear(mHorzSpeed, 0, 0x1000);
    } else {

        {
            u16 flags = data_0209f498[gActivePlayerSlot].pressed;
            if (flags & 1) {
                this->ChangeState(data_ov002_021105d4);
                return 1;
            }

            if (mIsAirborne != 0) {
                DropHeldObj();
                this->ChangeState(data_ov002_021101b4);
                mHoldHeavyTimer = 10;
                return 1;
            }

            {
                s16 t = data_0209f498[gActivePlayerSlot].mag;
                if (t != 0) {
                    ApproachAngle(&mPrevAngle.y, mDesiredAngleY, 8, 0x1000, 0x400);
                    targetSpeed = data_ov002_020ff1d0[param1];
                }
            }
        }

        {
            if (data_0209f498[gActivePlayerSlot].touching == 0) {
                if (!(data_0209f498[gActivePlayerSlot].held & 0x800)) {
                    targetSpeed >>= 1;
                }
            } else {
                targetSpeed = ScaleByStickMag(targetSpeed, 0);
            }
            UpdateGroundSpeed(targetSpeed, 0x1000);
        }

        if (mHorzSpeed == 0) {
            mAngle.y = mPrevAngle.y;
        } else if (param1 == 1) {
            ApproachAngle(&mAngle.y, mPrevAngle.y, 0x10, 0x1000, 0x100);
        } else {
            ApproachAngle(&mAngle.y, mPrevAngle.y, 8, 0x2000, 0x400);
        }

        if (mHorzSpeed == 0) {
            if (this->FinishedAnim() ||
                !mModels.mBodyModels[this->GetBodyModelID((u8)param1, 0)]->GetFlags()) {
                this->SetAnim(data_ov002_020ff254[mStateWork + 2], 0, 0x1000, 0);
            }
        } else {
            AnimAndAudioForHoldWalk(data_ov002_020ff254[mStateWork + 4]);
        }
    }
    AdvanceAnims();
    return 1;
}

int daPly_c::St_HoldHeavy_Init() {

  mStateWork=0;
  this->SetAnim(data_ov002_020ff254[mStateWork], 0x40000000, 0x1000, 0);
  Sound::PlayCharVoice(mCharacter, 0x12, mCamSpacePos);
  return 1;
}

int daPly_c::St_HoldLight_Cleanup() {
    if (mHeldObj) {
        mHeldObj->mFlags |= 0x4000;
    }
    return 1;
}

/* Carrying a light object, per frame. Losing it goes to Walk and a steep
 * floor starts a slide.
 *   0  picking it up: slow to a stop; frame 6 of the pick-up anim sets
 *      the object's 0x4000 flag, and step 1 starts when the anim ends.
 *   1  walking with it. Sinking 0x19 into quicksand drops it; speed comes
 *      from the per-character table, slowed to 0.625 without the dash
 *      button. B throws, A jumps, Z puts it down; leaving the ground falls.
 */
int daPly_c::St_HoldLight_Main() {
    extern s16 data_0209f4a0[];
    extern u8 data_0209f4ac[];
    extern u16 data_0209f49c[];
    extern u16 data_0209f49e[];

    if (mHeldObj == 0) {
        this->ChangeState(data_ov002_0211013c);
        return 1;
    }
    if (ShouldBeginSliding()) {
        BeginSliding(3);
        return 1;
    }

    if (mStateStep == 0) {
        ApproachLinear(mHorzSpeed, 0, 0x800);
        if (this->IsAnim(0x2f) || this->IsAnim(0x86)) {
            if (this->FinishedAnim()) {
                if (TryEnterCrazedCrateState(mHeldObj)) {
                    return 1;
                }
                mPrevAngle.y = mAngle.y;
                mHorzSpeed = 0;
                mStateStep = 1;
            } else {
                u32 arg = (u8)param1;
                int modelIdx = this->GetBodyModelID(arg, 0);
                if (mModels.mBodyModels[modelIdx]->WillHitFrame(6)) {
                    dActor_c *light = mHeldObj;
                    if (light != 0) {
                        u32 *p = &light->mFlags;
                        *p |= 0x4000;
                    }
                }
            }
        }
    } else {

        if (func_ov002_020c5244()) {
            return 1;
        }

        if (mSinkDepth > 0x19000) {
            ReleaseHeldActor();
            this->ChangeState(data_ov002_0211013c);
            return 1;
        }

        int targetSpeed = 0;
        if (data_0209f498[gActivePlayerSlot].mag != 0) {
            s16 t = mDesiredAngleY;
            if (mStateArg != 0) {
                mPrevAngle.y = t;
                mStateArg = 0;
            }
            ApproachAngle(&mPrevAngle.y, t, 4, 0x2000, 0x800);
            targetSpeed = data_ov002_020ff1c0[param1];
        }

        if (data_0209f498[gActivePlayerSlot].touching == 0) {
            if (!(data_0209f498[gActivePlayerSlot].held & 0x800)) {
                targetSpeed = FX_MUL(targetSpeed, 0xa00);
            }
        } else {
            targetSpeed = ScaleByStickMag(targetSpeed, 0);
        }

        mStateArg = 0;
        if (mHorzSpeed == 0) {
            mStateArg = 1;
            mAngle.y = mPrevAngle.y;
        } else {
            ApproachAngle(&mAngle.y, mPrevAngle.y, 8, 0x2000, 0x800);
        }

        UpdateGroundSpeed(targetSpeed, 0x1000);

        {
            u16 flags = data_0209f498[gActivePlayerSlot].pressed;
            if (flags & 1) {
                this->ChangeState(data_ov002_021105d4);
                return 1;
            }
            if (flags & 2) {
                mJumpComboTimer = 0;
                this->ChangeState(data_ov002_0211019c);
                return 1;
            }
            if (flags & 0x400) {
                if (ReleaseHeldActor()) {
                    this->ChangeState(data_ov002_0211013c);
                }
                return 1;
            }
        }

        if (mIsAirborne != 0) {
            this->ChangeState(data_ov002_021101b4);
            return 1;
        }
        if (TryStartSwingPlayer()) {
            return 1;
        }

        if (mHorzSpeed == 0) {
            if (this->FinishedAnim() ||
                !mModels.mBodyModels[this->GetBodyModelID((u8)param1, 0)]->GetFlags()) {
                dActor_c *light = mHeldObj;
                u32 animId = 0x33;
                if (light != 0) {
                    if (IsFlagSet(light, 0x8000)) {
                        animId = 0x87;
                        if (param1 == 2) {
                            if (IsActorID(light, 0xce)) {
                                animId = 0x33;
                            }
                        }
                    }
                }
                this->SetAnim(animId, 0, 0x1000, 0);
            }
        } else {
            AnimAndAudioForHoldWalk(0x48);
        }
    }
    AdvanceAnims();
    return 1;
}

int daPly_c::St_HoldLight_Init() {

    if (mHorzSpeed >= ScaleByCharFactor(0x1c000)) {
        mHorzSpeed = ScaleByCharFactor(0x1c000);
    }
    if (mStateStep == 0) {
        dActor_c *held = mHeldObj;
        unsigned int anim = 0x2f;
        if (held != 0) {
            if (IsFlagSet(held, 0x8000)) {
                anim = 0x86;
                if (param1 == 2) {
                    if (IsActorID(held, 0xce))
                        anim = 0x2f;
                }
            }
        }
        this->SetAnim(anim, 0x40000000, 0x1000, 0);
        Sound::PlayCharVoice(mCharacter, 0x12, mCamSpacePos);
    }
    mStateWork = 0;
    mAngleYSpeed = 0;
    mStateArg = 0;
    return 1;
}

/* Super Mario 64's anim_and_audio_for_hold_walk / anim_and_audio_for_heavy_walk
 * (mario_actions_moving.c), one function for both carry walks: the walk
 * anim `param` at a speed-scaled rate, and on its two footfall frames the
 * step sound or, in shallow water, the ripple (play_step_sound). */
void daPly_c::AnimAndAudioForHoldWalk(u32 param) {
    typedef struct { u8 pad[0x18]; } Rec18;
    extern Rec18 data_0209f4ac[];
    extern Rec18 data_0209f49c[];
    extern Rec18 data_0209f4a0[];

    int idx;
    int flag;
    int id;
    u32 w;
    int state;
    int target;

    idx = gActivePlayerSlot;
    flag = 0;
    if (data_0209f498[idx].touching == 0) {
        if ((data_0209f498[idx].held & 0x800) == 0)
            flag = 1;
    } else {
        if (data_0209f498[idx].mag < 0xb33)
            flag = 1;
    }

    if (param1 == 2 && flag == 0) {
        dExtFrameCtrl_c &anim = *mModels.mBodyModels[GetBodyModelID(param1 & 0xff, 0)];
        w = anim.currFrame;
        /* The whole frame of the 20.12 counter; the u16 parameter's narrowing
           folds with the shift into the ROM's lsl #4 / lsr #16. */
        SetAnim(0x3f, 0, 0x2800, w >> 12);
    } else {
        int v = mHorzSpeed;
        int shift = v >> 3;
        if (shift < 0x400)
            shift = 0x400;
        SetAnim(param, 0, shift, 0);
    }

    id = GetBodyModelID(param1 & 0xff, 0);
    if (!mModels.mBodyModels[id]->WillHitFrame(4)) {
        id = GetBodyModelID(param1 & 0xff, 0);
        if (!mModels.mBodyModels[id]->WillHitFrame(0x13))
            return;
    }

    if (mIsInShallowWater != 0) {
        u32 newId = Particle::System::NewCheckWaterRipple(mParticle1, kPtclShallowWaterLand, mPos.x,
                                                          gWaterHeight, mPos.z, 0);
        mParticle1 = newId;
        return;
    }

    func_0201251c(0, mGroundSoundType + 0x20, &mCamSpacePos, mHorzSpeed);

    state = mGroundSoundType;
    target = -1;
    if (state != 6) {
        if (state != 8) {
            if (state == 9)
                target = 0xe6;
        } else
            target = 0xe4;
    } else
        target = 0xe5;
    if (target == -1)
        return;

    Particle::System::NewSimple(target, mPos.x, mPos.y, mPos.z);
}

int daPly_c::St_WaitQuicksand_Main() {

    int v = mSinkDepth;
    if (v < 0x1e000) {
        this->ChangeState(ST_WAIT);
        return 1;
    }
    if (v >= 0x46000) {
        this->SetAnim(0x82, 0, 0x1000, 0);
    }
    if (mSinkDepth >= 0xb4000) {
        if (Die(3))
            return 1;
    }
    CheckWaitCancels(0);
    AdvanceAnims();
    return 1;
}

int daPly_c::St_WaitQuicksand_Init() {

    this->SetAnim(0x47, 0, 0x1000, 0);
    mStateWork = 0;
    return 1;
}

/* True for Yoshi (param1 3) in sleep stage 2 with mStatePhase 0. Render draws the sleep
 * bubble on it and func_ov002_020e444c positions the bubble model. */
int daPly_c::HasSleepBubble() {

    if (param1 == 3 && mSleepStage == 2 && mStatePhase == 0)
        return 1;
    return 0;
}

void daPly_c::FallAsleep() {

    ChangeState(daPly_c::ST_WAIT);
    SetAnim(9, 0, 0x1000, 0);
    mStateStep = 4;
    mSleepBubbleScale.x = 0;
    mSleepBubbleScale.y = 0;
    mSleepBubbleScale.z = 0;
    mSleepStage = 2;
    mStateArg = 0;
}

int daPly_c::CheckWaitCancels(int arg) {
    extern char data_0209f4a0[];

    if (data_0209f498[gActivePlayerSlot].mag > arg) {
        ChangeState(data_ov002_0211013c);
        return 1;
    }
    if ((unsigned short)(mStateFlags & 4)) {
        TryEnterCameraZoomState();
        return 1;
    }
    return CheckGroundCancels(0);
}

int daPly_c::St_Wait_Cleanup() {
    extern dCamera_c *gCamera;

    dCamera_c *r4 = gCamera;
    r4->mFlags &= ~0x2000;
    mSleepStage = 0;
    if (!IsVsMode() &&
        ((gSaveBlock.file.flags2 & FILE_FLAGS2_INTRO_DONE) == 0 || IsCastleFallCutsceneRunning())) {
        if (mAnimScriptId == 0xf)
            mRootMotionMode = 0;
        mAnimScriptId = 0;
        mAnimScriptStep = 0;
    }
    return 1;
}

int daPly_c::St_Wait_Main() {

    extern dCamera_c *gCamera;
    extern unsigned char data_0209f49c[];
    extern unsigned char data_0209f49e[];
    if ((unsigned short)(mStateFlags & 1)) {
        BeginSliding(3);
        return 1;
    }
    if (func_ov002_020c5244()) {
        return 1;
    }
    if (TryEnterTeleportState()) {
        return 1;
    }
    if (mSinkDepth >= 0x1e000) {
        this->ChangeState(data_ov002_0211049c);
        return 1;
    }

    {
        unsigned char st = mStateStep;
        dCamera_c *r4 = gCamera;
        switch (st) {
        default:
            break;

        case 8: {
            if (!(data_0209f498[gActivePlayerSlot].held & 0x800) &&
                mModels.mBodyModels[this->GetBodyModelID(param1 & 0xff, 0)]->WillHitFrame(0)) {
                Sound::PlayCharVoice(mCharacter, 0x2c, mCamSpacePos);
            }
        }
        case 0: {
            if (!IsVsMode() && (!(gSaveBlock.file.flags2 & FILE_FLAGS2_INTRO_DONE) ||
                                IsCastleFallCutsceneRunning()))
                (this)->UpdateAnimScript();
            else if (func_ov002_020d2fdc() != 0)
                break;
            {
                short lvl0 = data_0209f498[gActivePlayerSlot].mag;
                if (lvl0 != 0) {
                    int thr0 = (data_0209f498[gActivePlayerSlot].mode != 2) ? 0x471 : 0x555;
                    if (lvl0 < thr0) {
                        mPrevAngle.y = mDesiredAngleY;
                        mAngle.y = mPrevAngle.y;
                    }
                }
                {
                    int thr0b = (data_0209f498[gActivePlayerSlot].mode != 2) ? 0x471 : 0x555;
                    CheckWaitCancels(thr0b);
                }
            }
            break;
        }

        case 10: {
            if (mIsMetal != 0 || mIsVanish != 0) {
                mStateStep = 0;
                this->SetAnim(0x47, 0, 0x1000, 0);
                mStateTimer = 900;
            }
            {
                short lvl10 = data_0209f498[gActivePlayerSlot].mag;
                if (lvl10 != 0) {
                    int thr10 = (data_0209f498[gActivePlayerSlot].mode != 2) ? 0x471 : 0x555;
                    if (lvl10 < thr10) {
                        mPrevAngle.y = mDesiredAngleY;
                        mAngle.y = mPrevAngle.y;
                    }
                }
                {
                    int thr10b = (data_0209f498[gActivePlayerSlot].mode != 2) ? 0x471 : 0x555;
                    CheckWaitCancels(thr10b);
                }
            }
            break;
        }

        case 1: {
            if (this->FinishedAnim()) {
                this->SetAnim(0xc, 0, 0x1000, 0);
                mStateStep = 2;
            }
            {
                unsigned int x1 = param1;
                switch (x1) {
                default:
                    break;
                case 0: {
                    int idA = this->GetBodyModelID(x1 & 0xff, 0);
                    dExtAnmModel_c *animA = mModels.mBodyModels[idA];
                    if (animA->WillHitFrame(0x5a)) {
                        Sound::PlayCharVoice(mCharacter, 0x2d, mCamSpacePos);
                    } else if (mModels.mBodyModels[this->GetBodyModelID(param1 & 0xff, 0)]
                                   ->WillHitFrame(0x3a) ||
                               mModels.mBodyModels[this->GetBodyModelID(param1 & 0xff, 0)]
                                   ->WillHitFrame(0x44)) {
                        Sound::PlayBank0(4, mCamSpacePos);
                    }
                    break;
                }
                case 1: {
                    int idD = this->GetBodyModelID(x1 & 0xff, 0);
                    dExtAnmModel_c *animD = mModels.mBodyModels[idD];
                    if (animD->WillHitFrame(0x6e)) {
                        Sound::PlayCharVoice(mCharacter, 0x2d, mCamSpacePos);
                    } else {
                        int idE = this->GetBodyModelID(param1 & 0xff, 0);
                        dExtAnmModel_c *animE = mModels.mBodyModels[idE];
                        if (animE->WillHitFrame(0x32)) {
                            Sound::PlayBank0(0xb1, mCamSpacePos);
                        }
                    }
                    break;
                }
                case 2: {
                    int idF = this->GetBodyModelID(x1 & 0xff, 0);
                    dExtAnmModel_c *animF = mModels.mBodyModels[idF];
                    if (animF->WillHitFrame(0x20)) {
                        Sound::PlayBank0(2, mCamSpacePos);
                    } else if (mModels.mBodyModels[this->GetBodyModelID(param1 & 0xff, 0)]
                                   ->WillHitFrame(0x47) ||
                               mModels.mBodyModels[this->GetBodyModelID(param1 & 0xff, 0)]
                                   ->WillHitFrame(0x60)) {
                        Sound::PlayBank0(3, mCamSpacePos);
                    }
                    break;
                }
                case 3: {
                    int idI = this->GetBodyModelID(x1 & 0xff, 0);
                    dExtAnmModel_c *animI = mModels.mBodyModels[idI];
                    if (animI->WillHitFrame(0xad)) {
                        Sound::PlayBank0(0x50, mCamSpacePos);
                    }
                    break;
                }
                }
            }
            if (CheckWaitCancels(0)) {
                r4->mFlags &= ~0x2000;
                Sound::PlayCharVoice(mCharacter, 0x2e, mCamSpacePos);
            }
            break;
        }

        case 2: {
            if (mMuteSleepVoice == 0 &&
                mModels.mBodyModels[this->GetBodyModelID(param1 & 0xff, 0)]->WillHitFrame(1)) {
                Sound::PlayCharVoice(mCharacter, 0x2a, mCamSpacePos);
            }
            if (!IsVsMode() && ((gSaveBlock.file.flags2 & FILE_FLAGS2_INTRO_DONE) == 0 ||
                                IsCastleFallCutsceneRunning()))
                break;
            if (mStateTimer == 0) {
                Sound::PlayCharVoice(mCharacter, 0x2e, mCamSpacePos);
                this->SetAnim(0xa, 0x40000000, 0x1000, 0);
                mStateStep = 3;
                mSleepStage = 1;
            }
            if (data_0209f498[gActivePlayerSlot].pressed & 2) {
                this->ChangeState(data_ov002_0211019c);
                r4->mFlags &= ~0x2000;
                Sound::PlayCharVoice(mCharacter, 0x2e, mCamSpacePos);
                return 1;
            }
            if (CheckWakeUp() == 1 || (unsigned short)(mStateFlags & 4) != 0) {
                this->SetAnim(0xb, 0x40000000, 0x1000, 0);
                mStateStep = 9;
            }
            break;
        }

        case 3: {
            if (this->FinishedAnim()) {
                this->SetAnim(9, 0, 0x1000, 0);
                mStateStep = 4;
                mSleepBubbleScale.x = 0;
                mSleepBubbleScale.y = 0;
                mSleepBubbleScale.z = 0;
                mSleepStage = 2;
                mStateArg = 1;
            }
            if ((unsigned short)(mStateFlags & 4) != 0) {
                TryEnterCameraZoomState();
                return 1;
            }
            break;
        }

        case 5: {
            if (this->FinishedAnim()) {
                mStateStep = 6;
                this->SetAnim(0x96, 0, 0x1000, 0);
            }
            CheckWaitCancels(0);
            break;
        }

        case 4: {
            if (mStatePhase == 0) {
                UpdateSleepBubble();
                if (mMuteSleepVoice == 0 &&
                    mModels.mBodyModels[this->GetBodyModelID(param1 & 0xff, 0)]->WillHitFrame(
                        0xd)) {
                    Sound::PlayCharVoice(mCharacter, 0x2b, mCamSpacePos);
                }
            }
            {
                if (!IsVsMode() && ((gSaveBlock.file.flags2 & FILE_FLAGS2_INTRO_DONE) == 0 ||
                                    IsCastleFallCutsceneRunning()))
                    break;
                if (CheckWakeUp() == 1 || mSleepBubbleScale.x >= 0x3000 || mIsInShallowWater != 0 ||
                    (unsigned short)(mStateFlags & 4)) {
                    (this)->func_ov002_020d2e74();
                    mSleepStage = 0;
                    this->SetAnim(8, 0x40000000, 0x1000, 0);
                    mStateStep = 9;
                }
            }
            break;
        }

        case 6: {
            if (CheckWakeUp() == 1) {
                this->SetAnim(0x97, 0x40000000, 0x1000, 0);
                mStateStep = 9;
            }
            break;
        }

        case 7: {
            if (this->FinishedAnim()) {
                this->SetAnim(0xf, 0, 0x1000, 0);
                mStateStep = 8;
            }
            if ((unsigned short)(mStateFlags & 0x800) == 0) {
                CheckWaitCancels(0);
            }
            break;
        }

        case 9: {
            if (this->FinishedAnim()) {
                this->ChangeState(data_ov002_0211013c);
            }
            break;
        }
        }
    }

    AdvanceAnims();
    return 1;
}

int daPly_c::CheckWakeUp() {
    struct E18 {
        short v;
        char pad[0x16];
    };
    extern struct E18 data_0209f4a0[];
    extern struct E18 data_0209f49e[];
    extern dCamera_c *gCamera;

    unsigned char idx = gActivePlayerSlot;
    dCamera_c *p = gCamera;
    int cond = (data_0209f4a0[idx].v >= 0x200);
    if (cond | (((unsigned short)data_0209f49e[idx].v) & 0xc03)) {
        p->mFlags &= ~0x2000;
        Sound::PlayCharVoice(mCharacter, 0x2e, mCamSpacePos);
        return 1;
    }
    if (mIsAirborne == 0)
        return 0;
    p->mFlags &= ~0x2000;
    ChangeState(data_ov002_021101b4);
    return 2;
}

void daPly_c::func_ov002_020d2e74() {

    Vector3 v;
    Vector3 off;
    if (this->mIsInShallowWater != 0)
        return;
    if (this->param1 != 3)
        return;
    Sound::PlayBank0(0xbc, this->mCamSpacePos);
    Sound::PlayCharVoice(this->mCharacter, 0x2f, this->mCamSpacePos);
    off.x = 0;
    off.y = 0x1e000;
    off.z = 0x64000;
    Vec3_RotateYAndTranslate(&v, &this->mPos, this->mAngle.y, &off);
    Particle::System::NewSimple(kPtclPiranhaWakeA, v.x, v.y, v.z);
    Particle::System::NewSimple(kPtclPiranhaWakeB, v.x, v.y, v.z);
}

void daPly_c::UpdateSleepBubble() {

    int v;
    int r4;
    u32 id;

    id = param1;
    if (id != 3) return;

    r4 = mSleepBubbleScale.x;
    {
        dExtFrameCtrl_c &anim = *mModels.mBodyModels[GetBodyModelID(id & 0xff, 0)];
        v = (u32)(anim.currFrame << 4) >> 0x10;
    }

    if (v >= 6 && v <= 0x1c) {
        r4 -= 0x180;
    } else if (v >= 0x24 && v <= 0x3a) {
        if (r4 < 0x2800) r4 += 0x180;
        else r4 += 0x300;
    } else if (v == 0x3b) {
        if (mStateArg != 0)
            r4 += 0x10;
    }

    if (r4 < 0x400) r4 = 0x400;
    if (r4 > 0x4000) r4 = 0x4000;
    mSleepBubbleScale.x = r4;
    mSleepBubbleScale.y = r4;
    mSleepBubbleScale.z = r4;
}

int daPly_c::func_ov002_020d2fdc() {
    typedef struct { u16 flags; char pad[22]; } Entry24;
    extern Entry24 data_0209f49c[];
    extern dCamera_c *gCamera;

    int r5;
    int id;

    mDashBoostTimer = 0;
    if (mIsMega != 0) {
        return 0;
    }

    if ((unsigned short)(mStateFlags & 0x800)) {
        return 1;
    }

    if (data_0209f49c[gActivePlayerSlot].flags & 0x800) {
        if (mStateWork < 30) {
            mStateWork += 1;
            r5 = mStateWork * 0x111 + 0x1000;
        } else {
            mDashBoostTimer = 30;
            r5 = 0x3000;
            if (mIsInShallowWater == 0) {
                Particle::RunningSlidingDustAt(mPos.x, mPos.y, mPos.z);
            }
        }

        SetAnim(0x3f, 0, r5, 0);

        id = GetBodyModelID(param1 & 0xff, 0);
        if (mModels.mBodyModels[id]->WillHitFrame(4) ||
            (id = GetBodyModelID(param1 & 0xff, 0), mModels.mBodyModels[id]->WillHitFrame(0x13))) {
            PlayLandingEffects();
        }
        return 0;
    }

    mStateWork = 0;
    {
        int flag = 0;
        if (gGameMode == 1)
            flag = 1;
        if (flag != 0) {
            SetAnim(0x47, 0, 0x1000, 0);
            return 0;
        }
    }

    if (mSinkDepth > 0x32000) {
        SetAnim(0x7d, 0, 0x1000, 0);
        return 0;
    }

    if (mStateStep == 0) {
        SetAnim(0x47, 0, 0x1000, 0);
        if (mStateTimer == 0) {
            char v = gCurrentSublevel;
            if (v == 0x13 || v == 0xa || (unsigned)(v - 0x30) <= 1) {
                SetAnim(0x95, 0x40000000, 0x1000, 0);
                mStateStep = 5;
            } else {
                mStateTimer = 1800;
                SetAnim(0xd, 0x40000000, 0x1000, 0);
                mStateStep = 1;
            }
            gCamera->mFlags |= 0x2000;
        }
    } else {
        SetAnim(0xf, 0, 0x1000, 0);
    }
    return 0;
}

int daPly_c::St_Wait_Init() {
    mStatePhase = 0;
    if (!IsVsMode() &&
        ((gSaveBlock.file.flags2 & FILE_FLAGS2_INTRO_DONE) == 0 || IsCastleFallCutsceneRunning())) {
        this->SetAnim(0xb3, 0, 0x1000, 0);
        mStateStep = 0;
        return 1;
    }

    if (mIsMega != 0) {
        if (!IsVsMode() && !(gSaveBlock.file.flags2 & FILE_FLAGS2_INTRO_DONE))
            this->SetAnim(0xa0, 0, 0x1000, 0);
        mStateTimer = 900;
        return 1;
    }

    if (mToxicSurfaceY != 0x80000000 && mPos.y < mToxicSurfaceY - 0x64000 && mIsMetal == 0 &&
        mIsVanish == 0) {
        mStateStep = 0xa;
        this->SetAnim(5, 0, 0x1000, 0);
        return 1;
    }

    mStateStep = 0;
    if (mSinkDepth > 0x32000) {
        this->SetAnim(0x7d, 0, 0x1000, 0);
    } else if (this->GetHealth() <= 2) {
        mStateStep = 7;
        this->SetAnim(0xe, 0x40000000, 0x1000, 0);
    } else {
        this->SetAnim(0x47, 0, 0x1000, 0);
    }
    mStateTimer = 900;
    return 1;
}

void daPly_c::TurnAround() {

    mHorzSpeed = -mHorzSpeed;
    mAngle.y = mAngle.y + 0x8000;
    mPrevAngle.y = mAngle.y;
}

int daPly_c::St_TurnAround_Main() {

    extern u16 data_0209f49e[];
    extern s16 data_0209f4a0[];
    int r5v;
    s16 angle;
    int sel;
    int raw;
    int speed;

    raw = mDesiredAngleY;
    if (data_0209f498[gActivePlayerSlot].mag != 0) {
        angle = (s16)(raw + 0x8000);
        sel = (mHorzSpeed < 0) ? 0x1800 : 0x8000;
        r5v = GetSlopeDecel(sel);
        ApproachAngle(&mPrevAngle.y, angle, 0x10, 0x1000, 0x200);
        speed = ScaleByCharFactor(0x28000);
        ApproachLinear(mHorzSpeed, -speed, r5v);
    } else {
        this->ChangeState(data_ov002_0211013c);
        return 1;
    }

    ApproachAngle(&mAngle.y, mPrevAngle.y, 8, 0x2000, 0x800);

    if ((data_0209f498[gActivePlayerSlot].pressed & 2) != 0) {
        this->ChangeState(data_ov002_021101e4);
    } else if (mIsAirborne != 0) {
        this->ChangeState(data_ov002_021101b4);
    } else if (mHorzSpeed <= 0x12000) {
        if (!this->IsAnim(0x45))
            this->SetAnim(0x45, 0x40000000, 0x1000, 0);
        if (this->FinishedAnim()) {
            TurnAround();
            this->ChangeState(data_ov002_0211013c);
        }
    } else {
        SpawnGroundDust();
        mLoopingSoundHandle = func_0201226c(mLoopingSoundHandle, 0, mGroundSoundType + 0xe2,
                                            &mCamSpacePos, mHorzSpeed, 0);
    }

    AdvanceAnims();
    return 1;
}

int daPly_c::St_TurnAround_Init() {

    this->SetAnim(0x46, 0x40000000, 0x1000, 0);
    mStateStep = 0;
    return 1;
}

int daPly_c::CheckGroundCancels(int arg) {
    extern unsigned char data_0209f49e[];
    extern unsigned char data_0209f49c[];

    if ((unsigned short)(mStateFlags & 0x40))
        return 0;

    if (ShouldBeginSliding() != 0) {
        BeginSliding(3);
        return 1;
    }
    if (TryEnterDizzyStarsState() != 0)
        return 1;
    if (func_ov002_020d5c6c() != 0)
        return 1;

    {
        unsigned short buttons = data_0209f498[gActivePlayerSlot].pressed;
        if (buttons & 1) {
            return BeginAttack() != 0;
        }
        if ((data_0209f498[gActivePlayerSlot].held & 0x400) && (arg & 1) == 0) {
            if (HasSwallowableMouthObj() != 0) {
                ChangeState(data_ov002_0211004c);
            } else {
                mStateStep = 0;
                ChangeState(data_ov002_021104e4);
            }
            return 1;
        }
        if (buttons & 2) {
            if (mCrouchTimer == 0) {
                ChangeState(data_ov002_0211019c);
                return 1;
            }
            if (CheckCrouchJump() != 0)
                return 1;
        }
    }

    if (mIsAirborne != 0) {
        if (mPos.y - mGroundY >= 0x28000) {
            ChangeState(data_ov002_021101b4);
            return 1;
        }
    }
    return 0;
}

int daPly_c::St_Walk_Main() {

    if ((u16)(mStateFlags & 0x800)) {
        this->ChangeState(daPly_c::ST_WAIT);
        return 1;
    }
    if (func_ov002_020c5244()) return 1;
    if (CheckGroundCancels(0))
        return 1;

    UpdateRunDust();
    short startYaw = mPrevAngle.y;
    if (UpdateWalkingSpeed())
        return 1;

    TiltBodyWalking(startYaw);

    if (mHorzSpeed == 0) {
        mAngle.y = mPrevAngle.y;
    } else {
        ApproachAngle(&mAngle.y, mPrevAngle.y, 4, 0x2000, 0x800);
    }

    if (mIsBraking != 0) {
        if (!this->IsAnim(0x37)) {
            int result = func_0201226c(mLoopingSoundHandle, 0, mGroundSoundType + 0xe2,
                                       &mCamSpacePos, mHorzSpeed, 0);
            mLoopingSoundHandle = result;
        }
        if (this->FinishedAnim()) {
            if (this->IsAnim(0x36)) {
                if (mHorzSpeed == 0) {
                    this->SetAnim(0x37, 0x40000000, 0x1000, 0);
                }
            } else {
                if (this->IsAnim(0x37)) {
                    ClearBraking();
                }
            }
        }
    } else if (mHorzSpeed == 0 &&
               (data_0209f498[gActivePlayerSlot].mag <
                    ((data_0209f498[gActivePlayerSlot].mode != 2) ? 0x471 : 0x555) -
                        (mIsWalkPace << 7) ||
                (u16)(mStateFlags & 0xc) != 0)) {
        if (mIsMega != 0) {
            if (this->FinishedAnim() && this->IsAnim(0x9d)) {
                this->ChangeState(daPly_c::ST_WAIT);
                mStateWork = 1;
                TryEnterCameraZoomState();
            }
        } else if (this->FinishedAnim() ||
                   !mModels.mBodyModels[this->GetBodyModelID((u8)param1, 0)]->GetFlags()) {
            this->ChangeState(daPly_c::ST_WAIT);
            mStateWork = 1;
            TryEnterCameraZoomState();
        }
    } else {
        UpdateWalkAnim();
        mStateWork = 1;
    }
    AdvanceAnims();
    return 1;
}

extern "C" {
static inline s16 GetStick(void)
{
    extern short data_0209f4a0[];
    return *((s16 *) (((char *) data_0209f4a0) + gActivePlayerSlot * 0x18));
}
static inline u8 GetMode(void)
{
    return data_0209f498[gActivePlayerSlot].mode;
}
static inline u8 GetB14(void)
{
    extern unsigned char data_0209f4ac[];
    return data_0209f498[gActivePlayerSlot].touching;
}
static inline int StickLo(void) { return (GetMode() != 2) ? 0x471 : 0x555; }
static inline int StickHi(void) { return (GetMode() != 2) ? 0x955 : 0xAAA; }
static inline int StickScale(void) { return (GetMode() != 2) ? 0x24 : 0x30; }
static inline int StickLoSpd(void) { return (GetMode() != 2) ? 0xa : 0x10; }
static inline int StickHiSpd(void) { return (GetMode() != 2) ? 0x15 : 0x20; }
}

int daPly_c::UpdateWalkingSpeed() {
    extern short data_0209f4a0[];
    extern char data_0209f49c[];
    extern unsigned char data_0209f4ac[];
    int targetSpeed;
    int acc;
    s16 stick;
    s16 targetYaw;
    int yawDiff;
    targetSpeed = 0;
    stick = *((s16 *)(((char *)data_0209f4a0) + (gActivePlayerSlot * 0x18)));
    acc = targetSpeed;
    if ((stick != 0) && (((u16)(mStateFlags & 0xc)) == 0)) {
        mStickGraceTimer = 4;
        if ((*((u8 *)(data_0209f4ac + (gActivePlayerSlot * 0x18)))) == 0) {
            targetSpeed = ScaleByCharFactor(0x14000);
            acc = 0x1000;
            if (((data_0209f498[gActivePlayerSlot].held) & 0x800) == 0) {
                if (mStateTimer != 0) {
                    targetSpeed = ScaleByCharFactor(0xa000);
                }
            } else {
                targetSpeed = ScaleByCharFactor(0x28000);
            }
        } else {
            if (GetStick() <= StickLo()) {
                targetSpeed = 0;
            } else if (GetStick() <= StickHi()) {
                int t = (GetStick() * StickScale()) >> 12;
                targetSpeed = (t - StickLoSpd()) << 15;
                targetSpeed = targetSpeed / (StickHiSpd() - StickLoSpd());
            } else {
                int a = ScaleByCharFactor(0x28000);
                int b = ScaleByCharFactor(0xa000);
                targetSpeed = ScaleByStickMag(a, b);
            }
            acc = 0x1000;
            if ((*((s16 *)(((char *)data_0209f4a0) + (gActivePlayerSlot * 0x18)))) >= 0xf00) {
                acc = 0x1000;
            }
        }
        if (mDashBoostTimer != 0) {
            if (((data_0209f498[gActivePlayerSlot].held) & 0x800) != 0) {
                u8 *p = &mDashBoostTimer;
                *p = (u8)((*p) - 1);
                targetSpeed = FX_MUL(targetSpeed, 0x1333);
                acc = 0x1e000;
                SpawnGroundDust();
            } else {
                mDashBoostTimer = 0;
            }
        }
        {
            int v = mSinkDepth;
            if (v > 0xa000) {
                int q = 0x6400 / (v >> 12);
                targetSpeed = FX_MUL(targetSpeed, q);
            }
        }
        mModelOffsetY = 0;
        if ((param1) == 1) {
            u16 h = mWaterRunTimer;
            if (((h != 0) && (mWaterRunLatch != 0)) && (h < 30)) {
                int a = ScaleByCharFactor(0x28000);
                int prod = h * a;
                {
                    int cap = prod / 30;
                    if (targetSpeed > cap) {
                        targetSpeed = cap;
                    }
                }
                {
                    int offsetY = -((30 - h) << 12);
                    offsetY = offsetY * 2;
                    mModelOffsetY = offsetY;
                }
            }
        }
        if (FloorIsSlope(GetFloorClass(), mFloorNormal.y) != 0) {
            acc = 0x1000;
        }
        targetYaw = mDesiredAngleY;
        yawDiff = AngleDiff(mPrevAngle.y, targetYaw);
        if (yawDiff < 0) {
            yawDiff = -yawDiff;
        }
        if (yawDiff > 0x6000) {
            int cur = mHorzSpeed;
            if ((cur >= ScaleByCharFactor(0x1c000)) && (mIsMega == 0)) {
                ChangeState(data_ov002_02110184);
                AdvanceAnims();
                return 1;
            }
            if (cur == 0) {
                mPrevAngle.y = targetYaw;
            } else {
                ApproachAngle(&mPrevAngle.y, targetYaw, 4, 0x2000, 0x800);
            }
        } else {
            int turnDivisor;
            int maxTurnStep;
            int slot;
            maxTurnStep = 0x800;
            slot = gActivePlayerSlot * 0x18;
            turnDivisor = 4;
            if ((*((data_0209f4ac + slot))) == 0) {
                if ((*((s16 *)(((char *)data_0209f4a0) + slot))) >= 0xa00) {
                    if (AngleDiff(mPrevAngle.y, targetYaw) >= 0x1000) {
                        if (mTurnRamp < 24) {
                            mTurnRamp++;
                            turnDivisor = (s16)(0x10 - (mTurnRamp >> 1));
                        }
                    } else {
                        turnDivisor = 0x10;
                        if (mTurnRamp >= 2) {
                            mTurnRamp -= 2;
                        }
                    }
                    maxTurnStep = (s16)((0x10 - (turnDivisor - 4)) << 3);
                } else if (mTurnRamp >= 2) {
                    mTurnRamp -= 2;
                }
            }
            ApproachAngle(&mPrevAngle.y, targetYaw, turnDivisor, 0x2000, maxTurnStep);
        }
        if (mIsBraking != 0) {
            ClearBraking();
        }
    } else {
        mDashBoostTimer = 0;
        if (mIsBraking != 0) {
            acc = GetSlopeDecel(0x2000);
            SpawnGroundDust();
        } else if (mStickGraceTimer == 0) {
            if (mIsMega == 0)
                acc = 0x1000;
            else
                acc = 0x4000;
            if (mHorzSpeed < (-0xa000)) {
                mHorzSpeed = -0xa000;
            }
            if (mIsMega == 0) {
                if (mHorzSpeed > ScaleByCharFactor(0x10000)) {
                    StartBraking();
                }
            }
        }
        if (mHorzSpeed < ScaleByCharFactor(0xa000)) {
            mStateTimer = 60;
        }
    }
    UpdateGroundSpeed(targetSpeed, acc);
    TiltToFloor(1);
    mAngle.z = 0;
    return 0;
}

void daPly_c::TiltBodyWalking(int startYaw) {
    int threshold;
    int speed;
    short pitch;
    if (mIsMega)
        return;
    threshold = ScaleByCharFactor(0x1c000);
    speed = mHorzSpeed;
    if (speed < threshold) {
        mSpineRot[1] = 0;
        mSpineRot[2] = mSpineRot[1];
        return;
    }
    pitch = (short)(FX_MUL(((speed - threshold) / 12), 0x1c71));
    {
        short t = pitch;
        if (t >= 0x2000) t = 0x2000;
        ApproachAngle(&mSpineRot[2], t, 4, 0x2000, 0x100);
    }
    {
        short t = (short)((startYaw - mPrevAngle.y) * 6);
        if (t < -0x1555) t = -0x1555;
        else if (t > 0x1555) t = 0x1555;
        ApproachAngle(&mSpineRot[1], t, 8, 0x100, 0x10);
    }
}

int daPly_c::St_Walk_Init() {
    extern short data_0209f4a0;
    extern unsigned char data_0209f4ac;
    extern LevelRng data_ov002_0210e160;
    if (this->GetHealth() == 0) {
        mStateStep = 1;
        this->ChangeState(data_ov002_0211010c);
        return 1;
    }

    if (mHorzSpeed > ScaleByCharFactor(0x28000)) {
        mHorzSpeed = ScaleByCharFactor(0x28000);
    }
    if (mHorzSpeed < -0xe000) {
        mHorzSpeed = -0xe000;
    }

    if (data_0209f498[gActivePlayerSlot].mag == 0) {
        if (IsVsMode() ||
            ((gSaveBlock.file.flags2 & FILE_FLAGS2_INTRO_DONE) && !IsCastleFallCutsceneRunning())) {
            if (mIsMega != 0) {
                this->SetAnim(0xa0, 0, 0x1000, 0);
            } else {
                this->SetAnim(0x47, 0, 0x1000, 0);
            }
        }
    } else {
        UpdateWalkAnim();
    }
    mStateTimer = 0;
    if (data_0209f498[gActivePlayerSlot].touching == 0) {
        if (mHorzSpeed == 0) {
            mStateTimer = 60;
        }
    }

    mPeakY = mPos.y;
    mStateWork = 0;
    mStateArg = 0;
    if (mHorzSpeed > ScaleByCharFactor(0x24000)) {
        mStateArg = 1;
    }
    mStateFlags &= ~0x100;
    mIsUnderwater = 0;
    ClearBraking();

    ClearClimbCollider();

    mRidingShell = 0;
    mHeldObj = 0;
    mGrabbedByActor = 0;
    mStateStep = 0;
    mEatingPlayer = 0;
    if (WasState(&daPly_c::ST_WAIT) != 0) {
        mWalkTimer = 16;
        if (data_0209f498[gActivePlayerSlot].mag != 0) {
            mPrevAngle.y = mDesiredAngleY;
            mAngle.y = mPrevAngle.y;
        }
        if (mDashBoostTimer != 0) {
            unsigned int rnd = RandomIntInternal(&data_ov002_0210e160.value);
            int idx = (rnd >> 6) & 3;
            int voiceId = data_ov002_020ff1b0[idx];
            Sound::PlayCharVoice(mCharacter, voiceId, mCamSpacePos);
        }
    }

    if (param1 == 1) {
        if (mIsInShallowWater == 0) {
            mDetectWater = 1;
        }
    }

    if (mIsMega != 0 && mScale.x != 0x3000) {
        this->SetNoControlState(0xd, -1, 0);
    }
    return 1;
}

void daPly_c::ClearBraking() {
    mIsBraking = 0;
}

void daPly_c::StartBraking() {
    if (mIsAirborne != 0)
        return;
    if (mHorzSpeed > ScaleByCharFactor(0x10000))
        mHorzSpeed = ScaleByCharFactor(0x10000);
    mIsBraking = 1;
    SetAnim(0x36, 0x40000000, 0x1000, 0);
}

void daPly_c::UpdateRunDust() {
    extern s16 data_0209f4a0[];
    extern u8 data_0209f4ac[];
    extern u16 data_0209f49c[];
    if (mIsInShallowWater != 0)
        return;
    if (gSubSoundID == 0x2e)
        return;

    if (mHorzSpeed < ScaleByCharFactor(0x24000)) {
        if (data_0209f498[gActivePlayerSlot].mag >= 0xe00) {
            if (data_0209f498[gActivePlayerSlot].touching != 0 ||
                (data_0209f498[gActivePlayerSlot].held & 0x800)) {
                if (mIsMega != 0)
                    Particle::MegaRunningSlidingDustAt(mPos.x, mPos.y, mPos.z);
                else
                    Particle::RunningSlidingDustAt(mPos.x, mPos.y, mPos.z);
            }
        }
    }

    if (data_0209f498[gActivePlayerSlot].touching == 0)
        return;

    if (mStateArg != 0) {
        if (mStateWaitTimer != 0) {
            if (mIsMega != 0)
                Particle::MegaRunningSlidingDustAt(mPos.x, mPos.y, mPos.z);
            else
                Particle::RunningSlidingDustAt(mPos.x, mPos.y, mPos.z);
        }
        if (mHorzSpeed < ScaleByCharFactor(0x1c000))
            mStateArg = 0;
    } else {
        if (mHorzSpeed > ScaleByCharFactor(0x26000)) {
            mStateWaitTimer = 16;
            mStateArg = 1;
        }
    }
}

/* The body model's frame controller: dExtAnm2Model_c's dExtFrameCtrl_c base. */
static inline dExtFrameCtrl_c &BodyAnim(daPly_c *player) {
    return *player->mModels.mBodyModels[player->GetBodyModelID((unsigned char)player->param1, 0)];
}
static inline u16 BodyAnimFrame(daPly_c *player) {
    return BodyAnim(player).currFrame >> 12;
}

void daPly_c::UpdateWalkAnim() {
    int flag = 0;

    if (data_0209f498[gActivePlayerSlot].touching == 0) {
        if (!(data_0209f498[gActivePlayerSlot].held & 0x800))
            flag = 1;
    } else {
        int k = (data_0209f498[gActivePlayerSlot].mode != 2) ? 0xdc7 : 0xe00;
        if (data_0209f498[gActivePlayerSlot].mag < k + (this->mIsWalkPace << 7))
            flag = 1;
    }
    this->mIsWalkPace = flag;

    if (this->mIsMega != 0) {
        short v;
        this->SpawnMegaFootstep();
        if (this->IsAnim(0x9f) != 0)
            return;
        v = data_0209f498[gActivePlayerSlot].mag;
        if (v != 0) {
            if (flag != 0) {
                int spd;
                if (data_0209f498[gActivePlayerSlot].touching == 0) {
                    spd = (this->mStateTimer != 0) ? 0x1000 : 0x2000;
                } else {
                    spd = v * 3;
                }
                SetAnim(0x9e, 0, spd, 0);
                return;
            } else {
                SetAnim(0xa4, 0, 0x2000, 0);
                return;
            }
        } else {
            SetAnim(0x9d, 0x40000000, 0x1000, 0);
            return;
        }
    } else {
        if (data_0209f498[gActivePlayerSlot].touching != 0) {
            int thr;
            mStateStep++;
            thr = (data_0209f498[gActivePlayerSlot].mode != 2) ? 0x955 : 0xaaa;
            if (data_0209f498[gActivePlayerSlot].mag > thr)
                this->mStateStep = 0;
            if (!IsVsMode() && (!(gSaveBlock.file.flags2 & FILE_FLAGS2_INTRO_DONE) ||
                                IsCastleFallCutsceneRunning()))
                this->mStateStep = 0;
        } else {
            this->mStateStep = 0;
        }

        if (this->mSinkDepth > 0x32000) {
            SetAnim(0x7e, 0, data_0209f498[gActivePlayerSlot].mag, BodyAnimFrame(this));
        } else if (this->mStateStep >= 0x17) {
            this->mStateStep = 0x17;
            SetAnim(0x61, 0, 0x1000, BodyAnimFrame(this));
        } else if (this->mFloorClass == 4 && data_0209f498[gActivePlayerSlot].mag == 0) {
            Particle::RunningSlidingDustAt(this->mPos.x, this->mPos.y, this->mPos.z);
            SetAnim(0x47, 0, 0x1000, 0);
        } else if (this->mIsWalkPace != 0) {
            u16 s5 = BodyAnimFrame(this);
            int spd = this->mHorzSpeed >> 3;
            if (spd < 0x400)
                spd = 0x400;
            SetAnim(0x48, 0, spd, s5);
        } else {
            int t = 0x1000 - this->mFloorNormal.y;
            int f = (int)((((long long)t << 10) + 0x800) >> 12);
            int v;
            int diff = ScaleByCharFactor(0x1c000) - this->mHorzSpeed;
            v = FX_MUL(diff, f);
            if (v < 0)
                v = 0;
            SetAnim(0x3f, 0, v + 0x2800, BodyAnimFrame(this));
        }

        if (BodyAnim(this).WillHitFrame(4) != 0 || BodyAnim(this).WillHitFrame(0x13) != 0) {
            PlayLandingEffects();
        }
    }
}

void daPly_c::PlayLandingEffects() {
    int id;
    if (mIsInShallowWater) {
        mParticle1 = Particle::System::NewCheckWaterRipple(mParticle1, kPtclShallowWaterLand,
                                                           mPos.x, gWaterHeight, mPos.z, 0);
    }
    if (mSinkDepth > 0x32000) {
        Sound::PlayBank0(0xb3, mCamSpacePos);
    } else if (mStateStep >= 0x1e) {
        if (mIsMetal == 0) {
            Sound::PlayBank0(mGroundSoundType + 0x70, mCamSpacePos);
        } else {
            Sound::PlayBank0(0xa4, mCamSpacePos);
        }
    } else {
        if (mIsMetal == 0) {
            func_0201251c(0, mGroundSoundType + 0x20, &mCamSpacePos, mHorzSpeed);
        } else {
            func_0201251c(0, 0xaa, &mCamSpacePos, mHorzSpeed);
        }
    }
    if (gSubSoundID == 0x2e)
        return;
    id = -1;
    if (mGroundSoundType != 6) {
        if (mGroundSoundType != 8) {
            if (mGroundSoundType == 9)
                id = 0xe6;
        } else
            id = 0xe4;
    } else
        id = 0xe5;
    if (id == -1) return;
    Particle::System::NewSimple(id, mPos.x, mPos.y, mPos.z);
}

/* Step the ground speed toward targetSpeed, then let the slope pull on it
 * while targetSpeed is nonzero or FloorIsSlippery has flagged the floor
 * (state flag bit 0). Returns 1 when the slope was applied. */
int daPly_c::UpdateGroundSpeed(int targetSpeed, int accel) {
    ApproachLinear(mHorzSpeed, targetSpeed, accel);
    if (targetSpeed != 0 || (unsigned short)(mStateFlags & 1)) {
        ApplySlopeAccel();
        return 1;
    }
    return 0;
}

int daPly_c::St_Bonk_Main() {
    extern dCamera_c *gCamera;
    int rate;

    if (mStateTimer != 0) {
        mHorzSpeed = 0x40000;
        mSpeed.y = 0x8000;
    } else {
        rate = 0x1000;
        if (mIsAirborne == 0) {
            int v = mPrevVertSpeed;
            if (v < 0) {
                mSpeed.y = (-v) / 3;
                if (mSpeed.y <= 0x1000) {
                    mSpeed.y = 0;
                }
            }

            if (mStateArg == 0) {
                Sound::PlayBank0(mGroundSoundType + 0x50, mCamSpacePos);
                Sound::PlayCharVoice(mCharacter, 0x11, mCamSpacePos);
                mStateArg = 1;
            }

            if (mPeakY - mPos.y > 0xbb8000) {
                gCamera->ShakeFromPoint(&mPos, 0x7d0000);
            }

            rate = 0x1800;
        }

        ApproachLinear(mHorzSpeed, 0, rate);

        if (mHorzSpeed != 0 || mIsAirborne != 0) {
            u32 arg = (u8)param1;
            int modelIdx = this->GetBodyModelID(arg, 0);
            if (mModels.mBodyModels[modelIdx]->WillHitFrame(0x2e) != 0) {
                mStateWork = 1;
            }
        } else {
            mStateWork = 0;
            if (this->FinishedAnim() != 0) {
                mPrevAngle.y = mPrevAngle.y + 0x8000;
                mAngle.y = mPrevAngle.y;
                this->ChangeState(data_ov002_0211013c);
                return 1;
            }
        }
        if (mStateWork == 0) {
            AdvanceAnims();
        }
        mPrevVertSpeed = mSpeed.y;
    }
    return 1;
}

int daPly_c::St_Bonk_Init() {
    this->SetAnim(0x13, 0x40000000, 0x1000, 0);
    mStateTimer = 16;
    mHorzSpeed = 0x40;
    mSpeed.y = 0xa000;
    mStateWork = 0;
    return 1;
}

extern "C" {
extern daPly_c::State data_ov002_0211037c;
}

void daPly_c::BlowAway(short v) {

    if (mIsMetal)
        return;
    if (mIsBalloon)
        return;
    mPrevAngle.y = v;
    mAngle.y = (short)(v + 0x8000);
    this->ChangeState(data_ov002_0211037c);
}

/* Burn-in-lava, per frame: kills the player once outside battle levels, spawns
 * smoke/steam particles with the burn SFX, then runs the three-hop bounce
 * (halving horizontal speed each hop, hop height 0x14000 then 0xa000) until
 * the burnt animation finishes, and leaves via state change or death.
 */
/* current level id */
/* sin/cos pair table, indexed by angle >> 4 */
/* the walk state */
int daPly_c::St_BurnLava_Main() {
    if (gMeterShownHealth == 0 && mStateArg == 0) {
        KillPlayer();
        mStateArg = 1;
        mIsBodyClsnEnabled = 0;
    }

    {
        s8 lv = gCurrentSublevel;
        if (lv != 0x13 && lv != 0x31 && mSpeed.y >= 0) {
            Vector3_16f dir;
            Vector3 pos(mPos.x, mPos.y, mPos.z - 0x1e000);
            /* The u16 cast is the semantics, not a missing type fix. mAngle.y
               really is signed -- AngleDiff takes it signed and mPrevAngle.y is
               assigned from it directly -- but indexing this table wants the
               angle to WRAP, so the shift must be logical. Spelling it
               `mAngle.y >> 4` costs 2 words and changes the meaning for
               negative angles. */
            dir.x = FX_SinCosTable_[((u16)mAngle.y >> 4) * 2];
            dir.y = 0;
            dir.z = FX_SinCosTable_[((u16)mAngle.y >> 4) * 2 + 1];
            mParticle1 =
                Particle::System::New(mParticle1, kPtclPlayerBurnA, pos.x, pos.y, pos.z, &dir, 0);
            mParticle2 =
                Particle::System::New(mParticle2, kPtclPlayerBurnB, pos.x, pos.y, pos.z, &dir, 0);
            mLoopingSoundHandle = Sound::PlayLong(mLoopingSoundHandle, 0, 0x106, mCamSpacePos, 0);
        }
    }

    if (mStateStep == 0) {
        UpdateAirMovement(0x1000, 0x1000);
        if (mIsAirborne == 0) {
            mStateWork++;
            if (mStateWork >= 3) {
                this->SetAnim(0x17, 0x40000000, 0x1000, 0);
                mHorzSpeed = 0;
                mStateStep++;
            } else {
                mHorzSpeed >>= 1;
                mIsAirborne = 1;
                mLandSoundPlayed = 0;
                if (mStateWork == 1)
                    mSpeed.y = 0x14000;
                else
                    mSpeed.y = 0xa000;
            }
        }
    } else {
        if (FinishedAnim() != 0) {
            mPrevAngle.y = mAngle.y;
            if (GetHealth() == 0)
                Die(2);
            else
                this->ChangeState(data_ov002_0211013c);
        }
    }

    AdvanceAnims();
    return 1;
}

int daPly_c::St_BurnLava_Init() {
    mIsInAirState = 1;
    mJumpComboStage = 0;
    mIsAirborne = 1;
    mLandSoundPlayed = 0;
    mIsTakingDamage = 1;
    this->SetAnim(0x16, 0, 0x1000, 0);
    mHorzSpeed = 0;
    mSpeed.y = 0x64000;
    mStateWork = 0;
    mStateStep = 0;
    if (WasState(&data_ov002_021100f4) == 0) {
        mStateArg = 0;
    }
    TakeDamage(0x300, 1);
    Sound::PlayCharVoice(mCharacter, 0x23, mCamSpacePos);
    return 1;
}

int daPly_c::TryEnterBurnLavaState() {

    if (this->IsState(data_ov002_02110304) || this->IsState(data_ov002_02110484) ||
        this->mIsMetal != 0 || this->mIsNoControl != 0)
        return 0;
    this->ChangeState(data_ov002_021100f4);
    return 1;
}

/* daPly_c burn-in-fire state: early-exits via ChangeState on a couple of
 * flag checks, then (unless blocked by a hazard-level check) spawns two
 * fire/smoke particles plus a burn sound at the player's position offset
 * upward, then runs a small state machine (0/1) driving the burn anim and
 * a homing turn+speed approach before handing off to the common per-frame
 * tail function.
 */

int daPly_c::St_BurnFire_Main() {

    extern u16 data_0209f49e[];
    extern s16 data_0209f4a0[];
    extern void func_02012694(unsigned int id, const Vector3 *v);
    int speed = 0;

    if (mStateWork >= 0xa0 || mIsMetal != 0) {
        this->ChangeState(data_ov002_0211013c);
        return 1;
    }

    if (mIsInShallowWater != 0) {
        func_02012694(3, &mCamSpacePos);
        this->ChangeState(data_ov002_0211013c);
        return 1;
    }

    {
        u16 lvl = mStateTimer;
        if (lvl == 80 || lvl == 50 || lvl == 20) {
            if (TakeDamage(0x100, 1) != 0) {
                Die(2);
                return 1;
            }
        }
    }

    *(&mStateWork) += 2;

    {
        Vector3_16f dir;
        Vector3 pos(mPos.x, mPos.y + 0x32000, mPos.z - 0x1e000);

        dir.x = FX_SinCosTable_[((u16)mAngle.y >> 4) * 2];
        dir.y = 0;
        dir.z = FX_SinCosTable_[((u16)mAngle.y >> 4) * 2 + 1];

        mParticle1 =
            Particle::System::New(mParticle1, kPtclPlayerBurnA, pos.x, pos.y, pos.z, &dir, 0);
        mParticle2 =
            Particle::System::New(mParticle2, kPtclPlayerBurnB, pos.x, pos.y, pos.z, &dir, 0);
        mLoopingSoundHandle = Sound::PlayLong(mLoopingSoundHandle, 0, 0x106, mCamSpacePos, 0);
    }

    switch (mStateStep) {
    case 0:
        if (this->IsAnim(0x53) != 0) {
            this->mStateWork += 1;
        }
        if (mIsAirborne == 0) {
            mStateStep = 1;
            this->SetAnim(0x3f, 0, 0x1000, 0);
            dExtFrameCtrl_c &anim = *mModels.mBodyModels[this->GetBodyModelID(param1 & 0xff, 0)];
            anim.speed = 0x4000;
        }
        break;
    case 1:
        {
        if ((data_0209f498[gActivePlayerSlot].pressed & 2) != 0) {
            mStateStep = 0;
            this->SetAnim(0x53, 0, 0x1000, 0);
            mIsAirborne = 1;
            mLandSoundPlayed = 0;
            mSpeed.y = 0x1e000;
            break;
        }
        }
        if (mIsAirborne != 0) {
            mStateStep = 0;
            this->SetAnim(0x54, 0, 0x1000, 0);
            mIsAirborne = 1;
            mLandSoundPlayed = 0;
            break;
        }
        this->SetAnim(0x3f, 0, 0x1000, 0);
        {
            dExtFrameCtrl_c &anim = *mModels.mBodyModels[this->GetBodyModelID(param1 & 0xff, 0)];
            anim.speed = 0x4000;
        }
        {
            speed = 0x28000;
            if (data_0209f498[gActivePlayerSlot].mag != 0) {
                ApproachAngle(&mAngle.y, mDesiredAngleY, 8, 0x4000, 0x10);
            }
            mPrevAngle.y = mAngle.y;
        }
        break;
    }

    ApproachLinear(mHorzSpeed, speed, 0x1000);
    AdvanceAnims();
    return 1;
}

int daPly_c::St_BurnFire_Init() {
    mIsTakingDamage = 1;
    mIsAirborne = 1;
    mLandSoundPlayed = 0;
    this->SetAnim(0x16, 0, 0x1000, 0);
    mStateStep = 0;
    mStateTimer = 81;
    /* mFloorClass == 1 is the class SetFloorSurfaceInfo latches on (see the
       CLPS block in daPly_c.h): on it the player is planted on the ground
       instead of being popped upward by the burn. */
    if (mFloorClass != 1) {
        mSpeed.y = 0x1e000;
    } else {
        mPos.y = mGroundY;
    }
    mHorzSpeed = 0;
    mStateWork = 0;
    Sound::PlayCharVoice(mCharacter, 0x23, mCamSpacePos);
    return 1;
}

int daPly_c::Burn() {

    if (IsVulnerable() == 0)
        return 0;
    if (mIsMetal || mIsUnderwater)
        return 0;
    this->ChangeState(data_ov002_021100dc);
    return 1;
}

/* Electrocution, per frame: a looping shock sound and three stacked particle
 * systems at the player's position raised 0x32000, then when the state timer
 * expires the two low bits of mStateWork decide where to go -- bit 0 selects
 * the "took damage" path over a plain exit, bit 1 selects the swimming exit
 * over the walking one.
 *
 * The particle point is a Vector3 declared up front and filled after the
 * sound call; constructing it at the declaration is 23 words off.
 */
/* the walk state */
/* the swim state */
int daPly_c::St_Electrocute_Main() {
    Vector3 pos;

    mLoopingSoundHandle = Sound::PlayLong(mLoopingSoundHandle, 0, 0x10b, mCamSpacePos, 0);

    pos = mPos;
    pos.y += 0x32000;
    mParticle1 = Particle::System::New(mParticle1, kPtclElectrocuteA, pos.x, pos.y, pos.z, 0, 0);
    mParticle2 = Particle::System::New(mParticle2, kPtclElectrocuteB, pos.x, pos.y, pos.z, 0, 0);
    mParticle3 = Particle::System::New(mParticle3, kPtclElectrocuteC, pos.x, pos.y, pos.z, 0, 0);

    if (mStateTimer == 0) {
        u8 flags = mStateWork;
        if ((flags & 1) == 0) {
            mInvincibleTimer = 36;
            flags = mStateWork;
            if ((flags & 2) == 0) {
                this->ChangeState(data_ov002_0211013c);
            } else {
                this->ChangeState(data_ov002_0211067c);
            }
        } else {
            if ((flags & 2) != 0) {
                Die(8);
            } else {
                mInvincibleTimer = 36;
                if (Die(4) == 0) {
                    this->ChangeState(data_ov002_0211013c);
                }
            }
        }
    }

    AdvanceAnims();
    return 1;
}

int daPly_c::St_Electrocute_Init() {
    DropHeldObj();
    mIsTakingDamage = 1;
    mStateTimer = 30;
    mInvincibleTimer = 30;
    mHorzSpeed = 0;
    mSpeed.y = 0;
    mVertAccel = 0;
    this->SetAnim(0x11, 0, 0x1000, 0);
    Sound::PlayCharVoice(mCharacter, 7, mCamSpacePos);
    return 1;
}

int daPly_c::Shock(unsigned int j) {

    if (IsVulnerable() == 0)
        return 0;
    if (mIsMetal)
        j = 0;
    mStateWork = 0;
    if (TakeDamage(j << 8, 1))
        mStateWork = 1;
    if (mIsUnderwater) {
        unsigned char *p = &this->mStateWork;
        *p |= 2;
    }
    this->ChangeState(data_ov002_021100c4);
    return 1;
}

/* Called on the player inside Yoshi's mouth when Yoshi swallows: copies Yoshi's angles, puts the
 * player 0x64000 behind him, spawns a daYegg_c (actor 9, param 2) that points back at the
 * player, hides the player (mOpacity 0), starts the 210 frame egg timer at step 3 and clears the
 * eater link. */
int daPly_c::TurnIntoYoshiEgg() {
    typedef long long s64;
    Vector3 pos;
    void *spawned;
    short *rp;
    int *pp;
    int a;

    if (this->IsState(data_ov002_02110064) == 0) {
        return 0;
    }

    rp = &this->mEatingPlayer->mAngle.x;
    this->mAngle.x = rp[0];
    this->mAngle.y = rp[1];
    this->mAngle.z = rp[2];
    this->mPrevAngle.x = this->mAngle.x;
    this->mPrevAngle.y = this->mAngle.y;
    this->mPrevAngle.z = this->mAngle.z;

    pp = &this->mEatingPlayer->mPos.x;
    pos.x = pp[0];
    pos.y = pp[1];
    pos.z = pp[2];

    a = (unsigned short)(short)(this->mAngle.y + 0x8000) >> 4;
    pos.x = pos.x + FX_MUL(FX_SinCosTable_[a * 2], 0x64000);
    a = (unsigned short)(short)(this->mAngle.y + 0x8000) >> 4;
    pos.z = pos.z + FX_MUL(FX_SinCosTable_[a * 2 + 1], 0x64000);

    this->mPos.x = pos.x;
    this->mPos.y = pos.y;
    this->mPos.z = pos.z;

    spawned = dActor_c::Spawn(9, 2, pos, 0, this->mAreaId, -1);
    ((daYegg_c *)spawned)->mPlayer = this;
    this->mOpacity = 0;
    this->mStateTimer = 210;
    this->mdCcAcPos_c.flags &= ~2;
    this->mStateStep = 3;
    this->mPrevVertSpeed = 0;
    this->mEatingPlayer = 0;
    return 1;
}

int daPly_c::func_ov002_020d5c6c() {
    void* p;
    u16 f = mStateFlags & 2;
    if (f == 0)
        return 0;
    p = (void *)mObjInMouth;
    if (p == 0 || ((daPly_c *)p)->IsHiddenInYoshiMouth() == 0) {
        *(u16 *)(void *)(int)(&mStateFlags) &= ~2;
        return 0;
    }
    ChangeState(data_ov002_02110034);
    return 1;
}

/* Spits a player out of Yoshi's mouth (only from St_InYoshiMouth): copies Yoshi's angles,
 * launches at 0x18000 horizontally and vertically in anim 0x56, places the player 0x50000 ahead
 * of Yoshi (or at him if a wall is in the way), shows him again (mOpacity 0x1f) and goes to step
 * 2 with a 4 frame timer and mIsTakingDamage set. */
int daPly_c::BeSpitOut() {
    daPly_c *player = (daPly_c *)this;
    Vector3 v1;
    Vector3 v2;
    daPly_c *d0;
    short* m;
    Vector3 *p;
    int y1;
    int shifted;

    if (player->IsState(data_ov002_02110064) == 0)
        return 0;
    player->SetAnim(0x56, 0x40000000, 0x1000, 0);

    d0 = player->mEatingPlayer;
    m = &d0->mAngle.x;
    player->mPrevAngle.x = m[0];
    player->mPrevAngle.y = m[1];
    player->mPrevAngle.z = m[2];
    player->mAngle.y = player->mPrevAngle.y;
    player->mHorzSpeed = 0x18000;
    player->mSpeed.y = 0x18000;

    p = &player->mEatingPlayer->mPos;
    v1.x = p->x;
    y1 = p->y;
    v1.y = y1;
    v1.z = p->z;
    v1.y = y1 + 0x32000;

    shifted = (unsigned short)player->mAngle.y >> 4;
    v2.x = v1.x + FX_MUL(FX_SinCosTable_[shifted * 2], 0x50000);
    v2.y = v1.y;
    v2.z = v1.z + FX_MUL(FX_SinCosTable_[shifted * 2 + 1], 0x50000);

    dBgCh_Lin line;
    line.SetObjAndLine(v1, v2, player);
    if (line.DetectClsn()) {
        player->mPos.x = v1.x;
        player->mPos.y = v1.y;
        player->mPos.z = v1.z;
        player->mHorzSpeed = 0x8000;
    } else {
        player->mPos.x = v2.x;
        player->mPos.y = v2.y;
        player->mPos.z = v2.z;
    }
    player->mOpacity = 0x1f;
    player->mdCcAcPos_c.flags &= ~2;
    player->mStateStep = 2;
    player->mStateTimer = 4;
    player->mIsTakingDamage = 1;
    player->mEatingPlayer = 0;
    return 1;
}

/* Called on a player Yoshi has just taken into his mouth: if he is not in St_InYoshiMouth the
 * eater link is dropped and he returns to the walk state; otherwise step 1 with a 90 frame timer
 * and mOpacity 0 (see IsHiddenInYoshiMouth). */
int daPly_c::HideInYoshiMouth() {

    if (!this->IsState(data_ov002_02110064)) {
        this->mEatingPlayer = 0;
        this->ChangeState(data_ov002_0211013c);
        return 0;
    }
    this->mStateStep = 1;
    this->mStateTimer = 90;
    this->mOpacity = 0;
    return 1;
}

/* Swallowed by a Yoshi player: unless one already holds this player, remember
 * the Yoshi and enter the in-Yoshi's-mouth state. */
int daPly_c::EatenByYoshi(daPly_c *yoshi) {
    if (mEatingPlayer != 0)
        return 0;
    mEatingPlayer = yoshi;
    SetAnim(0x3f, 0, 0x3000, 0);
    mStateStep = 0;
    ChangeState(data_ov002_02110064);
    return 1;
}

/* daYegg_c asks its player each frame: while the player is inside the egg (St_InYoshiMouth step
 * 3) and mStateWork is non-zero it returns 1 with a random 0..3 in *a (which tilt pair to use)
 * and mStateWork in *b (the tilt scale). */
int daPly_c::GetEggWobble(unsigned char *a, unsigned char *b) {
    extern LevelRng data_ov002_0210e160;

    if (this->IsState(data_ov002_02110064) && this->mStateStep == 3 && this->mStateWork != 0) {
        *a = ((unsigned)RandomIntInternal(&data_ov002_0210e160.value) >> 4) & 3;
        *b = this->mStateWork;
        return 1;
    }
    return 0;
}

/* 1 while the player is in St_InYoshiMouth step 1, the hidden stage HideInYoshiMouth starts.
 * Asked by func_ov002_020d5c6c. */
int daPly_c::IsHiddenInYoshiMouth() {
    if (this->IsState(data_ov002_02110064)) {
        if (this->mStateStep == 1)
            return 1;
    }
    return 0;
}

extern "C" {
extern daPly_c::State data_ov002_02110064;
}

int daPly_c::IsInsideEgg() {

    if (this->IsState(data_ov002_02110064)) {
        if (this->mStateStep == 3)
            return 1;
    }
    return 0;
}

/* Leaving the state Yoshi has you in: two body
 * collision bits are cleared and two markers set, then it returns 1.
 *
 * `return 1` is not decoration here. ChangeState calls mCleanup FIRST, on the
 * state being left, and TESTS the result -- a 0 vetoes the transition. So this
 * handler's return value is what lets the player leave Yoshi's mouth at all.
 *
 * The word at 0x2ec used to be a daPly_c field called mBodyClsnFlags. It is
 * not one: it is the body collider's own `flags` -- dCc_c's, at +0x18
 * -- reached through mdCcAcPos_c now that the member has its
 * real type. Clearing 0x2000 and 0x2 in it is what a cleanup of a carried
 * state looks like. The other two writes are still unnamed offsets -- 0x713
 * and 0x6f5 -- and are left as such rather than guessed at.
 *
 * THE TWO CLEARS DO NOT MERGE. `*p &= ~0x2002` is one instruction shorter and
 * changes the size, so the ROM really does mask twice; measured, not assumed.
 * The `(long long)` round-trip the placeholder body carried was free, and is
 * gone.
 *
 * This file carried the placeholder name func_ov002_020d6084 until the symbol
 * was moved here from ov006. See the commit and include/daPly_c.h.
 */
int daPly_c::St_InYoshiMouth_Cleanup() {
    unsigned int *p = &mdCcAcPos_c.flags;
    *p &= ~0x2000;
    *p &= ~2;
    mIsBodyClsnEnabled = 1;
    mOpacity = 0x1f;
    return 1;
}

int daPly_c::St_InYoshiMouth_Main() {
    switch (mStateStep) {
    case 0:
        break;
    case 1:
        {
        daPly_c *r4 = mEatingPlayer;
        daPly_c *eater = r4;
        u32 t;
        int d;
        if (r4 != 0 && eater->mObjInMouth != this) {
            if ((this)->BeSpitOut())
                return 1;
        }
            {
                int *p = &eater->mPos.x;
                mPos.x = p[0];
                mPos.y = p[1];
                mPos.z = p[2];
            }
            d = CountMashInputs();
            t = eater->mMouthHoldTimer;
            if (eater->mIsNoControl == 0 && eater->mIsTakingDamage == 0) {
                t = (u16)(t - d);
                mStatePhase += d;
                if ((s16)t < 0)
                    t = 0;
            }
            if (t <= 1 && mStatePhase >= 0x1e) {
                Vector3 res;
                Vector3 addv;
                Vector3 hv;
                addv.x = 0;
                addv.y = 0x64000;
                addv.z = 0x64000;
                Vec3_RotateYAndTranslate(&res, &eater->mPos, eater->mAngle.y, &addv);
                hv.x = res.x;
                hv.y = res.y;
                hv.z = res.z;
                r4->Hurt(hv, 1, 0, 0, (eater->param1 + 1) & 0xff, 1);
                this->ChangeState(data_ov002_0211019c);
                eater->mObjInMouth = 0;
                mEatingPlayer = 0;
                return 1;
            }
            eater->mMouthHoldTimer = (s16)t;
            break;
        }
    case 2:
        if (mStateTimer == 0)
            mdCcAcPos_c.flags |= 0x2000;
        if (this->FinishedAnim()) {
            mStateStep = 3;
            mHurtDamage = 1;
            this->ChangeState(data_ov002_02110094);
        }
        break;
    case 3: {
        int d = CountMashInputs();
        mStateTimer -= (d << 2);
        mStateWork = d;
        if ((s16)mStateTimer <= 0) {
            mStateTimer = 0;
            mOpacity = 0x1f;
            this->ChangeState(data_ov002_0211007c);
        }
    } break;
    }
    AdvanceAnims();
    return 1;
}

int daPly_c::St_InYoshiMouth_Init() {
    unsigned int r3;

    ReleaseHeldAndMouthObjs(0);
    r3 = 0;
    mStateWork = (unsigned char)r3;
    mStatePhase = (unsigned char)r3;
    mdCcAcPos_c.flags |= 2u;
    mIsBodyClsnEnabled = (unsigned char)r3;
    return 1;
}

int daPly_c::AddToHeldObjQueue(dActor_c *val) {
    int i;
    dActor_c **arr;
    arr = mHeldObjQueue;
    for (i = 0; i < 5; i++) {
        if (arr[i] == 0) {
            arr[i] = val;
            return 1;
        }
    }
    return 0;
}

void daPly_c::SpawnEgg() {
    Vector3_16 rot;
    Vector3 pos;

    pos = mPos;
    pos.x -= FX_MUL(FX_SinIdx((u16)mAngle.y >> 4), 0x14000);
    pos.y -= FX_MUL(FX_CosIdx((u16)mAngle.y >> 4), 0x14000);

    short rotY = mAngle.y;
    rot.x = 0;
    rot.z = 0;
    rot.y = rotY;

    daYegg_c *spawned = (daYegg_c *)dActor_c::Spawn(9, mEggParams << 4, pos, &rot, mAreaId, -1);
    spawned->mPlayer = this;
    AddToHeldObjQueue(spawned);
    mEggParams = 0;
}

int daPly_c::St_Swallow_Main() {
    /* Raw on purpose: data_0209ee90 (untyped arm9 .bss, 8 TUs) has no recovered layout. */
    extern int data_0209ee90[];
    dActor_c *p360;

    if (mModels.mBodyModels[this->GetBodyModelID(param1 & 0xff, 0)]->WillHitFrame(3)) {
        ResetYoshiMouthAnim();
    } else if (mModels.mBodyModels[this->GetBodyModelID(param1 & 0xff, 0)]->WillHitFrame(7) != 0) {
        p360 = mObjInMouth;
        if (p360 != 0) {
            if (IsPlayerActor(p360)) {
                p360->mAngle.x = mAngle.x;
                p360->mAngle.y = mAngle.y;
                p360->mAngle.z = mAngle.z;
                ((daPly_c *)(void *)mObjInMouth)->TurnIntoYoshiEgg();
                Sound::PlayCharVoice(0, 0x100, mCamSpacePos);
            } else {
                p360->OnTurnIntoEgg(*this);
                void *q = mObjInMouth;
                if (((dActor_c *)q)->OnYoshiTryEat() != 1 &&
                    (unsigned short)(mStateFlags & 0x1000) == 0) {
                    unsigned char flag = 0;
                    if (IsActorID(mObjInMouth, 0xc2) ||
                        *(int *)((char *)data_0209ee90 + 0x238) != 0) {
                        flag |= 1;
                    }
                    mEggParams |= (flag + 1);
                    SpawnEgg();
                    Sound::PlayCharVoice(0, 0x100, mCamSpacePos);
                }
            }
        }
        mObjInMouth = 0;
    }
    if (mIsUnderwater != 0) {
        mSpeed.y += GetWaterIdleVertSpeed();
    }
    if (this->FinishedAnim()) {
        if (mIsUnderwater != 0) {
            this->ChangeState(data_ov002_0211067c);
        } else {
            this->ChangeState(data_ov002_0211013c);
        }
    }
    AdvanceAnims();
    return 1;
}

int daPly_c::St_Swallow_Init() {
    if (mObjInMouth) {
        void *o = mObjInMouth;
        if (((dActor_c *)o)->OnYoshiTryEat() == 4) {
            DisableInteraction();
        }
        if (IsPlayerActor(mObjInMouth)) {
            this->ChangeState(data_ov002_02110034);
            return 1;
        }
    }
    this->SetAnim(0x70, 0x40000000, 0x1000, 0);
    return 1;
}

void daPly_c::RegisterEggCoinCount(unsigned int count, bool b2, bool b3) {
    mEggParams = (count & 0xf) << 2;
    if (b3)
        mEggParams |= 0x40;
    if (b2)
        mEggParams |= 0x80;
}

/* True when the object in Yoshi's mouth answers OnYoshiTryEat() with 6, so the 0x400 button
 * swallows instead of the usual action. Used by CheckAirCancels and the Fly and CeilingGrate
 * mains (pressed 0x400, otherwise St_GroundPound) and by St_Shell_Main and CheckGroundCancels
 * (held 0x400, otherwise St_Crouch). */
int daPly_c::HasSwallowableMouthObj() {
    dActor_c *o = mObjInMouth;
    if (o == 0)
        return 0;
    return o->OnYoshiTryEat() == 6;
}

int daPly_c::func_ov002_020d6790() {
    if (mMouthHoldTimer != 0)
        return 0;

    dActor_c *o = mObjInMouth;
    if (o == 0) return 0;

    if (IsPlayerActor(o)) {
        if (mIsNoControl == 0 && mIsTakingDamage == 0) {
            ChangeState(data_ov002_02110034);
            DisableInteraction();
            return 1;
        }
        return 0;
    }

    if (!IsState(data_ov002_0211013c)) {
        if (!IsState(daPly_c::ST_WAIT)) {
            if (!IsState(data_ov002_0211067c))
                return 0;
        }
    }

    o = mObjInMouth;
    switch (o->OnYoshiTryEat()) {
    case 2:
    case 4:
        EatMouthObject(*this);
        break;
    case 5: {
        if (IsActorID(mObjInMouth, 0x132)) {
            InitFire();
        }
        mObjInMouth->OnTurnIntoEgg(*this);
        mObjInMouth = 0;
        mFireBreaths = 1;
        break;
    }
    case 3:
        ChangeState(data_ov002_02110034);
        return 1;
    case 1:
    case 6:
        ChangeState(data_ov002_0211004c);
        return 1;
    case 7:
        if (mUseAltBodyModel == 0) {
            mObjInMouth->mFlags |= 0x40000;
            mObjInMouth->mFlags &= ~0x20000;
            mUseAltBodyModel = 1;
        }
        return 1;
    }
    return 0;
}

int daPly_c::UpdateTongue() {
    typedef int (*VFunc)(void*);
    s16 saved;
    dActor_c *other;
    u32 id;

    if (IsChangingCap()) {
        if (IsCollectingCap() != 0) return 0;
        if (this->mHatCharacter != 3) return 0;
    }
    {
        u16 flag = (u16)(this->mStateFlags & 0x1000);
        if (flag) return 0;
    }
    {
        s16 *p = &this->mAngle.y;
        s16 diff = *p - mHeadRot[1];
        saved = this->mAngle.y;
        *p = diff;
    }
    if (TongueWallProbe() != 0) {
        RetractTongue(2);
        this->mAngle.y = saved;
        return 1;
    }
    this->mAngle.y = saved;

    if (mObjInMouth == 0) {
        id = this->mAttackClsn.otherOwner;
        if (id != 0) {
            other = dActor_c::FindWithID(id);
            if (other != 0 && other != this) {
                if (IsCollectingCap() == 0 && other->OnYoshiTryEat() != 0) {
                    if (IsPlayerActor(other)) {
                        if (other->param1 == 3) {
                            if (TrySwallowPlayer((daPly_c *)other) != 0)
                                return 1;
                        } else {
                            Vector3 out;
                            Vector3_16 pos16;
                            Vector3 rotSrc;
                            s16 angle;
                            int idx;

                            angle = Vec3_HorzAngle(&other->mPos, &mPos);
                            idx = ((u16)angle >> 4) * 2;

                            pos16.x = FX_SinCosTable_[idx];
                            pos16.y = 0;
                            pos16.z = FX_SinCosTable_[idx + 1];

                            rotSrc.x = 0;
                            rotSrc.y = 0x32000;
                            rotSrc.z = 0x32000;

                            Vec3_RotateYAndTranslate(&out, &other->mPos, angle, &rotSrc);

                            Particle::System::New(0, kPtclTongueHitA, out.x, out.y, out.z,
                                                  (const Vector3_16f *)(&pos16), 0);
                            Particle::System::New(0, kPtclTongueHitB, out.x, out.y, out.z,
                                                  (const Vector3_16f *)(&pos16), 0);
                        }
                    } else {
                        int r;
                        if (TakeIntoMouth(other) != 0) {
                            r = other->OnYoshiTryEat();
                            if (r == 4)
                                DisableInteraction();
                            return 1;
                        }
                    }
                }
                if ((this->mAttackClsn.hitFlags & 2) == 0) {
                    RetractTongue(2);
                    Sound::PlayCharVoice(0, 0xfe, mCamSpacePos);
                    return 1;
                }
            }
        }
    }
    SetTongueAttackClsn();
    mAttackClsn.Clear();
    mAttackClsn.Update();
    return 0;
}

/* Yoshi (this) tries to swallow another player that his attack hit (called from
 * UpdateTongue for a player actor with param1 3): needs it vulnerable and nobody in
 * the mouth, then either swallows a spawned cap actor 0x10d (when its mCharacter differs
 * from its param1) or calls EatenByYoshi. */
int daPly_c::TrySwallowPlayer(daPly_c *other) {
    Vector3 v;
    int b;
    int y;
    dActor_c *sp;
    if (other->IsVulnerable() == 0 || HasObjInMouth(other))
        return 0;
    b = (other->mCharacter != other->param1);
    if (b != 0) {
        v.x = mPos.x;
        y = mPos.y;
        v.y = y;
        v.z = mPos.z;
        v.y = y + 0x64000;
        sp = dActor_c::Spawn(0x10d, (other->param1 << 8) | 5, v, &mAngle, mAreaId, -1);
        if (sp != 0) {
            TakeIntoMouth(sp);
            other->SetNewHatCharacter(mCharacter, 0, 0);
            DisableInteraction();
            return 1;
        }
    } else if (other->EatenByYoshi(this) != 0) {
        mObjInMouth = other;
        other->mFlags = other->mFlags | 0x20000;
        RetractTongue(1);
        DisableInteraction();
        return 1;
    }
    return 0;
}

/* The line hit is copied into a local dBgPi (its implicit copy
 * constructor) before the collider owner is looked up. */

int daPly_c::TongueWallProbe() {
    Vector3_16f dir;
    Vector3 p1;
    Vector3 p2;
    dBgCh_Lin rl;
    dActor_c *actor;
    s16 ang;
    int idx;

    {
        u8 b = mUseAltBodyModel;
        int model;
        Matrix4x3 *m1 = mModels.mHeadModels[(b << 2) + 3]->data.transforms;
        model = GetBodyModelID(param1 & 0xff, 0);
        MTX_MultVec43(&m1->t, &mModels.mBodyModels[model]->mat4x3, &p1);
        Vec3_MulScalarInPlace(&p1, 0x8000);
    }

    {
        u8 b2 = mUseAltBodyModel;
        Matrix4x3 *m2i = &mModels.mHeadModels[(b2 << 2) + 3]->data.transforms[3];
        int model2 = GetBodyModelID(param1 & 0xff, 0);
        void *a0, *a1, *a2;
        a1 = mModels.mBodyModels[model2];
        a0 = &m2i->t;
        a1 = &((dExtAnmModel_c *)a1)->mat4x3;
        a2 = &p2;
        MTX_MultVec43((Vector3 *)a0, (Matrix4x3 *)a1, (Vector3 *)a2);
        Vec3_MulScalarInPlace(&p2, 0x8000);
    }

    rl.SetObjAndLine(p1, p2, this);

    if (rl.DetectClsn() == 0) {
        return 0;
    }

    dBgPi res(rl);
    actor = dActor_c::FindWithID(res.GetClsnID());
    if (actor != 0 && IsActorID(actor, 0xc2)) {
        return 0;
    }

    ::Vector3 clsnPos = rl.GetClsnPos();
    mTongueHitDist = VEC_Distance(&p1, &clsnPos);
    Vector3 normal;
    rl.surface.CopyNormalTo(normal);
    ang = cstd::atan2(normal.x, normal.z);
    idx = (u16)ang >> 4;
    dir.x = FX_SinCosTable_[idx * 2];
    dir.y = 0;
    dir.z = FX_SinCosTable_[idx * 2 + 1];
    Particle::System::New(0, kPtclTongueHitA, clsnPos.x, clsnPos.y, clsnPos.z, &dir, 0);
    Particle::System::New(0, kPtclTongueHitB, clsnPos.x, clsnPos.y, clsnPos.z, &dir, 0);

    return 1;
}

/* Refuses actors with flags 0x60000; otherwise sets the Yoshi-mouth flag 0x20000 on the
 * actor, stores mEatingPlayer and mObjInMouth and calls RetractTongue(1). Called from
 * UpdateTongue and TrySwallowPlayer. */
int daPly_c::TakeIntoMouth(dActor_c *b) {
    if (IsFlagSet(b, 0x60000))
        return 0;
    b->mFlags |= 0x20000;
    b->mEatingPlayer = this;
    mObjInMouth = b;
    RetractTongue(1);
    return 1;
}

dActor_c *daPly_c::FindEatTarget() {
    dActor_c *a;
    dActor_c *best = 0;
    int bestAng = 0x238e;
    a = Next(best);
    if (a) {
        int thresh = bestAng;
        do {
            if (a != this) {
                if (a->OnYoshiTryEat()) {
                    if (Vec3_Dist(&mPos, &a->mPos) < 0x15e000) {
                        int diff = (short)(this->mAngle.y - Vec3_HorzAngle(&mPos, &a->mPos));
                        int ad = diff < 0 ? -diff : diff;
                        if (ad <= thresh) {
                            int ad2 = diff < 0 ? (short)(-diff) : diff;
                            if (ad2 < bestAng) {
                                bestAng = diff;
                                best = a;
                            }
                        }
                    }
                }
            }
            a = Next(a);
        } while (a);
    }
    if (best) {
        short v = Vec3_VertAngle(&mPos, &best->mPos);
        this->mHeadRot[0] = 0;
        this->mHeadRot[1] = (short)bestAng;
        this->mHeadRot[2] = v;
        this->mHeadRotMode = 1;
    }
    return best;
}

/* Zeroes mObjInMouth and calls ResetYoshiMouthAnim to reset head model 3's anim. Called from
 * daBmb_c::Explode, daStar_c::Behavior, St_YoshiPower_Cleanup, St_YoshiPower_Main,
 * St_CrazedCrate_Main and EatMouthObject. */
void daPly_c::ClearMouthObject() {

    this->mObjInMouth = 0;
    ResetYoshiMouthAnim();
}

/* Puts Yoshi's mouth back to rest: clears mUseAltBodyModel and restarts head model 3's animation
 * from gYHeadEatAnimationFile at frame 0. Callers: ClearMouthObject, St_Swallow_Main,
 * St_YoshiPower_Init and Cleanup, ReleaseHeldAndMouthObjs. */
void daPly_c::ResetYoshiMouthAnim() {
    struct G {
        int w[2];
    };
    extern struct G gYHeadEatAnimationFile;
    this->mUseAltBodyModel = 0;
    ((dExtAnmModel_c *)mModels.mHeadModels[3])
        ->SetAnim((BCA_File *)((void *)gYHeadEatAnimationFile.w[1]), 0x40000000, 0x1000, 0);
    ((dExtAnmModel_c *)mModels.mHeadModels[3])->currFrame = 0;
}

/* P2's only member is an array. With named members, C++ copies each
 * table into arr[] member by member, and the arr base and the zero for
 * the stack argument take their registers in the other order (5 words
 * differ, measured); a copy of an array member is one block move, as C
 * made it. */

void daPly_c::RetractTongue(int animIdx) {
    extern struct P2 gYHeadEatAnimationFile;
    P2 slot[2];
    u32 shifted;
    u32 val;

    if (animIdx != 2) {
        dExtFrameCtrl_c &anim = *mModels.mBodyModels[GetBodyModelID(param1 & 0xff, 0)];
        shifted = ((u32)anim.currFrame << 4) >> 0x10;
        slot[0] = data_ov002_0210a34c;
        slot[1] = data_ov002_0210a084;
        SetAnim((int)slot[0].w[animIdx], 0x40000000, 0x1000, 0);

        if (mUseAltBodyModel == 0) {
            SharedFilePtr *file = (SharedFilePtr *)slot[1].w[animIdx];
            ((dExtAnmModel_c *)mModels.mHeadModels[3])
                ->SetAnim((BCA_File *)file->filePtr, 0x40000000, 0x1000, 0);
        }

        if (animIdx == 1) {
            val = data_ov002_020ff0f8[shifted];
            dExtFrameCtrl_c &body = *mModels.mBodyModels[GetBodyModelID(param1 & 0xff, 0)];
            val = (val << 0x10) >> 4;
            body.currFrame = val;
            ((dExtAnmModel_c *)mModels.mHeadModels[3])->currFrame = val;
        }

        mStateStep = 1;
        return;
    }

    SetAnim(0x6c, 0x40000000, -0x1000, 0);
    ((dExtAnmModel_c *)mModels.mHeadModels[3])
        ->SetAnim((BCA_File *)gYHeadEatAnimationFile.w[1], 0x40000000, -0x1000, 0);
    mStateStep = 2;
    mStateTimer = 10;
}

int daPly_c::St_YoshiPower_Cleanup() {
    dActor_c *eaten = mObjInMouth;
    if (eaten != 0) {
        if (IsBeingEaten(eaten)) {
            eaten->mFlags &= ~0xe0000;
            ClearMouthObject();
            return 1;
        }
        eaten->mFlags &= ~0x20000;
    }
    if (mUseAltBodyModel == 0) {
        if (mObjInMouth != 0 && !IsPlayerActor(mObjInMouth)) {
            func_ov002_020d6790();
        } else {
            ClearMouthObject();
        }
    } else {
        if (mObjInMouth == 0 && mFireBreaths == 0)
            ResetYoshiMouthAnim();
    }
    return 1;
}

// State globals still have incompatible declarations across the legacy callers.
extern "C" {
void EatMouthObject(daPly_c &player) {
    dActor_c *mouthActor = player.mObjInMouth;
    if (mouthActor->OnYoshiTryEat() == 2) {
        Vector3 pos;
        pos.x = player.mPos.x;
        pos.y = player.mPos.y;
        pos.z = player.mPos.z;
        player.Hurt(pos, 1, 0xc000, 1, 0, 0);
        return;
    }
    player.ClearNoControl();
    mouthActor = player.mObjInMouth;
    mouthActor->OnTurnIntoEgg(player);
    if (player.IsState(data_ov002_02110034)) {
        player.ChangeState(data_ov002_0211013c);
    }
    player.ClearMouthObject();
    Sound::PlayCharVoice(0, 0xfd, player.mCamSpacePos);
}
}

/* Yoshi swallowing and spitting, per frame. mStateStep walks the sequence, and
 * most transitions are gated on the body model's dExtFrameCtrl_c reaching a specific
 * frame -- which is why GetBodyModelID is re-fetched at each one rather than
 * hoisted; the original does that too.
 */
/* local extern: the call passes an untyped this, so it cannot use the header method. */
/* local extern: the call passes an untyped this, so it cannot use the header method. */

int daPly_c::St_YoshiPower_Main() {
    extern int gYHeadEatOutAnimationFile[];
    Vector3_16f dir;
    Vector3 jointPos;
    Vector3 pos;
    dActor_c *obj0;
    dActor_c *dp;

    if (mIsAirborne == 0) {
        ApproachLinear(mHorzSpeed, 0, 0x1000);
        this->PlayLandingSoundOnce();
    }

    switch (mStateStep) {
    case 0: {
        if (mStateArg == 0) {
            u32 t4 = (((dExtAnmModel_c *)mModels.mHeadModels[3])->currFrame >> 0xc) << 0x10;
            dExtFrameCtrl_c &anim0 = *mModels.mBodyModels[GetBodyModelID(this->param1 & 0xff, 0)];
            anim0.currFrame = t4 >> 4;
            mStateArg = 1;
        }
        if (this->UpdateTongue() != 0) {
            return 1;
        }
        if (this->FinishedAnim() != 0) {
            RetractTongue(0);
        }
        break;
    }

    case 1: {
        ApproachLinear2(mHeadRot[1], 0, 0x200);
        ApproachLinear2(mHeadRot[2], 0, 0x200);
        int flag = 1;
        mHeadRotMode = flag;
        if (mObjInMouth != 0) {
            int b = mUseAltBodyModel;
            Matrix4x3 *t4 = &mModels.mHeadModels[(b << 2) + 3]->data.transforms[3];
            if (mObjInMouth != 0) {
                if (!(mObjInMouth->mFlags & 0x20000))
                    flag = 0;
                if (flag != 0) {
                    int id1 = this->GetBodyModelID(this->param1 & 0xff, 0);
                    MTX_MultVec43(&t4->t, &mModels.mBodyModels[id1]->mat4x3, &jointPos);
                    Vec3_MulScalarInPlace(&jointPos, 0x8000);
                    dp = mObjInMouth;
                    dp->mPos.x = jointPos.x;
                    dp->mPos.y = jointPos.y;
                    dp->mPos.z = jointPos.z;
                }
            }
            int id2 = this->GetBodyModelID(this->param1 & 0xff, 0);
            if (mModels.mBodyModels[id2]->WillHitFrame(0xa) != 0) {
                Vector3 *src = &mPos;
                dp = mObjInMouth;
                dp->mPos.x = src->x;
                dp->mPos.y = src->y;
                dp->mPos.z = src->z;
                dActor_c *o = mObjInMouth;
                if (IsPlayerActor(o)) {
                    o->mFlags &= ~0x20000;
                    if (((daPly_c *)mObjInMouth)->HideInYoshiMouth() == 0) {
                        ClearMouthObject();
                    }
                } else {
                    (o)->mFlags |= 0x40000;
                    mObjInMouth->mFlags &= ~0x20000;
                    if (mObjInMouth->OnYoshiTryEat() == 4 || mObjInMouth->OnYoshiTryEat() == 2) {
                        mStateStep = 3;
                        int f2 = 1;
                        mUseAltBodyModel = f2;
                        mStateTimer = 8;
                        if (mObjInMouth->actorID != 0x10d)
                            f2 = 0;
                        if (f2 != 0)
                            mStateTimer = 12;
                        unk_6ee = 1;
                        break;
                    }
                }
            } else {
                int id3 = this->GetBodyModelID(this->param1 & 0xff, 0);
                if (mModels.mBodyModels[id3]->WillHitFrame(0xc) != 0) {
                    mUseAltBodyModel = 1;
                    if (mObjInMouth->OnYoshiTryEat() == 5) {
                        if (IsActorID(mObjInMouth, 0x132)) {
                            InitFire();
                        }
                        mObjInMouth->OnTurnIntoEgg(*this);
                        mObjInMouth = 0;
                        mFireBreaths = 1;
                    }
                }
            }
        }
        if (this->FinishedAnim() != 0) {
            obj0 = mObjInMouth;
            if (obj0 != 0) {
                if (obj0->OnYoshiTryEat() == 3) {
                    this->ChangeState(data_ov002_02110034);
                    return 1;
                }
                if (TryEnterCrazedCrateState(mObjInMouth) != 0) {
                    return 1;
                }
                mMouthHoldTimer = 90;
            }
            if (mIsAirborne != 0) {
                this->ChangeState(data_ov002_021101b4);
            } else {
                this->ChangeState(data_ov002_0211013c);
            }
            return 1;
        }
        break;
    }

    case 2: {
        ApproachLinear2(mHeadRot[1], 0, 0x200);
        ApproachLinear2(mHeadRot[2], 0, 0x200);
        mHeadRotMode = 1;
        if (mStateTimer != 0) {
            return 1;
        }
        dExtFrameCtrl_c &anim4 = *mModels.mBodyModels[GetBodyModelID(this->param1 & 0xff, 0)];
        if ((unsigned short)(anim4.currFrame >> 0xc) == 0) {
            if (mIsAirborne != 0) {
                this->ChangeState(data_ov002_021101b4);
            } else {
                this->ChangeState(data_ov002_0211013c);
            }
            return 1;
        }
        break;
    }

    case 3:
        if (mStateTimer == 0) {
            if (mObjInMouth == 0) {
                if (mIsUnderwater != 0) {
                    this->ChangeState(data_ov002_0211067c);
                } else {
                    this->ChangeState(data_ov002_0211013c);
                }
            } else {
                EatMouthObject(*this);
            }
            return 1;
        }
        break;

    case 4: {
        int id5 = this->GetBodyModelID(this->param1 & 0xff, 0);
        if (mModels.mBodyModels[id5]->WillHitFrame(3) != 0) {
            int z = 0;
            mUseAltBodyModel = z;
            if (mUseAltBodyModel == 0) {
                dExtFrameCtrl_c &anim6 =
                    *mModels.mBodyModels[GetBodyModelID(this->param1 & 0xff, z)];
                /* The u16 startFrame takes the whole frame, currFrame >> 12;
                   its narrowing folds into the ROM's lsl #4 / lsr #16. */
                ((dExtAnmModel_c *)mModels.mHeadModels[3])
                    ->SetAnim((BCA_File *)gYHeadEatOutAnimationFile[1], 0x40000000, 0x1000,
                              anim6.currFrame >> 12);
            }
        }
        int id7 = this->GetBodyModelID(this->param1 & 0xff, 0);
        if (mModels.mBodyModels[id7]->WillHitFrame(4) != 0) {
            obj0 = mObjInMouth;
            if (obj0 != 0) {
                if (IsPlayerActor(obj0)) {
                    ((daPly_c *)obj0)->BeSpitOut();
                    mStateFlags &= ~2;
                } else {
                    (obj0)->mFlags |= 0x80000;
                    mObjInMouth->mFlags &= ~0x40000;
                }
            }
            mObjInMouth = 0;
            Sound::PlayCharVoice(0, 0xff, mCamSpacePos);
        }
        if (this->FinishedAnim() != 0) {
            this->ChangeState(data_ov002_0211013c);
            return 1;
        }
        break;
    }

    case 5: {
        if (mStateTimer != 0) {
            dExtFrameCtrl_c &anim8 = *mModels.mBodyModels[GetBodyModelID(this->param1 & 0xff, 0)];
            if (((unsigned int)(anim8.currFrame << 4) >> 0x10) >= 4) {
                int i2 = ((u16)mAngle.y >> 4) * 2;
                const short *tbl = FX_SinCosTable_;
                int zv = mPos.z + (int)(((((long long)tbl[i2 + 1]) << 18) + 0x800) >> 12);
                int yv = mPos.y + 0x37000;
                pos.x = mPos.x + (int)(((((long long)tbl[i2]) << 18) + 0x800) >> 12);
                pos.z = zv;
                pos.y = yv;
                dir.x = FX_SinCosTable_[((u16)mAngle.y >> 4) * 2];
                dir.y = 0;
                dir.z = FX_SinCosTable_[((u16)mAngle.y >> 4) * 2 + 1];
                mParticle1 = Particle::System::New(mParticle1, kPtclYoshiFireA, pos.x, pos.y, pos.z,
                                                   &dir, 0);
                mParticle2 = Particle::System::New(mParticle2, kPtclYoshiFireB, pos.x, pos.y, pos.z,
                                                   &dir, 0);
                (this)->SetFireBreathAttackClsn();
                mAttackClsn.Clear();
                mAttackClsn.Update();
                if (mStateTimer == 1 && mFireBreaths == 0) {
                    mUseAltBodyModel = 0;
                    dExtFrameCtrl_c &anim9 =
                        *mModels.mBodyModels[GetBodyModelID(this->param1 & 0xff, 0)];
                    ((dExtAnmModel_c *)mModels.mHeadModels[3])
                        ->SetAnim((BCA_File *)gYHeadEatOutAnimationFile[1], 0x40000000, 0x1000,
                                  anim9.currFrame >> 12);
                }
                return 1;
            }
        }
        if (this->FinishedAnim() != 0) {
            this->ChangeState(data_ov002_0211013c);
            return 1;
        }
        break;
    }

    case 6: {
        dActor_c *p = mHeldObj;
        if (p != 0) {
            ApproachAngle(&mAngle.y, p->mAngle.y, 4, 0x2000, 0x10);
        }
        mPrevAngle.y = mAngle.y;
        int id10 = this->GetBodyModelID(this->param1 & 0xff, 0);
        if (mModels.mBodyModels[id10]->WillHitFrame(6) != 0) {
            this->ThrowHeldObj();
            Sound::PlayCharVoice(0, 0x102, mCamSpacePos);
            break;
        }
        if (this->FinishedAnim() != 0) {
            this->ChangeState(data_ov002_0211013c);
            return 1;
        }
        break;
    }

    default:
        break;
    }

    AdvanceAnims();
    if (mUseAltBodyModel == 0 && mStateStep != 6) {
        ((dExtAnmModel_c *)mModels.mHeadModels[3])->Advance();
    }
    return 1;
}

int daPly_c::St_YoshiPower_Init() {
    mStateFlags |= 0x200;
    unk_6ee = 0;
    mEggParams = 0;
    if (mFireTimer != 0) {
        mFireBreaths = 2;
    }
    if (mHorzSpeed >= 0x1c000) {
        mHorzSpeed = 0x1c000;
    }
    if (mHeldObjQueue[0] == 0) {
        if (mFireBreaths != 0) {
            this->SetAnim(0x6d, 0x40000000, 0x1000, 0);
            mStateStep = 5;
            mStateTimer = 30;
            mFireBreaths -= 1;
            Sound::PlayCharVoice(0, 0x101, mCamSpacePos);
        } else if (mObjInMouth == 0) {
            this->SetAnim(0x6c, 0x40000000, 0x1000, 0);
            if (mUseAltBodyModel != 0) {
                ResetYoshiMouthAnim();
            }
            mStateStep = 0;
            mStateArg = 0;
            mAttackClsn.Clear();
            FindEatTarget();
            Sound::PlayCharVoice(0, 0xfc, mCamSpacePos);
        } else {
            this->SetAnim(0x6d, 0x40000000, 0x1000, 0);
            mStateStep = 4;
        }
    } else {
        int i;
        this->SetAnim(0x30, 0x40000000, 0x1000, 0);
        mStateStep = 6;
        mHeldObj = mHeldObjQueue[0];
        mHeldObj->mFlags |= 0x100;
        ((daYegg_c *)mHeldObj)->func_ov002_020ed63c(1);
        mHeldObjQueue[0] = 0;
        for (i = 1; i < 5; i++) {
            dActor_c **p = mHeldObjQueue;
            dActor_c *v = p[i];
            if (v != 0) {
                (p + i)[-1] = v;
                mHeldObjQueue[i] = 0;
            }
        }
    }
    return 1;
}

void daPly_c::EndFire() {
    if (mIsFire != 1)
        return;
    mFireTimer = 0;
    mIsFire = 0;
    mFireBreaths = 0;
    mUseAltBodyModel = 0;
    EndPowerupMusic(0x32);
}

void daPly_c::InitFire() {
    EndAllPowerups();
    mFireTimer = 600;
    StartPowerupMusic(0x32);
    StartEvent(5);
    mIsFire = 1;
}

/* Per-frame fire check of Behavior, only for character 3 (any other clears mStateFlags bit
 * 0x1000): when that bit is set outside St_YoshiPower, St_Swallow and no-control it runs
 * InitFire, sets mFireBreaths to 1, clears the held queue and switches to the alternate body
 * model. */
void daPly_c::TryBecomeFireYoshi() {
    if (param1 != 3) {
        mStateFlags &= ~0x1000;
        return;
    }
    if (IsState(data_ov002_02110034))
        return;
    if (IsState(data_ov002_0211004c))
        return;
    if (mIsNoControl != 0)
        return;
    if ((u16)(mStateFlags & 0x1000) == 0)
        return;
    InitFire();
    mFireBreaths = 1;
    ClearHeldObjQueue();
    mStateFlags &= ~0x1000;
    mUseAltBodyModel = 1;
}

extern "C" {
extern daPly_c::State data_ov002_0211004c;
}

void daPly_c::InitFireYoshi() {

    u16 *p = &this->mStateFlags;
    *p |= 0x1000;
    if (mObjInMouth == 0)
        return;
    this->ChangeState(data_ov002_0211004c);
}

int daPly_c::St_DizzyStars_Cleanup() {

    mFlags &= ~0x80u;
    return 1;
}

/* the walk state */
int daPly_c::St_DizzyStars_Main() {

    UpdateDizzyStars();
    /* Read SIGNED on purpose. mStateTimer is u16 and every other user treats
       it that way, but this test is `> 0` against a signed short, which is a
       bgt rather than a bhi. Spelling it unsigned changes the instruction. */
    if ((s16)mStateTimer > 0)
        return 1;
    this->ChangeState(data_ov002_0211013c);
    return 1;
}

int daPly_c::St_DizzyStars_Init() {
    mStateTimer = 300;
    mFlags |= 0x80;
    return 1;
}

int daPly_c::IsVulnerable() {
    if (mInvincibleTimer != 0)
        return 0;
    if (mIsMega != 0)
        return 0;
    if (mCapFlags != 0)
        return 0;
    if (mIsVanish != 0)
        return 0;
    if (mIsTakingDamage != 0 || mIsNoControl != 0)
        return 0;
    return 1;
}

int daPly_c::HitByPlayerAttack(daPly_c *other, unsigned int flags) {

    {
        int r = IsVulnerable();
        if (!r) return r;
    }

    {
        unsigned char t = other->mAttackClashed;
        if (t) return t;
    }

    if (func_ov002_020d853c(other) == 0) {
        unsigned int m = mdCcAcPos_c.hitFlags & 0x3c0;
        if (m == 0) return m;

        {
            int r = ClashAttacks(other, this);
            if (r != 0) {
                r = 1;
                other->mAttackClashed = r;
                mAttackClashed = r;
            }
            return r;
        }
    }

    {
        int flag = flags & 0x380;
        if (flag != 0) {
            mIsAirborne = 1;
            mLandSoundPlayed = 0;
        }
        {
            Vector3 out, tr, v, cp;
            int *p = &other->mPos.x;
            v.x = p[0];
            v.y = p[1];
            v.z = p[2];
            {
                int hr = Hurt(v, 1, 0, 0, (other->param1 + 1) & 0xff, 1);
                if (!hr) return hr;
            }
            tr.x = 0;
            tr.y = 0x50000;
            tr.z = 0x64000;
            Vec3_RotateYAndTranslate(&out, &mPos, mAngle.y, &tr);
            cp.x = out.x;
            cp.y = out.y;
            cp.z = out.z;
            SpawnAttackHitEffect(&cp);
        }
        func_020105cc(flags);
        {
            unsigned char b6f9 = mIsMetal;
            unsigned short idx = (unsigned short)(param1 + (other->param1 << 2));
            int t98;
            if (b6f9 != 0) idx = 0x11;
            t98 = data_ov002_020ff29c[idx] << 3;
            mHorzSpeed = t98;
            mIsAirborne = 1;
            mLandSoundPlayed = 0;
            if (flag != 0) {
                mSpeed.y = t98 + 0x20000;
                {
                    int *hp = (int *)(int)(&mHorzSpeed);
                    int half = *hp >> 1;
                    *hp = half;
                    return half;
                }
            }
            mSpeed.y = 0x18000;
            return 0x18000;
        }
    }
}

int daPly_c::func_ov002_020d853c(dActor_c *o) {
    if (IsState(data_ov002_02110574)) {
        int j = (mPunchKickStep << 1) & 0xff;
        dExtFrameCtrl_c &anim = *mModels.mBodyModels[GetBodyModelID(param1 & 0xff, 0)];
        int v = anim.currFrame;
        int k = (unsigned short)(v >> 12);
        if (k < data_ov002_0210a5dc[j] || k > data_ov002_0210a5dc[j + 1])
            return 1;
        if (AngleDiff(Vec3_HorzAngle(&mPos, &o->mPos), mAngle.y) < 0x4000)
            return 0;
    }
    return 1;
}

int daPly_c::TryBeGrabbed(daPly_c *arg, int flags) {
    if ((flags & 0x1000) && arg->param1 == 2 &&
        (this->IsState(data_ov002_0211034c) ||
         (this->IsState(data_ov002_02110094) && this->mStateTimer != 0)) &&
        arg->TryGrab(*this)) {
        (this)->GrabbedBy(arg);
        return 1;
    }
    return 0;
}

int daPly_c::CheckHitByPlayer() {
    daPly_c *other;
    u32 flags;
    u32 f2;
    Vector3 p;
    s32 x;
    s32 y;
    s32 z;

    if (mEatingPlayer != 0 || mIsBodyClsnEnabled == 0)
        return 0;
    if (mdCcAcPos_c.otherOwner == 0)
        return 0;
    other = (daPly_c *)dActor_c::FindWithID(mdCcAcPos_c.otherOwner);
    if (other == 0 || other == this)
        return 0;
    if (!IsPlayerActor(other))
        return 0;

    flags = mdCcAcPos_c.hitFlags & 0x27fe0;
    if (flags != 0) {
        if ((this)->TryBeGrabbed(other, flags) == 1)
            return 0;
        f2 = flags & ~0x1000u;
        if (f2 != 0)
            HitByPlayerAttack(other, f2);
    } else {
        if (mIsNoControl != 0)
            return 0;
        if (JumpedOnByPlayer(mdCcAcPos_c, *other) != 0) {
            if (other->IsInAir() == 0)
                return 0;
            if ((other)->BounceOffPlayer() != 0) {
                StartScaleAnim(0);
                x = mPos.x;
                y = mPos.y + 0x82000;
                z = mPos.z;
                p.x = x;
                p.y = y;
                p.z = z;
                Particle::System::NewSimple(kPtclLandingDust, p.x, p.y, p.z);
                Sound::PlayBank0(0x12, mCamSpacePos);
                Sound::PlayCharVoice(mCharacter, 0x19, mCamSpacePos);
            }
        }
    }
    return 1;
}

// Set bit 0x20 in mStateFlags. d_bg_actor.cpp calls it when a ray from the player
// hits a level object.
void daPly_c::func_ov002_020d8838() {
    this->mStateFlags |= 0x20;
}

void daPly_c::func_ov002_020d8854() {
    daPly_c *other = (daPly_c *)dActor_c::FindWithID(mAttackClsn.otherOwner);
    if (other == 0)
        return;
    {
        if (IsPlayerActor(other)) {
            if (other->mPlayerNo <= mPlayerNo)
                return;
            if ((mAttackClsn.hitFlags & 0x3c0) == 0)
                return;
            if (ClashAttacks(this, other) != 0) {
                other->mAttackClashed = 1;
                mAttackClashed = 1;
            }
            return;
        }
    }
    {
        Vector3 out;
        Vector3 tr;
        Vector3 cp;
        tr.x = 0;
        tr.y = 0x50000;
        tr.z = 0x64000;
        Vec3_RotateYAndTranslate(&out, &mPos, mAngle.y, &tr);
        cp = out;
        SpawnAttackHitEffect(&cp);
    }
}

// Vector3's declared destructor keeps the particle-spawn vector on the stack (no SROA)

int daPly_c::ClashAttacks(daPly_c *enemy, daPly_c *v1) {
    Vector3 p;
    Vector3 sum;
    Vector3 asr;
    if (IsPlayerActor(v1)) {
        s16 ang = Vec3_HorzAngle(&(enemy)->mPos, &(v1)->mPos);
        if (AngleDiff(ang, (enemy)->mAngle.y) >= 0x4000)
            return 0;
        (enemy)->mHorzSpeed = 0xa000;
        (v1)->mHorzSpeed = 0xa000;
        (enemy)->mPrevAngle.x = 0;
        (enemy)->mPrevAngle.y = ang + 0x8000;
        (enemy)->mPrevAngle.z = 0;
        (v1)->mPrevAngle.x = 0;
        (v1)->mPrevAngle.y = ang;
        (v1)->mPrevAngle.z = 0;
        Vec3_Add(&sum, &(enemy)->mPos, &(v1)->mPos);
        Vec3_Asr(&asr, &sum, 1);
        p.x = asr.x;
        p.y = asr.y;
        p.z = asr.z;
        p.y += 0x50000;
        Particle::System::NewSimple(kPtclAttackClashA, p.x, p.y, p.z);
        Particle::System::NewSimple(kPtclAttackClashB, p.x, p.y, p.z);
        enemy->mAttackClashed = 1;
        v1->mAttackClashed = 1;
        return 1;
    }
    return 0;
}

void daPly_c::UpdatePunchKickAttack(int which) {
    int flag = 1;
    u32 i2 = (u8)(which << 1);
    dExtAnmModel_c *model;
    int frame;

    dExtFrameCtrl_c &anim = *mModels.mBodyModels[GetBodyModelID(param1 & 0xff, 0)];
    frame = (u16)(anim.currFrame >> 12);
    if (frame < data_ov002_0210a5cc[i2] || frame > data_ov002_0210a5cc[i2 + 1]) {
        flag = 0;
        mAttackClsn.Clear();
    }

    if (mAttackClashed != 0)
        return;

    switch (which) {
    case 0:
        SetFirstPunchAttackClsn();
        break;
    case 1:
        SetSecondPunchAttackClsn();
        break;
    case 2:
        SetKickAttackClsn();
        break;
    case 3:
        SetSweepKickAttackClsn();
        break;
    }

    if (mAttackClsn.otherOwner != 0) {
        mHorzSpeed = 0xa000;
        mPrevAngle.y = mAngle.y + 0x8000;
        func_ov002_020d8854();
    }

    mAttackClsn.Clear();
    if (flag == 1)
        mAttackClsn.Update();

    model = mModels.mBodyModels[GetBodyModelID(param1 & 0xff, 0)];
    if (!model->WillHitFrame(data_ov002_0210a5cc[i2]))
        return;

    switch (which) {
    case 0:
    case 1:
        ((BgChEvt *)&mMeshClsn)->NotifyFrontAttacked2(this);
        break;
    case 2:
    case 3:
        ((BgChEvt *)&mMeshClsn)->NotifyFrontKicked(this);
        break;
    }

    {
        u16 t = mStateFlags & 0x20;
        if (t == 0)
            return;
    }

    mStateFlags &= ~0x20;
    Sound::PlayBank0(0xb5, mCamSpacePos);

    {
        u16 ang = mAngle.y;
        dBgCh_Lin ray;
        Vector3 v1;
        Vector3 v2;
        Vector3 normal;
        int idx;

        idx = ang >> 4;
        v1.x = mPos.x;
        v1.y = mPos.y;
        v1.z = mPos.z;
        v1.y += 0x32000;
        v2.x = v1.x;
        v2.y = v1.y;
        v2.z = v1.z;
        v2.x += FX_SinCosTable_[idx * 2] * 0x64;
        v2.z += FX_SinCosTable_[idx * 2 + 1] * 0x64;
        ray.SetObjAndLine(v1, v2, this);
        if (ray.DetectClsn()) {
            ray.surface.CopyNormalTo(normal);
            if (normal.y == 0) {
                mHorzSpeed = 0xa000;
                mPrevAngle.y = mAngle.y + 0x8000;
                ::Vector3 clsnPos = ray.GetClsnPos();
                SpawnAttackHitEffect(&clsnPos);
            }
        }
    }
}

void daPly_c::SpawnAttackHitEffect(Vector3 *pos) {
    struct Callback;
    Vector3_16 vec;

    vec.x = FX_SinCosTable_[((unsigned short)(short)(mAngle.y + 0x8000) >> 4) * 2];
    vec.y = 0;
    vec.z = FX_SinCosTable_[(((unsigned short)(short)(mAngle.y + 0x8000) >> 4) * 2) + 1];

    if (param1 != 2) {
        Particle::System::New(0, kPtclAttackHitA, pos->x, pos->y, pos->z,
                              (const Vector3_16f *)(&vec), 0);
        Particle::System::New(0, kPtclAttackHitB, pos->x, pos->y, pos->z, 0, 0);
    } else {
        Particle::System::New(0, kPtclWarioAttackHitA, pos->x, pos->y, pos->z,
                              (const Vector3_16f *)(&vec), 0);
        Particle::System::New(0, kPtclWarioAttackHitB, pos->x, pos->y, pos->z,
                              (const Vector3_16f *)(&vec), 0);
        Particle::System::New(0, kPtclWarioAttackHitC, pos->x, pos->y, pos->z, 0, 0);
    }
}

int daPly_c::Hurt(const Vector3 &a, u32 b, fx32 dmg, u8 scaleByChar, u8 arg5, u8 spawnParticles) {
    s16 ang;
    dActor_c *eaten;
    int hasCap;

    if (IsVulnerable() == 0) {
        return 0;
    }

    if (arg5 != 0) {
        if ((int)b < 2) {
            b += 2;
        }
    }

    hasCap = this->HasNoCap();
    if (hasCap == 0 && this->mCharacter != this->param1 && this->mIsMetal == 0 && b != 0) {
        Sound::PlayCharVoice(this->mCharacter, 0x22, this->mCamSpacePos);
    } else {
        int t = 0;
        if ((int)b > 1) t = 1;
        PlayHurtVoice(t);
    }

    if (this->mIsMetal != 0) {
        b = 0;
    }
    eaten = this->mObjInMouth;
    if (eaten != 0) {
        if (IsPlayerActor(eaten)) {
            ((daPly_c *)eaten)->BeSpitOut();
            this->mStateFlags &= ~2;
        }
        this->mUseAltBodyModel = 0;
        {
            this->mObjInMouth->mFlags |= 0x80000;
        }
        {
            this->mObjInMouth->mFlags &= ~0x40000;
        }
        {
            this->mObjInMouth->mFlags &= ~0x20000;
        }
        this->mObjInMouth = 0;
    }

    this->mStateStep = 0;

    if (b != 0) {
        int neq = 0;
        if (this->mCharacter != this->param1)
            neq = 1;
        if (neq)
            this->mStateStep = 2;
    }
    if ((int)b > 1) {
        this->mStateStep = 2;
    }
    if (this->mIsAirborne != 0) {
        this->mStateStep = 4;
    }

    ang = Vec3_HorzAngle(&this->mPos, &a);
    if (AngleDiff(this->mAngle.y, ang) > 0x4000) {
        this->mStateStep += 1;
    }
    this->mPrevAngle.y = ang + 0x8000;
    if (this->mStateStep & 1) {
        this->mAngle.y = this->mPrevAngle.y;
    } else {
        this->mAngle.y = ang;
    }

    if (scaleByChar == 1) {
        u16 tv = data_ov002_020ff128[this->param1];
        dmg = (dmg * tv) / 100;
    }
    this->mHorzSpeed = dmg;

    if (arg5 != 0) {
        u8 t = arg5 - 1;
        this->mStateStep |= 0x10;
        this->mStateWork = t;
    }

    this->mAttackClsn.Unlink();
    this->mHurtDamage = b;

    if (this->mIsUnderwater == 0) {
        if (this->mHurtDamage != 0) {
            if (spawnParticles != 0) {
                Vector3 v(this->mPos.x, this->mPos.y + 0x50000, this->mPos.z);
                if (this->mHurtDamage == 1) {
                    Particle::System::NewSimple(kPtclPlayerHurtOneA, v.x, v.y, v.z);
                    Particle::System::NewSimple(kPtclPlayerHurtOneB, v.x, v.y, v.z);
                } else {
                    Particle::System::NewSimple(kPtclPlayerHurtA, v.x, v.y, v.z);
                    Particle::System::NewSimple(kPtclPlayerHurtB, v.x, v.y, v.z);
                }
            }
        }

        this->ChangeState(data_ov002_02110094);
        if (TakeDamage(b << 8, 1) != 0) {
            this->mStateStep &= 1;
            this->ChangeState(data_ov002_0211010c);
        }
    } else {
        this->ChangeState(data_ov002_021100ac);
        TakeDamage(b << 8, 1);
    }

    return 1;
}

void daPly_c::PlayHurtVoice(int a) {
    Sound::PlayCharVoice(mCharacter, data_ov002_020ff120[a & 1], mCamSpacePos);
}

int daPly_c::TakeDamage(int damage, int doPre) {
    /* Raw on purpose: data_0209ee90 (untyped arm9 .bss, 8 TUs) has no recovered layout. */
    extern char data_0209ee90[];
    if (doPre != 0)
        DropHeldObj();

    if (SaveData::HasPlayerLostCap()) {
        if (mHasWings == 0)
            damage = damage + (damage >> 1);
    }

    {
        if (IsVsMode())
            return 0;
    }

    if (*(int*)(data_0209ee90 + 0x248) == 0) {
        Heal(-damage);
    }
    if (GetHealth() != 0)
        return 0;

    Heal(-0x100);
    return 1;
}

int daPly_c::BounceOffPlayer() {
    if (this->IsState(data_ov002_021105a4))
        return 0;
    Sound::PlayCharVoice(this->mCharacter, 0x14, this->mCamSpacePos);
    if (this->IsState(data_ov002_021100f4)) {
        this->mSpeed.y = 0x40000;
        return 1;
    }
    if (this->IsState(data_ov002_0211019c)) {
        this->mJumpComboTimer = 10;
    }
    this->ChangeState(data_ov002_0211019c);
    return 1;
}

void daPly_c::Bounce(fx32 f) {
    if (this->IsState(data_ov002_021105a4))
        return;
    if (this->GetHealth() == 0)
        return;
    this->ChangeState(data_ov002_0211019c);
    this->mSpeed.y = f;
    Sound::PlayCharVoice(this->mCharacter, 0x14, this->mCamSpacePos);
    Sound::PlayBank0(0xb6, this->mCamSpacePos);
}

int daPly_c::BlowOffCap() {
    Vector3 pos;
    dActor_c *spawned;
    u32 chr;
    int xv, yv, sum, zv;
    int ang, xx, zz;

    if (!this->HasNoCap()) {
        chr = this->param1 & 0xff;
        if (this->mCharacter != chr && chr != 3) {
            this->SetNewHatCharacter(this->mCharacter, 0, false);
            this->mHasNoCap = 1;

            yv = this->mPos.y;
            zv = this->mPos.z;
            xv = this->mPos.x;
            sum = yv + 0x82000;
            pos.x = xv;
            pos.y = sum;
            pos.z = zv;
            spawned = Spawn(0x10d, (chr << 8) | 5, pos, 0, this->mAreaId, -1);
            if (spawned != 0) {
                if (!IsVsMode()) {
                    ang = GetAngleToCamera(this->mPlayerNo);
                    zz = this->mPrevAngle.z;
                    xx = this->mPrevAngle.x;
                    ang += 0x8000;
                    spawned->mPrevAngle.x = xx;
                    spawned->mPrevAngle.y = ang;
                    spawned->mPrevAngle.z = zz;
                } else {
                    spawned->mPrevAngle.x = this->mPrevAngle.x;
                    spawned->mPrevAngle.y = this->mPrevAngle.y;
                    spawned->mPrevAngle.z = this->mPrevAngle.z;
                }
                spawned->mHorzSpeed = 0xb000;
                return 1;
            }
        }
    }
    return 0;
}

int daPly_c::DropStar() {
    void GiveVsStars(int idx, int delta);
    extern s8 gNumStageStars;
    Vector3 pos;
    dActor_c *sndobj;
    dActor_c *spawned;
    int ang, xx, zz;
    int xv, yv, sum, zv;

    if ((&gNumStageStars)[this->mPlayerNo] > 0) {
        sndobj = SpawnSoundObj(3);
        if (IsVsMode()) {
            if (sndobj != 0)
                ((daSoundObj_c *)sndobj)->mSoundID = 0x50;
        }

        GiveVsStars(this->mPlayerNo, -1);

        yv = this->mPos.y;
        zv = this->mPos.z;
        xv = this->mPos.x;
        sum = yv + 0x82000;
        pos.x = xv;
        pos.y = sum;
        pos.z = zv;

        if (IsVsMode())
            spawned = Spawn(0xb2, 0x10, pos, 0, this->mAreaId, -1);
        else
            spawned = Spawn(0xb3, 0x10, pos, 0, this->mAreaId, -1);

        if (spawned != 0) {
            ((daStar_c *)spawned)->SeekNewMarker(this, 0);

            if (!IsVsMode()) {
                ang = GetAngleToCamera(this->mPlayerNo);
                zz = this->mPrevAngle.z;
                xx = this->mPrevAngle.x;
                ang += 0x8000;
                spawned->mPrevAngle.x = xx;
                spawned->mPrevAngle.y = ang;
                spawned->mPrevAngle.z = zz;
            } else {
                spawned->mPrevAngle.x = this->mPrevAngle.x;
                spawned->mPrevAngle.y = this->mPrevAngle.y;
                spawned->mPrevAngle.z = this->mPrevAngle.z;
            }
            spawned->mHorzSpeed = this->mHorzSpeed;
            return 1;
        }
    }
    return 0;
}

// daPly_c::St_Hurt_Cleanup - clear flag bit 0x80 in the u32 at this+0xb0, return 1.
int daPly_c::St_Hurt_Cleanup() {
    mFlags &= ~0x80;
    return 1;
}

/* Three-phase hurt state, sequenced by mStatePhase: 0 lands the hit (sound, voice,
 * knockback), 1 waits for horizontal speed to bleed off, 2 runs out the timer
 * and then hands back to the swimming or walking state depending on
 * mIsUnderwater. mStateWork is used as two nibbles here -- the high one
 * selects the hurt variant, the low one gates animation advance.
 */
/* the swim state */
/* the walk state */
int daPly_c::St_Hurt_Main() {
    mIsBodyClsnEnabled = 1;
    if (mJumpComboTimer != 0) {
        mIsBodyClsnEnabled = 0;
    }

    switch (mStatePhase) {
    case 0:
        func_ov002_020d9a4c();
        StartHurtFallAnim();
        if (mIsAirborne != 0) break;
        func_ov002_020d9aac();
        mStateTimer = 0;
        if ((mStateStep & 7) >= 2) {
            Sound::PlayBank0((u32)mGroundSoundType + 0x50, mCamSpacePos);
            Sound::PlayCharVoice(mCharacter, 0x11, mCamSpacePos);
        }
        if (mHurtDamage != 0) {
            u32 masked = mStateStep & 0xf0;
            if (masked == 0 || masked == 0x10) {
                DropStar();
            }
            mHurtDamage = 0;
        }
        if (mIsInShallowWater == 0) {
            SpawnMegaLandingPuff();
        }
        mStatePhase = 1;
        break;

    case 1:
        func_ov002_020d9a4c();
        StartHurtFallAnim();
        if (mIsAirborne != 0) break;
        func_ov002_020d9aac();
        if (mHorzSpeed != 0) break;
        mStatePhase = 2;
        if ((mStateWork >> 4) == 2) {
            mStateTimer = 90;
        }
        break;

    case 2:
        if (mStateTimer != 0) {
            UpdateDizzyStars();
            return 1;
        }
        mFlags &= ~0x80;
        mStateWork &= 0xf0;
        if (FinishedAnim()) {
            if ((mStateStep & 1) == 0) {
                mPrevAngle.y = mPrevAngle.y + 0x8000;
                mAngle.y = mPrevAngle.y;
            }
            mIsTakingDamage = 0;
            if (mStateArg & 2) {
                mInvincibleTimer = 36;
            }
            if (mIsUnderwater != 0) {
                this->ChangeState(data_ov002_0211067c);
            } else {
                this->ChangeState(data_ov002_0211013c);
            }
        }
        break;

    default:
        break;
    }

    if ((mStateWork & 0xf) == 0) {
        AdvanceAnims();
    }
    mPrevVertSpeed = mSpeed.y;
    if (mIsAirborne == 0) {
        CheckFallDamage();
    }
    return 1;
}

/* St_DizzyStars_Main and St_Hurt_Main: takes CountMashInputs() off mStateTimer (floor 0) and
 * keeps a kPtclDizzyStars effect over the head joint. */
void daPly_c::UpdateDizzyStars() {
    int t = this->CountMashInputs();
    this->mStateTimer -= t;
    {
        if ((s16)mStateTimer < 0)
            mStateTimer = 0;
    }
    {
        unsigned int id = this->GetBodyModelID(param1 & 0xff, 0);
        Matrix4x3 *bone = &mModels.mBodyModels[id]->data.transforms[15];
        unsigned int id2 = this->GetBodyModelID(param1 & 0xff, 0);
        Vector3 v;
        Vector3 s;
        MTX_MultVec43(&bone->t, &mModels.mBodyModels[id2]->mat4x3, &v);
        Vec3_MulScalar(&s, &v, 0x8000);
        s.y += 0x50000;
        mParticle1 = (s32)Particle::System::New(mParticle1, kPtclDizzyStars, s.x, s.y, s.z, 0, 0);
    }
    mFlags |= 0x80;
}

void daPly_c::StartHurtFallAnim() {
    u8 idx;
    if (mIsAirborne == 0)
        return;
    idx = mStateStep;
    if (idx > 1) return;
    SetAnim(data_ov002_0210a6ec[idx & 7], 0x40000000, 0x1000, (u16)(data_ov002_02109dcc[idx] + 1));
    mStateStep += 2;
    mStateWork |= 1;
}

void daPly_c::func_ov002_020d9a4c() {
    int idx = GetBodyModelID(param1 & 0xff, 0);
    dExtAnmModel_c *anim = mModels.mBodyModels[idx];
    if (anim->WillHitFrame(data_ov002_02109dc4[mStateStep & 7]) != 0)
        mStateWork |= 1;
}

void daPly_c::func_ov002_020d9aac() {
    int v;

    if ((mStateStep & 7) >= 2) {
        if (mPrevVertSpeed < 0) {
            mSpeed.y = -(mPrevVertSpeed >> 2);
            v = mSpeed.y;
            if (v <= 0x1000) {
                mSpeed.y = 0;
            } else if (v >= 0xa000) {
                mSpeed.y = 0xa000;
            }
            if (mHorzSpeed >= 0xa000)
                mHorzSpeed = 0xa000;
        }
    } else {
        if (mHorzSpeed >= 0x12000)
            mHorzSpeed = 0x12000;
    }

    if ((mStateStep & 7) < 2) {
        ApproachLinear(mHorzSpeed, 0, 0x800);
    } else {
        ApproachLinear(mHorzSpeed, 0, 0x1800);
    }
}

int daPly_c::St_Hurt_Init() {
    extern dCamera_c *gCamera;
    int mid;
    char *m;
    u8 old;
    this->SetAnim(data_ov002_0210a6d4[mStateStep & 7], 0x40000000, 0x1000, 0);
    mid = this->GetBodyModelID(param1 & 0xff, 0);
    m = (char *)mModels.mBodyModels[mid];
    /* r19: the ROM forms the dExtFrameCtrl_c base (+0x50) in a register and
     * stores currFrame at +8 from it. Every typed form folds that to one
     * store at +0x58, 0xdc -> 0xd8: the St_CameraZoom_Main reference,
     * a dExtAnmModel_c * local, a dExtFrameCtrl_c * from the reference
     * cast, mBodyModels[mid]->currFrame and a reference-then-address
     * split. An implicitly converted dExtFrameCtrl_c * adds the null test
     * (0xe0). The masked round trip is what keeps the add. */
    m = (char *)((unsigned int)&(dExtFrameCtrl_c &)*(dExtAnmModel_c *)m & 0xFFFFFFFFU);
    ((dExtFrameCtrl_c *)m)->currFrame = 0;
    mStatePhase = 0;
    old = mStateWork;
    mStateWork = 0;
    if ((mStateStep & 0xf0) == 0x10)
        mStateWork = old << 4;
    mStateArg = 0;
    if (mHurtDamage != 0) {
        mStateArg = 2;
        BlowOffCap();
    }
    mIsTakingDamage = 1;
    mPrevVertSpeed = mSpeed.y;
    gCamera->StartRollShake();
    mJumpComboTimer = 5;
    return 1;
}

extern "C" {
extern daPly_c::State data_ov002_02110094;
}

int daPly_c::GetHurtState() {
    if (this->IsState(data_ov002_02110094))
        return mStateStep & 7;
    return -1;
}

/* Releases the object swung in St_SwingPlayer: horizontal speed scaled from |mAngleYSpeed|,
 * launch angle mAngle.y plus or minus |mAngleYSpeed| * 0x1c71 by spin direction, vertical speed
 * 0x20000. A player is thrown with BeThrown, anything else gets the angle and speeds written
 * directly. Callers: St_SwingPlayer_Main, SetNewHatCharacter. */
void daPly_c::ThrowSwungObj() {
    short v = mAngleYSpeed;
    int absv;
    int A, Braw;
    short Bnarrow, Bresult;
    dActor_c *p;

    absv = (v < 0) ? (short)(-v) : v;
    A = FX_MUL(absv, 0x28000);

    absv = (v < 0) ? (short)(-v) : v;
    Braw = FX_MUL(absv, 0x1c71);
    Bnarrow = (short)Braw;

    Bresult = (v < 0) ? (short)(mAngle.y - Bnarrow) : (short)(mAngle.y + Bnarrow);

    p = mHeldObj;
    if (p == 0)
        return;

    if (IsPlayerActor(p)) {
        ((daPly_c *)p)->BeThrown(A, 0x20000, Bresult);
        return;
    }

    p->mPrevAngle.x = 0;
    p->mPrevAngle.y = Bresult;
    p->mPrevAngle.z = 0;
    {
        dActor_c *q = mHeldObj;
        Vector3_16 *prev = &q->mPrevAngle;
        q->mAngle.x = prev->x;
        q->mAngle.y = prev->y;
        q->mAngle.z = prev->z;
    }
    mHeldObj->mHorzSpeed = A;
    {
        dActor_c *q = mHeldObj;
        q->mSpeed.x = 0;
        q->mSpeed.y = 0x20000;
        q->mSpeed.z = 0;
    }
}

/* Swing pickup for character 2 holding another player: counts quarter turns of
 * mAngle.y around the stick (mStateWork, signed) and once |mStateWork| reaches 5
 * enters St_SwingPlayer; the count resets when the stick stops, the player leaves
 * the ground or the direction reverses. The held-actor test goes through
 * IsPlayerActor, whose int result keeps the 0/1. In C++ the comparison is a bool:
 * tested directly, the 0/1 is folded into the branch (12 bytes short), and
 * widened to long long, as the C shard spelled it, the early return's 0 is loaded
 * ahead of the branch and reused below it (29 words differ). The int view keeps
 * the 0/1 and gives the return 0 its own path. */
int daPly_c::TryStartSwingPlayer() {
    extern s16 data_0209f4a0[];
    dActor_c *p;

    if (param1 != 2)
        return 0;

    p = mHeldObj;
    if (p == 0 || !IsPlayerActor(p))
        return 0;

    if (data_0209f498[gActivePlayerSlot].mag == 0 || mIsAirborne != 0) {
        mStateTimer = 0;
        return 0;
    }

    if (mStateTimer == 0) {
        mStateTimer = 60;
        mAngleYSpeed = mAngle.y;
        mStateWork = 0;
        return 0;
    }

    if (mStateWork == 0) {
        if (mAngle.y < mAngleYSpeed)
            mStateWork = 0xff;
        else
            mStateWork = 1;
    }

    s16 diff = mAngle.y - mPreClsnAngleY;
    if ((s8)mStateWork >= 0) {
        if (diff < 0) {
            mStateTimer = 0;
            return 0;
        }
        if (AngleDiff(mAngle.y, mAngleYSpeed) >= 0x4000) {
            mStateWork += 1;
            mAngleYSpeed += 0x4000;
        }
    } else {
        if (diff > 0) {
            mStateTimer = 0;
            return 0;
        }
        if (AngleDiff(mAngle.y, mAngleYSpeed) >= 0x4000) {
            mStateWork -= 1;
            mAngleYSpeed -= 0x4000;
        }
    }

    s8 v = mStateWork;
    if (v < 0)
        v = -v;
    if (v < 5)
        return 0;

    ChangeState(data_ov002_02110604);
    return 1;
}

int daPly_c::St_SwingPlayer_Cleanup() {
    if (mHeldObj) {
        mHeldObj->mFlags &= ~0x800;
    }
    mPrevAngle.y = mAngle.y;
    return 1;
}

// Provenance: first drafted from nearmiss/db.jsonl (divergence 8) and kept on main as a
// decompiled-not-matched draft; matched 2026-10-12 under mwccarm 2004/b56. The swing step
// is the s16 angle difference shifted IN PLACE (`diff >>= 6` / `diff >>= 7`), which keeps
// the difference and the step in one register across both if-converted arms, and the
// angular speed is declared before the difference, which gives it ip and the step r3.

int daPly_c::St_SwingPlayer_Main() {
    extern u16 data_0209f49e[];
    extern s16 data_0209f4a0[];
    switch (this->mStateStep) {
    case 0:
        if (this->FinishedAnim()) {
            SetAnim(0x6d, 0x40000000, 0x1000, 0);
            this->mStateStep = 1;
        }
        this->mAngle.y += this->mAngleYSpeed;
        break;
    case 1: {
        Vector3 offset;
        Vector3 v;
        if ((data_0209f498[gActivePlayerSlot].pressed & 1) != 0) {
            dActor_c *p = mHeldObj;
            if (p != 0) {
                if (!IsFlagSet(p, 0x200)) {
                    ThrowSwungObj();
                    func_ov002_020da95c();
                    SetAnim(0x6e, 0x40000000, 0x1000, 0);
                    this->mStateStep = 3;
                } else {
                    DropHeldObj();
                }
            }
            return 1;
        }
        if (data_0209f498[gActivePlayerSlot].mag != 0) {
            s16 av = this->mAngleYSpeed;
            s16 diff = this->mDesiredAngleY - this->mPrevDesiredAngleY;
            if (av < 0) av = -av;
            if (av < 0x800) diff >>= 6; else diff >>= 7;
            if (diff != 0) {
                this->mAngleYSpeed += diff;
                if (this->mAngleYSpeed >= 0x1800)
                    this->mAngleYSpeed = 0x1800;
                else if (this->mAngleYSpeed <= -0x1800)
                    this->mAngleYSpeed = -0x1800;
            } else {
                ApproachLinear2(this->mAngleYSpeed, 0, 0x20);
            }
        } else {
            ApproachLinear2(this->mAngleYSpeed, 0, 0x80);
        }
        {
            s16 a2 = this->mAngleYSpeed;
            if (a2 < 0) a2 = -a2;
            if (a2 >= 0xf99) {
                u32 id = 0x132;
                v.x = this->mPos.x;
                v.y = this->mPos.y;
                v.z = this->mPos.z;
                v.y = this->mPos.y + 0x3c000;
                if (this->mAngleYSpeed > 0)
                    id = 0x133;
                mParticle1 = Particle::System::New(mParticle1, id, *&v.x, *&v.y, *&v.z, 0, 0);
                mLoopingSoundHandle =
                    Sound::PlayLong(mLoopingSoundHandle, 0, 0x1c, mCamSpacePos, 0);
            }
            if (this->mAngleYSpeed != 0)
                this->mStateTimer = 10;
        }
        if (this->mStateTimer == 0) {
            SetAnim(0x6f, 0x40000000, 0x1000, 0);
            this->mStateStep = 2;
        }
        {
            s16 before = this->mAngle.y;
            this->mAngle.y += this->mAngleYSpeed;
            if ((this->mAngleYSpeed <= -0x100 && before < this->mAngle.y) ||
                (this->mAngleYSpeed >= 0x100 && before > this->mAngle.y))
                Sound::PlayBank0(0x1b, mCamSpacePos);
        }
        offset.x = 0;
        offset.y = 0x32000;
        offset.z = 0x64000;
        SetAttackClsn(&offset, 0x32000, 0x32000, 0x80, 0);
        mAttackClsn.Clear();
        mAttackClsn.Update();
        break;
    }
    case 2:
        if (this->FinishedAnim())
            this->ChangeState(data_ov002_0211013c);
        break;
    case 3:
        if (this->FinishedAnim())
            this->ChangeState(data_ov002_0211013c);
        break;
    }

    AdvanceAnims();
    return 1;
}

int daPly_c::St_SwingPlayer_Init() {
    mHorzSpeed = 0;
    this->SetAnim(0x6c, 0x40000000, 0x1000, 0);
    mStateStep = 0;
    mAngleYSpeed = mAngle.y - mPreClsnAngleY;
    {
        dActor_c *obj = mHeldObj;
        if (obj != 0)
            obj->mFlags |= 0x800;
    }
    return 1;
}

int daPly_c::St_GrabBowserTail_Cleanup() {
    ThrowHeldObj();
    return 1;
}

int daPly_c::St_GrabBowserTail_Main() {
    extern void func_02012694(unsigned int id, const Vector3 *v);
    extern u16 data_0209f49e[];
    extern s16 data_0209f4a0[];
    /* Raw on purpose: data_0209ee90 (untyped arm9 .bss, 8 TUs) has no recovered layout. */
    extern char data_0209ee90[];
    switch (mStateStep) {
    case 0:
        if (this->FinishedAnim()) {
            mStateStep = 1;
            this->SetAnim(0x80, 0, 0x1000, 0);
        }
        break;
    case 1:
        if ((data_0209f498[gActivePlayerSlot].pressed & 1) != 0) {
            s16 x = mAngleYSpeed;
            if (x < 0) x = -x;
            if (x > 0xe00)
                Sound::PlayCharVoice(mCharacter, 0x32, mCamSpacePos);
            else
                Sound::PlayCharVoice(mCharacter, 0x33, mCamSpacePos);
            mStateStep = 2;
            this->SetAnim(0x7f, 0x40000000, 0x1000, 0);
            ThrowHeldObj();
            return 1;
        }
        if (*(int*)(data_0209ee90 + 0x24c) != 0)
            mStateWork = 0;
        if (data_0209f498[gActivePlayerSlot].mag == 0) {
            u8 v = mStateWork;
            (this->mStateWork)++;
            if (v > 0x78) {
                mStateStep = 2;
                this->SetAnim(0x7f, 0x40000000, 0x1000, 0);
                ThrowHeldObj();
                return 1;
            }
        } else {
            mStateWork = 0;
        }
        if (data_0209f498[gActivePlayerSlot].mag > 0x200) {
            if (mStateArg == 0) {
                mStateArg = 1;
                mPrevDesiredAngleY = mDesiredAngleY;
            } else {
                s16 xv = mAngleYSpeed;
                if (xv < 0) xv = -xv;
                s32 r3;
                if (xv < 0x800)
                    r3 = ((mDesiredAngleY - mPrevDesiredAngleY) << 10) >> 16;
                else
                    r3 = ((mDesiredAngleY - mPrevDesiredAngleY) << 9) >> 16;
                if (r3 < -0x80) r3 = -0x80;
                if (r3 > 0x80) r3 = 0x80;
                mAngleYSpeed += r3;
                if (mAngleYSpeed > 0x1000) mAngleYSpeed = 0x1000;
                if (mAngleYSpeed < -0x1000) mAngleYSpeed = -0x1000;
            }
        } else {
            mStateArg = 0;
            ApproachLinear2(this->mAngleYSpeed, 0, 0x40);
        }
        {
            s16 before = mAngle.y;
            mAngle.y += mAngleYSpeed;
            if ((mAngleYSpeed <= -0x100 && before < mAngle.y) ||
                (mAngleYSpeed >= 0x100 && before > mAngle.y))
                func_02012694(0xb4, &mCamSpacePos);
            s16 sp = mAngleYSpeed;
            if (sp >= 0)
                mAngle.x = -sp;
            else
                mAngle.x = sp;
        }
        break;
    case 2:
        if (this->FinishedAnim())
            this->ChangeState(daPly_c::ST_WAIT);
        break;
    }

    AdvanceAnims();
    return 1;
}

int daPly_c::St_GrabBowserTail_Init() {
    extern dCamera_c *gCamera;
    this->SetAnim(0x81, 0x40000000, 0x1000, 0);
    mStateStep = 0;
    mAngleYSpeed = 0;
    mStateWork = 0;
    mStateArg = 0;
    gCamera->SetGrabBowserTailState(mPlayerNo);
    return 1;
}

int daPly_c::DropActor() {

    u32 *s = (u32 *)mHeldObj;
    if (IsHoldingObject(this)) {
        if (!IsFlagSet((dActor_c *)s, 0x200)) {
            u32 *s_ptr1 = &((dActor_c *)s)->mFlags;
            *s_ptr1 &= ~0x4000u;

            u32 *s_ptr2 = (u32 *)mHeldObj;
            u32 *field_ptr2 = &((dActor_c *)s_ptr2)->mFlags;
            *field_ptr2 &= ~0x100u;

            u32 *s_ptr3 = (u32 *)mHeldObj;
            u32 *field_ptr3 = &((dActor_c *)s_ptr3)->mFlags;
            *field_ptr3 &= ~0x400u;

            u32 *s_ptr4 = (u32 *)mHeldObj;
            u32 *field_ptr4 = &((dActor_c *)s_ptr4)->mFlags;
            *field_ptr4 &= ~0x2000u;

            u32 *s_ptr5 = (u32 *)mHeldObj;
            u32 *field_ptr5 = &((dActor_c *)s_ptr5)->mFlags;
            *field_ptr5 &= ~0x800u;

            u32 *s_ptr6 = (u32 *)mHeldObj;
            u32 *field_ptr6 = &((dActor_c *)s_ptr6)->mFlags;
            *field_ptr6 &= ~0x1000u;

            mHeldObj = 0;

            if (this->IsState(data_ov002_02110364) ||
                this->IsState(data_ov002_02110394) ||
                this->IsState(data_ov002_02110604))
            {
                this->ChangeState(data_ov002_0211013c);
            }
        } else {
            this->ChangeState(data_ov002_021105d4);
        }
        return 1;
    }
    if (!HasObjInMouth(this)) {
        return 0;
    }
    this->ChangeState(data_ov002_02110034);
    return 1;
}

int daPly_c::func_ov002_020da95c() {
    dActor_c *p = mHeldObj;
    if (!IsHoldingObject(this))
        return 0;
    p->mFlags &= ~0x800;
    mHeldObj->mFlags &= ~0x4000;
    mHeldObj->mFlags |= 0x1000;
    mHeldObj->mFlags &= ~0x100;
    mHeldObj = 0;
    return 1;
}

int daPly_c::DropHeldObj() {
    dActor_c *s = mHeldObj;
    if (!IsHoldingObject(this))
        return 0;
    {
        if (IsPlayerActor(s))
            ((daPly_c *)s)->BeThrown(0x10000, 0x10000, mAngle.y);
    }
    mHeldObj->mFlags &= ~0x4000;
    mHeldObj->mFlags |= 0x2000;
    mHeldObj->mFlags &= ~0x100;
    mHeldObj = 0;
    return 1;
}

int daPly_c::ThrowHeldObj() {
    dActor_c *s = mHeldObj;
    if (!IsHoldingObject(this))
        return 0;
    s->mFlags &= ~0x4000;
    mHeldObj->mFlags |= 0x400;
    mHeldObj->mFlags &= ~0x100;
    {
        dActor_c *s2 = mHeldObj;
        if (IsPlayerActor(s2)) {
            int c_val = this->mAngle.y;
            ((daPly_c *)s2)->BeThrown(0x30000, 0x10000, c_val);
        }
    }
    mHeldObj = 0;
    return 1;
}

int daPly_c::ReleaseHeldActor() {
    dActor_c *p = mHeldObj;
    if (!IsHoldingObject(this))
        return 0;
    if (IsPlayerActor(p)) {
        ((daPly_c *)p)->BeThrown(0x10000, 0x10000, mAngle.y);
    }
    mHeldObj->mFlags &= ~0x4000;
    mHeldObj->mFlags &= ~0x100;
    mHeldObj = 0;
    return 1;
}

/* Refuses if already holding something or if the target does not carry the
 * grabbable flag (0x80). Grabbing is allowed from the punch state past step 2,
 * from swimming, or -- for actor IDs other than 0xbd/0xbe -- from the crouch
 * state.
 */
/* punch */
/* swim */
/* crouch */

int daPly_c::TryGrab(dActor_c &actor_) {
    dActor_c *actor = &actor_;
    if (IsHoldingObject(this))
        return 0;
    if ((actor->mFlags & 0x80) == 0) return 0;
    if ((IsState(data_ov002_02110574) && mPunchKickStep != 2) || IsState(data_ov002_0211067c)) {
        StartHolding(actor);
        return 1;
    }
    {
        if (!IsActorID(actor, 0xbd)) {
            if (!IsActorID(actor, 0xbe)) {
                if (IsState(data_ov002_021105bc)) {
                    StartHolding(actor);
                    return 1;
                }
            }
        }
    }
    return 0;
}

int daPly_c::StartHolding(dActor_c *actor) {

    mHeldObj = actor;
    mHeldObj->mFlags &= ~0x400;
    mHeldObj->mFlags &= ~0x2000;
    mHeldObj->mFlags |= 0x100;
    mHorzSpeed = 0;

    if (mIsUnderwater != 0) {
        (this)->func_ov002_020cd28c();
    } else {
        if (IsActorID(mHeldObj, 0x116)) {
            mStateStep = 0;
            ChangeState(data_ov002_021105ec);
            return 1;
        }
        if (!IsState(data_ov002_021105bc)) {
            mStateStep = 0;
            if (IsActorID(mHeldObj, 0xbd) || IsActorID(mHeldObj, 0xbe))
                ChangeState(data_ov002_02110394);
            else
                ChangeState(data_ov002_02110364);
        }
    }

    {
        dActor_c *a2 = mHeldObj;
        int offset = 0xc4;
        if (IsFlagSet(a2, 0x8000)) {
            offset = 0x224;
            if (param1 == 2) {
                if (IsActorID(a2, 0xce))
                    offset = 0xc4;
            }
        }
        {
            int player_var = param1;
            int model_idx = GetBodyModelID(player_var & 0xff, 0);
            dExtAnm2Model_c *model = mModels.mBodyModels[model_idx];
            BCA_File *j = (BCA_File *)data_ov002_020ff480[offset + player_var]->filePtr;
            model->Func_020162C4(j, 0, 0x1000, 0);
        }
    }
    return 1;
}

int daPly_c::St_Throw_Main() {
    if (mIsAirborne == 0) {
        ApproachLinear(mHorzSpeed, 0, 0x1000);
    }
    if (mHeldObj) {
        int r4 = 5;
        int id = this->GetBodyModelID(param1 & 0xff, 0);
        dExtAnmModel_c *anim = mModels.mBodyModels[id];
        if (anim->WillHitFrame(0)) {
            if (IsWallAhead(0x40, 0x32))
                r4 = 0;
        }
        dActor_c *q = mHeldObj;
        if (IsActorID(q, 0xbd) || IsActorID(q, 0xbe)) {
            r4 = 7;
        } else if (IsFlagSet(q, 0x200)) {
            r4 = 0xd;
        }
        int id2 = this->GetBodyModelID(param1 & 0xff, 0);
        dExtAnmModel_c *anim2 = mModels.mBodyModels[id2];
        if (anim2->WillHitFrame(r4)) {
            if (!IsFlagSet(mHeldObj, 0x200))
                ThrowHeldObj();
            else
                DropHeldObj();
        }
    }
    if (this->FinishedAnim())
        this->ChangeState(data_ov002_0211013c);
    AdvanceAnims();
    return 1;
}

/* mHeldObj is an actor pointer: this reads fBase_c's mFlags (+0xb0) and
 * actorID (+0xc) through it. dActor_c IDs 0xbd
 * and 0xbe get the alternate throw animation.
 */
int daPly_c::St_Throw_Init() {
    dActor_c *held = mHeldObj;
    if (!IsFlagSet(held, 0x200)) {
        if (IsActorID(held, 0xbd) || IsActorID(held, 0xbe)) {
            this->SetAnim(0x91, 0x40000000, 0x1000, 0);
        } else {
            this->SetAnim(0x30, 0x40000000, 0x1000, 0);
        }
        Sound::PlayCharVoice(mCharacter, 0x13, mCamSpacePos);
    } else {
        this->SetAnim(0x8a, 0x40000000, 0x1000, 0);
    }
    return 1;
}

// daPly_c::St_Thrown_Cleanup - clear flag bit 0x2000 in the u32 at this+0x2ec, return 1.
int daPly_c::St_Thrown_Cleanup() {
    mdCcAcPos_c.flags &= ~0x2000;
    return 1;
}

int daPly_c::St_Thrown_Main() {
    if (mStateTimer == 1) {
        mdCcAcPos_c.flags |= 0x2000;
    }
    PlaySlideSoundAndDust();

    u8 state = mStateStep;
    switch (state) {
    case 0:
        if (mIsAirborne == 0) {
            mAngle.x = 0;
            mdCcAcPos_c.flags &= ~0x2000;
            UpdateSliding(0x8000);
            if (mStateArg == 0) {
                mStateArg = 1;
                Sound::PlayCharVoice(mCharacter, 6, mCamSpacePos);
            }
            int r5 = CheckFallDamage();
            if (r5 != 2 && mIsInShallowWater == 0) {
                SpawnMegaLandingPuff();
            }
            if (r5 != 0) {
                return 1;
            }
            if (mFloorNormal.y == 0x1000) {
                if (mHorzSpeed == 0) {
                    mStateStep = 1;
                    break;
                }
            } else {
                this->ChangeState(data_ov002_0211031c);
                return 1;
            }
        }
        mAngle.y = mPrevAngle.y;
        mHorzSpeed = FX_MUL(mHorzSpeed, 0xfae);
        if (mIsAirborne != 0) {
            int a = cstd::atan2(mHorzSpeed, mSpeed.y);
            s16 b = a - 0x4000;
            if (b > 0x3000) b = 0x3000;
            mAngle.x = b;
        } else {
            ApproachLinear2(mAngle.x, 0, 0x400);
        }
        break;
    case 1:
        if (this->GetHealth() == 0) {
            mStateStep = 1;
            this->ChangeState(data_ov002_0211010c);
            return 1;
        }
        if (this->FinishedAnim() != 0) {
            this->ChangeState(data_ov002_0211013c);
            mPrevAngle.y = mAngle.y;
        }
        AdvanceAnims();
        break;
    }

    if (mIsAirborne == 0) {
        CheckFallDamage();
    }
    return 1;
}

int daPly_c::St_Thrown_Init() {
    if (IsFlagSet(this, 0x400))
        mStateTimer = 4;
    Sound::PlayCharVoice(mCharacter, 0x1d, mCamSpacePos);
    this->SetAnim(0x15, 0x40000000, 0x1000, 0x12);
    mStateStep = 0;
    mStateWork = 0;
    mAngle.y = mPrevAngle.y;
    mStateArg = 0;
    return 1;
}

/* Clears bit 1 of the body-collision flags, then if something is holding the
 * player at +0x35c and its actorID is 0xbf, tells it to drop and clears the
 * slot. Note the callee is daPly_c::DropActor() --
 * invoked with THAT actor as its this, not the player's: whatever occupies
 * 0x35c is itself a daPly_c. Kept as an extern "C" call rather than a method
 * call so the source does not assert a type this function cannot evidence.
 *
 * 0x35c is mGrabbedByActor, NOT mHeldObj at 0x358 -- those are different slots; the
 * object the player holds and the actor holding the player.
 */
int daPly_c::St_Grabbed_Cleanup() {
    daPly_c *a;
    *&mdCcAcPos_c.flags &= ~2;
    a = (daPly_c *)mGrabbedByActor;
    if (a) {
        if (IsPlayerActor(a)) {
            a->DropActor();
            mGrabbedByActor = 0;
        }
    }
    return 1;
}

int daPly_c::St_Grabbed_Main() {
    dActor_c *grab;
    u8* p;
    unsigned int id;
    int ret;
    int *pRate;
    char* model;

    mPeakY = mPos.y;
    grab = mGrabbedByActor;
    if (grab != 0) {
        if (IsPlayerActor(grab)) {
            ret = CountMashInputs();
            if (ret != 0) {
                p = &mStateStep;
                *p = (u8)(*p + ret);
                mStateTimer = 6;
                if ((s16)(mStateStep - ret) < 0) {
                    ((daPly_c *)mGrabbedByActor)->DropActor();
                    (this)->BeThrown(0x10000, 0x10000, mAngle.y);
                    return 1;
                }
            }
        }
    }

    /* r19: the pRate launder keeps the dExtFrameCtrl_c base (+0x50) and
     * the speed field as separate adds, as the ROM has them. Typed stores
     * (a dExtFrameCtrl_c reference, a dExtAnmModel_c * local, a
     * dExtFrameCtrl_c * from the reference cast, both locals) fold them
     * into one offset, 0x11c -> 0x114. */
    if (mStateTimer != 0) {
        id = this->GetBodyModelID(param1 & 0xff, 0);
        model = (char *)mModels.mBodyModels[id];
        pRate = (int *)&(dExtFrameCtrl_c &)*(dExtAnmModel_c *)model;
        pRate = (int *)&((dExtFrameCtrl_c *)pRate)->speed;
        *pRate = 0x4000;
    } else {
        id = this->GetBodyModelID(param1 & 0xff, 0);
        model = (char *)mModels.mBodyModels[id];
        pRate = (int *)&(dExtFrameCtrl_c &)*(dExtAnmModel_c *)model;
        pRate = (int *)&((dExtFrameCtrl_c *)pRate)->speed;
        *pRate = 0x1000;
    }
    AdvanceAnims();
    return 1;
}

int daPly_c::St_Grabbed_Init() {
    DropHeldObj();
    mdCcAcPos_c.flags |= 2;
    mIsBodyClsnEnabled = 0;
    mSkipGroundUpdate = 1;
    Sound::PlayCharVoice(mCharacter, 6, mCamSpacePos);
    this->SetAnim(0x71, 0, 0x1000, 0);
    mHideShadow = 1;
    mStateStep = 0;
    return 1;
}

void daPly_c::BeThrown(int a, int b, short c) {
    daPly_c *p = (daPly_c *)this;
    void *node;
    p->mPrevAngle.y = c;
    p->mHorzSpeed = a;
    p->mSpeed.y = b;
    node = p->mGrabbedByActor;
    if (node != 0) {
        if (IsPlayerActor((dActor_c *)node)) {
            Vector3 *src = &((dActor_c *)node)->mPos;
            Vector3 v;
            int ty;
            v.x = src->x;
            ty = src->y;
            v.y = ty;
            v.z = src->z;
            v.y = ty + 0x64000;
            func_02035860(&p->mMeshClsn, &v);
            p->mPrevPos.x = v.x;
            p->mPrevPos.y = v.y;
            p->mPrevPos.z = v.z;
        }
    }
    p->mGrabbedByActor = 0;
    p->ChangeState(data_ov002_021101cc);
}

int daPly_c::GrabbedBy(dActor_c *arg) {
    daPly_c *player = this;
    if (!IsPlayerActor(arg)) {
        if (this->IsVulnerable() == 0)
            return 0;
    }
    if (player->mGrabbedByActor != 0)
        return 0;
    player->mGrabbedByActor = arg;
    (this)->ChangeState(data_ov002_0211016c);
    return 1;
}

int daPly_c::KnockBack(int a1, int a2, int a3) {
    if (this->IsVulnerable() == 0)
        return 0;
    Sound::PlayCharVoice(this->mCharacter, 0x1d, this->mCamSpacePos);
    this->mPrevAngle.y = a3;
    this->mAngle.y = a3 + 0x8000;
    this->mHorzSpeed = a1;
    this->mSpeed.y = a2;
    this->mHurtDamage = 0;
    this->mStateStep = 4;
    this->mIsAirborne = 1;
    this->mLandSoundPlayed = 0;
    this->ChangeState(data_ov002_02110094);
    return 1;
}

void daPly_c::UpdateScaleAnim() {
    int s;
    u8 i;
    int j;

    s = mScaleAnimStep;
    if (s == 0)
        return;

    i = 0;
    j = 0;
    switch (mScaleAnimKind) {
    case 1:
        i = 2;
        j = 6;
    case 0:
        if (mScaleAnimTimer == 0) {
            if (s == 1)
                i++;
            if (ApproachLinear(mScale.y, data_ov002_020ff2c0[s - 1 + j], data_ov002_020ff230[i])) {
                if (mScaleAnimStep == 1 || mScaleAnimStep == 6) {
                    mScaleAnimTimer = 10;
                } else {
                    mScaleAnimStep++;
                }
            }
        } else if (mScaleAnimTimer == 1) {
            if (s == 1) {
                mScaleAnimStep++;
            } else {
                mScaleAnimStep = 0;
                mScaleAnimTimer = 0;
                if (mIsMega) {
                    mScale.x = 0x3000;
                    mScale.y = 0x3000;
                    mScale.z = 0x3000;
                    return;
                }
            }
        }
        mScale.z = (0x1000 - mScale.y) / 2 + 0x1000;
        mScale.x = mScale.z;
        return;
    case 2:
        if (ApproachLinear(mScale.y, 0x3000, 0x200)) {
            mScaleAnimStep = 0;
        }
        mScale.z = mScale.y;
        mScale.x = mScale.z;
        return;
    case 3:
        if (ApproachLinear(mScale.y, 0x1000, 0x200)) {
            mScaleAnimStep = 0;
        }
        mScale.z = mScale.y;
        mScale.x = mScale.z;
        return;
    }
}

void daPly_c::StartScaleAnim(unsigned char kind) {
    mScaleAnimStep = 1;
    mScaleAnimTimer = 0;
    mScaleAnimKind = kind;
}

void daPly_c::SetTongueAttackClsn() {
    Vector3 backup;
    Vector3 jointPos;
    Vector3 dir;
    Vector3 scaled;
    int model;
    Matrix4x3 *m;
    int b;
    backup = mPos;
    b = this->mUseAltBodyModel;
    m = &mModels.mHeadModels[(b << 2) + 3]->data.transforms[3];
    model = this->GetBodyModelID(param1 & 0xff, 0);
    MTX_MultVec43(&m->t, &mModels.mBodyModels[model]->mat4x3, &jointPos);
    Vec3_MulScalar(&scaled, &jointPos, 0x8000);
    mPos = scaled;
    dir.x = 0;
    dir.z = 0;
    dir.y = -0x32000;
    if (IsVsMode()) {
        SetAttackClsn(&dir, 0x46000, 0x96000, 0x8000, 0);
    } else {
        SetAttackClsn(&dir, 0x32000, 0x64000, 0x8000, 0);
    }
    mPos = backup;
}

void daPly_c::SetStomachSlideAttackClsn() {
    Vector3 v;
    int r2, r3;
    unsigned int a5;
    if (IsVsMode()) {
        v.z = 0xa0000;
        v.x = 0;
        r2 = 0x78000;
        v.y = 0;
        v.z = 0x78000;
        r3 = 0x50000;
    } else if (mIsMega == 0) {
        r2 = 0x78000;
        v.z = 0x78000;
        r3 = 0x50000;
        v.x = 0;
        v.y = 0;
        r2 = r3;
        if (param1 == 2) {
            v.z = 0xa0000;
            r2 = 0x78000;
        }
    } else {
        v.x = 0;
        v.y = -0x40000;
        v.z = 0x80000;
        r3 = 0x100000;
        r2 = 0xc0000;
    }
    a5 = 0x1400;
    if (param1 == 3)
        a5 = 0x400;
    SetAttackClsn(&v, r2, r3, a5, 0);
}

void daPly_c::SetSlideKickAttackClsn() {
    Vector3 v;
    int r2, r3;
    if (IsVsMode()) {
        v.z = 0xa0000;
        v.x = 0;
        r2 = 0x78000;
        v.y = 0;
        v.z = 0x78000;
        r3 = 0x50000;
    } else if (mIsMega == 0) {
        r2 = 0x78000;
        v.z = 0x78000;
        r3 = 0x50000;
        v.x = 0;
        v.y = 0;
        r2 = r3;
        if (param1 == 2) {
            v.z = 0xa0000;
            r2 = 0x78000;
        }
    } else {
        v.x = 0;
        v.y = -0x40000;
        v.z = 0x80000;
        r3 = 0x100000;
        r2 = 0xc0000;
    }
    SetAttackClsn(&v, r2, r3, 0x200, 0);
}

void daPly_c::SetSweepKickAttackClsn() {
    Vector3 v;
    int r2, r3;
    if (IsVsMode()) {
        v.z = 0xa0000;
        v.x = 0;
        r2 = 0x78000;
        v.y = 0;
        v.z = 0x78000;
        r3 = 0x50000;
    } else if (mIsMega == 0) {
        r2 = 0x78000;
        v.z = 0x78000;
        r3 = 0x50000;
        v.x = 0;
        v.y = 0;
        r2 = r3;
        if (param1 == 2) {
            v.z = 0xa0000;
            r2 = 0x78000;
        }
    } else {
        v.x = 0;
        v.y = -0x40000;
        v.z = 0x80000;
        r3 = 0x100000;
        r2 = 0xc0000;
    }
    SetAttackClsn(&v, r2, r3, 0x100, 0);
}

void daPly_c::SetGroundPoundAttackClsn() {
    Vector3 v;
    if (IsVsMode()) {
        int r2 = 0x82000;
        v.x = 0;
        v.y = -0x32000;
        v.z = 0;
        if (param1 == 2)
            r2 = 0xc8000;
        SetAttackClsn(&v, r2, 0x5a000, 0x20, 0);
    } else if (mIsMega == 0) {
        v.x = 0;
        v.y = -0x32000;
        v.z = 0;
        SetAttackClsn(&v, 0x32000, 0x5a000, 0x20, 0);
    } else {
        v.x = 0;
        v.y = -0x40000;
        v.z = 0;
        SetAttackClsn(&v, 0xc0000, 0x80000, 0x20, 0);
    }
}

void daPly_c::SetKickAttackClsn() {
    Vector3 v;
    int r2, r3;
    if (IsVsMode()) {
        v.z = 0x8c000;
        v.x = 0;
        v.y = 0xa000;
        v.z = 0x64000;
        r3 = 0xbe000;
        r2 = 0x78000;
    } else if (mIsMega == 0) {
        v.x = 0;
        v.y = 0xa000;
        v.z = 0x64000;
        r2 = 0x50000;
        r3 = 0xbe000;
        if (param1 == 2) {
            v.z = 0x8c000;
            r2 = 0x78000;
        }
    } else {
        v.x = 0;
        v.y = 0x40000;
        v.z = 0xd0000;
        r3 = 0x200000;
        r2 = 0x90000;
    }
    SetAttackClsn(&v, r2, r3, 0x80, 0xc0);
}

void daPly_c::SetSecondPunchAttackClsn() {
    Vector3 v;
    int r2, r3;
    if (IsVsMode()) {
        v.z = 0x78000;
        v.x = 0;
        v.y = 0xa000;
        v.z = 0x5a000;
        r3 = 0x82000;
        r2 = 0x64000;
    } else if (mIsMega == 0) {
        v.x = 0;
        v.y = 0xa000;
        v.z = 0x5a000;
        r2 = 0x46000;
        r3 = 0x82000;
        if (param1 == 2) {
            v.z = 0x78000;
            r2 = 0x64000;
        }
    } else {
        v.x = 0;
        v.y = 0x40000;
        v.z = 0xe0000;
        r3 = 0x140000;
        r2 = 0xa0000;
    }
    SetAttackClsn(&v, r2, r3, 0x40, 0xc0);
}

void daPly_c::SetFirstPunchAttackClsn() {
    Vector3 v;
    int r2, r3;
    if (IsVsMode()) {
        v.x = 0;
        v.y = 0xa000;
        v.z = 0x50000;
        r3 = 0x6e000;
        r2 = 0x5a000;
    } else if (mIsMega == 0) {
        v.x = 0;
        v.y = 0xa000;
        v.z = 0x50000;
        r2 = 0x3c000;
        r3 = 0x46000;
        if (param1 == 2) {
            v.z = 0x6e000;
            r2 = 0x5a000;
        }
    } else {
        v.x = 0;
        v.y = 0x40000;
        v.z = 0xc0000;
        r3 = 0x100000;
        r2 = 0x80000;
    }
    SetAttackClsn(&v, r2, r3, 0x40, 0xc0);
}

void daPly_c::SetGrabAttackClsn() {
    Vector3 v;
    int r2, r3;
    if (mIsMega == 0) {
        v.x = 0;
        v.y = 0xa000;
        v.z = 0x3c000;
        r3 = 0x46000;
        r2 = 0x28000;
    } else {
        v.x = 0;
        v.y = 0x40000;
        v.z = 0xc0000;
        r3 = 0x100000;
        r2 = 0x80000;
    }
    SetAttackClsn(&v, r2, r3, 0x1000, 0);
}

void daPly_c::SetFireBreathAttackClsn() {
    Vector3 v;
    int r2, r3;
    if (this->mIsMega == 0) {
        if (this->mStateTimer & 1) {
            r3 = 0x28000;
            v.x = 0;
            v.y = 0x28000;
            v.z = 0x87000;
            r2 = 0x3c000;
        } else {
            r3 = 0x50000;
            v.x = 0;
            v.y = 0x28000;
            v.z = 0x10e000;
            r2 = 0x50000;
        }
    } else {
        r2 = 0x80000;
        if (this->mStateTimer & 1) {
            v.x = 0;
            v.y = 0x80000;
            v.z = 0xc0000;
            r3 = 0x80000;
        } else {
            v.x = 0;
            v.y = 0x80000;
            v.z = 0x1c0000;
            r3 = 0x100000;
        }
    }
    this->SetAttackClsn(&v, r2, r3, 0x40000, 0);
}

/* The attack collision's offset, reach and height. pos is a const Vector3 *: it
   goes straight to dCcAcPos_c::Init, whose ROM symbol mangles that
   parameter as RK7Vector3, a const Vector3 &. Eleven callers in this file each used to spell it void *. */
void daPly_c::SetAttackClsn(const Vector3 *pos, fx32 reach, fx32 height, u32 flags, u32 a6) {
    int megaFlag = mIsMega ? 0x10 : 0;
    mAttackClsn.Init(this, *pos, reach, height, flags | 2 | megaFlag, a6);
}

int daPly_c::St_SlideKick_Main() {
    extern u16 data_0209f49e[];
    PlaySlideSoundAndDust();
    if (mIsAirborne == 0) {
        mIsSlidingOnGround = 1;
        UpdateSliding(0x4000);
        DeflectSlideOffWall();
    }

    if (mHorzSpeed == 0) {
        if (this->FinishedAnim() != 0) {
            if (this->IsAnim(0x67) != 0) {
                this->SetAnim(0x66, 0x40000000, 0x1000, 0);
            } else {
                mPrevAngle.y = mAngle.y;
                mStateStep = 1;
                this->ChangeState(data_ov002_021104e4);
            }
        }
    } else {
        if (SnapToSlideGround() != 0) {
            if (mStateWork == 0) {
                if (mPrevVertSpeed < 0) {
                    u16 bit = mStateFlags & 1;
                    if (bit == 0) {
                        int t = -mPrevVertSpeed;
                        if (t > 0x14000)
                            t = 0x14000;
                        mSpeed.y = t;
                        mStateWork = 1;
                    }
                }
            }

            {
                u16 r1 = data_0209f498[gActivePlayerSlot].pressed;
                if ((r1 & 1) || (r1 & 2)) {
                    if (mSlideType == 0) {
                        this->ChangeState(data_ov002_021101fc);
                    }
                }
            }
            mStateStep = 0;
        } else {
            mStateStep++;
            if (mStateStep > 0x1e && mPos.y - mGroundY > 0x64000)
                this->ChangeState(data_ov002_021101b4);
        }

        {
            dExtFrameCtrl_c &anim = *mModels.mBodyModels[GetBodyModelID(param1 & 0xff, 0)];
            u32 w = anim.currFrame;
            if ((u16)(w >> 12) >= 4) {
                SetSlideKickAttackClsn();
                mAttackClsn.Clear();
                mAttackClsn.Update();
            }
        }
    }

    AdvanceAnims();
    mPrevVertSpeed = mSpeed.y;
    return 1;
}

int daPly_c::St_SlideKick_Init() {
    extern LevelRng data_ov002_0210e160;
    Sound::PlayBank0(0x11, mCamSpacePos);
    unsigned int r = RandomIntInternal(&data_ov002_0210e160.value);
    Sound::PlayCharVoice(mCharacter, data_ov002_020ff130[(r >> 4) & 1], mCamSpacePos);
    this->SetAnim(0x67, 0x40000000, 0x1000, 0);
    int *yv = &mHorzSpeed;
    mSpeed.y = 0x14000;
    yv[0] += 0xf000;
    if (mHorzSpeed > 0x28000) mHorzSpeed = 0x28000;
    mStateWork = 0;
    mIsSlidingOnGround = 0;
    mIsAirborne = 1;
    mLandSoundPlayed = 0;
    return 1;
}

int daPly_c::St_SweepKick_Main() {
    extern unsigned short data_0209f49e[];
    if (data_0209f498[gActivePlayerSlot].pressed & 2)
        this->ChangeState(data_ov002_0211019c);
    UpdatePunchKickAttack(3);
    if (this->FinishedAnim()) {
        mStateStep = 1;
        this->ChangeState(data_ov002_021104e4);
    }
    AdvanceAnims();
    return 1;
}

int daPly_c::St_SweepKick_Init() {
    this->SetAnim(0x68, 0x40000000, 0x1000, 0);
    mHorzSpeed = 0;
    mAttackClashed = 0;
    Sound::PlayCharVoice(mCharacter, 0xa, mCamSpacePos);
    return 1;
}

#define ADDR(p) ((int *)(p))

/* Super Mario 64's update_air_with_turn (mario_actions_airborne.c), as
 * act_butt_slide_air calls it: forward speed approaches 0 by 0.35, the stick
 * adds 1.5 * cos(stick yaw - move yaw) * magnitude to it and turns the move
 * yaw by 512 * sin(...) * magnitude, then speed above 48 loses 1 and the
 * reverse-speed check gains 2 (its -16.0f is compared against the unscaled
 * fixed-point speed). */
void daPly_c::UpdateAirWithTurn() {
    extern char data_0209f4a0[];
    ApproachLinear(mHorzSpeed, 0, 0x599);

    {
        int tblval = data_0209f498[gActivePlayerSlot].mag;
        if (tblval != 0) {
            short diff = (short)(mDesiredAngleY - mPrevAngle.y);
            int idx2 = ((unsigned short)diff >> 4) * 2;
            int r1 = func_01ffa344(0x48400000, (unsigned short)diff >> 4);
            int sinv = FX_SinCosTable_[idx2 + 1];
            int scaled = FX_MUL(sinv, 0x1800);
            int combined = FX_MUL(scaled, tblval);
            ApproachLinear(mHorzSpeed, r1, combined);

            {
                short *p94 = (short *)ADDR(&mPrevAngle.y);
                int cosv = FX_SinCosTable_[idx2];
                int tblval2 = data_0209f498[gActivePlayerSlot].mag;
                int scaled2 = FX_MUL(cosv, 0x200);
                int combined2 = FX_MUL(scaled2, tblval2);
                *p94 = (short)(*p94 + combined2);
            }
        }
    }

    {
        short cur = mPrevAngle.y;
        int ad = AngleDiff(cur, mAngle.y);
        short target = cur;
        if (ad >= 0x4000)
            target = (short)(mPrevAngle.y + 0x8000);
        ApproachAngle(&mAngle.y, target, 8, 0x4000, 0x10);
    }

    if (func_01ff99a4(func_01ffa4bc(mHorzSpeed), 0x48400000) != 0) {
        *ADDR(&mHorzSpeed) -= 0x1000;
    }

    if (func_01ff98f4(func_01ffa4bc(mHorzSpeed), -0x3e800000) != 0) {
        *ADDR(&mHorzSpeed) += 0x2000;
    }
}

#undef ADDR

int daPly_c::St_ButtSlide_Main() {
    extern u16 data_0209f49e[];
    switch (mStatePhase) {
    case 0:
        PlaySlideSoundAndDust();
        if (mIsAirborne == 0) {
            mIsSlidingOnGround = 1;
            UpdateSliding(0x4000);
            DeflectSlideOffWall();
        }
        if (mHorzSpeed == 0) {
            if (mSlideType == 0) {
                mStatePhase = 2;
                mStateWork = 0;
                break;
            }
            (this->mSlideStoppedTimer)++;
            if (mSlideStoppedTimer >= 30) {
                mStatePhase = 2;
                mStateWork = 0;
                break;
            }
        } else {
            mSlideStoppedTimer = 0;
        }
        if (SnapToSlideGround() != 0) {
            if ((data_0209f498[gActivePlayerSlot].pressed & 2) != 0 && mStateWaitTimer == 0) {
                mJumpComboStage = 0;
                this->ChangeState(data_ov002_0211019c);
                return 1;
            }
            mLoopingSoundHandle = func_0201226c(mLoopingSoundHandle, 0, mGroundSoundType + 0xe2,
                                                &mCamSpacePos, mHorzSpeed, 0);
        } else {
            mStateStep = 0;
            mStatePhase = 1;
            mStateWork = 0;
            if ((mStateArg | mSlideType) != 0)
                mSpeed.y = 0x15000;
            PlayJumpSound(0);
            mIsAirborne = 1;
            mLandSoundPlayed = 0;
            break;
        }
        TiltToFloor(0);
        TiltBodyButtSlide();
        break;
    case 1:
        mAngle.z = 0;
        mAngle.x = mAngle.z;
        if (mIsAirborne == 0) {
            if (mLandSoundPlayed == 0) {
                mLandSoundPlayed = 1;
                Sound::PlayBank0(mGroundSoundType + 0x50, mCamSpacePos);
            }
            if (mStateWork == 0 && mFloorNormal.y >= 0xfc1) {
                mSpeed.y = -mPrevVertSpeed / 2;
                (this->mStateWork)++;
            } else {
                mStatePhase = 0;
                mSpeed.y = 0;
                break;
            }
        } else {
            UpdateAirWithTurn();
        }
        (this->mStateStep)++;
        if (mStateStep > 0x1e && mPos.y - mGroundY > 0x1f4000) {
            this->ChangeState(data_ov002_021101b4);
            return 1;
        }
        break;
    case 2:
        mAngle.z = 0;
        mAngle.x = mAngle.z;
        if (mStateWork == 0) {
            this->SetAnim(0x42, 0x40000000, 0x1000, 0);
            mPrevAngle.y = mAngle.y;
            mStateWork = 1;
        } else if (this->FinishedAnim() != 0) {
            this->ChangeState(data_ov002_0211013c);
        }
        break;
    }

    mPrevVertSpeed = mSpeed.y;
    AdvanceAnims();
    mStateArg = mSlideType;
    return 1;
}

int daPly_c::St_ButtSlide_Init() {
    extern dCamera_c *gCamera;
    this->SetAnim(0x41, 0x40000000, 0x1000, 0);
    mStateStep = 0;
    if (mSlideType) {
        gCamera->SetSlideState(mPlayerNo);
    }
    mStatePhase = 0;
    mStateArg = mSlideType;
    mStateWaitTimer = 6;
    mIsSlidingOnGround = 0;
    return 1;
}

void daPly_c::TiltBodyButtSlide() {
    s16 spineRotY = 0, spineRotZ = 0;
    s16 stickX, stickY;

    if (mHorzSpeed != 0) {
        stickX = data_0209f498[gActivePlayerSlot].nx;
        stickY = data_0209f498[gActivePlayerSlot].ny;
        spineRotY = (s16)FX_MUL(stickX, 0xaab);
        spineRotZ = (s16)FX_MUL(-stickY, 0x1555);
    }

    if (AngleDiff(mAngle.y, mPrevAngle.y) >= 0x4000) {
        spineRotY = (s16)(-spineRotY);
        spineRotZ = (s16)(-spineRotZ);
    }

    ApproachAngle(&mSpineRot[1], spineRotY, 8, 0x200, 0x20);
    ApproachAngle(&mSpineRot[2], spineRotZ, 8, 0x200, 0x20);
}

int daPly_c::St_StomachSlide_Main() {
    extern u16 data_0209f49e[];
    /* Raw on purpose: data_0209ee90 (untyped arm9 .bss, 8 TUs) has no recovered layout. */
    extern u8 data_0209ee90;
    dActor_c *light0 = mHeldObj;
    if (light0 != 0) {
        u32 *p = &light0->mFlags;
        *p |= 0x4000;
    }

    switch (mStatePhase) {
    case 0:
        PlaySlideSoundAndDust();
        if (mIsAirborne == 0) {
            mIsSlidingOnGround = 1;
            if (this->IsState(data_ov002_021105bc) && mHeldObj != 0) {
                mHorzSpeed = 0;
            } else {
                {
                    u32 arg = 0x4000;
                    if (mSlideType == 0)
                        arg = 0x8000;
                    UpdateSliding(arg);
                }
                DeflectSlideOffWall();
                if (this->IsState(data_ov002_021105bc) && (u16)(mStateFlags & 1)) {
                    BeginSliding(2);
                }
            }
        }
        if (mHorzSpeed == 0) {
            if (mSlideType == 0) {
                mStateStep = 0;
                mStatePhase = 2;
                break;
            }
            {
                {
                    u8 *p = &mSlideStoppedTimer;
                    *p = (u8)(*p + 1);
                }
            }
            if (mSlideStoppedTimer >= 30) {
                mStateStep = 0;
                mStatePhase = 2;
                break;
            }
        } else {
            mSlideStoppedTimer = 0;
        }

        if (SnapToSlideGround()) {
            if (TryEnterBigFallLanding()) {
                return 1;
            }
            if (this->IsAnim(0x40) && this->FinishedAnim()) {
                this->SetAnim(0x43, 0x40000000, 0x1000, 0);
            }
            {
                u16 flags = data_0209f498[gActivePlayerSlot].pressed;
                if ((flags & 1) || (flags & 2)) {
                    if (!(u16)(mStateFlags & 1)) {
                        this->ChangeState(data_ov002_021101fc);
                    }
                }
            }
            TiltToFloor(0);
        } else {
            if (this->IsState(data_ov002_0211031c)) {
                mStatePhase = 1;
                mStateStep = 0;
                if (*(int*)((char*)&data_0209ee90 + 0x244) != 0) {
                    if ((mStateArg | mSlideType) != 0) {
                        mSpeed.y = 0x15000;
                    }
                }
                PlayJumpSound(0);
                this->SetAnim(0x54, 0x40000000, 0x1000, 0);
            }
        }
        SetStomachSlideAttackClsn();
        mAttackClsn.Clear();
        mAttackClsn.Update();
        break;

    case 1:
        SetStomachSlideAttackClsn();
        mAttackClsn.Clear();
        mAttackClsn.Update();
        if (mIsAirborne == 0) {
            mStatePhase = 0;
            mSpeed.y = 0;
            mStateStep = 0;
            this->SetAnim(0x43, 0x40000000, 0x1000, 0);
            break;
        }
        UpdateAirWithTurn();
        {
            u8 *p = &mStateStep;
            *p = (u8)(*p + 1);
        }
        if (mStateStep <= 0x1e)
            break;
        if (mPos.y - mGroundY <= 0x1f4000)
            break;
        this->ChangeState(data_ov002_021101b4);
        return 1;

    case 2:
        mAngle.z = 0;
        mAngle.x = mAngle.z;
        if (mStateStep == 0) {
            dActor_c *light = mHeldObj;
            if (IsHoldingObject(this)) {
                u32 animId = 0x18;
                if (IsFlagSet(light, 0x8000)) {
                    animId = 0x8b;
                    if (param1 == 2) {
                        if (IsActorID(light, 0xce)) {
                            animId = 0x18;
                        }
                    }
                }
                this->SetAnim(animId, 0x40000000, 0x1000, 0);
            } else {
                this->SetAnim(0x3e, 0x40000000, 0x1000, 0);
            }
            mPrevAngle.y = mAngle.y;
            {
                u8 *p = &mStateStep;
                *p = (u8)(*p + 1);
            }
            break;
        }
        if (this->FinishedAnim()) {
            if (TryEnterCrazedCrateState(mHeldObj)) {
                return 1;
            }
            this->ChangeState(data_ov002_0211013c);
        }
        break;
    }

    if (mIsAirborne != 0) {
        s16 v = cstd::atan2(mHorzSpeed >> 8, mSpeed.y >> 8) - 0x4000;
        if (v < 0) v = 0;
        if (v >= 0x2aaa) v = 0x2aaa;
        ApproachLinear2(mAngle.x, v, 0x200);
    }
    AdvanceAnims();
    mStateArg = mSlideType;
    return 1;
}

int daPly_c::St_StomachSlide_Init() {
    extern dCamera_c *gCamera;
    this->SetAnim(0x40, 0x40000000, 0x1000, 0);
    mStateStep = 0;
    if (mSlideType) {
        gCamera->SetSlideState(mPlayerNo);
    }
    mStateWork = 0;
    mStatePhase = 0;
    mSlideStoppedTimer = 0;
    mStateArg = mSlideType;
    mIsSlidingOnGround = 0;
    return 1;
}

int daPly_c::St_Dive_Init() {
    extern LevelRng data_ov002_0210e160;
    Sound::PlayBank0(0x11, mCamSpacePos);
    unsigned int r = RandomIntInternal(&data_ov002_0210e160.value);
    Sound::PlayCharVoice(mCharacter, data_ov002_020ff100[(r >> 4) & 1], mCamSpacePos);
    this->SetAnim(0x40, 0x40000000, 0x1000, 0);
    mStateStep = 0;
    int *yv = &mHorzSpeed;
    mSpeed.y = 0x1e000;
    yv[0] += 0xf000;
    if (mHorzSpeed > 0x28000) mHorzSpeed = 0x28000;
    mIsAirborne = 1;
    mLandSoundPlayed = 0;
    mStateWork = 0;
    mStatePhase = 0;
    mSlideStoppedTimer = 0;
    mIsSlidingOnGround = 0;
    mStateArg = mSlideType;
    return 1;
}

extern "C" {
extern daPly_c::State data_ov002_021105bc;
}

int daPly_c::IsDiving() {

    return this->IsState(data_ov002_021105bc) != 0;
}

int daPly_c::LostGrabbedObject() {
    return ((this))->IsAnim(0x18) || ((this))->IsAnim(0x8b);
}

int daPly_c::IsFrontSliding() {
    return ((this))->IsAnim(0x43) || ((this))->IsAnim(0x40);
}

int daPly_c::DeflectSlideOffWall() {
    int atan;

    if (!(mClsnFlags & 2))
        return 0;

    atan = cstd::atan2(mWallNormal.x, mWallNormal.z);
    if (AngleDiff(atan, mPrevAngle.y) < 0x6000)
        return 0;

    if (FloorIsSlippery() != 0) {
        mHorzSpeed = FX_MUL(mHorzSpeed, 0xe66);
        if (mHorzSpeed < 0x4000)
            mHorzSpeed = 0x4000;
        mPrevAngle.y = atan - (s16)(mPrevAngle.y - atan) + 0x8000;
    }
    return 0;
}

int daPly_c::St_PunchKick_Main() {
    extern u16 data_0209f49e[];
    extern s16 data_0209f4a0[];
    u16 st = mStateTimer;

    if (st != 0) {
        if (st == 1) {
            StartPunchKickStep();
        }
    } else {
        if (mPunchKickCooldown == 0) {
            u8 idx = gActivePlayerSlot;
            u16 flags = data_0209f498[idx].pressed;
            if ((flags & 1) != 0 && mPunchKickStep < 2) {
                mPunchKickStep++;
                this->St_PunchKick_Init();
                return 1;
            }
        }

        UpdatePunchKickAttack(mPunchKickStep);

        if (mIsAirborne == 0) {
            if (mPunchKickStep == 2 && mStatePhase == 0) {
                mStatePhase = 1;
                if (CheckFallDamage() != 0)
                    return 1;
            }

            ApproachLinear(mHorzSpeed, 0, 0x800);
            PlayLandingSoundOnce();

            if (ShouldBeginSliding() != 0) {
                BeginSliding(3);
                return 1;
            }

            if (this->FinishedAnim() || mPunchKickStep == 2) {
                this->ChangeState(data_ov002_0211013c);
                mPunchKickCooldown = 16;

                if (mPunchKickStep != 2)
                    mHorzSpeed = 0;

                if (mPrevAngle.y != mAngle.y) {
                    mHorzSpeed = 0;
                    mPrevAngle.y = mAngle.y;
                }

                {
                    u8 idx2 = gActivePlayerSlot;
                    s16 val = data_0209f498[idx2].mag;
                    if (val == 0 && mPunchKickStep == 2) {
                        this->SetAnim(0x52, 0x40000000, 0x1000, 0);
                        mPrevAngle.y = mAngle.y;
                        mHorzSpeed = 0;
                    }
                }

                if (mPunchKickStep == 2 && mIsInShallowWater == 0)
                    SpawnMegaLandingPuff();
            }
        }
    }

    AdvanceAnims();
    return 1;
}

/* St_PunchKick_Main: starts the current step mPunchKickStep (a held 0x2 button forces the kick,
 * step 2): anim data_ov002_0210a5c0[step] from frame 0, the step's cooldown, the kick's hop
 * (speed.y 0x20000 airborne or button held, else 0xc000), a voice and a swing sound (0xd5 for
 * Mega, 7 for punches, 8 for the kick). */
void daPly_c::StartPunchKickStep() {
    extern u16 data_0209f49c[];
    extern LevelRng data_ov002_0210e160;
    int model;
    u32 r;
    int idx;
    if (data_0209f498[gActivePlayerSlot].held & 2) {
        mPunchKickStep = 2;
    }
    SetAnim(data_ov002_0210a5c0[mPunchKickStep], 0x40000000, 0x1000, 0);
    model = GetBodyModelID(param1 & 0xff, 0);
    dExtFrameCtrl_c *ctrl = &(dExtFrameCtrl_c &)*mModels.mBodyModels[model];
    if ((this && this) && this) {
    }
    ctrl->currFrame = 0;
    mPunchKickCooldown = data_ov002_02109dbc[mPunchKickStep];
    if ((mPunchKickStep) == 2) {
        if (((data_0209f498[gActivePlayerSlot].held & 2) != 0) || ((mIsAirborne) != 0)) {
            mSpeed.y = 0x20000;
            mVertAccel = -0x4000;
        } else {
            mSpeed.y = 0xc000;
            mVertAccel = -0x1800;
        }
        mIsAirborne = 1;
        mLandSoundPlayed = 0;
    }
    idx = mPunchKickStep;
    if (idx != 2) {
        r = RandomIntInternal(&data_ov002_0210e160.value);
        idx = (idx + (r >> 4)) & 1;
    }
    Sound::PlayCharVoice(mCharacter, data_ov002_020ff194[idx], mCamSpacePos);
    if ((mIsMega) != 0) {
        Sound::PlayBank0(0xd5, mCamSpacePos);
        return;
    }
    if ((mPunchKickStep) != 2) {
        Sound::PlayBank0(7, mCamSpacePos);
    } else {
        Sound::PlayBank0(8, mCamSpacePos);
    }
}

int daPly_c::St_PunchKick_Init() {
    mPeakY = mPos.y;
    mAttackClashed = 0;
    mStateTimer = 2;
    mStatePhase = 0;
    if (mPunchKickStep == 2 || this->IsCollectingCap())
        return 1;
    if (mIsMega == 0) {
        SetGrabAttackClsn();
        mAttackClsn.Clear();
        mAttackClsn.Update();
    } else {
        mAttackClsn.Clear();
    }
  return 1;
}

int daPly_c::TryEnterDizzyStarsState() {
    if (mIsAirborne)
        return 0;
    if (IsVulnerable() == 0)
        return 0;
    if (mIsMetal)
        return 0;
    if (mdCcAcPos_c.otherOwner == 0)
        return 0;
    if (mdCcAcPos_c.hitFlags & 0x10000) {
        return ChangeState(data_ov002_0211034c) != 0;
    }
    return 0;
}

/* In the ground pound's falling and impact phase (St_GroundPound_Main's
 * mStateStep 0), not the spin-up or the recovery. */
int daPly_c::IsGroundPounding() {
    if (!IsState(data_ov002_021105a4))
        return 0;
    if (mStateStep == 0)
        return 1;
    return 0;
}

void daPly_c::func_ov002_020dd8f4() {
    ChangeState(data_ov002_021101b4);
}

/* St_GroundPound_Main, VS only: every other player on a climb (mClimbClsn set) within 0x12c000
 * horizontally of the pound is dropped into St_Fall. */
void daPly_c::KnockOffClimbingPlayers() {
    int i;
    Vector3 v;
    if (!IsVsMode())
        return;
    for (i = 0; i < gNumPlayers; i++) {
        daPly_c *player = gPlayers[i];
        int *p;
        if (player == 0)
            continue;
        if (player->mClimbClsn == 0)
            continue;
        p = &player->mPos.x;
        v.x = p[0];
        v.y = p[1];
        v.z = p[2];
        v.y = mPos.y;
        if (Vec3_Dist(&mPos, &v) >= 0x12c000)
            continue;
        player->func_ov002_020dd8f4();
    }
}

// daPly_c::St_GroundPound_Cleanup - clear flag bit 0x20 in the u32 at this+0x2ec, return 1.
int daPly_c::St_GroundPound_Cleanup() {
    mdCcAcPos_c.flags &= ~0x20;
    return 1;
}

/* Ground pound, per frame. mStateStep is read SIGNED and acts as a three-way
 * selector: positive counts down the spin-up animations, 0 is the falling and
 * impact phase, and negative (0xff, set on impact) is the recovery. The impact
 * branch picks one of three particle sets by cap state and character, shakes
 * the camera, and skips the upper particles in shallow water.
 */

int daPly_c::St_GroundPound_Main() {
    extern dCamera_c *gCamera;
    extern char data_0209f4a0[];
    s8 timer = mStateStep;
    if (timer > 0) {
        mSpeed.y = 0;
        if (mStateStep == 2)
            mSpeed.y = 0xa000;
        if (FinishedAnim() != 0) {
            mStateStep -= 1;
            if (mStateStep != 0) {
                u32 anim = 0x3c;
                if (mIsMega != 0) anim = 0xa2;
                this->SetAnim(anim, 0x40000000, 0x1000, 0);
            } else {
                u32 anim = 0x3d;
                if (mIsMega != 0) anim = 0xa1;
                this->SetAnim(anim, 0x40000000, 0x1000, 0);
                mSpeed.y = -0x32000;
                Sound::PlayCharVoice(mCharacter, 0x15, mCamSpacePos);
                mPeakY = mPos.y;
            }
        }
    } else if (timer == 0) {
        u16 st;
        ((BgChEvt *)&mMeshClsn)->NotifyFloorGroundPounded(this);
        st = mStateTimer;
        if (st != 0) {
            if (st == 1) {
                PlayLandingSoundOnce();
                this->SetAnim(0x42, 0x40000000, 0x1000, 0);
                mStateStep = 0xff;
                *&mdCcAcPos_c.flags &= ~0x20;
            }
            {
                u16 f = mStateFlags & 1;
                if (f != 0) {
                    BeginSliding(1);
                    return 1;
                }
            }
        } else {
            if (mIsAirborne == 0) {
                if (CheckFallDamage() == 2)
                    return 1;
                KnockOffClimbingPlayers();
                if (mIsMega != 0) {
                    Sound::PlayBank0(0xd3, mCamSpacePos);
                } else {
                    Sound::PlayBank0((u32)mGroundSoundType + 0x90, mCamSpacePos);
                }
                {
                    Vector3 v;
                    int x = mPos.x;
                    v.x = x;
                    v.y = mPos.y;
                    int z = mPos.z;
                    v.z = z;
                    if (mIsMega != 0) {
                        int yy = mPos.y + 0x14000;
                        v.y = yy;
                        Particle::System::NewSimple(kPtclMegaGroundPoundA, x, yy, z);
                        Particle::System::NewSimple(kPtclMegaGroundPoundB, v.x, v.y, v.z);
                        if (mIsInShallowWater == 0) {
                            Particle::System::NewSimple(kPtclMegaGroundPoundDryA, v.x, v.y, v.z);
                            int y2 = mPos.y + 0x3c000;
                            int xx = v.x;
                            int zz = v.z;
                            v.y = y2;
                            Particle::System::NewSimple(kPtclMegaGroundPoundDryB, xx, y2, zz);
                        }
                    } else if (param1 != 2) {
                        int yy = mPos.y + 0xa000;
                        v.y = yy;
                        Particle::System::NewSimple(kPtclGroundPound, x, yy, z);
                        if (mIsInShallowWater == 0) {
                            int y2 = mPos.y + 0x3c000;
                            int xx = v.x;
                            int zz = v.z;
                            v.y = y2;
                            Particle::System::NewSimple(kPtclGroundPoundDryA, xx, y2, zz);
                            Particle::System::NewSimple(kPtclGroundPoundDryB, v.x, v.y, v.z);
                        }
                    } else {
                        int yy = mPos.y + 0xa000;
                        v.y = yy;
                        Particle::System::NewSimple(kPtclWarioGroundPoundA, x, yy, z);
                        Particle::System::NewSimple(kPtclWarioGroundPoundB, v.x, v.y, v.z);
                        if (mIsInShallowWater == 0) {
                            int y2 = mPos.y + 0x32000;
                            int xx = v.x;
                            int zz = v.z;
                            v.y = y2;
                            Particle::System::NewSimple(kPtclWarioGroundPoundDryA, xx, y2, zz);
                            Particle::System::NewSimple(kPtclWarioGroundPoundDryB, v.x, v.y, v.z);
                        }
                    }
                }
                gCamera->ShakeFromPoint(&mPos, 0x578000);
                mStateTimer = 6;
            } else {
                SetGroundPoundAttackClsn();
                mAttackClsn.Clear();
                mAttackClsn.Update();
            }
        }
    } else {
        if (data_0209f498[gActivePlayerSlot].mag != 0 || FinishedAnim() != 0) {
            this->ChangeState(data_ov002_0211013c);
            return 1;
        }
        CheckGroundCancels(1);
    }
    AdvanceAnims();
    return 1;
}

int daPly_c::St_GroundPound_Init() {
  unsigned int anim;
  ReleaseHeldActor();
  mJumpComboStage = 0;
  mSpeed.y = 0;
  mHorzSpeed = 0;
  mPrevAngle.y = mAngle.y;
  anim=0x3b;
  if (mIsMega)
      anim = 0xa3;
  this->SetAnim(anim, 0x40000000, 0x1000, 0);
  mStateStep = 2;
  Sound::PlayBank0(6, mCamSpacePos);
  mdCcAcPos_c.flags |= 0x20;
  return 1;
}

int daPly_c::BeginAttack() {
    extern char data_0209f49c[];
    if (IsHoldingObject(this)) {
        ChangeState(data_ov002_021105d4);
        return 1;
    }
    if (param1 == 3 && mIsMega == 0) {
        ChangeState(data_ov002_02110034);
        return 1;
    }
    if (!(data_0209f498[gActivePlayerSlot].held & 2) && mIsMega == 0 &&
        (mHorzSpeed >= ScaleByCharFactor(0x20000) || IsState(data_ov002_021101e4) ||
         (IsState(data_ov002_0211019c) && mJumpComboStage == 2))) {
        if (mHorzSpeed < ScaleByCharFactor(0x24000))
            mHorzSpeed = ScaleByCharFactor(0x24000);
        return ChangeState(data_ov002_021105bc);
    }

    if (mIsAirborne != 0)
        mPunchKickStep = 2;
    else
        mPunchKickStep = 0;
    return ChangeState(data_ov002_02110574);
}

/* Being carried up a tornado. The player orbits mAttachedActor: the horizontal
 * offset is rotated by an ever-increasing mAngleYSpeed while mAttachOffsetY
 * climbs at mSpeed.y. Leaving happens at the tornado's own height limit
 * (+0xdc on it) or on a collision bit. A dBgCh_Gnd from 0x64000 above the
 * candidate position decides whether the player is placed there or clamped to
 * mGroundY.
 */
int daPly_c::St_TornadoSpin_Main() {
    Vector3 pos;
    Vector3 clsnPos;
    int dx = mPos.x - mAttachedActor->mPos.x;
    int dz = mPos.z - mAttachedActor->mPos.z;
    int sx = FX_MUL(dx, 0xf33);
    int sz = FX_MUL(dz, 0xf33);
    int spd = mSpeed.y;
    if (spd < 0) {
        mSpeed.y = 0x1000;
    } else if (spd < 0x3c000) {
        mSpeed.y += 0x1000;
    }
    mAttachOffsetY += mSpeed.y;
    if (mAttachOffsetY < 0)
        mAttachOffsetY = 0;
    /* The attached actor is the tornado: EnterTornado, the only way
       into this state, is called only by daTor_c with itself. */
    if (mAttachOffsetY > ((daTor_c *)mAttachedActor)->mdCcAc_c.height || (mClsnFlags & 4) != 0) {
        mStatePhase = 0;
        this->ChangeState(data_ov002_02110454);
        if (mSpeed.y < 0x14000)
            mSpeed.y = 0x14000;
        return 1;
    }
    if (mAngleYSpeed < 0x3000)
        mAngleYSpeed += 0x100;
    mAngle.y += mAngleYSpeed;
    {
        int v = mAngleYSpeed;
        if (v >= 0x1000) v = 0x1000;
        {
            int k = (u16)v >> 4;
            int sinv = FX_SinCosTable_[k * 2 + 1];
            int cosv = FX_SinCosTable_[k * 2];
            pos.x = FX_MUL(sz, cosv) + (mAttachedActor->mPos.x + FX_MUL(sx, sinv));
            pos.z = FX_MUL(sz, sinv) + (mAttachedActor->mPos.z - FX_MUL(sx, cosv));
            pos.y = mAttachOffsetY + mAttachedActor->mPos.y;
        }
    }
    dBgCh_Gnd rc;
    clsnPos = pos;
    clsnPos.y += 0x64000;
    rc.SetObjAndPos(clsnPos, this);
    if (rc.DetectClsn() != 0) {
        mPos.x = pos.x;
        mPos.y = pos.y;
        mPos.z = pos.z;
    } else {
        if (mPos.y >= mGroundY)
            mPos.y = pos.y;
        else
            mPos.y = mGroundY;
    }
    AdvanceAnims();
    return 1;
}

int daPly_c::St_TornadoSpin_Init() {
    extern dCamera_c *gCamera;
    ReleaseHeldActor();
    this->SetAnim(0x5f, 0, 0x1000, 0);
    mSpeed.y = 0;
    mVertAccel = 0;
    mIsAirborne = 1;
    mLandSoundPlayed = 0;
    gCamera->SetCarriedState(mPlayerNo);
    mAttachOffsetY = mPos.y - mAttachedActor->mPos.y;
    Sound::PlayCharVoice(mCharacter, 0x26, mCamSpacePos);
    return 1;
}

int daPly_c::IsTornadoSpinning() {
    return this->IsState(data_ov002_021102bc);
}

/* Caught by a tornado: unless under no-control, already spinning in one or in
 * the crazed-crate state, attach to it and enter St_TornadoSpin. */
int daPly_c::EnterTornado(dActor_c *tornado) {
    if (mIsNoControl != 0 || IsState(data_ov002_021102bc) || IsState(data_ov002_02110484))
        return 0;
    mAttachedActor = tornado;
    ChangeState(data_ov002_021102bc);
    return 1;
}

int daPly_c::St_Balloon_Cleanup() {
    EndBalloon();
    return 1;
}

/* Spring step of St_Balloon_Main's sway: r2 is the angular speed and r1 the angle; the speed is
 * damped by 0x20 beyond +-0x100, pulled back by 0x10 against the angle's sign, then added to the
 * angle. Called for the z roll with mAngleYSpeed and the x pitch with mAngleXSpeed. */
void daPly_c::UpdateBalloonWobble(short *r1, short *r2) {
    if (*r2 >= 0x100)
        *r2 -= 0x20;
    if (*r2 <= -0x100)
        *r2 += 0x20;
    if (*r1 < 0)
        *r2 += 0x10;
    else
        *r2 -= 0x10;
    *r1 = *r1 + *r2;
}

/* Balloon bounce sound: St_Balloon_Main calls it on a bounce; unless the mStateArg cooldown
 * (which St_Balloon_Main counts down) is still running it plays sound 0xbd at mCamSpacePos and
 * arms a 0x1e frame cooldown. */
void daPly_c::PlayBalloonBounceSound() {
    if (mStateArg)
        return;
    Sound::PlayBank0(0xbd, mCamSpacePos);
    mStateArg = 0x1e;
}

/* Balloon (wing-cap style) flight, per frame. Bails out to one of two states
 * when the balloon timer runs out or the global flag says so; otherwise the
 * A-button bit adds lift in one of two bands, a collision bit bounces the
 * player off a wall by reflecting mPrevAngle.y, and the pitch/roll pair is
 * driven from the turn rate.
 */
/* local extern: the call passes an untyped this, so it cannot use the header method. */

s32 daPly_c::St_Balloon_Main() {
    extern s16 data_0209f49e[];
    extern s16 data_0209f4a0[];
    if (mStateArg != 0) {
        mStateArg--;
    }
    mPeakY = mPos.y;
    mVertAccel = 0;
    mTerminalVelocity = -0xc000;
    ApproachLinear(mSpeed.y, -0x6000, 0x800);

    if (mBalloonTimer == 0) {
        EndBalloon();
        this->ChangeState(data_ov002_021101b4);
        return 1;
    }

    u16 flags = data_0209f498[gActivePlayerSlot].pressed;
    if (flags & 0x400) {
        EndBalloon();
        this->ChangeState(data_ov002_021105a4);
        return 1;
    }

    if ((flags & 2) && mStateWaitTimer == 0) {
        if (mStateTimer == 0) {
            mSpeed.y += 0xc000;
            if (mSpeed.y < 0xc000)
                mSpeed.y = 0xc000;
            if (mSpeed.y > 0x10000)
                mSpeed.y = 0x10000;
        } else {
            mSpeed.y += 0x6000;
            if (mSpeed.y < 0x6000)
                mSpeed.y = 0x6000;
            if (mSpeed.y > 0xc000)
                mSpeed.y = 0xc000;
        }
        Sound::PlayBank0(0xbe, mCamSpacePos);
        mStateTimer = 8;
    }

    if (mClsnFlags & 2) {
        s16 ang = cstd::atan2(mWallNormal.x, mWallNormal.z);
        s16 diff = AngleDiff(ang, mPrevAngle.y);
        if (diff > 0x4000) {
            this->PlayBalloonBounceSound();
            mPrevAngle.y = (s16)((ang * 2 + 0x8000) - mPrevAngle.y);
            mHorzSpeed = FX_MUL(mHorzSpeed, 0x1400);
            if (mHorzSpeed > 0x14000)
                mHorzSpeed = 0x14000;
            if (mHorzSpeed < 0x4000)
                mHorzSpeed = 0x4000;
            s32 idx = ((u16)diff >> 4) * 2;
            s16 t0 = FX_SinCosTable_[idx + 1];
            s32 v1 = FX_MUL(mHorzSpeed, t0);
            s32 v = FX_MUL(v1, 0xa0);
            s16 t1 = FX_SinCosTable_[idx];
            mAngleYSpeed = (s16)FX_MUL(t1, v);
            mAngleXSpeed = (s16)FX_MUL(t0, v);
        }
    }

    u8 mode = mClsnFlags;
    if (mode & 1) {
        s32 g = mPrevVertSpeed;
        if (g < 0) {
            mSpeed.y = -FX_MUL(g, 0x2800);
            this->PlayBalloonBounceSound();
        }
    } else if (mode & 4) {
        s32 g = mPrevVertSpeed;
        if (g > 0) {
            mSpeed.y = -(s32)((((long long)g << 14) + 0x800) >> 12);
            mStateWaitTimer = 30;
            this->PlayBalloonBounceSound();
        }
    }

    if (mSpeed.y >= 0xa000)
        mSpeed.y = 0xa000;

    s32 r4 = 0;
    if (data_0209f498[gActivePlayerSlot].mag != 0) {
        ApproachAngle(&mPrevAngle.y, mDesiredAngleY, 0x20, 0x2000, 0x10);
        r4 = 0x10000;
    }
    ApproachLinear2(mAngle.y, mPrevAngle.y, 0x200);
    ApproachLinear(mHorzSpeed, ScaleByStickMag(r4, 0), 0x100);
    UpdateBalloonWobble(&mAngle.z, &mAngleYSpeed);
    UpdateBalloonWobble(&mAngle.x, &mAngleXSpeed);
    mPrevVertSpeed = mSpeed.y;
    mModels.mAnmModel1.Advance();
    return 1;
}

int daPly_c::St_Balloon_Init() {
    extern dCamera_c *gCamera;
    extern int gBMarioStartAnimationFile[];
    ReleaseHeldActor();
    mIsInAirState = 1;
    mIsFallScreaming = 0;
    if (mSpeed.y >= 0x10000)
        mSpeed.y = 0x10000;
    if (mSpeed.y <= -0x10000)
        mSpeed.y = -0x10000;
    mHorzSpeed = 0;
    mModelOffsetY = 0x64000;
    gCamera->SetFloatState(mPlayerNo);
    mAngleYSpeed = 0x100;
    mAngleXSpeed = 0x100;
    mPrevVertSpeed = mSpeed.y;
    mModels.mAnmModel1.SetAnim((BCA_File *)((void *)gBMarioStartAnimationFile[1]), 0x40000000,
                               0x1000, 0);
    mModels.mAnmModel1.currFrame = 0;
    return 1;
}

// local extern: this file's local Vector3/fx32 shadow the shared headers, so it cannot include daPly_c.h and use the member

void daPly_c::EndBalloon() {
    mBalloonTimer = 0;
    if (mIsBalloon != 1)
        return;
    mIsBalloon = 0;
    mOpacity = 0x1f;
    EndPowerupMusic(0x30);
    Vector3 v;
    v.x = mPos.x;
    v.y = mPos.y;
    v.z = mPos.z;
    v.y = mPos.y + 0x50000;
    Particle::System::NewSimple(kPtclBalloonPowerA, v.x, v.y, v.z);
    Particle::System::NewSimple(kPtclBalloonPowerB, v.x, v.y, v.z);
    Sound::PlayBank0(0xd8, mCamSpacePos);
}

void daPly_c::InitBalloonMario() {
    Vector3 v;

    if (mIsBalloon != 0) return;

    EndAllPowerups();
    mIsBalloon = 1;
    mBalloonTimer = 600;
    this->ChangeState(data_ov002_0211028c);
    StartPowerupMusic(0x30);
    StartEvent(2);

    v.x = mPos.x;
    v.y = mPos.y;
    v.z = mPos.z;
    v.y = mPos.y + 0x50000;
    Particle::System::NewSimple(kPtclBalloonPowerA, v.x, v.y, v.z);
    Particle::System::NewSimple(kPtclBalloonPowerB, v.x, v.y, v.z);

    Sound::PlayBank0(0xd7, mCamSpacePos);
}

int daPly_c::St_WindCarry_Main() {

    if (mIsAirborne == 0) {
        this->PlayLandingSoundOnce();
        this->ChangeState(data_ov002_021105bc);
        this->SetAnim(0x43, 0x40000000, 0x1000, 0);
        mSpeed.y = 0;
        return 1;
    }

    UpdateAirMovement(0x1800, 0x800);
    {
        int val = mPos.y + 0x514000;
        if (mSurfaceType == 0x13 && val > -0x2134000 && val < 0x898000) {
            int speed;
            if (val < 0)
                speed = 0x32000;
            else
                speed = 0x2710000 / ((val + 0xc8000) >> 12);
            if (mSpeed.y < speed) {
                int *p = &this->mSpeed.y;
                *p = *p + (speed >> 3);
                if (mSpeed.y > speed)
                    mSpeed.y = speed;
            }
        }
    }

    if (mStateStep == 0 && FinishedAnim() != 0) {
        this->SetAnim(0x73, 0, 0x1000, 0);
        {
            u8* q = &this->mStateStep;
            *q = *q + 1;
        }
    }
    AdvanceAnims();
    return 1;
}

int daPly_c::St_WindCarry_Init() {
    extern dCamera_c *gCamera;
    DropHeldObj();
    this->SetAnim(0x4a, 0x40000000, 0x1000, 0);
    mSpeed.y = 0;
    mIsAirborne = 1;
    mLandSoundPlayed = 0;
    gCamera->SetFloatState(mPlayerNo);
    return 1;
}

int daPly_c::CheckVerticalWind() {
    int t = mPos.y + 0x514000;
    if (t < -0x2134000)
        return 0;
    {
        Vector3_16f v;
        v.z = 0;
        v.y = 0x1000;
        v.x = v.z;
        SpawnCurrentFlowParticle(v);
    }
    mSurfaceSoundHandle = Sound::PlayLong(mSurfaceSoundHandle, 3, 0x90, mCamSpacePos, 0);
    if (IsState(data_ov002_02110274) || IsState(data_ov002_021102d4) || IsState(daPly_c::ST_OWL) ||
        mIsMetal || mIsMega || mIsNoControl || mIsAirborne == 0)
        return 0;
    if (IsFlying() != 0 || mIsBalloon != 0) {
        if (t < 0x898000)
            mPos.y += 0x8000;
        return 0;
    }
    ChangeState(data_ov002_02110274);
    return 1;
}

int daPly_c::St_JumpQuicksand_Main() {

    u8 t = mStateWork;
    mStateWork++;
    if (t < 6) {
        mSinkDepth -= FX_MUL((7 - mStateWork) << 12, 0xccc);
        if (mSinkDepth < 0x1000)
            mSinkDepth = 0x1100;
    } else {
        this->ChangeState(data_ov002_02110424);
    }
    AdvanceAnims();
    return 1;
}

int daPly_c::St_JumpQuicksand_Init() {
    mJumpedFromQuicksand = 1;
    this->SetAnim(0x53, 0x40000000, 0x1000, 0);
    mStateWork = 0;
    mSpeed.y = 0;
    mIsAirborne = 1;
    mLandSoundPlayed = 0;
    return 1;
}

// daPly_c::St_Cannon_Cleanup - clear flag bit 0x20 in the u32 at this+0x2ec, return 1.
int daPly_c::St_Cannon_Cleanup() {
    mdCcAcPos_c.flags &= ~0x20;
    return 1;
}

int daPly_c::St_Cannon_Main() {
    extern void func_02012694(unsigned int id, const Vector3 *v);
    extern u16 data_0209f49e[];
    extern dCamera_c *gCamera;
    switch (mStateStep) {
    case 0:
        break;
    case 1: {
        if ((data_0209f498[gActivePlayerSlot].pressed & 3) == 0)
            break;

        dCamera_c *p = gCamera;
        mPrevAngle.y = GetAngleToCamera(mPlayerNo) + 0x8000;
        mAngle.y = mPrevAngle.y;

        int ang = (u16)p->mAngleX;
        int j = ang >> 4;
        mHorzSpeed = FX_MUL(FX_SinCosTable_[j * 2 + 1], 0x64000);
        mSpeed.y = FX_MUL(FX_SinCosTable_[j * 2], 0x64000);
        mAngle.x = 0;
        mStateStep = 2;
        mOpacity = 0x1f;
        mIsBodyClsnEnabled = 1;
        mdCcAcPos_c.flags |= 0x20;
        p->SetFlyState(mPlayerNo);
        func_02012694(0x14f, &mCamSpacePos);
        Sound::PlayBank0(0xb9, mCamSpacePos);
        Sound::PlayCharVoice(mCharacter, 0xc, mCamSpacePos);
        ClearNoControl();
        mIsControlDisabled = 0;
        break;
    }
    case 2:
        if ((mClsnFlags & 6) != 0) {
            StartWallBonk((short)(mAngle.y + 0x8000));
            return 1;
        }
        if (mIsAirborne == 0) {
            if (mStateWork != 0) {
                this->ChangeState(data_ov002_0211031c);
                return 1;
            }
            this->ChangeState(data_ov002_0211031c);
            mIsAirborne = 1;
            mLandSoundPlayed = 0;
            mSpeed.y = 0xa000;
            return 1;
        }
        if (mHasWings != 0 && mSpeed.y < 0) {
            this->SetAnim(0x72, 0x40000000, 0x1000, 0);
            mStateStep = 3;
            return 1;
        }
        mHorzSpeed -= 0x80;
        if (mHorzSpeed < 0xa000)
            mHorzSpeed = 0xa000;
        if (mSpeed.y >= 0)
            Particle::RunningSlidingDustAt(mPos.x, mPos.y, mPos.z);
        if (mStateWork == 0)
            mAngle.x = cstd::atan2(mHorzSpeed >> 8, mSpeed.y >> 8) - 0x4000;
        AdvanceAnims();
        // fall through
    case 3:
        if (this->FinishedAnim()) {
            mStateStep = 1;
            this->ChangeState(data_ov002_02110214);
        }
        AdvanceAnims();
        break;
    }
    return 1;
}

int daPly_c::St_Cannon_Init() {
    DisableInteraction();
    mIsUnderwater = 0;
    mIsInAirState = 1;
    mIsFallScreaming = 0;
    mIsAirborne = 1;
    mLandSoundPlayed = 0;
    ReleaseHeldActor();
    mStateStep = 0;
    this->SetAnim(0x73, 0, 0x1000, 0);
    mVertAccel = -0x1200;
    mOpacity = 0;
    mIsBodyClsnEnabled = 0;
    mStateWork = 0;
    mIsControlDisabled = 1;
    return 1;
}

extern "C" {
extern daPly_c::State data_ov002_021102d4;
}

int daPly_c::IsInsideOfCannon() {

    if (!this->IsState(data_ov002_021102d4))
        return 0;
    if (mStateStep != 2)
        return 1;
    return 0;
}

extern "C" {
extern daPly_c::State data_ov002_021102d4;
}

int daPly_c::IsBeingShotOutOfCannon() {

    if (!this->IsState(data_ov002_021102d4))
        return 0;
    if (mStateStep == 2)
        return 1;
    return 0;
}

extern "C" {
int StartCannonAim(daPly_c *player) {
    extern dCamera_c *gCamera;
    if (player->mStateStep)
        return 0;
    player->mStateStep = 1;
    gCamera->SetInsideCannonState(player->mPlayerNo);
    return 1;
}
}


int daPly_c::TryEnterCannonState() {
    extern dCamera_c *gCamera;
    if (mIsNoControl != 0 || IsFlying() != 0 || IsState(data_ov002_0210ffec) != 0) {
        return 0;
    }
    mStateStep = 0;
    ChangeState(data_ov002_021102d4);
    gCamera->SetEnterCannonState(mPlayerNo);
    return 1;
}

int daPly_c::St_Owl_Cleanup() {
    EndStateMusic(0x2f);
    mHeldObj = 0;
    return 1;
}

int daPly_c::St_Owl_Main() {
    extern unsigned char data_0209f49c[];
    extern char data_0209f4a0[];
    extern dCamera_c *gCamera;
    unsigned char st;

    mPeakY = mPos.y;
    st = mStateStep;
    if (st != 2 && st != 3) {
        if (mHeldObj == 0 || (data_0209f498[gActivePlayerSlot].held & 2) == 0 || (mClsnFlags & 2)) {
            this->ChangeState(data_ov002_021101b4);
            return 1;
        }
    }

    switch (st) {
    case 0:
        if (mAttachOffsetY <= mPos.y) {
            (this->mStateStep)++;
            mVertAccel = -0x2c00;
        }
        if (mIsAirborne != 0) {
            if (mSpeed.y < 0) {
                ApproachLinear(mSpeed.y, 0x3c000, 0x8000);
            } else {
                ApproachLinear(mSpeed.y, 0x3c000, 0x2000);
            }
        } else {
            mSpeed.y = 0x8000;
            mIsAirborne = 1;
            mLandSoundPlayed = 0;
        }
        ApproachAngle(&mAngle.y, mAngleYSpeed, 0x10, 0x100, 0);
        break;

    case 1:
    case 4: {
        int frame = (u16)((u32)((daOwl_c *)mHeldObj)->mAnmModel.currFrame >> 12);
        short ang = (frame + 0xb) * 0xccc;
        mSpeed.y = FX_CosIdx((u16)ang >> 4) * 10;
        mHorzSpeed = 0x14000;
        if (data_0209f498[gActivePlayerSlot].mag != 0) {
            ApproachAngle(&mAngle.y, mDesiredAngleY, 0x20, 0x100, 0);
        }
        if (mStateStep == 1) {
            if (mAttachOffsetY - 0xed8000 > mPos.y) {
                mOwlFarCamera = 1;
                Message::OpenMessage(0xa3);
                gCamera->SetLookTargetState(mPlayerNo, 0);
                mVertAccel = 0;
                DisableInteraction();
                mStateStep = 2;
            }
        } else {
            if (mStateTimer == 0) {
                this->ChangeState(data_ov002_021101b4);
                return 1;
            }
        }
        break;
    }

    case 2:
        mHorzSpeed = 0;
        mSpeed.y = mHorzSpeed;
        if (data_0209d660 == 0) {
            mStateStep = 3;
            gCamera->SetCarriedState(mPlayerNo);
        }
        break;

    case 3:
        if ((gCamera->mFlags & 0x8000) == 0) {
            mStateStep = 4;
            mStateTimer = 60;
            ClearNoControl();
            mOwlFarCamera = 0;
        }
        break;
    }

    if (this->FinishedAnim()) {
        this->SetAnim(0x58, 0, 0x1000, 0);
    }
    mPrevAngle.y = mAngle.y;
    AdvanceAnims();
    return 1;
}

int daPly_c::St_Owl_Init() {
    extern dCamera_c *gCamera;
    mTerminalVelocity = -0x4b000;
    mVertAccel = 0;
    mStateStep = 0;
    mHorzSpeed = 0;
    this->SetAnim(0x5b, 0x40000000, 0x1000, 0);
    gCamera->SetCarriedState(mPlayerNo);
    StartStateMusic(0x2f);
    return 1;
}

int daPly_c::ReleaseOwl() {
    if (this->IsState(daPly_c::ST_OWL) == 0)
        return 0;
    this->St_Owl_Cleanup();
    this->ChangeState(data_ov002_021101b4);
    return 1;
}

int daPly_c::func_ov002_020df7f4() {
    if (!this->IsState(daPly_c::ST_OWL) || this->mHeldObj == 0)
        return -1;
    return this->mStateStep != 0;
}

int daPly_c::GrabOwl(dActor_c *obj, Vector3 *pos) {
    extern u16 data_0209f49c[];
    if (this->mIsMega != 0 || this->mIsBalloon != 0)
        return 0;
    if ((data_0209f498[gActivePlayerSlot].held & 2) == 0)
        return 0;
    if (this->mHeldObj != 0)
        return 0;
    this->ChangeState(daPly_c::ST_OWL);
    this->mHeldObj = obj;
    this->mAttachOffsetY = pos->y;
    this->mAngleYSpeed = Vec3_HorzAngle(&this->mPos, pos);
    return 1;
}

/* St_Fly_Main's motion update: stores the speed magnitude sqrt(speed.y^2 + horz^2) in
 * mPrevVertSpeed; eases the pitch rate mAngleXSpeed (stick Y, scaled by that speed / 5) and the
 * yaw rate mAngleYSpeed (stick X, speed / 4) with ApproachLinear2; adds the yaw rate to
 * mPrevAngle.y and sets the roll mPrevAngle.z = -mAngleYSpeed * 0x14; decays the speed with the
 * pitch and turn, drifts the pitch with the speed and clamps it to +-0x2aaa, derives mSpeed.y
 * and mHorzSpeed from speed * sin/cos of the pitch, and copies the angles to mAngle with the
 * visual pitch clamped by speed. */
void daPly_c::UpdateFlyMotion() {
    typedef unsigned long long u64;
    int vb = this->mSpeed.y;
    int va = this->mHorzSpeed;
    int b = vb >> 8;
    int sq = b * b;
    int a = va >> 8;
    sq += a * a;
    this->mPrevVertSpeed = cstd::sqrt((u64)sq) << 8;

    {
        s16 tval = data_0209f498[gActivePlayerSlot].ny;
        int div5 = this->mPrevVertSpeed / 5;
        int v = FX_MUL((tval >> 6), div5);
        if (v < -0x8000) v = -0x8000;
        if (v >= 0x8000) v = 0x7fff;

        if (v > 0) {
            if (this->mAngleXSpeed < 0) {
                this->mAngleXSpeed += 0x40;
                if (this->mAngleXSpeed > 0x20)
                    this->mAngleXSpeed = 0x20;
            } else {
                s16 step;
                if (this->mAngleXSpeed < v)
                    step = 0x20;
                else
                    step = 0x40;
                ApproachLinear2(this->mAngleXSpeed, (s16)v, step);
            }
        } else if (v < 0) {
            if (this->mAngleXSpeed > 0) {
                this->mAngleXSpeed -= 0x40;
                if (this->mAngleXSpeed < -0x20)
                    this->mAngleXSpeed = -0x20;
            } else {
                s16 step;
                if (this->mAngleXSpeed < v)
                    step = 0x40;
                else
                    step = 0x20;
                ApproachLinear2(this->mAngleXSpeed, (s16)v, step);
            }
        } else {
            ApproachLinear2(this->mAngleXSpeed, 0, 0x40);
        }
    }

    {
        int u2 = this->mPrevVertSpeed;
        s16 tval2 = data_0209f498[gActivePlayerSlot].nx;
        int quarter = u2 / 4;
        int v2 = 0 - FX_MUL((tval2 >> 6), quarter);
        if (v2 < -0x8000) v2 = -0x8000;
        if (v2 >= 0x8000) v2 = 0x7fff;

        if (v2 > 0) {
            if (this->mAngleYSpeed < 0) {
                this->mAngleYSpeed += 0x40;
                if (this->mAngleYSpeed > 0x10)
                    this->mAngleYSpeed = 0x10;
            } else {
                s16 step;
                if (this->mAngleYSpeed < v2)
                    step = 0x10;
                else
                    step = 0x20;
                ApproachLinear2(this->mAngleYSpeed, (s16)v2, step);
            }
        } else if (v2 < 0) {
            if (this->mAngleYSpeed > 0) {
                this->mAngleYSpeed -= 0x40;
                if (this->mAngleYSpeed < -0x10)
                    this->mAngleYSpeed = -0x10;
            } else {
                s16 step;
                if (this->mAngleYSpeed < v2)
                    step = 0x20;
                else
                    step = 0x10;
                ApproachLinear2(this->mAngleYSpeed, (s16)v2, step);
            }
        } else {
            ApproachLinear2(this->mAngleYSpeed, 0, 0x40);
        }
    }

    this->mPrevAngle.y += this->mAngleYSpeed;
    this->mPrevAngle.z = (s16)((0 - this->mAngleYSpeed) * 0x14);

    this->mPrevVertSpeed -= ((this->mPrevAngle.x >> 1) + 0x100);
    if (this->mPrevVertSpeed < 0)
        this->mPrevVertSpeed = -this->mPrevVertSpeed;

    {
        int *p = &this->mPrevVertSpeed;
        *p -= (0x1000 - FX_SinCosTable_[((u16)(this->mAngleYSpeed) >> 4) * 2 + 1]) >> 1;
    }
    if (this->mPrevVertSpeed < 0)
        this->mPrevVertSpeed = 0;

    if (this->mPrevVertSpeed > 0x10000) {
        this->mPrevAngle.x += ((this->mPrevVertSpeed - 0x20000) * 6) >> 12;
    } else if (this->mPrevVertSpeed <= 0x4000) {
        this->mPrevAngle.x -= 0x600;
    } else {
        this->mPrevAngle.x += ((this->mPrevVertSpeed - 0x20000) * 0xa) >> 12;
    }

    this->mPrevAngle.x += this->mAngleXSpeed;
    if (this->mPrevAngle.x > 0x2aaa)
        this->mPrevAngle.x = 0x2aaa;
    if (this->mPrevAngle.x < -0x2aaa)
        this->mPrevAngle.x = -0x2aaa;

    this->mSpeed.y =
        FX_MUL(this->mPrevVertSpeed, FX_SinCosTable_[((u16)this->mPrevAngle.x >> 4) * 2]);
    this->mHorzSpeed =
        FX_MUL(this->mPrevVertSpeed, FX_SinCosTable_[((u16)this->mPrevAngle.x >> 4) * 2 + 1]);

    {
        this->mAngle.x = this->mPrevAngle.x;
        this->mAngle.y = this->mPrevAngle.y;
        this->mAngle.z = this->mPrevAngle.z;
        s16 r = (s16)(0 - this->mPrevAngle.x);
        int spd = this->mPrevVertSpeed;
        int t = spd >> 5;
        if (t >= 0x1000) t = 0x1000;
        s16 P = (s16)FX_MUL(t, 0x2aaaU);
        if (r > P) r = P;
        if (r < -P) r = (s16)(-P);
        this->mAngle.x = r;
    }
}

int daPly_c::St_Fly_Main() {
    extern u16 data_0209f49e;
    extern u16 data_0209f49c;
    mPeakY = mPos.y;

    if ((data_0209f498[gActivePlayerSlot].pressed & 0x400) != 0) {
        if (HasSwallowableMouthObj() != 0) {
            this->ChangeState(data_ov002_0211004c);
        } else {
            this->ChangeState(data_ov002_021105a4);
        }
        return 1;
    }

    if (mHasWings == 0) {
        this->ChangeState(data_ov002_021101b4);
        return 1;
    }
    if (mIsAirborne == 0) {
        this->PlayLandingSoundOnce();
        this->ChangeState(data_ov002_021105bc);
        this->SetAnim(0x43, 0x40000000, 0x1000, 0);
        mSpeed.y = 0;
        return 1;
    }

    if (this->IsAnim(0x4a) != 0) {
        if (mSpeed.y > 0x20000) {
            mVertAccel = -0x3400;
            if (mSpeed.y >= 0) {
                if ((data_0209f498[gActivePlayerSlot].held & 2) == 0) {
                    mVertAccel = -0x8000;
                }
            } else {
                mVertAccel = -0x2000;
                this->mHorzSpeed = this->mHorzSpeed + 0xe00;
            }
            if (this->FinishedAnim() != 0) {
                mVertAccel = 0;
                mTerminalVelocity = -0x4b000;
                this->SetAnim(0x49, 0, 0x1000, 0);
            }
        } else {
            mVertAccel = 0;
            mTerminalVelocity = -0x4b000;
            (this)->UpdateFlyMotion();
        }
    } else {
        (this)->UpdateFlyMotion();
    }

    Vector3_16f dir;
    Vector3 jointPos;
    {
        s16 n = FX_SinCosTable_[((u16)mPrevAngle.x >> 4) * 2 + 1];
        s32 r0 = (s16)-n;
        s16 t = FX_SinCosTable_[((u16)mAngle.y >> 4) * 2];
        dir.x = (s16)FX_MUL(r0, t);
        dir.y = FX_SinCosTable_[((u16)mAngle.x >> 4) * 2];
        s16 t2 = FX_SinCosTable_[((u16)mAngle.y >> 4) * 2 + 1];
        dir.z = (s16)FX_MUL(r0, t2);
    }

    if (mPrevVertSpeed >= 0x28000) {
        mParticle1 = Particle::System::New(mParticle1, 0xd1, mPos.x, mPos.y, mPos.z, &dir, 0);
    }

    if (mPrevVertSpeed >= 0x30000) {
        if (mPrevAngle.x > 0x800) {
            if (mStateArg == 0) {
                Sound::PlayBank0(0xb9, mCamSpacePos);
                PlayJumpSound(2);
                mStateArg++;
            }
            {
                Matrix4x3 *bone =
                    &mModels.mBodyModels[this->GetBodyModelID(this->param1 & 0xff, 0)]
                         ->data.transforms[14];
                dExtAnmModel_c *m2 =
                    mModels.mBodyModels[this->GetBodyModelID(this->param1 & 0xff, 0)];
                MTX_MultVec43(&bone->t, &m2->mat4x3, &jointPos);
                Vec3_MulScalarInPlace(&jointPos, 0x8000);
                mParticle2 = Particle::System::New(mParticle2, 0xd0, jointPos.x, jointPos.y,
                                                   jointPos.z, (const Vector3_16f *)(&dir), 0);
            }
            {
                Matrix4x3 *bone =
                    &mModels.mBodyModels[this->GetBodyModelID(this->param1 & 0xff, 0)]
                         ->data.transforms[11];
                dExtAnmModel_c *m2 =
                    mModels.mBodyModels[this->GetBodyModelID(this->param1 & 0xff, 0)];
                MTX_MultVec43(&bone->t, &m2->mat4x3, &jointPos);
                Vec3_MulScalarInPlace(&jointPos, 0x8000);
                mParticle3 = Particle::System::New(mParticle3, 0xd0, jointPos.x, jointPos.y,
                                                   jointPos.z, (const Vector3_16f *)(&dir), 0);
            }
        }
    } else {
        mStateArg = 0;
    }

    {
        s32 v = mPrevVertSpeed;
        s32 r1 = (v / 0x1000) * 3;
        if (r1 >= 0x100) {
            r1 = 0x100;
        }
        mLoopingSoundHandle = func_02012194(mLoopingSoundHandle, 0, 0x104, 3, r1, &mCamSpacePos, 0);
    }
    AdvanceAnims();
    return 1;
}


int daPly_c::St_Fly_Init() {
    extern dCamera_c *gCamera;
    mAngleXSpeed = 0;
    mAngleYSpeed = 0;
    mPrevAngle.x = 0;
    mPrevAngle.z = 0;
    mPrevAngle.y = mAngle.y;
    ReleaseHeldActor();
    if (mStateStep == 0) {
        mSpeed.y = 0x5d000;
        this->SetAnim(0x4a, 0x40000000, 0x1000, 0);
        mTerminalVelocity = -0x4000;
    } else {
        mVertAccel = 0;
        this->SetAnim(0x49, 0, 0x1000, 0);
    }
    gCamera->SetFlyState(mPlayerNo);
    return 1;
}

void daPly_c::EndWings() {
    if (mHasWings == 0)
        return;
    mHasWings = 0;
    if (!IsVsMode()) {
        if ((gSaveBlock.file.flags2 & FILE_FLAGS2_INTRO_DONE) == 0)
            return;
        if (IsCastleFallCutsceneRunning())
            return;
    }
    EndPowerupMusic(0x33);
}

void daPly_c::InitWingFeathers(bool b_) {
    int b = b_;

    if (!IsVsMode()) {
        if (param1 != 0) return;
    }
    EndMega();
    mHasWings = 1;
    mPowerupTimer = 1800;
    {
        if (!IsVsMode())
            StartPowerupMusic(0x33);
        else
            StartPowerupMusic(0x4e);
    }
    if (b == 0) return;
    StartEvent(1);
}

int daPly_c::IsFlying() {
    return IsState(data_ov002_02110214) != 0;
}

void daPly_c::func_ov002_020e04a4() {
    if (data_0209f498[gActivePlayerSlot].mag < 0x600)
        return;
    SpawnGroundDust();
}

int daPly_c::St_Land_Main() {
    extern u16 data_0209f49e[];
    extern u16 data_0209f49c[];
    extern s16 data_0209f4a0[];
    if (ShouldBeginSliding()) {
        BeginSliding(3);
        UpdateSliding(0x4000);
        return 1;
    }

    func_ov002_020e04a4();
    u16 stateFlags = mStateFlags;

    if ((u16)(stateFlags & 0x40) == 0) {
        if ((data_0209f498[gActivePlayerSlot].pressed & 2) || (u16)(stateFlags & 0x100) != 0) {
            mStateFlags &= ~0x100;
            if (WasState(&data_ov002_0211055c) != 0 &&
                (data_0209f498[gActivePlayerSlot].held & 0x400) && mHorzSpeed >= 0) {
                this->ChangeState(data_ov002_0211055c);
                return 1;
            }
            if (this->IsAnim(0x4e) != 0) {
                mAngle.y = mPrevAngle.y;
            }
            if (IsHoldingObject(this)) {
                mJumpComboTimer = 0;
            }
            this->ChangeState(data_ov002_0211019c);
            return 1;
        }
        if (func_ov002_020d5c6c() != 0) {
            return 1;
        }
        if (data_0209f498[gActivePlayerSlot].pressed & 1) {
            return BeginAttack();
        }
    } else {
        mStateFlags &= ~0x100;
    }

    ApproachLinear(mHorzSpeed, ScaleByStickMag(ScaleByCharFactor(0x20000), 0), 0x4000);

    if (WasState(&data_ov002_0211052c) != 0) {
        mHorzSpeed = 0;
    }

    if (mStateTimer == 0) {
        if ((data_0209f498[gActivePlayerSlot].mag != 0) || (this->FinishedAnim() != 0)) {
            if (this->IsAnim(0x1b) != 0) {
                this->SetAnim(0x2e, 0x40000000, 0x1000, 0);
            } else {
                if (this->IsAnim(0x4e) != 0) {
                    mAngle.y = (s16)(mAngle.y + 0x8000);
                }
                if ((data_0209f498[gActivePlayerSlot].mag != 0) &&
                    AngleDiff(mAngle.y, mPrevAngle.y) >= 0x4000) {
                    if (AngleDiff(mDesiredAngleY, mAngle.y) >= 0x4000) {
                        mAngle.y = mPrevAngle.y;
                    } else {
                        mHorzSpeed = 0 - mHorzSpeed;
                    }
                }
                mPrevAngle.y = mAngle.y;
                this->ChangeState(data_ov002_0211013c);
                if (this->IsState(data_ov002_0211013c) != 0 && mStateStep != 0 &&
                    mHorzSpeed >= ScaleByCharFactor(0x1c000)) {
                    mSpineRot[2] = 0x4000;
                }
                return 1;
            }
        } else if (WasState(&data_ov002_0211019c) == 0) {
            mHorzSpeed = 0;
        }
    }

    AdvanceAnims();
    return 1;
}

int daPly_c::St_Land_Init() {
    extern char data_0209f4a0[];
    daPly_c::State *r4;

    this->PlayLandingSoundOnce();
    r4 = mPrevState;

    if (mJumpedFromQuicksand == 0) {
        int v = mSurfaceType;
        if (v >= 6 && v <= 9) {
            int s = mSinkDepth;
            if (s < 0x1e000) {
                mSinkDepth = 0x1e000;
            }
        }
    }

    int r1;
    if (r4 == &data_ov002_0211019c) {
        r1 = GetLandingAnim();
    } else if (r4 == &data_ov002_021101b4) {
        r1 = 0x55;
    } else if (r4 == &data_ov002_021101e4) {
        r1 = 0x4e;
    } else if (r4 == &data_ov002_0211052c) {
        mPrevAngle.y = mAngle.y;
        mHorzSpeed = 0;
        r1 = 0x2b;
    } else if (r4 == &data_ov002_02110724 || r4 == &data_ov002_0211007c) {
        r1 = 0x51;
    } else if (r4 == &data_ov002_0211055c) {
        r1 = 0x1b;
    } else if (r4 == &data_ov002_02110454) {
        r1 = 0x60;
    } else {
        r1 = 0x52;
    }

    this->SetAnim(r1, 0x40000000, 0x1000, 0);

    int idx = gActivePlayerSlot;
    short sval = data_0209f498[idx].mag;
    if (sval == 0 && (IsAnim(0x2b) || IsAnim(0x4c))) {
        (this)->func_ov002_020e25d4();
    }
    mStateStep = 0;
    if (r4 == &data_ov002_0211019c && mJumpComboStage == 2) {
        mStateStep = 1;
    }

    mStateTimer = 2;
    if (CheckFallDamage() != 2 && mIsInShallowWater == 0) {
        this->SpawnMegaLandingPuff();
    }

    return 1;
}

int daPly_c::GetLandingAnim() {
    if (IsAnim(0x54) == 0)
        mJumpComboTimer = 8;
    if (mIsMega != 0)
        return 0x9b;
    return data_ov002_0210a5b4[mJumpComboStage];
}

int daPly_c::St_SmallLaunchUp_Main() {

  if(mIsAirborne==0){
    this->ChangeState(data_ov002_02110424);
  }
  AdvanceAnims();
  return 1;
}

int daPly_c::St_SmallLaunchUp_Init() {
    mJumpedFromQuicksand = 0;
    mIsInAirState = 1;
    mIsFallScreaming = 0;
    mJumpComboStage = 0;
    mIsAirborne = 1;
    mLandSoundPlayed = 0;
    this->SetAnim(0x56, 0, 0x1000, 0);
    mSpeed.y = 0x2a000;
    mHorzSpeed = 0;
    mAngle.x = mPrevAngle.x;
    mAngle.y = mPrevAngle.y;
    mAngle.z = mPrevAngle.z;
    return 1;
}

int daPly_c::St_SlopeJump_Main() {
    extern unsigned short data_0209f49e[];
    ApproachLinear(mHorzSpeed, 0, 0x800);
    if (mIsAirborne == 0) {
        this->ChangeState(data_ov002_0211013c);
    }
    if (data_0209f498[gActivePlayerSlot].pressed & 1) {
        mPrevAngle.y = mAngle.y;
        if (mIsMega == 0) {
            if (param1 == 3) {
                this->ChangeState(data_ov002_02110034);
            } else {
                this->ChangeState(data_ov002_021105bc);
            }
        }
    }
    AdvanceAnims();
    return 1;
}

int daPly_c::St_SlopeJump_Init() {
    mJumpedFromQuicksand = 0;
    if (TryQuicksandJump())
        return 1;
    mIsInAirState = 1;
    mIsFallScreaming = 0;
    mJumpComboStage = 0;
    mIsAirborne = 1;
    mLandSoundPlayed = 0;
    this->SetAnim(0x53, 0x40000000, 0x1000, 0);
    mSpeed.y = 0x2a000;
    ApplyQuicksandToJump();
    if (mHorzSpeed > 0) {
        mHorzSpeed = FX_MUL(mHorzSpeed, 0xc00);
    }
    PlayJumpSound(0);
    return 1;
}

int daPly_c::TryEnterCrazedCrateState(dActor_c *held) {
    if (held == 0)
        return 0;
    if (!IsActorID(held, 0xc1))
        return 0;
    ChangeState(data_ov002_02110484);
    return 1;
}

int daPly_c::St_CrazedCrate_Cleanup() {
    mdCcAcPos_c.flags &= ~0x20;
    mJumpComboStage = 0;
    return 1;
}

int daPly_c::St_CrazedCrate_Main() {
    UpdateAirMovement(0x1000, 0x1800);

    if (mClsnFlags & 2) {
        int atan = cstd::atan2(mWallNormal.x, this->mWallNormal.z);
        int diff = AngleDiff(atan, this->mAngle.y);
        if (diff >= 0x6000) {
            mAngle.y = (s16)(2 * atan - mAngle.y) + 0x8000;
            mPrevAngle.y = mAngle.y;
            mPos.x += FX_MUL(mHorzSpeed, FX_CosIdx((u16)mPrevAngle.y >> 4));
            mPos.z += FX_MUL(mHorzSpeed, FX_SinIdx((u16)mPrevAngle.y >> 4));
        }
    }

    mAngle.y = mPrevAngle.y;

    if (mIsAirborne == 0) {
        if (mJumpComboStage < 2) {
            mJumpComboStage++;
            StartCrazedCrateBounce(this->mJumpComboStage);
        } else {
            if (param1 == 3) {
                if (mObjInMouth != 0) {
                    ((fBase_c *)mObjInMouth)->MarkForDestruction();
                }
                Vector3 pos;
                pos.x = mPos.x;
                pos.y = mPos.y;
                pos.z = mPos.z;
                this->SpawnCoins(pos, 5, 0xf000, 0);
                ClearMouthObject();
            } else {
                ReleaseHeldActor();
            }
            this->ChangeState(data_ov002_0211031c);
            this->SetAnim(0x43, 0x40000000, 0x1000, 0);
        }
    }

    int v98 = mHorzSpeed;
    int va8 = mSpeed.y;
    int atan2 = cstd::atan2(v98 >> 8, va8 >> 8);
    mAngle.x = (s16)(atan2 - 0x4000);

    return 1;
}

void daPly_c::StartCrazedCrateBounce(int a) {
    mSpeed.y = data_ov002_020ff17c[a];
    mHorzSpeed = data_ov002_020ff188[a];
    if (a != 0)
        LandingDust(true);
    if (a != 2)
        func_0201267c(0x6c, &mCamSpacePos);
    else
        func_0201267c(0x6d, &mCamSpacePos);
}

int daPly_c::St_CrazedCrate_Init() {
  mJumpedFromQuicksand = 0;
  mIsInAirState = 1;
  mIsFallScreaming = 0;
  mJumpComboStage = 0;
  mIsAirborne = 1;
  mLandSoundPlayed = 0;
  this->SetAnim(0x43, 0x40000000, 0x1000, 0);
  StartCrazedCrateBounce(mJumpComboStage);
  mPrevAngle.y = mAngle.y;
  mdCcAcPos_c.flags |= 0x20;
  return 1;
}

void daPly_c::SpinBounce(fx32 f) {
    if (this->IsState(data_ov002_021105a4))
        return;
    if (this->GetHealth() == 0)
        return;
    this->mSpeed.y = f;
    Sound::PlayCharVoice(this->mCharacter, 0x28, this->mCamSpacePos);
    Sound::PlayBank0(0xb6, this->mCamSpacePos);
    this->mStatePhase = 1;
    this->ChangeState(data_ov002_02110454);
}

int daPly_c::IsSpinning() {
    return this->IsState(data_ov002_02110454) != 0;
}

int daPly_c::St_Spin_Cleanup() {
    mdCcAcPos_c.flags &= ~0x20;
    return 1;
}

/* Spin-jump, per frame. Landing hands off to another state after snapping the
 * facing angle back to mPrevAngle.y. The global bit at data_0209f49c selects
 * between two spin rates and two terminal velocities.
 */

int daPly_c::St_Spin_Main() {
    extern u16 data_0209f49c[];
    UpdateAirMovement(0x1000, 0x1000);
    if (mIsAirborne == 0) {
        mAngle.y = mPrevAngle.y;
        this->ChangeState(data_ov002_02110424);
    }
    if (data_0209f498[gActivePlayerSlot].held & 2) {
        mTerminalVelocity = -0x9000;
        mAngle.y += 0x2000;
    } else {
        mTerminalVelocity = -0xc000;
        mAngle.y += 0x1800;
    }
    AdvanceAnims();
    return 1;
}

int daPly_c::St_Spin_Init() {
    extern dCamera_c *gCamera;
    mJumpedFromQuicksand = 0;
    mIsInAirState = 1;
    mIsFallScreaming = 0;
    mJumpComboStage = 0;
    mIsAirborne = 1;
    mLandSoundPlayed = 0;
    this->SetAnim(0x5f, 0, 0x1000, 0);
    mTerminalVelocity = -0x10000;
    if (mStatePhase) {
        mSpeed.y = 0x50000;
        PlayJumpSound(2);
    }
    u32 *p = &mdCcAcPos_c.flags;
    int old = *p;
    dCamera_c **cam = &gCamera;
    *p = old | 0x20;
    unsigned char pid = mPlayerNo;
    (*cam)->SetSpinState(pid);
    return 1;
}

int daPly_c::St_LongJump_Main() {
    UpdateAirMovement(0x1800, 0x800);
    if (mIsAirborne == 0) {
        this->ChangeState(data_ov002_02110424);
    }
    AdvanceAnims();
    return 1;
}

/* Three guards get first refusal on the long jump; if any takes it, this
 * returns without entering. Otherwise: airborne flags, the jump animation,
 * an upward kick, then horizontal speed scaled by 1.5 (0x1800 in 12.4 fixed
 * point, with the usual +0x800 round-to-nearest) and clamped to 0x3c000.
 */

int daPly_c::St_LongJump_Init() {
    mJumpedFromQuicksand = 0;
    if (TrySteepJump()) {
        return 1;
    }
    if (TryMegaJump()) {
        return 1;
    }
    if (TryQuicksandJump()) {
        return 1;
    }
    mIsInAirState = 1;
    mIsFallScreaming = 0;
    mJumpComboStage = 0;
    mIsAirborne = 1;
    mLandSoundPlayed = 0;
    this->SetAnim(0x1a, 0x40000000, 0x1000, 0);
    mSpeed.y = 0x1e000;
    ApplyQuicksandToJump();
    mVertAccel = -0x2000;
    mHorzSpeed = FX_MUL(mHorzSpeed, 0x1800);
    if (mHorzSpeed >= 0x3c000) {
        mHorzSpeed = 0x3c000;
    }
    if (mIsMetal == 0) {
        Sound::PlayBank0((u32)mGroundSoundType + 0x30, mCamSpacePos);
    } else {
        Sound::PlayBank0(0xa0, mCamSpacePos);
    }
    Sound::PlayCharVoice(mCharacter, 4, mCamSpacePos);
    return 1;
}

int daPly_c::St_SideFlip_Main() {
    extern u16 data_0209f49e[];
    extern u16 data_0209f49c[];
    ((BgChEvt *)&mMeshClsn)->NotifyCeilingHitFromUnderneath(this);

    if (IsState(data_ov002_02110694)) {
        if (mSpeed.y < 0) {
            mHorzSpeed = 0x12000;
        }
        UpdateAirMovement(0, 0x800);
    } else {
        UpdateAirMovement(0x1800, 0x800);
    }

    if (mIsAirborne == 0) {
        this->ChangeState(data_ov002_02110424);
    } else {
        if (!IsState(data_ov002_021101fc)) {
            u16 r0v = data_0209f498[gActivePlayerSlot].pressed;
            if (r0v & 0x400) {
                if (IsState(data_ov002_0211052c)) {
                    mPrevAngle.y = mAngle.y;
                }
            }
            if (CheckAirCancels()) {
                return 1;
            }
        } else {
            if (this->FinishedAnim()) {
                this->SetAnim(0x54, 0x40000000, 0x1000, 0);
            }
        }

        mVertAccel = -0x4000;

        if (mSpeed.y >= 0) {
            u16 r1v = data_0209f498[gActivePlayerSlot].held;
            if ((r1v & 2) != 0 || IsState(data_ov002_021101e4) || IsState(data_ov002_021101fc) ||
                IsState(data_ov002_0211052c)) {
                mVertAccel = -0x3400;
            }
        } else {
            if (param1 == 1 && IsState(data_ov002_0211052c)) {
                mStatePhase = 0;
                this->ChangeState(data_ov002_02110454);
                return 1;
            }
        }

        if (IsState(data_ov002_021101e4)) {
            dExtFrameCtrl_c &anim = *mModels.mBodyModels[GetBodyModelID(param1 & 0xff, 0)];
            u32 w = anim.currFrame;
            if ((u16)(w >> 12) == 0x10) {
                Sound::PlayBank0(0xf, mCamSpacePos);
            }
        }
    }

    AdvanceAnims();
    return 1;
}

int daPly_c::St_WaterJump_Init() {
    mJumpedFromQuicksand = 0;
    mIsInAirState = 1;
    mIsFallScreaming = 0;
    mJumpComboStage = 0;
    mIsAirborne = 1;
    mLandSoundPlayed = 0;
    this->SetAnim(0x53, 0x40000000, 0x1000, 0);
    mSpeed.y = 0x2a000;
    mHorzSpeed = 0x12000;
    Sound::PlayBank0(0x18, mCamSpacePos);
    PlayJumpSound(0);
    return 1;
}

int daPly_c::St_HeadstandJump_Init() {
    mJumpedFromQuicksand = 0;
    mIsInAirState = 1;
    mIsFallScreaming = 0;
    mJumpComboStage = 0;
    mIsAirborne = 1;
    mLandSoundPlayed = 0;
    this->SetAnim(0x1c, 0x40000000, 0x1000, 0);
    mSpeed.y = 0x3e000;
    mHorzSpeed = 0x18000;
    Sound::PlayCharVoice(mCharacter, 0xc, mCamSpacePos);
    return 1;
}

int daPly_c::St_WallJump_Main() {
    extern unsigned short data_0209f49e[];
    extern void (daPly_c::*data_ov002_0211073c[])();
    ((BgChEvt *)&mMeshClsn)->NotifyCeilingHitFromUnderneath(this);
    UpdateAirMovement(0x1800, 0x800);
    if (mIsAirborne == 0) {
        this->ChangeState(data_ov002_02110424);
    } else {
        if (data_0209f498[gActivePlayerSlot].pressed & 0x400) {
            if (this->IsState(data_ov002_0211052c)) {
                mPrevAngle.y = mAngle.y;
            }
        }
        if (CheckAirCancels())
            return 1;
        (this->*data_ov002_0211073c[param1])();
    }
    AdvanceAnims();
    return 1;
}

/* Entering the wall jump: clear the airborne
 * bookkeeping, start anim 0x28, set the launch speeds, TURN AROUND, and shout.
 *
 * The turn is the whole move. mAngle.y += 0x8000 is exactly half a revolution
 * on a 16-bit angle, and mPrevAngle.y is snapped to the new value in the same
 * breath so nothing interpolates through the 180 degrees -- the player faces
 * away from the wall instantly rather than spinning.
 *
 * Every offset the placeholder body carried is a named field of daPly_c or of
 * its dActor_c base, so the shadow `struct daPly_c` it used to declare is gone.
 * The vertical speed is chosen by param1: character 2 gets a fixed 0x2aa00,
 * everyone else goes through the ov002 worker with 0x3e000.
 *
 * `x = x + k` AND `x += k` ARE NOT THE SAME FUNCTION HERE, and that one line
 * is the whole difference between this file matching and not. On the s16
 * member the compound form makes mwcc materialise &mAngle.y into a register --
 * `add r,r,#0x8e` then `ldrsh r,[r]` and later `strh r,[r]` -- one instruction
 * more than the ROM, which addresses the field directly off the object both
 * times (`ldrsh r,[r,#0x8e]` / `strh r,[r,#0x8e]`). Written out longhand it
 * matches. Nothing else in the function was ever wrong: the draft was 44 of 45
 * instructions correct and had been sitting unenrolled for it.
 */
int daPly_c::St_WallJump_Init() {
    mJumpedFromQuicksand = 0;
    mIsInAirState = 1;
    mIsFallScreaming = 0;
    mJumpComboStage = 0;
    mIsAirborne = 1;
    mLandSoundPlayed = 0;
    this->SetAnim(0x28, 0x40000000, 0x1000, 0);
    if (param1 == 2) {
        mSpeed.y = 0x2aa00;
    } else {
        SetVertSpeedByCharFactor(0x3e000);
    }
    mHorzSpeed = 0x18000;
    mAngle.y = mAngle.y + 0x8000;
    mPrevAngle.y = mAngle.y;
    mStateWork = 1;
    mStateStep = 0;
    Sound::PlayCharVoice(mCharacter, 0xc, mCamSpacePos);
    return 1;
}

int daPly_c::St_BackFlip_Init() {
    mJumpedFromQuicksand = 0;
    if (TrySteepJump())
        return 1;
    if (TryMegaJump())
        return 1;
    if (TryQuicksandJump())
        return 1;
    mIsInAirState = 1;
    mIsFallScreaming = 0;
    mJumpComboStage = 0;
    mIsAirborne = 1;
    mLandSoundPlayed = 0;
    this->SetAnim(0x2a, 0x40000000, 0x1000, 0);
    mSpeed.y = 0x3e000;
    if (param1 == 1)
        mSpeed.y = 0x4c000;
    ApplyQuicksandToJump();
    mHorzSpeed = 0x10000;
    mPrevAngle.y = mAngle.y + 0x8000;
    PlayJumpSound(0);
    return 1;
}

int daPly_c::St_SlideKickRecover_Init() {
    mJumpedFromQuicksand = 0;
    mIsInAirState = 1;
    mIsFallScreaming = 0;
    ReleaseHeldActor();
    mJumpComboStage = 0;
    mIsAirborne = 1;
    mLandSoundPlayed = 0;
    mSpeed.y = 0x20000;
    this->SetAnim(0x56, 0x40000000, 0x1000, 0);
    PlayJumpSound(0);
    Sound::PlayBank0(0xf, mCamSpacePos);
    return 1;
}

int daPly_c::St_SideFlip_Init() {
    mJumpedFromQuicksand = 0;
    if (TrySteepJump())
        return 1;
    if (TryMegaJump())
        return 1;
    if (TryQuicksandJump())
        return 1;
    mIsInAirState = 1;
    mIsFallScreaming = 0;
    mJumpComboStage = 0;
    mIsAirborne = 1;
    mLandSoundPlayed = 0;
    mHorzSpeed = 0x8000;
    mSpeed.y = 0x3e000;
    ApplyQuicksandToJump();
    this->SetAnim(0x4d, 0x40000000, 0x1000, 0);
    mPrevAngle.y = mDesiredAngleY;
    mAngle.y = mDesiredAngleY + 0x8000;
    PlayJumpSound(0);
    return 1;
}

int daPly_c::St_Fall_Main() {
    UpdateAirMovement(0x1800, 0x800);
    if (mIsAirborne == 0) {
        this->ChangeState(data_ov002_02110424);
    } else if (CheckAirCancels()) {
        return 1;
    }
    AdvanceAnims();
    if (mHorzSpeed >= ScaleByCharFactor(0x28000))
        mHorzSpeed = ScaleByCharFactor(0x28000);
    return 1;
}

int daPly_c::St_Fall_Init() {
    mJumpedFromQuicksand = 0;
    mIsInAirState = 1;
    mIsFallScreaming = 0;
    mJumpComboStage = 0;
    mIsAirborne = 1;
    mLandSoundPlayed = 0;
    if (this->IsAnim(0x41)) {
        this->SetAnim(0x44, 0x40000000, 0x1000, 0);
        mStateStep = 1;
    } else {
        this->SetAnim(0x54, 0x40000000, 0x1000, 0);
        mStateStep = 0;
    }
    mPeakY = mPos.y;
    return 1;
}

/* Yoshi's flutter jump, entry 3 of the per-character air table data_ov002_0211073c that
 * St_Jump_Main and St_WallJump_Main index by param1. A ceiling or head-bonk hit (mClsnFlags & 0xc) drops to St_Fall; it
 * starts (step 1, anim 0x3f) when button 2 is held while falling faster than -0x8000 with
 * mStateWork 1, then holds with loop sound 0x18 and lift while held, and ends in anim 0x54 when
 * speed.y passes 0x11000 or the button is released. */
void daPly_c::UpdateYoshiFlutter() {
    extern unsigned char data_0209f49c[];
    if ((mClsnFlags) & 0xc) {
        ChangeState(data_ov002_021101b4);
        return;
    }

    if ((mStateStep) != 0) {
        if ((data_0209f498[gActivePlayerSlot].held) & 2) {
            if ((mClsnFlags) & 4) {
                mSpeed.y = -0x20000;
            }
            mLoopingSoundHandle =
                func_02012120(mLoopingSoundHandle, mCharacter, 0x18, &mCamSpacePos, 0);
            mHorzSpeed = FX_MUL(mHorzSpeed, 0xf00);
            if ((mSpeed.y) < 0) {
                int *p = (&mSpeed.y);
                *p = *p + 0xc00;
            } else {
                int *p = (&mSpeed.y);
                *p = *p + 0x1000;
            }
            if ((mSpeed.y) < 0x11000) {
                return;
            }
        }
        mStateStep = 0;
        mStateWork = 0;
        SetAnim(0x54, 0x40000000, 0x1000, 0);
        return;
    }

    mVertAccel = ScaleGravityByCharFactor(-0x4000);
    if ((mSpeed.y) >= 0) {
        mVertAccel = -0x8000;
        if ((data_0209f498[gActivePlayerSlot].held) & 2) {
            mVertAccel = ScaleGravityByCharFactor(-0x3000);
        }
        return;
    }

    if ((mSpeed.y) >= -0x8000) {
        return;
    }

    if ((data_0209f498[gActivePlayerSlot].held) & 2) {
        if ((mStateWork) == 1) {
            mStateStep = 1;
            mVertAccel = 0;
            SetAnim(0x3f, 0, 0x1000, 0);
            dExtFrameCtrl_c &anim = *mModels.mBodyModels[GetBodyModelID(param1 & 0xff, 0)];
            anim.speed = 0x4000;
        }
    }
}

// leftover: member form DIFFs
extern "C" {
void func_ov002_020e1e70(daPly_c *player) {
    extern unsigned char data_0209f49c[];
    player->mVertAccel = -0x4000;
    player->mTerminalVelocity = -0x4b000;
    if ((player->mSpeed.y) >= 0) {
        player->mVertAccel = -0x8000;
        if ((data_0209f498[gActivePlayerSlot].held) & 2) {
            player->mVertAccel = -0x3400;
        }
    }
    if ((player->mSpeed.y) >= 0) {
        return;
    }
    if ((data_0209f498[gActivePlayerSlot].held) & 2) {
        player->SetAnim(0x3f, 0, 0x1000, 0);
        dExtFrameCtrl_c &anim =
            *player->mModels.mBodyModels[player->GetBodyModelID(player->param1 & 0xff, 0)];
        anim.speed = 0x4000;
        player->mLoopingSoundHandle = func_02012120(player->mLoopingSoundHandle, player->mCharacter,
                                                    0x18, &player->mCamSpacePos, 0);
        if ((player->mHasWings) != 0) {
            player->mVertAccel = player->ScaleGravityByCharFactor(-0x4000) >> 1;
            player->mTerminalVelocity = -0x25800;
        } else {
            player->mVertAccel = player->ScaleGravityByCharFactor(-0x4000);
        }
    } else if (player->IsAnim(0x3f) != 0) {
        player->SetAnim(0x54, 0, 0x1000, 0);
    }
}
}

// leftover: member form DIFFs
extern "C" {
void func_ov002_020e200c(daPly_c *player) {
    extern unsigned char data_0209f49c[];
    player->mVertAccel = player->ScaleGravityByCharFactor(-0x4000);
    player->mTerminalVelocity = -0x4b000;
    if (player->mSpeed.y >= 0) {
        player->mVertAccel = -0x8000;
        if (data_0209f498[gActivePlayerSlot].held & 2)
            player->mVertAccel = -0x3400;
    }
    if (player->mSpeed.y >= 0)
        return;
    if (player->mJumpComboStage == 1)
        player->SetAnim(0x50, 0x40000000, 0x1000, 0);
    if ((data_0209f498[gActivePlayerSlot].held & 2) == 0)
        return;
    if (player->mHasWings == 0)
        return;
    player->mVertAccel = -0x2000;
    player->mTerminalVelocity = -0x25800;
}
}

int daPly_c::St_Jump_Main() {
    extern u16 data_0209f49e[];
    extern void (daPly_c::*data_ov002_0211073c[])();
    ((BgChEvt *)&mMeshClsn)->NotifyCeilingHitFromUnderneath(this);
    UpdateAirMovement(0xd00, 0x800);

    if (mIsAirborne == 0) {
        if (mStateTimer != 0) {
            mStateFlags |= 0x100;
        }
        this->ChangeState(data_ov002_02110424);
    } else {
        {
            if (data_0209f498[gActivePlayerSlot].cnt != 0) {
                data_0209f498[gActivePlayerSlot].cnt = 5;
            }
            if (data_0209f498[gActivePlayerSlot].pressed & 2) {
                mStateTimer = 5;
            }
        }

        if (CheckAirCancels())
            return 1;

        if (mJumpComboStage == 2) {
            mVertAccel = -0x4000;
            mTerminalVelocity = -0x4b000;
            if (mSpeed.y >= 0) {
                mVertAccel = -0x3400;
            }

            {
                dExtFrameCtrl_c &anim = *mModels.mBodyModels[GetBodyModelID(param1 & 0xff, 0)];
                u32 w = anim.currFrame;
                u16 t = (u16)(w >> 12);
                if (t == 4 || t == 0x18 || t == 0x2c) {
                    Sound::PlayBank0(0xf, mCamSpacePos);
                }
            }
        } else {
            int idx = param1;
            if (mIsMega != 0) {
                idx = 0;
            }
            (this->*data_ov002_0211073c[idx])();
        }
    }

    AdvanceAnims();
    return 1;
}

/* Entering the jump state. Two guards get first refusal. Then the triple-jump
 * combo stage advances (mod 3) if the combo timer is still running, and is
 * reset by any of: sinking deeper than 0x1000, carrying something, being mega,
 * or -- at stage 2 without wings -- not running fast enough. Wings at stage 2
 * divert to a different state entirely; otherwise the per-stage launch speed
 * and animation are looked up by stage, speed is scaled by 0.8, quartered on a
 * sharp turn, and zeroed if a ledge check fires.
 */
/* launch speed, by combo stage */
/* jump animation, by combo stage */
/* the winged-jump state */
int daPly_c::St_Jump_Init() {

    mJumpedFromQuicksand = 0;
    if (TrySteepJump() != 0)
        return 1;
    if (TryQuicksandJump() != 0)
        return 1;

    mIsInAirState = 1;
    mIsFallScreaming = 0;
    if (mJumpComboTimer == 0) {
        mJumpComboStage = 0;
    } else {
        mJumpComboStage = (mJumpComboStage + 1) % 3;
    }

    if (mSinkDepth > 0x1000 || IsHoldingObject(this))
        mJumpComboStage = 0;

    if (mIsMega != 0)
        mJumpComboStage = 0;

    if (mJumpComboStage == 2 && mHasWings == 0) {
        if (mHorzSpeed <= ScaleByCharFactor(0x14000))
            mJumpComboStage = 0;
    }

    mIsAirborne = 1;
    mLandSoundPlayed = 0;
    if (mHasWings == 1 && mJumpComboStage == 2) {
        mStateStep = 0;
        this->ChangeState(data_ov002_02110214);
    } else {
        int v = data_ov002_0210a59c[mJumpComboStage] + (mHorzSpeed >> 2);
        if (mIsMega != 0) {
            SetVertSpeedByCharFactor(FX_MUL(v, 0x1400));
        } else {
            SetVertSpeedByCharFactor(v);
        }
        ApplyQuicksandToJump();
        if (mIsMega == 0) {
            this->SetAnim(data_ov002_0210a5a8[mJumpComboStage], 0x40000000, 0x1000, 0);
        } else {
            this->SetAnim(0x9c, 0x40000000, 0x1000, 0);
        }
        if (mHorzSpeed > ScaleByCharFactor(0x64000)) {
            mHorzSpeed = ScaleByCharFactor(0x64000);
        }
    }

    mStateWork = 0;
    if (param1 == 3) {
        if (mJumpComboStage != 2)
            mStateWork = 1;
    }

    mStateStep = 0;
    mStateArg = 0;
    unk_6cc = 0;
    PlayJumpSound(mJumpComboStage);

    mHorzSpeed = FX_MUL(mHorzSpeed, 0xccc);

    if (AngleDiff(mPrevAngle.y, mAngle.y) >= 0x4000) {
        mHorzSpeed >>= 2;
    }

    if (IsWallAhead(0x64, 0x32) != 0) {
        mStateFlags |= 0x200;
        mHorzSpeed = 0;
    }
    return 1;
}

/* recovered: shared common types */

void daPly_c::func_ov002_020e25d4() {
    Sound::PlayCharVoice(this->mCharacter, 0x10, this->mCamSpacePos);
}

extern "C" {
inline int inline_fn(int *state) {
    return RandomIntInternal(state);
}
}

void daPly_c::PlayJumpSound(int jumpStage) {
    extern LevelRng data_ov002_0210e160;
    if ((mIsMetal) == 0) {
        Sound::PlayBank0((mGroundSoundType) + 0x30, mCamSpacePos);
    } else {
        Sound::PlayBank0(0xa0, mCamSpacePos);
    }
    int voice = (jumpStage * 2) + (inline_fn(&data_ov002_0210e160.value) & 1);
    Sound::PlayCharVoice(mCharacter, data_ov002_020ff284[voice], mCamSpacePos);
}

int daPly_c::CheckAirCancels() {
    extern u16 data_0209f49e[];
    u16 buttons;
    dActor_c *held;

    if (func_ov002_020d5c6c())
        return 1;

    buttons = data_0209f498[gActivePlayerSlot].pressed;
    if (buttons & 0x400) {
        if (IsState(data_ov002_021101e4)) {
            mAngle.y = mAngle.y + 0x8000;
        }
        if (HasSwallowableMouthObj()) {
            ChangeState(data_ov002_0211004c);
        } else {
            ChangeState(data_ov002_021105a4);
        }
        return 1;
    }

    if (buttons & 1) {
        held = mHeldObj;
        if (IsHoldingObject(this)) {
            if (!IsFlagSet(held, 0x200)) {
                ChangeState(data_ov002_021105d4);
            }
            return 1;
        }

        if (IsState(data_ov002_0211019c) && mJumpComboStage != 2) {
            if (BeginAttack())
                return 1;
        } else {
            if (IsState(data_ov002_021101b4) || IsState(data_ov002_02110724) ||
                IsState(data_ov002_021101fc) || IsState(data_ov002_0211052c) ||
                IsState(data_ov002_0211055c) || IsState(data_ov002_02110694))
                return 0;

            if (IsState(data_ov002_021101e4)) {
                mAngle.y = mAngle.y + 0x8000;
            }
            mPrevAngle.y = mAngle.y;

            if (mIsMega == 0) {
                if (param1 == 3) {
                    ChangeState(data_ov002_02110034);
                } else {
                    ChangeState(data_ov002_021105bc);
                }
            } else {
                mPunchKickStep = 2;
                ChangeState(data_ov002_02110574);
            }

            mAngle.y = mPrevAngle.y;
            return 1;
        }
    }
    return 0;
}

void daPly_c::UpdateAirMovement(int accel, int decel) {
    extern s16 data_0209f4a0[];
    int targetSpeed;

    if (param1 == 1)
        accel <<= 1;

    if (data_0209f498[gActivePlayerSlot].mag != 0) {
        if (mClsnFlags & 2) {
            int t = cstd::atan2(mWallNormal.x, mWallNormal.z);
            if (AngleDiff((s16)(t + 0x8000), mPrevAngle.y) < 0x2000) {
                if (mHorzSpeed >= 0x3000)
                    mHorzSpeed = 0x3000;
            }
        }
        if (IsState(data_ov002_0211055c)) {
            targetSpeed = ScaleByCharFactor(0x3c000);
            s16 yawDiff = AngleDiff(mDesiredAngleY, mAngle.y);
            yawDiff = yawDiff + 0x4000;
            s16 cosine = FX_SinCosTable_[((u16)yawDiff >> 4) * 2];
            targetSpeed = FX_MUL(targetSpeed, cosine);
            if (targetSpeed < 0)
                targetSpeed = -targetSpeed;
            if (targetSpeed < 0xa000)
                targetSpeed = 0xa000;
        } else {
            targetSpeed = ScaleByStickMag(ScaleByCharFactor(0x21000), ScaleByCharFactor(0xa000));
        }

        s16 targetYaw = mDesiredAngleY;
        if (mHorzSpeed != 0) {
            if (AngleDiff(mPrevAngle.y, targetYaw) > 0x6000) {
                targetYaw = targetYaw + 0x8000;
                targetSpeed = -targetSpeed;
            }
            ApproachAngle(&mPrevAngle.y, targetYaw, 0x10, 0x100, 0);
        } else {
            mPrevAngle.y = targetYaw;
        }
    } else {
        targetSpeed = 0;
        accel = decel;
    }

    ApproachLinear(mHorzSpeed, targetSpeed, accel);

    if (AngleDiff(mPrevAngle.y, mAngle.y) < 0x4000)
        return;

    if (mHorzSpeed >= 0x10000)
        mHorzSpeed -= 0x2000;
}

void daPly_c::ApplyQuicksandToJump() {
    if (mSinkDepth <= 0x1000)
        return;
    if (mQuicksandJumpTimer == 0) {
        mSpeed.y = FX_MUL(mSpeed.y, 0x900);
        mHorzSpeed >>= 1;
        mJumpedFromQuicksand = 1;
    } else {
        if (mSinkDepth < 0xb000)
            mSinkDepth = 0xb000;
    }
}

int daPly_c::TryQuicksandJump() {
    if (mSinkDepth < 0xb000)
        return 0;
    ChangeState(data_ov002_021104cc);
    return 1;
}

/* Called by the St_BackFlip, St_LongJump and St_SideFlip inits: a Mega player (mIsMega) cannot
 * flip, so it switches to St_Jump and returns 1; otherwise 0. */
int daPly_c::TryMegaJump() {
    if (mIsMega == 0)
        return 0;
    ChangeState(data_ov002_0211019c);
    return 1;
}

int daPly_c::TrySteepJump() {
    int thr;
    if (IsFacingDownhill())
        return 0;
    switch (GetFloorClass()) {
    case 4:
    case 5:
        thr = 0xf74;
        break;
    case 3:
        thr = 0xf04;
        break;
    default:
        thr = 0xddb;
        break;
    case 1:
    case 2:
        thr = 0xddb;
        break;
    }
    if (mFloorNormal.y > thr)
        return 0;
    ChangeState(data_ov002_021103f4);
    return 1;
}

int daPly_c::CheckFallDamage() {
    extern dCamera_c *gCamera;
    int fallHeight;

    fallHeight = mPeakY - mPos.y;
    ShakeCameraOnWarioLanding();

    if (WasState(&data_ov002_02110454) != 0 || WasState(&data_ov002_02110484) != 0 || mIsMega != 0)
        return 0;

    if (TryEnterBigFallLanding() != 0)
        return 2;

    if (fallHeight > 0xbb8000) {
        mStateStep = 2;
        mHurtDamage = 0;
        ChangeState(data_ov002_02110094);

        if (TakeDamage(0x400, 1) != 0) {
            {
                u8 *p = &mStateStep;
                *p &= 1;
            }
            ChangeState(data_ov002_0211010c);
            return 1;
        }

        gCamera->ShakeFromPoint(&mPos, 0x7d0000);
        mIsFallScreaming = 0;
        Sound::PlayCharVoice(mCharacter, 7, mCamSpacePos);
    } else if (fallHeight > 0x47e000) {
        if (FloorIsSlippery() == 0) {
            if (TakeDamage(0x200, 1) != 0) {
                if (IsState(data_ov002_02110094) != 0) {
                    {
                        u8 *p = &mStateStep;
                        *p &= 1;
                    }
                    ChangeState(data_ov002_0211010c);
                } else {
                    Die(2);
                }
                return 1;
            }

            StartScaleAnim(1);
            mSpeed.y = 0;
            gCamera->ShakeFromPoint(&mPos, 0x7d0000);
            mIsFallScreaming = 0;
            Sound::PlayCharVoice(mCharacter, 7, mCamSpacePos);
        }
    }

    mPeakY = mPos.y;
    return 0;
}

int daPly_c::TryEnterBigFallLanding() {
    signed char c = gCurrentSublevel;

    if (c == 0x13 || c == 0xa || c == 0x10 || c == 0x22) {
        int val = mSurfaceType;
        if (val == 1 || val == 0xe) {
            return 0;
        }

        if (!mMeshClsn.IsOnGround()) {
            return 0;
        }

        dBgPi *cr = mMeshClsn.GetFloorResult();
        if (cr->GetClsnID() != -1) {
            if (dActor_c::FindWithID(cr->GetClsnID()) != 0) {
                return 0;
            }
        }

        int diff = mPeakY - mPos.y;
        if (diff > 0x3e8000 && mFloorNormal.y >= 0xddb) {
            mStateStep = 0;
            if (IsState(data_ov002_021105bc)) {
                mStateStep = 1;
            } else if (IsState(data_ov002_021105a4)) {
                mStateStep = 2;
            } else {
                if (WasState(&data_ov002_021101e4)) {
                    mAngle.y = mPrevAngle.y;
                }
            }

            mStateArg = 0;
            if (c == 0x10) {
                mStateArg = 1;
            } else if (c == 0x22) {
                mStateArg = 2;
            }

            ChangeState(data_ov002_0211040c);
            return 1;
        }
    }
    return 0;
}

void daPly_c::ShakeCameraOnWarioLanding() {
    extern dCamera_c *gCamera;
    if (param1 != 2)
        return;
    if (mPeakY - mPos.y < 0x190000)
        return;
    gCamera->ShakeFromPoint(&mPos, 0x320000);
}

struct Player3078 { char p[0x400]; };
int daPly_c::WasState(void *s) {
    return mPrevState == s;
}

/* Five instructions, and every one of them is in the source now:
     ldr r0, [r0, #0x370]   -> mState
     cmp r0, r1             -> == &state
     moveq r0, #1 / movne r0, #0
     bx lr
   The moveq/movne pair is the compiler normalising to a truth value, which is
   what makes bool the honest return type rather than int -- contrast the
   dBgCh_Actr accessors, which return a raw mask straight out of an `and`.

   The parameter is a reference, so the caller passes an address and this
   compares pointer identity: two distinct State objects with identical
   contents are NOT the same state. That is the whole semantic. */
bool daPly_c::IsState(daPly_c::State &state) {
    return mState == &state;
}

/* The parameter is a REFERENCE -- the ROM name says RNS_5StateE -- so it is
 * taken as one and bound to a local pointer, leaving every expression in the
 * body exactly as it was.
 */

int daPly_c::ChangeState(daPly_c::State &state) {
    extern dCamera_c *gCamera;
    daPly_c::State *newState = &state;
    mRequestedState = newState;

    {
        daPly_c::State *cur;
        int ok;
        /* Test the pointer-to-member itself, not `*(void**)&cur->mCleanup`:
           taking the ADDRESS of one makes mwcc materialise the whole 8-byte
           pmf first and costs 4 words. */
        cur = mState;
        if (cur == 0)
            ok = 1;
        else if (cur->mCleanup == 0)
            ok = 1;
        else
            ok = (this->*(cur->mCleanup))();
        if (!ok) return 0;
    }

    if (mState == &data_ov002_0211022c
        && (unsigned short)(mStateFlags & 0x400) == 0
        && mIsNoControl != 0
        && newState != &data_ov002_0211013c
        && newState != &data_ov002_0211067c
        && newState != &data_ov002_021106ac
        && newState != &data_ov002_0211022c)
    {
        return 0;
    }

    if (IsHoldingObject(this)) {
        if (newState == &data_ov002_0211013c) {
            mStateStep = 1;
            newState = &data_ov002_02110364;
        }
    }

    mLoopingSoundHandle = 0;
    mParticle3 = 0;
    mParticle2 = mParticle3;
    mParticle1 = mParticle2;

    mPrevState = mState;
    mState = newState;

    mHideShadow = 0;
    mIsBodyClsnEnabled = 1;
    mSkipGroundUpdate = 0;

    mModelOffsetZ = 0;
    mModelOffsetY = mModelOffsetZ;

    mIsInAirState = 0;
    mTongueHitDist = 0;

    mAngle.z = 0;
    mAngle.x = mAngle.z;

    mIsControlDisabled = 0;
    mDetectWater = 0;
    mAttackClashed = 0;

    mStateFlags &= ~0x200;

    {
        int v1 = 0x4000;
        int v2 = 0x4b000;
        v1 = -v1;
        v2 = -v2;
        mVertAccel = v1;
        mTerminalVelocity = v2;
    }

    mStateTimer = 0;

    ClearBraking();

    mIsTakingDamage = 0;
    ClearNoControl();

    ResetHeadAndSpineRot();

    if (gCamera != 0) {
        gCamera->SetDefaultState(mPlayerNo);
    }

    {
        daPly_c::State *s = mState;
        if (s->mInit == 0)
            return 1;
        return (this->*(s->mInit))();
    }
}

/* _020bdef0, _020bdd9c, _020e032c and __cxa_vec_delete come from decl_common.h
   above; redeclaring one here with `char *` where that header says `void *`
   is not a redeclaration but an attempt to overload a C-linkage name, which
   mwccarm rejects outright. EndMega is a daPly_c member now and
   comes from daPly_c.h. */

int daPly_c::CleanupResources() {
    void UnloadSilverStarAndNumber(void);
    void UnloadKeyModels(int n);
    extern AnimFile gYHeadEatOutAnimationFile;
    extern AnimFile gBMarioStartAnimationFile;
    extern AnimFile gYHeadEatAnimationFile;
    int i;

    EndMega();
    EndVanish();
    EndMetal();
    EndWings();
    for (i = 0; i < 4; i++) {
        int j;
        if (mModels.mBodyModels[i] != 0)
            delete mModels.mBodyModels[i];
        if (mModels.mHeadModels[i] != 0)
            delete mModels.mHeadModels[i];
        j = i + 4;
        if (mModels.mHeadModels[j] != 0)
            delete mModels.mHeadModels[j];
        {
            int *q = mModels.mBodyTexParams[i];
            if (q != 0)
                ::operator delete[]((void *)q);
            q = mModels.mHeadTexParams[i];
            if (q != 0)
                ::operator delete[]((void *)q);
            q = mModels.mHeadTexParams[j];
            if (q != 0)
                ::operator delete[]((void *)q);
        }
    }
    if (mModels.mBodyModels[4] != 0)
        delete mModels.mBodyModels[4];
    if (mModels.mSleepBubbleModel != 0)
        delete mModels.mSleepBubbleModel;
    {
        if (mTrailPos != 0)
            delete[] mTrailPos;
        if (mTrailFlags != 0)
            ::operator delete[](mTrailFlags);
        if (mHeldObjQueue != 0)
            ::operator delete[]((void *)mHeldObjQueue);
    }
    ((data_ov002_020ff480[mCharFileBase + (param1 & 3)]))->Release();
    if (IsVsMode())
        ReleaseVsAnimFiles();
    gMarioModelModelFile.Release();
    gLuigiModelModelFile.Release();
    gWarioModelModelFile.Release();
    gYoshiModelModelFile.Release();
    gMarioHeadCapModelFile.Release();
    gLuigiHeadCapModelFile.Release();
    gWarioHeadCapModelFile.Release();
    gMarioHeadNocapModelFile.Release();
    gLuigiHeadNocapModelFile.Release();
    gWarioHeadNocapModelFile.Release();
    gYoshiHeadModelFile.Release();
    gYoshiHeadFillModelFile.Release();
    gCarryPoseAnimationFile.Release();
    gWCarryPoseAnimationFile.Release();
    gYHeadEatOutAnimationFile.Release();
    gYHeadEatAnimationFile.Release();
    gYHeadEatFailAnimationFile.Release();
    gYHeadEatSuccessAnimationFile.Release();
    gWingFlutterAnimationFile.Release();
    gTxWaitTextureSequenceFile.Release();
    gTxSdownTextureSequenceFile.Release();
    gTxBkdwnTextureSequenceFile.Release();
    gTxJfdwnTextureSequenceFile.Release();
    gTxFirejmpTextureSequenceFile.Release();
    gTxFjpendTextureSequenceFile.Release();
    gLTxWaitTextureSequenceFile.Release();
    gLTxSdownTextureSequenceFile.Release();
    gLTxBkdwnTextureSequenceFile.Release();
    gLTxJfdwnTextureSequenceFile.Release();
    gLTxFirejmpTextureSequenceFile.Release();
    gLTxFjpendTextureSequenceFile.Release();
    gWTxWaitTextureSequenceFile.Release();
    gWTxSdownTextureSequenceFile.Release();
    gWTxBkdwnTextureSequenceFile.Release();
    gWTxJfdwnTextureSequenceFile.Release();
    gWTxFirejmpTextureSequenceFile.Release();
    gWTxFjpendTextureSequenceFile.Release();
    gYTxWaitTextureSequenceFile.Release();
    gYTxSdownTextureSequenceFile.Release();
    gYTxBkdwnTextureSequenceFile.Release();
    gYTxJfdwnTextureSequenceFile.Release();
    gYTxFirejmpTextureSequenceFile.Release();
    gYTxFjpendTextureSequenceFile.Release();
    gLTxBodytransTextureSequenceFile.Release();
    gLTxHeadtransTextureSequenceFile.Release();
    if (!IsVsMode()) {
        data_ov002_0210d9a8.Release();
        data_ov002_02110aa4.Release();
        data_ov002_0210da38.Release();
        gBMarioStartAnimationFile.Release();
        gNCarryPoseAnimationFile.Release();
        data_ov002_0210e7e8.Release();
        data_ov002_0210e450.Release();
        data_ov002_0210e788.Release();
        data_ov002_0210e1e8.Release();
        data_ov002_0210e1e0.Release();
        data_ov002_0210e4d0.Release();
        data_ov002_0210e4e8.Release();
        data_ov002_0210e1d0.Release();
        data_ov002_0210e800.Release();
        data_ov002_0210e4b8.Release();
        data_ov002_0210e270.Release();
        data_ov002_0210e458.Release();
        data_ov002_0210ea70.Release();
        data_ov002_0210e540.Release();
        data_ov002_0210e8e8.Release();
        data_ov002_0210eca8.Release();
        data_ov002_0210ec98.Release();
        data_ov002_0210e600.Release();
        data_ov002_0210ea88.Release();
        data_ov002_0210e910.Release();
        data_ov002_0210e460.Release();
        data_ov002_0210e2f0.Release();
        data_ov002_0210e958.Release();
        data_ov002_0210eb38.Release();
        data_ov002_0210e660.Release();
        data_ov002_0210ea30.Release();
        data_ov002_0210e3e8.Release();
        data_ov002_0210eb90.Release();
        data_ov002_0210e6b8.Release();
        data_ov002_0210e620.Release();
        data_ov002_0210e6a0.Release();
        data_ov002_0210eb58.Release();
        data_ov002_0210e3e0.Release();
        data_ov002_0210eb10.Release();
        data_ov002_0210e708.Release();
        data_ov002_0210ebc8.Release();
        data_ov002_0210e6e0.Release();
        gYTxSleepWaitTextureSequenceFile.Release();
        data_ov002_0210ec40.Release();
        data_ov002_0210e738.Release();
        data_ov002_0210e250.Release();
        data_ov002_0210ec10.Release();
        data_ov002_0210ec00.Release();
        data_ov002_0210e728.Release();
    }
    if (mLoadedResourceFlags & 1)
        UnloadSilverStarAndNumber();
    if (mLoadedResourceFlags & 2)
        data_ov002_0210da40.Release();
    if (mLoadedResourceFlags & 4)
        data_ov002_0210d9a0.Release();
    if (mLoadedResourceFlags & 8)
        data_ov002_0210d9c0.Release();
    if (mLoadedResourceFlags & 0x10)
        UnloadKeyModels(mKeyModelId);
    if (!IsVsMode()) {
        if (mLoadedResourceFlags & 0x20) {
            data_ov002_0210e6f8.Release();
            gWingModelModelFile.Release();
            data_ov002_0210e780.Release();
        }
    } else {
        gWingModelModelFile.Release();
    }
    if (mLoadedResourceFlags & 0x40) {
        u32 idx = mHatCharacter;
        if (idx == param1)
            idx = mPrevCharacter;
        ((data_ov002_020ff480[mCharFileBase + idx]))->Release();
    }
    return 1;
}

/* Vtable slot 12. Empty override; daPly_c does nothing when marked for destruction.
 */
void daPly_c::OnPendingDestroy() {}

int daPly_c::Render() {
    struct VObj {
        virtual void d00();
        virtual void d04();
        virtual void d08();
        virtual void d0c();
        virtual void d10();
        virtual void m14(void* a);
        virtual void m18(void* a, void* b);
    };
    extern Matrix4x3 gScratchMtx;
    if (IsVsMode()) {
        if (data_0209fc5c[mPlayerNo] == 0)
            return 1;
    }
    if (this->IsState(data_ov002_021100c4)) {
        if (mInvincibleTimer & 2)
            return 1;
    } else {
        if (mInvincibleTimer & 1)
            return 1;
    }
    if (mOpacity == 0)
        return 1;
    if (!(mFlags & 0x10)) {
        dExtAnm2Model_c *bodyMdl;
        int i;
        bodyMdl = mModels.mBodyModels[this->GetBodyModelID(mBodyModelId, 1)];
        if (mIsBalloon == 0) {
            bodyMdl->ApplyOpacity(mOpacity, 0);
            {
                if (IsVsMode()) {
                    if (param1 == 3) {
                        int *p = (int *)(int)&bodyMdl->data;
                        BMD_File *hdr = (BMD_File *)p[0];
                        BMD_Material *rec = (BMD_Material *)p[1];
                        u32 i2;
                        for (i2 = 0; i2 < hdr->numMaterials; i2++) {
                            rec->texImageParam = mVsYoshiMaterialParam;
                            rec++;
                        }
                    }
                }
            }
            bodyMdl->dExtSimpleModel_c::Render(&mScale);
            if (param1 == 1) {
                mModels.mTexSeqPlayer[0].Update(mModels.mBodyModels[1]->data);
                mModels.mTexSeqPlayer[0].currFrame = mPlayerTexFrame << 12;
            }
            func_ov002_020e3e00(bodyMdl, &mScale, mOpacity);
            if (mDrawnHasWings != 0) {
                mModels.mAnmModel2.ApplyOpacity(mOpacity, 0);
                if (mBodyModelId == 3) {
                    Matrix4x3_FromTranslation(&gScratchMtx, -0x1b33, -0x666, 0);
                    Matrix4x3_ApplyInPlaceToRotationZ(&gScratchMtx, 0x4000);
                    MTX_Concat43(&gScratchMtx, &bodyMdl->data.transforms[8], &gScratchMtx);
                    ((VObj *)((char *)&mModels.mAnmModel2))->m18(&gScratchMtx, &mScale);
                } else {
                    mModels.mAnmModel2.Virtual18((u32)&bodyMdl->data.transforms[15], &mScale);
                }
            }
        } else {
            mModels.mAnmModel1.ApplyOpacity(mOpacity, 0);
            mModels.mAnmModel1.Render(&mScale);
        }
        i = GetHeadModelID(mBodyModelId, 1);
        {
            dExtSimpleModel_c *mdl4 = mModels.mHeadModels[i];
            if (mdl4 != 0 && i != 9 && i != 8) {
                mdl4->ApplyOpacity(mOpacity, 0);
                {
                    if (IsVsMode()) {
                        if (param1 == 3) {
                            int *p = (int *)(int)&mModels.mHeadModels[i]->data;
                            BMD_File *hdr = (BMD_File *)p[0];
                            BMD_Material *rec = (BMD_Material *)p[1];
                            u32 i2;
                            for (i2 = 0; i2 < hdr->numMaterials; i2++) {
                                rec->texImageParam = mVsYoshiMaterialParam;
                                rec++;
                            }
                        }
                    }
                }
                if (i == 3) {
                    mModels.mHeadModels[i]->dExtSimpleModel_c::Render(&mScale);
                } else {
                    Matrix4x3 *dst = mModels.mHeadModels[i]->data.transforms;
                    Matrix4x3 *src = &bodyMdl->data.transforms[15];
                    *dst = *src;
                    ((VObj *)(char *)mModels.mHeadModels[i])->m14(&mScale);
                }
                if (param1 == 1) {
                    mModels.mTexSeqPlayer[1].Update(mModels.mHeadModels[1]->data);
                    mModels.mTexSeqPlayer[1].currFrame = mPlayerTexFrame << 12;
                }
                if (IsChangingCap() == 0) {
                    mModels.mTexSeqBody[mBodyModelId].Update(mModels.mHeadModels[i]->data);
                }
                func_ov002_020e3e00((dExtSimpleModel_c *)(char *)mModels.mHeadModels[i], &mScale,
                                    mOpacity);
                if (HasSleepBubble()) {
                    mModels.mSleepBubbleModel->Render(&mSleepBubbleScale);
                }
            }
        }
    }
    return 1;
}

//
/* decl_common.h is deliberately NOT included. This file declares its callees
   concretely -- `const int *`, `unsigned int`, `dExtSimpleModel_c *` -- while the header
   declares the same symbols with generic `void*`/`int`. Under `extern "C"`
   those are not compatible redeclarations but illegal overloads, so the file
   did not compile AT ALL (errors on the MTX_Concat33, ClearMaterialFlags and
   func_ov002_020e3e00 lines) for as long as the include was here -- which is
   why no gate ever noticed: an uncompilable file is dropped by all of them.
   Only two declarations were ever needed from the header; they are restated
   below under their real names. */
/* Were spelled `func_02111b64` / `func_02111b6c` -- invented names that
       exist in no symbols.txt anywhere in config/. ov002's own relocs record
       both sites as `kind:load` to an address claimed by 17 and 13 modules
       respectively (config/arm9/overlays/ov002/relocs.txt:6676-6677). A `load`
       cannot answer a function, which rules out ov012/ov025/ov045/ov052; of
       the data claimants that remain, ov055 alone declares BOTH addresses
       unambiguous `kind:bss`. ov017 and ov033 are clean at 0x02111b6c but
       ambiguous at 0x02111b64; every other candidate is ambiguous at both. */

extern "C" void func_ov002_020e3e00(dExtSimpleModel_c *obj, Vector3 *vec, unsigned int opacity) {
    extern Matrix4x3 gScratchMtx;
    void func_0203c178(void *m, int sx, int sy, int sz);
    int ip = (gCurrentSublevel == 0x2f);

    if (!ip) {
        if (gCurrentSublevel != 5)
            return;
        if (gCurrentAreaId != 3)
            return;
    }

    if (ip) {
        int ok;
        if (data_ov055_02111b6c == 0 || (data_ov055_02111b64 & 0x20000) != 0)
            ok = 1;
        else
            ok = 0;
        if (!ok) return;
    }

    Matrix4x3 saved;
    Matrix4x3 *src = &obj->mat4x3;
    saved = *src;

    int r0;
    if (ip)
        r0 = 0;
    else
        r0 = 0x1086000;
    int t = r0 >> 3;
    t <<= 1;
    int diff = t - src->t.x;
    src->t.x = diff;

    func_0203c178(&gScratchMtx, -0x1000, 0x1000, 0x1000);
    MTX_Concat33(&src->r, &gScratchMtx.r, &src->r);

    obj->ClearMaterialFlags(0x80);
    obj->SetMaterialFlags(0x40);
    obj->dExtSimpleModel_c::Render(vec);
    obj->ApplyOpacity(opacity, 0);
    obj->SetMaterialFlags(0x80);
    obj->ClearMaterialFlags(0x40);

    *src = saved;
}

int daPly_c::func_ov002_020e3f90() {
    extern Matrix4x3 gScratchMtx;
    Vector3s angs;
    Vector3 v;
    Vector3 tgt;
    daPly_c *p;
    unsigned int n;
    char* m;

    if (mGrabbedByActor == 0)
        return 0;
    if (mGrabbedByActor->mCarryMatrix == 0)
        return 0;

    v.x = 0;
    v.y = 0;
    v.z = 0;
    gScratchMtx = *mGrabbedByActor->mCarryMatrix;
    p = (daPly_c *)mGrabbedByActor;
    if (IsPlayerActor(p)) {
        if (!IsHoldingObject(p))
            return 0;
        if (!IsFlagSet(this, 0x4000))
            return 0;
        if ((unsigned int)(((int)p->mCharFileBase >> 2) - 0x6c) <= 1) {
            tgt.x = -0x3000;
            tgt.y = -0x1000;
            tgt.z = -0x4000;
            angs.x = -0x2000;
            angs.y = -0x1000;
            angs.z = -0x1000;
        } else {
            tgt.x = 0;
            tgt.y = -0x3000;
            tgt.z = -0x4000;
            angs.x = 0x1000;
            angs.y = 0x7000;
            angs.z = 0;
        }
        ApproachLinear(mStateTarget.x, tgt.x, 0x400);
        ApproachLinear(mStateTarget.y, tgt.y, 0x400);
        ApproachLinear(mStateTarget.z, tgt.z, 0x400);
        ApproachAngle(&mAngle.x, angs.x, 0x10, 0x1000, 0x100);
        ApproachAngle(&mAngle.y, angs.y, 0x10, 0x1000, 0x100);
        ApproachAngle(&mAngle.z, angs.z, 0x10, 0x1000, 0x100);
        Matrix4x3_ApplyInPlaceToTranslation(&gScratchMtx, mStateTarget.x, mStateTarget.y,
                                            mStateTarget.z);
        Matrix4x3_ApplyInPlaceToRotationY(&gScratchMtx, mAngle.y);
        Matrix4x3_ApplyInPlaceToRotationX(&gScratchMtx, mAngle.x);
        Matrix4x3_ApplyInPlaceToRotationZ(&gScratchMtx, mAngle.z);
    } else {
        if (IsActorID(p, 0xbd)) {
            Matrix4x3_ApplyInPlaceToTranslation(&gScratchMtx, 0x5800, -0x6800, -0x2000);
            Matrix4x3_ApplyInPlaceToRotationXYZExt(&gScratchMtx, 0x3c71, 0x38e, -0x4e38);
        } else {
            Matrix4x3_ApplyInPlaceToTranslation(&gScratchMtx, 0x5800, 0x5000, 0xb000);
            Matrix4x3_ApplyInPlaceToRotationXYZExt(&gScratchMtx, -0x600, -0x2600, 0);
        }
    }
    mShadowMatrix = gScratchMtx;
    v.x = gScratchMtx.t.x;
    v.y = gScratchMtx.t.y;
    v.z = gScratchMtx.t.z;
    mPos.x = v.x << 3;
    mPos.y = v.y << 3;
    mPos.z = v.z << 3;
    mPrevAngle.y = mGrabbedByActor->mAngle.y;
    n = GetBodyModelID(param1 & 0xff, 0);
    m = (char *)mModels.mBodyModels[n];
    ((dExtSimpleModel_c *)m)->mat4x3 = gScratchMtx;
    mModels.mAnmModel2.mat4x3 = gScratchMtx;
    n = GetHeadModelID(param1 & 0xff, 0);
    if (n != 9 && n != 8) {
        m = (char *)mModels.mHeadModels[n];
        if (m != 0) {
            ((dExtSimpleModel_c *)m)->mat4x3 = gScratchMtx;
        }
    }
    return 1;
}

void daPly_c::GetShadowSize(int *p1, int *p2) {
    int v;
    int m;
    *p1 = (mModelOffsetY + (mPos.y - mSinkDepth) + 0xf000) - mGroundY;
    if (mIsBalloon != 0)
        *p1 -= 0x70000;
    if (*p1 <= 0x1000) *p1 = 0x1000;
    m = 0x64000;
    if (mIsMega != 0) {
        m = mScale.y * 0x64;
    } else if (mIsBalloon != 0) {
        m = 0xc8000;
    }
    v = FX_MUL(*p1, 0x180);
    *p2 = m - v;
    if (*p2 < 0xa000) *p2 = 0xa000;
    *p1 += 0x28000;
}

void daPly_c::func_ov002_020e444c() {
    extern union Matrix4x3 gScratchMtx;
    int depth, radius;

    if (func_ov002_020e3f90() == 0) {
        int y = mModelOffsetY + (mPos.y - mSinkDepth) + 0xf000;
        if (mIsBalloon != 0)
            y -= 0x70000;
        Matrix4x3_FromTranslation(&gScratchMtx, mPos.x >> 3, y >> 3, mPos.z >> 3);
        mShadowMatrix = gScratchMtx;

        {
            Vector3 out;
            Vector3 src;
            int offsetZ = mModelOffsetZ;
            src.y = mModelOffsetY - mSinkDepth;
            src.z = offsetZ;
            src.x = 0;
            Vec3_RotateYAndTranslate(&out, &mPos, mAngle.y, &src);
            Matrix4x3_FromTranslation(&gScratchMtx, out.x >> 3, out.y >> 3, out.z >> 3);
        }

        Matrix4x3_ApplyInPlaceToRotationY(&gScratchMtx, mAngle.y);
        Matrix4x3_ApplyInPlaceToRotationX(&gScratchMtx, mAngle.x);
        Matrix4x3_ApplyInPlaceToRotationZ(&gScratchMtx, mAngle.z);

        if (mIsBalloon == 0) {
            int bodyID = GetBodyModelID(param1 & 0xff, 0);
            mModels.mBodyModels[bodyID]->mat4x3 = gScratchMtx;
            mModels.mAnmModel2.mat4x3 = gScratchMtx;
        } else {
            mModels.mAnmModel1.mat4x3 = gScratchMtx;
        }

        {
            int r0 = GetHeadModelID(param1 & 0xff, 0);
            if (r0 != 9 && r0 != 8) {
                dExtSimpleModel_c *q = mModels.mHeadModels[r0];
                if (q != 0) {
                    q->mat4x3 = gScratchMtx;
                }
            }
        }

        if (HasSleepBubble() != 0) {
            int z = FX_MUL(mSleepBubbleScale.z, 0x2400) + 0xc000;
            Matrix4x3_ApplyInPlaceToTranslation(&gScratchMtx, 0, 0x7000, z);
            mModels.mSleepBubbleModel->mat4x3 = gScratchMtx;
        }
    }

    GetShadowSize(&depth, &radius);

    if ((mOpacity | mIsVanish) == 0)
        mHideShadow = 1;

    if (mMeshClsn.IsOnGround() != 0) {
        dBgPi *fr = mMeshClsn.GetFloorResult();
        if (fr->GetClsnID() != -1) {
            void *a = dActor_c::FindWithID(fr->GetClsnID());
            if (a != 0) {
                if (IsActorID((dActor_c *)a, 0xa1)) {
                    depth += 0x3c000;
                }
            }
        }
    }

    if (mHideShadow != 0)
        return;

    DropShadowRadHeight(mShadowModel, mShadowMatrix, radius, depth, 0xf);
}

// local extern: include-free shard, the call passes the object as an untyped pointer so it cannot use the header member

void daPly_c::func_ov002_020e4768() {
    extern Matrix4x3 gScratchMtx;
    unsigned int mid;
    dExtAnm2Model_c *comp;
    int idx;

    mid = GetBodyModelID(param1 & 0xff, 0);
    comp = mModels.mBodyModels[mid];
    comp->func_020167a4();

    func_ov002_020e640c();

    mid = GetBodyModelID(param1 & 0xff, 0);
    comp = mModels.mBodyModels[mid];
    comp->data.UpdateVertsUsingBones();

    idx = GetHeadModelID(param1 & 0xff, 0);

    if (idx == 3) {
        comp = mModels.mBodyModels[GetBodyModelID(param1 & 0xff, 0)];
        mModels.mHeadModels[idx]->Virtual10(comp->data.transforms[15]);
    }

    {
        if (IsHoldingObject(this)) {
            mid = GetBodyModelID(param1 & 0xff, 0);
            comp = mModels.mBodyModels[mid];
            gScratchMtx = comp->mat4x3;

            mid = GetBodyModelID(param1 & 0xff, 0);
            comp = mModels.mBodyModels[mid];
            MTX_Concat43(&comp->data.transforms[14], &gScratchMtx, &gScratchMtx);

            mHeldObjMatrix = gScratchMtx;
            mCarryMatrix = &mHeldObjMatrix;
        }
    }

    mid = GetBodyModelID(param1 & 0xff, 0);
    comp = mModels.mBodyModels[mid];
    gScratchMtx = comp->mat4x3;

    mid = GetBodyModelID(param1 & 0xff, 0);
    comp = mModels.mBodyModels[mid];
    MTX_Concat43(&comp->data.transforms[15], &gScratchMtx, &gScratchMtx);

    mHeadMatrix = gScratchMtx;
}

dExtAnm2Model_c *daPly_c::GetBodyModel() {
    int id = GetBodyModelID(mBodyModelId, 1);
    return mModels.mBodyModels[id];
}

int daPly_c::func_ov002_020e4990() {
    int id;
    id = GetBodyModelID(param1 & 0xff, 0);
    mModels.mBodyModels[id]->func_0201628c(8);
    if (!IsHoldingObject(this))
        return 0;
    if (IsAnim(0x30) || IsAnim(0x2f) || IsAnim(0x33) || IsAnim(0x18) || IsAnim(0x8a) ||
        IsAnim(0x87) || IsAnim(0x8b) || IsAnim(0x6d) || IsAnim(0x6f) || IsAnim(0x6c) ||
        IsAnim(0x91) || IsAnim(0x8e) || IsAnim(0x90) || IsAnim(0x8f) || IsAnim(0x43) ||
        IsAnim(0x5b) || IsAnim(0x58) || IsAnim(0x81) || IsAnim(0x80) || IsAnim(0xaf) ||
        IsAnim(0xb0))
        return 0;
    id = GetBodyModelID(param1 & 0xff, 0);
    mModels.mBodyModels[id]->func_020162a4(8);
    return 1;
}

void daPly_c::UpdateModels() {
    u8 save_6fd;
    u8 save_6f9;
    u8 save_6fb;
    u8 save_6ff;

    UpdateCharacterChange();

    save_6fd = mIsBalloon;
    save_6f9 = mIsMetal;
    save_6fb = mIsVanish;
    save_6ff = mHasWings;

    mPowerupBlinkOn = 0;
    if (mPowerupTimer < 63) {
        mPowerupBlinkOn = (u8)(mPowerupTimer & 1);
        if (mPowerupBlinkOn == 0) {
            if (mHasWings == 1 || mIsVanish != 0) {
                mIsVanish = 0;
                mHasWings = mIsVanish;
            }
            if (mIsMetal != 0) {
                u32 v;
                u32 id;
                dExtAnm2Model_c *dst;
                dExtAnm2Model_c *src;
                SharedFilePtr *poolEntry;
                char* p;

                mIsMetal = 0;
                v = param1;
                id = GetBodyModelID((u8)v, 0);
                dst = mModels.mBodyModels[id];
                src = mModels.mBodyModels[4];
                poolEntry = data_ov002_020ff480[mCharFileBase + v];
                p = (char *)poolEntry->filePtr;
                dst->Copy(*src, p, 0);
            }
        }
    }

    if (mBalloonTimer < 63) {
        if (mIsBalloon != 0) {
            mIsBalloon = (u8)(mBalloonTimer & 1);
            mHideShadow = 0;
            if (mIsBalloon == 0) {
                mOpacity = 0;
            } else {
                mOpacity = 0x1f;
            }
        }
    }

    func_ov002_020e444c();
    func_ov002_020e4990();
    func_ov002_020e4768();

    mBodyModelId = (u8)param1;
    mDrawnIsBalloon = mIsBalloon;
    mDrawnIsMetal = mIsMetal;
    mPlayerTexFrame = mIsVanish;
    mDrawnHasWings = mHasWings;
    mDrawnHasNoCap = (u8)HasNoCap();

    mIsBalloon = save_6fd;
    mIsMetal = save_6f9;
    mIsVanish = save_6fb;
    mHasWings = save_6ff;
}

/* local extern: the call passes an untyped this, so it cannot use the header method. */
#define LAU(p) (p)

int daPly_c::Behavior() {
    struct C3;
    typedef int (C3::*PMF)();
    struct G_ee90 {
        char pad[0x26c];
        s32 flag26c;
    };
    extern G_ee90 data_0209ee90;
    extern s16 data_0209f4a6;
    s32 scale;
    s32 r2;
    s32 size;
    s32 mul;
    s32 fallFlag;
    Vector3 v0;
    Vector3 v1;

    if (IsVsMode() && data_0209fc5c[mPlayerNo] == 0)
        return 1;

    scale = 0x1000;
    r2 = scale;
    if (mIsMega != 0) {
        scale = 0x3000;
        r2 = 0x4200;
    } else if (mIsBalloon != 0) {
        scale = 0x1400;
        r2 = 0x2000;
    }
    size = FX_MUL(r2, 0x32000);
    mMeshClsn.SetRadius(size);
    mMeshClsn.SetHeight(size);
    mdCcAcPos_c.radius = scale * 0x28;
    mul = 0x96;
    if (IsState(data_ov002_021104e4)
        || IsState(data_ov002_02110514)
        || IsState(data_ov002_02110334)
        || IsState(data_ov002_0211031c)
        || IsState(data_ov002_021105bc)
        || IsState(data_ov002_0211061c)
        || IsState(data_ov002_02110634)) {
        mul = 0x5a;
    }
    mdCcAcPos_c.height = mul * scale;

    if (mIsMega != 0)
        mdCcAcPos_c.flags |= 0x10;
    else
        mdCcAcPos_c.flags &= ~0x10;

    if (data_0209fc68 == 0 && !IsKuppaScriptRunning())
        gActivePlayerSlot = 0;
    else
        gActivePlayerSlot = mPlayerNo;

    if (UpdateEvent() != 0)
        return 1;

    DecIfAbove0_Short(&mStateTimer);
    DecIfAbove0_Short(&mStateWaitTimer);
    DecIfAbove0_Short(&mInvincibleTimer);
    DecIfAbove0_Short(&mJumpComboTimer);
    DecIfAbove0_Short(&mPunchKickCooldown);
    DecIfAbove0_Short(&mStickGraceTimer);
    DecIfAbove0_Short(&mCrouchTimer);
    DecIfAbove0_Short(&mScaleAnimTimer);
    DecIfAbove0_Short(&mHoldHeavyTimer);
    DecIfAbove0_Short(&mClimbCooldown);
    DecIfAbove0_Short(&mWalkTimer);
    DecIfAbove0_Short(&mWaterRunTimer);
    DecIfAbove0_Short(&mQuicksandRunTimer);
    DecIfAbove0_Short(&mQuicksandJumpTimer);
    DecIfAbove0_Short(&mTeleportTimer);

    if (mTeleportTimer == 1)
        gShowTouchScreenArrows = 0;

    if (mIsControlDisabled == 0) {
        DecIfAbove0_Short(&mBalloonTimer);
        if (DecIfAbove0_Short(&mFireTimer) == 0)
            EndFire();
        if (DecIfAbove0_Short(&mPowerupTimer) == 0) {
            EndWings();
            EndVanish();
            EndMetal();
        }
        if (DecIfAbove0_Short(&mMegaTimer) == 0)
            EndMega();

        if (mPrevAreaId != mAreaId) {
            mPrevAreaId = mAreaId;
            mMouthHoldTimer = 0;
        }
        if (DecIfAbove0_Short(&mMouthHoldTimer) == 0 && mObjInMouth != 0)
            func_ov002_020d6790();
    }

    {
        s16 ang = mDesiredAngleY;
        mPrevDesiredAngleY = ang;
        mDesiredAngleY = data_0209f498[gActivePlayerSlot].ang;
        if (data_0209fc68 == 0) {
            s16 add = GetAngleToCamera(0);
            s16 *p = &mDesiredAngleY;
            *p = (s16)(*p + add);
        } else {
            s16 add = GetAngleToCamera(mPlayerNo);
            s16 *p = &mDesiredAngleY;
            *p = (s16)(*p + add);
        }
    }

    CheckWarpRequest();
    UpdateCameraMode();
    TryBecomeFireYoshi();

    {
        daPly_c::State *st = mState;
        if (st->mMain != 0)
            (this->*(st->mMain))();
    }

    if ((u16)(mStateFlags & 0x80) != 0) {
        this->ChangeState(data_ov002_021104fc);
        mStateFlags &= ~0x80;
    }

    if (mIsNoControl != 0)
        fallFlag = 1;
    else
        fallFlag = 0;
    if (gCurrentSublevel == 0x1f && IsState(data_ov002_021104b4) != 0)
        fallFlag = 0;

    if (mIsAirborne == 0 || fallFlag != 0 || mPeakY < mPos.y)
        mPeakY = mPos.y;

    if (mIsAirborne == 0 && mIsFallScreaming != 0) {
        Sound::PlayCharVoice(mCharacter, 0x2e, mCamSpacePos);
        mIsFallScreaming = 0;
    }
    if (mIsAirborne != 0 && mIsFallScreaming == 0 && IsState(data_ov002_02110454) == 0 &&
        (mPeakY - mPos.y) > 0x47e000) {
        mIsFallScreaming = 1;
        Sound::PlayCharVoice(mCharacter, 0x1d, mCamSpacePos);
    }

    if (mIsInShallowWater != 0 && mIsUnderwater == 0 && mIsAirborne == 0)
        SpawnWaterSurfaceEffect(mHorzSpeed);

    mPreClsnAngleY = mAngle.y;
    mStateFlags &= ~0x440;

    if (mHasWings != 0)
        mModels.mAnmModel2.Advance();

    mPreClsnPos = mPos;
    UpdatePosWithSurfaceForces(&mdCcAcPos_c);
    func_ov002_020bf13c();

    {
        s32 *p = (s32 *)LAU((int)&v0);
        s32 z = 0;
        p[0] = z;
        p[1] = z;
        {
            daPly_c::State *st = &data_ov002_0210ffec;
            p[2] = z;
            if (IsState(*st) != 0) {
                if (mIsMega != 0) {
                    s32 t = 0x12c000;
                    v0.y = -t;
                } else {
                    s32 t = 0x64000;
                    v0.y = -t;
                }
            } else if (IsState(data_ov002_021106f4) != 0) {
                v0.y = 0x64000;
            }
        }
    }
    v1.x = v0.x;
    v1.y = v0.y;
    v1.z = v0.z;
    mdCcAcPos_c.SetPosRelativeToActor(v1);
    UpdateGroundCollision();

    if (mIsInShallowWater != 0)
        mGroundSoundType = 3;

    if (data_0209ee90.flag26c != 0) {
        data_0209ee90.flag26c = 0;
        this->ChangeState(data_ov002_021101b4);
        mStateStep = 0;
        this->ChangeState(*reinterpret_cast<daPly_c::State *>(&data_ov002_0210ffec));
    }

    UpdateScaleAnim();
    CheckHitByPlayer();

    {
        u16 t = mInvincibleTimer;
        if (t != 0) {
            if (t == 1)
                mdCcAcPos_c.vulnFlags |= 0x10000000;
            else
                mdCcAcPos_c.vulnFlags &= ~0x10000000;
        }
    }

    mdCcAcPos_c.Clear();
    if (mIsBodyClsnEnabled != 0)
        mdCcAcPos_c.Update();

    if (data_0209fc68 == 0)
        gActivePlayerSlot = 0;
    else
        gActivePlayerSlot = gLocalPlayerId;

    UpdateModels();

    {
        s32 r2 = mTongueHitDist;
        if (r2 != 0) {
            u8 ch = mUseAltBodyModel;
            Matrix4x3 *t4 = &mModels.mHeadModels[(ch << 2) + 3]->data.transforms[3];
            if (r2 < 0)
                r2 = -r2;
            t4->t.z = r2 >> 3;
        }
    }

    data_0209f254 = 0;
    if (param1 == 3) {
        void *p = mHeldObjQueue[0];
        if (p != 0)
            data_0209f254 = ((daYegg_c *)p)->mParamHigh;
    }

    return 1;
}

#undef LAU

// Match: daPly_c::InitResources (ov002:0x020e558c).
// The 0x14-byte block allocated for mHeldObjQueue is zeroed in place with
// mwccarm's __builtin__clear intrinsic: that is the compiler's inline CLEAR
// (5 x 4 strb post-inc, subs/bne) aimed at the heap pointer itself. Value-
// init, placement new, struct assignment and memset all go through a stack
// temporary or an out-of-line __clear/memset call instead.
// Also: decl order td,tx,tz + load order for dBgCh_Gnd pos regs.

s32 daPly_c::InitResources() {
    extern void func_02035644(int *p, int a);
    void LoadSilverStarAndNumber(void);
    void func_02013a00(void);
    int StartWithFarCamera(void);
    extern s8 data_02092114;
    extern u8 gPrevReturnState;
    Vector3 pos;
    unsigned int a, b;
    u8 n8;
    u8 sub;
    int changed;
    int i; unsigned int u;
    u8 f254;
    u8 cur;
    int td, tx, tz;

    a = param1;
    mPlayerNo = (a >> 6) & 3;
    n8 = a >> 8;
    b = param1;
    sub = (b >> 3) & 7;
    mCharacter = b & 7;
    pad_6da[0] = sub;
    changed = 0;
    if (!IsVsMode()) {
        if (SublevelToLevel(gCurrentSublevel) == 0x1d) {
            data_0209f254 = 0;
            cur = mCharacter;
            if (sub != cur) {
                data_02092114 = -1;
                sub = cur;
                data_02092128[mPlayerNo] = mCharacter;
                changed = 1;
            }
        }
        if (data_02092114 >= 0) sub = mCharacter;
    }
    param1 = sub;
    if (!IsCastleFallCutsceneRunning() &&
        (IsVsMode() || (gSaveBlock.file.flags2 & FILE_FLAGS2_INTRO_DONE) != 0 ||
         IsKuppaScriptRunning())) {
        if (mPlayerNo == gLocalPlayerId) {
            LoadCharacterGroup();
            LoadCharacterBgmGroup();
        }
    }
    InitModels();
    if (changed != 0)
        StartCapChange();
    mTrailPos = daPly_AllocTrailPositions();
    mTrailFlags = (u8 *)::operator new[](0x32);
    mHeldObjQueue = (dActor_c **)::operator new[](5 * sizeof(dActor_c *));
    __builtin__clear((void *)mHeldObjQueue, 5 * sizeof(dActor_c *));
    mScale.x = 0x1000;
    mScale.y = 0x1000;
    mScale.z = 0x1000;
    InitBodyClsn();
    mMeshClsn.Init(this, 0x32000, 0x32000, &mPrevAngle, &mAngle);
    func_02035644((int *)&mMeshClsn, 0x28000);
    mTerminalVelocity = -0x4b000;
    mSpawnPos = mPos;
    mSpawnAngleY = mAngle.y;
    mGroundY = 0x80000000;
    mWaterSurfaceY = 0x80000000;
    mToxicSurfaceY = 0x80000000;
    mOpacity = 0x1f;
    mFloorPathID = 0xff;
    mPrevAreaId = mAreaId;
    f254 = data_0209f254;
    if (f254 != 0) {
        if (param1 == 3) {
            mEggParams = f254;
            SpawnEgg();
            if ((f254 & 0x80) != 0) {
                if ((mLoadedResourceFlags & 1) == 0) {
                    LoadSilverStarAndNumber();
                    mLoadedResourceFlags |= 1;
                }
            }
        }
    }
    data_0209f254 = 0;
    if (gPrevReturnState == 1) {
        if (SaveData::HasPlayerLostCap() != 0)
            func_02013a00();
    }
    StartLevelEntry(n8);
    dBgCh_Gnd rc;
    tz = mPos.z;
    tx = mPos.x;
    td = gLevelMaxY;
    pos.x = tx;
    pos.y = td;
    pos.z = tz;
    rc.mProbeHeight = td * 2;
    rc.SetObjAndPos(pos, this);
    rc.StartDetectingWater();
    if (gCurrentSublevel == 0x1d) {
        gReturnSublevel = 2;
        gReturnEntranceId = 0xe;
    }
    if (StartWithFarCamera() != 0) mUseFarCamera = 1;
    mPeakY = mPos.y;
    return 1;
}

/* defined in src/game/actors/d_a_obj1up_logo.cpp */

void daPly_c::InitModels() {
    extern s8 gNumStageStars[];
    extern AnimFile gYHeadEatOutAnimationFile;
    extern AnimFile gYHeadEatAnimationFile;
    extern AnimFile gBMarioStartAnimationFile;
    s32 i;
    s32 j;
    s32 bodyId;
    void* ma;
    void* p;
    s32 n;
    s32 k;
    s32 outer;
    dExtAnmTexPat_c *texseq;
    SharedFilePtr *entry;

    dExtFrameCtrl_c::LoadFile(gCarryPoseAnimationFile);
    dExtFrameCtrl_c::LoadFile(gWCarryPoseAnimationFile);
    dExtFrameCtrl_c::LoadFile(gYHeadEatOutAnimationFile);
    dExtFrameCtrl_c::LoadFile(gYHeadEatFailAnimationFile);
    dExtFrameCtrl_c::LoadFile(gYHeadEatSuccessAnimationFile);
    dExtFrameCtrl_c::LoadFile(gYHeadEatAnimationFile);
    dExtFrameCtrl_c::LoadFile(gWingFlutterAnimationFile);

    if (gNumStageStars[mPlayerNo] != 0) {
        LoadSilverStarAndNumber();
        mLoadedResourceFlags |= 1;
    }

    {
        s32 b = param1;
        s32 a = mCharacter;
        if (a != b) {
        switch (b) {
        case 0:
            dExtSimpleModel_c::LoadFile(data_ov002_0210da40);
            mLoadedResourceFlags |= 2;
            break;
        case 1:
            dExtSimpleModel_c::LoadFile(data_ov002_0210d9a0);
            mLoadedResourceFlags |= 4;
            break;
        case 2:
            dExtSimpleModel_c::LoadFile(data_ov002_0210d9c0);
            mLoadedResourceFlags |= 8;
            break;
        }
    }
    }

    dExtAnmTexPat_c::LoadFile(gTxWaitTextureSequenceFile);
    dExtAnmTexPat_c::LoadFile(gTxSdownTextureSequenceFile);
    dExtAnmTexPat_c::LoadFile(gTxBkdwnTextureSequenceFile);
    dExtAnmTexPat_c::LoadFile(gTxJfdwnTextureSequenceFile);
    dExtAnmTexPat_c::LoadFile(gTxFirejmpTextureSequenceFile);
    dExtAnmTexPat_c::LoadFile(gTxFjpendTextureSequenceFile);
    dExtAnmTexPat_c::LoadFile(gLTxWaitTextureSequenceFile);
    dExtAnmTexPat_c::LoadFile(gLTxSdownTextureSequenceFile);
    dExtAnmTexPat_c::LoadFile(gLTxBkdwnTextureSequenceFile);
    dExtAnmTexPat_c::LoadFile(gLTxJfdwnTextureSequenceFile);
    dExtAnmTexPat_c::LoadFile(gLTxFirejmpTextureSequenceFile);
    dExtAnmTexPat_c::LoadFile(gLTxFjpendTextureSequenceFile);
    dExtAnmTexPat_c::LoadFile(gWTxWaitTextureSequenceFile);
    dExtAnmTexPat_c::LoadFile(gWTxSdownTextureSequenceFile);
    dExtAnmTexPat_c::LoadFile(gWTxBkdwnTextureSequenceFile);
    dExtAnmTexPat_c::LoadFile(gWTxJfdwnTextureSequenceFile);
    dExtAnmTexPat_c::LoadFile(gWTxFirejmpTextureSequenceFile);
    dExtAnmTexPat_c::LoadFile(gWTxFjpendTextureSequenceFile);
    dExtAnmTexPat_c::LoadFile(gYTxWaitTextureSequenceFile);
    dExtAnmTexPat_c::LoadFile(gYTxSdownTextureSequenceFile);
    dExtAnmTexPat_c::LoadFile(gYTxBkdwnTextureSequenceFile);
    dExtAnmTexPat_c::LoadFile(gYTxJfdwnTextureSequenceFile);
    dExtAnmTexPat_c::LoadFile(gYTxFirejmpTextureSequenceFile);
    dExtAnmTexPat_c::LoadFile(gYTxFjpendTextureSequenceFile);
    dExtAnmTexPat_c::LoadFile(gLTxBodytransTextureSequenceFile);
    dExtAnmTexPat_c::LoadFile(gLTxHeadtransTextureSequenceFile);

    if (!IsVsMode()) {
        dExtFrameCtrl_c::LoadFile(gBMarioStartAnimationFile);
        dExtSimpleModel_c::LoadFile(data_ov002_0210d9a8);
        dExtSimpleModel_c::LoadFile(data_ov002_02110aa4);
        dExtFrameCtrl_c::LoadFile(gNCarryPoseAnimationFile);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210e7e8);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210e450);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210e788);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210e1e8);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210e1e0);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210e4d0);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210e4e8);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210e1d0);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210e800);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210e4b8);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210e270);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210e458);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210ea70);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210e540);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210e8e8);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210eca8);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210ec98);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210e600);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210ea88);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210e910);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210e460);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210e2f0);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210e958);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210eb38);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210e660);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210ea30);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210e3e8);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210eb90);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210e6b8);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210e620);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210e6a0);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210eb58);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210e3e0);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210eb10);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210e708);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210ebc8);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210e6e0);
        dExtAnmTexPat_c::LoadFile(gYTxSleepWaitTextureSequenceFile);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210ec40);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210e738);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210e250);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210ec10);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210ec00);
        dExtAnmTexPat_c::LoadFile(data_ov002_0210e728);
    }

    if (!IsVsMode()) {
        mCharFileBase = 0;
    } else {
        mCharFileBase = 0x44;
        LoadVsAnimFiles();
    }

    dExtFrameCtrl_c::LoadFile(*data_ov002_020ff480[mCharFileBase]);

    i = 0;
    do {
        mModels.mBodyModels[i] = new dExtAnm2Model_c;
        mModels.mBodyModels[i]->SetFile(dExtSimpleModel_c::LoadFile(*data_ov002_0210a68c[i]), 1, 1);
        mModels.mBodyModels[i]->Func_020162C4((BCA_File *)data_ov002_020ff480[i + 0xC4]->filePtr, 0,
                                              0x1000, 0);
        mModels.mBodyTexParams[i] = SaveTexImageParams(mModels.mBodyModels[i]);
        i++;
    } while (i < 4);

    ResetHeadAndSpineRot();

    i = 0;
    do {
        if (i == 3) {
            mModels.mHeadModels[i] = new dExtAnmModel_c;
            mModels.mHeadModels[i]->SetFile(dExtSimpleModel_c::LoadFile(*data_ov002_0210a69c[i]), 1,
                                            1);
            ((dExtAnmModel_c *)mModels.mHeadModels[i])
                ->SetAnim((BCA_File *)gYHeadEatAnimationFile.filePtr, 0, 0x1000, 0);
        } else {
            mModels.mHeadModels[i] = new dExtSimpleModel_c;
            mModels.mHeadModels[i]->SetFile(dExtSimpleModel_c::LoadFile(*data_ov002_0210a69c[i]), 1,
                                            1);
        }
        mModels.mHeadTexParams[i] = SaveTexImageParams(mModels.mHeadModels[i]);
        i++;
    } while (i < 4);

    j = 0;
    do {
        p = new dExtSimpleModel_c;
        {
            s32 idx = j + 4;
            mModels.mHeadModels[idx] = (dExtSimpleModel_c *)p;
            mModels.mHeadModels[idx]->SetFile(dExtSimpleModel_c::LoadFile(*data_ov002_0210a6ac[j]),
                                              1, 1);
            mModels.mHeadTexParams[idx] = SaveTexImageParams(mModels.mHeadModels[idx]);
        }
        j++;
    } while (j < 4);

    if (!IsVsMode()) {
        mModels.mSleepBubbleModel = new dExtSimpleModel_c;
        mModels.mSleepBubbleModel->SetFile(dExtSimpleModel_c::LoadFile(data_ov002_0210da38), 1, -1);

        if (gCurrentSublevel != 2 && gCurrentSublevel != 5 && gCurrentSublevel != 4) {
            mLoadedResourceFlags |= 0x20;
            mModels.mBodyModels[4] = new dExtAnm2Model_c;
            mModels.mBodyModels[4]->SetFile(dExtSimpleModel_c::LoadFile(data_ov002_0210e780), 1,
                                            -1);
            mModels.mBodyModels[4]->Func_020162C4((BCA_File *)data_ov002_020ff480[0xC6]->filePtr, 0,
                                                  0x1000, 0);
            mModels.mAnmModel1.SetFile(dExtSimpleModel_c::LoadFile(data_ov002_0210e6f8), 1, 1);
            mModels.mAnmModel1.SetAnim((BCA_File *)gBMarioStartAnimationFile.filePtr, 0, 0x1000, 0);
            mModels.mAnmModel2.SetFile(dExtSimpleModel_c::LoadFile(gWingModelModelFile), 1, 1);
            mModels.mAnmModel2.SetAnim((BCA_File *)gWingFlutterAnimationFile.filePtr, 0, 0x1000, 0);
        }
    } else {
        mModels.mAnmModel2.SetFile(dExtSimpleModel_c::LoadFile(gWingModelModelFile), 1, 1);
        mModels.mAnmModel2.SetAnim((BCA_File *)gWingFlutterAnimationFile.filePtr, 0, 0x1000, 0);
    }

    mShadowModel.InitCylinder();

    bodyId = GetBodyModelID(3, 0);
    ma = mModels.mBodyModels[bodyId];
    mVsYoshiMaterialParam =
        (mPlayerNo << 1) + ((dExtAnmModel_c *)ma)->data.materials->texImageParam;

    n = 0;
    if (IsVsMode())
        n = 0x11;

    if (n < 0x19) {
        outer = n * 4;
        do {
            k = 0;
            texseq = mModels.mTexSeqBody;
            do {
                entry = data_ov002_020ff2f0[outer + k];
                dExtAnmTexPat_c::Prepare(*(BMD_File *)data_ov002_0210a69c[k]->filePtr,
                                         *(BTP_File *)entry->filePtr);
                if (n == 0x18) {
                    texseq->SetFile(*(BTP_File *)entry->filePtr, 0, 0x1000, 0);
                }
                k++;
                texseq++;
            } while (k < 4);
            n++;
            outer += 4;
        } while (n < 0x19);
    }

    dExtAnmTexPat_c::Prepare(*(BMD_File *)gLuigiModelModelFile.filePtr,
                             *(BTP_File *)gLTxBodytransTextureSequenceFile.filePtr);
    mModels.mTexSeqPlayer[0].SetFile(*(BTP_File *)gLTxBodytransTextureSequenceFile.filePtr, 0,
                                     0x1000, 0);
    dExtAnmTexPat_c::Prepare(*(BMD_File *)gLuigiHeadCapModelFile.filePtr,
                             *(BTP_File *)gLTxHeadtransTextureSequenceFile.filePtr);
    mModels.mTexSeqPlayer[1].SetFile(*(BTP_File *)gLTxHeadtransTextureSequenceFile.filePtr, 0,
                                     0x1000, 0);
}

void daPly_c::LoadCharacterGroup() {
    func_02011f7c((void *)data_ov002_020ff0f0[mCharacter & 3]);
}

void daPly_c::LoadCharacterBgmGroup() {
    if (IsVsMode())
        return;
    func_02011ee4((void *)data_ov002_020ff0f4[param1 & 3]);
}

void daPly_c::InitBodyClsn() {
    Vector3 v;
    v.x = data_ov002_0210f92c[0];
    v.y = data_ov002_0210f92c[1];
    v.z = data_ov002_0210f92c[2];
    mdCcAcPos_c.Init(this, v, 0x28000, 0x96000, 0x400008, 0x4f3ffe0);
}

/* Writes the head (bone 15) and spine (bone 8) rotations, reads bone 1's
   translation as root motion, and resets every other bone's translation
   from the BMD file's rest pose. */
void daPly_c::func_ov002_020e640c() {
    ModelBone *md;
    BMD_File *mp;
    BMD_Bone *r4p;
    int id;
    Vector3 d;

    id = GetBodyModelID(param1 & 0xff, 0);
    {
        ModelComponents *p = &mModels.mBodyModels[id]->data;
        md = p->bones;
        mp = p->modelFile;
    }
    r4p = mp->bones;

    md[8].rotY += mSpineRot[1];
    md[8].rotZ += mSpineRot[2];

    {
        int b = mHeadRotMode;
        if (b == 0) {
        } else if (b == 1) {
            md[15].rotX += (u16)mHeadRot[0];
            md[15].rotY += (u16)mHeadRot[1];
            md[15].rotZ += (u16)mHeadRot[2];
        } else if (b == 2) {
            md[15].rotX = *mHeadRot;
            md[15].rotY = mHeadRot[1];
            md[15].rotZ = mHeadRot[2];
        } else if (b == 3) {
            md[15].rotZ = (s16)(*mHeadRot + 0x4000);
            md[15].rotY = mHeadRot[1];
            md[15].rotX = mHeadRot[2];
            md[8].rotZ = *mSpineRot;
            md[8].rotX = mSpineRot[1];
            md[8].rotY = mSpineRot[2];
        } else if (b == 4) {
            ApproachLinear2(mHeadRot[0], (s16)(md[15].rotZ - 0x4000), 0x400);
            ApproachLinear2(mHeadRot[1], md[15].rotY, 0x400);
            ApproachLinear2(mHeadRot[2], md[15].rotX, 0x400);
            md[15].rotZ = (s16)(*mHeadRot + 0x4000);
            md[15].rotY = mHeadRot[1];
            md[15].rotX = mHeadRot[2];
        }
    }

    mHeadBoneRot[0] = md[15].rotX;
    mHeadBoneRot[1] = md[15].rotY;
    mHeadBoneRot[2] = md[15].rotZ;

    md->transX = r4p->transX;
    md->transY = r4p->transY;
    md->transZ = r4p->transZ;

    {
        int b = mRootMotionMode;
        if (b != 0) {
            if ((b & 1) == 1) {
                mStateTarget.x = md[1].transX;
                if (mRootMotionMode < 3)
                    mStateTarget.y = 0;
                else
                    mStateTarget.y = md[1].transY;
                mStateTarget.z = md[1].transZ;
                mStateAnchor = mStateTarget;
                mRootMotionMode++;
            } else {
                d.x = (md[1].transX - mStateTarget.x) << 3;
                if (mRootMotionMode < 3)
                    d.y = 0;
                else
                    d.y = (md[1].transY - mStateTarget.y) << 3;
                d.z = (md[1].transZ - mStateTarget.z) << 3;
                Vec3_RotateYAndTranslate(&mPos, &mPos, mAngle.y, &d);
                mStateTarget.x = md[1].transX;
                if (mRootMotionMode >= 3)
                    mStateTarget.y = md[1].transY;
                mStateTarget.z = md[1].transZ;
            }
            md[1].transX = 0;
            if (mRootMotionMode >= 3)
                md[1].transY = 0;
            md[1].transZ = 0;
        }
    }

    md += 2;
    r4p += 2;
    {
        s16 i = 2;
        if (mp->numBones > 2) {
            do {
                md->transX = r4p->transX;
                md->transY = r4p->transY;
                md->transZ = r4p->transZ;
                i = (s16)(i + 1);
                md++;
                r4p++;
            } while ((u32)i < mp->numBones);
        }
    }
}

void daPly_c::ResetHeadAndSpineRot() {
    mSpineRot[0] = 0;
    mSpineRot[1] = 0;
    mSpineRot[2] = 0;
    mHeadRot[0] = 0;
    mHeadRot[1] = 0;
    mHeadRot[2] = 0;
    mHeadRotMode = 0;
}

/* Out-of-line ~daPly_c is the key function. The variants come out D2, D0,
 * D1; the cartridge order is D0 then D1, and D2 is not in the cartridge. The
 * vtable's typeinfo and type name are compared against the cartridge's
 * records. */
daPly_c::~daPly_c() {}

/* Every member is built by the compiler. mModels' implicit constructor is
 * inlined with its own `this` (daPly_c + 0xdc), which is the second base
 * register the retail body carries. C2 is not in the cartridge. */
daPly_c::daPly_c() {}

int daPly_c::OnYoshiTryEat() {
    return 1;
}

extern "C" {
extern unsigned short gRainbowToonTable[];
void RotateToonTable(void *) {
    unsigned short *dst = gRainbowToonTable;
    unsigned short a = *dst;
    unsigned short b = dst[1];
    /* byte +4 kept: &dst[2] adds a word (measured). */
    unsigned short *src = (unsigned short *)((char *)dst + 4);
    int i;
    for (i = 2; i < 32; i++) {
        *dst++ = *src++;
    }
    dst[0] = a;
    dst[1] = b;
}

/* Blends one RGB555 channel: to * t plus the already-scaled from term. */
static inline int Color_Lerp(int to, int t, int fromScaled) {
    return (to * t) + fromScaled;
}

/* Blends RGB555 colour from toward to by the fx12 weight t (0..0x1000).
 * The first argument is not read. */
int Color_Interp(int unused, int from, int to, int t) {
    int r;
    int g;
    int b;
    int s;
    unsigned int out;
    if (t >= 0x1000) {
        return to;
    }
    if (t <= 0) {
        return from;
    }
    s = 0x1000 - t;
    r = (from & 0x1f) * s;
    g = (from & 0x3e0) * s;
    b = (from & 0x7c00) * s;
    r = Color_Lerp(to & 0x1f, t, r);
    g = Color_Lerp(to & 0x3e0, t, g);
    b = Color_Lerp(to & 0x7c00, t, b);
    out = ((r | g) | b) << 4;
    return out >> 0x10;
}
}

extern "C" {
/* Blends the 32-entry ramp toward gRainbowToonTable (which
 * RotateToonTable rotates) by blend, into the ramp's second half,
 * and hands that half to G3X_SetToonTable. */
void BlendToonTable(void *ramp, int blend) {
    unsigned short *src = ((ColorRamp *)ramp)->base;
    unsigned short *target = gRainbowToonTable;
    unsigned short *dst = ((ColorRamp *)ramp)->blended;
    int i;
    for (i = 0; i < 32; i++) {
        *dst++ = Color_Interp((int)ramp, *src++, *target++, blend);
    }
    G3X_SetToonTable(((ColorRamp *)ramp)->blended);
}

/* Fills both halves of the ramp with the grey ramp (i, i, i) and clears
 * DISP3DCNT bits 1, 12 and 13. */
ColorRamp::ColorRamp() {
    unsigned short *dst = base;
    unsigned short *copy = blended;
    int i = 0;
    do {
        unsigned short grey = (i * 0x400) | (i | (i * 0x20));
        *dst++ = grey;
        *copy++ = grey;
        i++;
    } while (i < 32);
    REG_DISP3DCNT &= ~0x3002;
}
}

/* What the three material helpers below read from a model: its resource
 * at +0x08 (material count at +0x24) and its runtime materials at +0x0c,
 * 0x30 bytes each with TEXIMAGE_PARAM at +0x1c. */
struct ModelMaterialRes {
    char pad[0x24];
    unsigned int numMaterials; /* 0x24 */
};

struct ModelMaterial {
    char pad[0x1c];
    unsigned int texImageParam; /* 0x1c */
    char pad2[0x10];
};
extern "C" {
/* Zeroes every material's TEXIMAGE_PARAM (the untextured cap flash). */
void ClearTexImageParams(void *model) {
    void **p = (void **)((char *)model + 8);
    ModelMaterialRes *res = (ModelMaterialRes *)p[0];
    unsigned int n = res->numMaterials;
    ModelMaterial *mat = (ModelMaterial *)p[1];
    unsigned int i;
    for (i = 0; i < n; i++, mat++)
        mat->texImageParam = 0;
}

/* Writes the words SaveTexImageParams saved back into the materials. */
void RestoreTexImageParams(void *model, int *saved) {
    void **p = (void **)((char *)model + 8);
    ModelMaterialRes *res = (ModelMaterialRes *)p[0];
    unsigned int n = res->numMaterials;
    ModelMaterial *dst = (ModelMaterial *)p[1];
    unsigned int i;
    for (i = 0; i < n; i++, dst++, saved++)
        dst->texImageParam = *saved;
}

/* Allocates one word per material and saves each TEXIMAGE_PARAM into it. */
int *SaveTexImageParams(void *model) {
    void **pp;
    ModelMaterialRes *res;
    unsigned int count;
    int *out;
    int *p;
    ModelMaterial *src;
    unsigned int i;

    pp = (void **)((long long)(int)((char *)model + 8));
    res = (ModelMaterialRes *)pp[0];
    count = res->numMaterials;
    out = (int *)::operator new[](count << 2);

    p = out;
    src = (ModelMaterial *)pp[1];
    for (i = 0; i < count; i++, src++)
        *p++ = src->texImageParam;
    return out;
}
}

/* Zero-filled .bss owned by this TU that nothing constructs. */
extern "C" {
int data_ov002_0210f92c[3];
ScriptCommand data_ov002_02110794[14];
unsigned int data_ov002_0210e158;
AnimScriptStep data_ov002_0210e7b8[1];
}

/* The player's files: archive IDs of the models, animations and texture
 * sequences the handles below load. Unnamed IDs are spelled as numbers. */
enum PlayerAssetId {
    ASSET_B_MARIO_ALL_BMD = 0x04be,
    ASSET_B_MARIO_BODY_BMD = 0x04bf,
    ASSET_B_MARIO_HEAD_CAP_BMD = 0x04c0,
    ASSET_B_MARIO_START_BCA = 0x04c1,
    ASSET_COLD_WAIT_BCA = 0x04c2,
    ASSET_COLD_WAIT_END_BCA = 0x04c3,
    ASSET_COLD_WAIT_START_BCA = 0x04c4,
    ASSET_DAMAGE_START_BCA = 0x04c5,
    ASSET_DAMAGE_WAIT_BCA = 0x04c6,
    ASSET_DOOR_PULL_BCA = 0x04c7,
    ASSET_DOOR_PUSH_BCA = 0x04c8,
    ASSET_DROWN_DIE_BCA = 0x04c9,
    ASSET_ED_CAP_OFF_BCA = 0x04ca,
    ASSET_ED_CAP_OFF_WAIT_BCA = 0x04cb,
    ASSET_ED_FLY_BCA = 0x04cc,
    ASSET_ED_FLY_START_BCA = 0x04cd,
    ASSET_ED_KISS_TO_POSE_BCA = 0x04ce,
    ASSET_ED_KISS_WAIT_BCA = 0x04cf,
    ASSET_ED_LOOK_LEFT_BCA = 0x04d0,
    ASSET_ED_LOOK_LEFT_END_BCA = 0x04d1,
    ASSET_ED_LOOK_LEFT_WAIT_BCA = 0x04d2,
    ASSET_ED_NOD_BCA = 0x04d3,
    ASSET_ED_PUTUP_WAIT_BCA = 0x04d4,
    ASSET_ED_WAIT_BCA = 0x04d5,
    ASSET_ED_WAVE_BCA = 0x04d6,
    ASSET_E_DOWN_BCA = 0x04d7,
    ASSET_FALL_DIE_BCA = 0x04d8,
    ASSET_FALL_SAND_BCA = 0x04d9,
    ASSET_FIRST_CHANGE_BCA = 0x04da,
    ASSET_GAS_DIE_BCA = 0x04db,
    ASSET_GAS_WAIT_BCA = 0x04dc,
    ASSET_H_CARRY_START_BCA = 0x04dd,
    ASSET_H_CARRY_THROW_BCA = 0x04de,
    ASSET_H_CARRY_WAIT_BCA = 0x04df,
    ASSET_H_CARRY_WALK_BCA = 0x04e0,
    ASSET_KEY_GET_BCA = 0x04e1,
    ASSET_KEY_OPEN_BCA = 0x04e2,
    ASSET_LIE_END_BCA = 0x04e3,
    ASSET_LIE_WAIT_BCA = 0x04e4,
    ASSET_L_ED_AMAZED_BCA = 0x04e5,
    ASSET_L_ED_CAP_OFF_BCA = 0x04e6,
    ASSET_L_ED_CAP_OFF_WAIT_BCA = 0x04e7,
    ASSET_L_ED_LOOKUP_WAIT_BCA = 0x04e8,
    ASSET_L_ED_LOOK_MARIO_BCA = 0x04e9,
    ASSET_L_ED_LOOK_M_WAIT_BCA = 0x04ea,
    ASSET_L_ED_WAIT_BCA = 0x04eb,
    ASSET_L_ENTRY_WAIT_BCA = 0x04ec,
    ASSET_L_ENTRY_WAIT_END_BCA = 0x04ed,
    ASSET_L_FIRST_CHANGE_BCA = 0x04ee,
    ASSET_L_LIE_END_BCA = 0x04ef,
    ASSET_L_LIE_WAIT_BCA = 0x04f0,
    ASSET_L_OP_LOOK_WARIO_BCA = 0x04f1,
    ASSET_L_OP_NOD_BCA = 0x04f2,
    ASSET_L_OP_TURN_BCA = 0x04f3,
    ASSET_L_SLEEP_END_BCA = 0x04f4,
    ASSET_L_SLEEP_START_BCA = 0x04f5,
    ASSET_L_SLEEP_TO_LIE_BCA = 0x04f6,
    ASSET_L_SLEEP_WAIT_BCA = 0x04f7,
    ASSET_L_TX_DAMAGE_START_BTP = 0x04f8,
    ASSET_L_TX_DAMAGE_WAIT_BTP = 0x04f9,
    ASSET_L_TX_ED_AMAZED_BTP = 0x04fa,
    ASSET_L_TX_GAS_WAIT_BTP = 0x04fb,
    ASSET_L_TX_LIE_END_BTP = 0x04fc,
    ASSET_L_TX_LIE_WAIT_BTP = 0x04fd,
    ASSET_L_TX_RETURN_DOWN_BTP = 0x04fe,
    ASSET_L_TX_SLEEP_END_BTP = 0x04ff,
    ASSET_L_TX_SLEEP_START_BTP = 0x0500,
    ASSET_L_TX_SLEEP_TO_LIE_BTP = 0x0501,
    ASSET_L_TX_SLEEP_WAIT_BTP = 0x0502,
    ASSET_M_ENTRY_WAIT_BCA = 0x0503,
    ASSET_M_ENTRY_WAIT_END_BCA = 0x0504,
    ASSET_N_CARRY_LOST_BCA = 0x0505,
    ASSET_N_CARRY_POSE_BCA = 0x0506,
    ASSET_N_CARRY_PUT_BCA = 0x0507,
    ASSET_N_CARRY_START_BCA = 0x0508,
    ASSET_N_CARRY_WAIT_BCA = 0x0509,
    ASSET_N_CARRY_WALK_BCA = 0x050a,
    ASSET_OP_GO_BCA = 0x050b,
    ASSET_OP_WAIT_BCA = 0x050c,
    ASSET_PADDLE_1_BCA = 0x050d,
    ASSET_PADDLE_2_BCA = 0x050e,
    ASSET_PADDLE_CARRY_BCA = 0x050f,
    ASSET_PADDLE_END_BCA = 0x0510,
    ASSET_PUTON_T_CAP_BCA = 0x0511,
    ASSET_P_KOOPA_HOLD_BCA = 0x0512,
    ASSET_P_KOOPA_H_WAIT_BCA = 0x0513,
    ASSET_P_KOOPA_THROW_BCA = 0x0514,
    ASSET_RETURN_DOWN_BCA = 0x0515,
    ASSET_RETURN_NOCAP_BCA = 0x0516,
    ASSET_RETURN_STAR_BCA = 0x0517,
    ASSET_SCALE_UP_BCA = 0x0518,
    ASSET_SDROP_HEAD_BCA = 0x0519,
    ASSET_SDROP_HEAD_END_BCA = 0x051a,
    ASSET_SDROP_HEAD_WAIT_BCA = 0x051b,
    ASSET_SDROP_HIP_BCA = 0x051c,
    ASSET_SDROP_HIP_END_BCA = 0x051d,
    ASSET_SDROP_HIP_WAIT_BCA = 0x051e,
    ASSET_SDROP_LEG_BCA = 0x051f,
    ASSET_SDROP_LEG_END_BCA = 0x0520,
    ASSET_SDROP_LEG_WAIT_BCA = 0x0521,
    ASSET_SDROP_WAIT_BCA = 0x0522,
    ASSET_SDROP_WALK_BCA = 0x0523,
    ASSET_SHF_DIE_BCA = 0x0524,
    ASSET_SHOOT_BCA = 0x0525,
    ASSET_SHOOT_TO_FLY_BCA = 0x0526,
    ASSET_SLEEP_END_BCA = 0x0527,
    ASSET_SLEEP_START_BCA = 0x0528,
    ASSET_SLEEP_TO_LIE_BCA = 0x0529,
    ASSET_SLEEP_WAIT_BCA = 0x052a,
    ASSET_STAR_OPEN_BCA = 0x052b,
    ASSET_SU_HIPAT_BCA = 0x052c,
    ASSET_SU_HIPED_BCA = 0x052d,
    ASSET_SU_HIPSR_BCA = 0x052e,
    ASSET_SU_JUMP_BCA = 0x052f,
    ASSET_SU_JUMP_END_BCA = 0x0530,
    ASSET_SU_RUN_BCA = 0x0531,
    ASSET_SU_WAIT_BCA = 0x0532,
    ASSET_SU_WALK_BCA = 0x0533,
    ASSET_SU_WALK_END_BCA = 0x0534,
    ASSET_SU_WALK_START_BCA = 0x0535,
    ASSET_SWIM_BCA = 0x0536,
    ASSET_SWIM_ATTACK_BCA = 0x0537,
    ASSET_SWIM_CARRY_BCA = 0x0538,
    ASSET_SWIM_DAMAGE_BCA = 0x0539,
    ASSET_SWIM_DIE_BCA = 0x053a,
    ASSET_SWIM_IN_BCA = 0x053b,
    ASSET_SWIM_STAR_GET_BCA = 0x053c,
    ASSET_SWIM_THROW_BCA = 0x053d,
    ASSET_SWIM_WAIT_BCA = 0x053e,
    ASSET_S_DIE_BCA = 0x053f,
    ASSET_TX_DAMAGE_START_BTP = 0x0540,
    ASSET_TX_DAMAGE_WAIT_BTP = 0x0541,
    ASSET_TX_ED_KISS_TO_POSE_BTP = 0x0542,
    ASSET_TX_ED_KISS_WAIT_BTP = 0x0543,
    ASSET_TX_GAS_WAIT_BTP = 0x0544,
    ASSET_TX_LIE_END_BTP = 0x0545,
    ASSET_TX_LIE_WAIT_BTP = 0x0546,
    ASSET_TX_RETURN_DOWN_BTP = 0x0547,
    ASSET_TX_SLEEP_END_BTP = 0x0548,
    ASSET_TX_SLEEP_START_BTP = 0x0549,
    ASSET_TX_SLEEP_TO_LIE_BTP = 0x054a,
    ASSET_TX_SLEEP_WAIT_BTP = 0x054b,
    ASSET_WARIO_METAL_MODEL_BMD = 0x054c,
    ASSET_W_ED_AMAZED_WAIR_BCA = 0x054d,
    ASSET_W_ED_CAP_OFF_BCA = 0x054e,
    ASSET_W_ED_CAP_OFF_WAIT_BCA = 0x054f,
    ASSET_W_ED_LOOKUP_WAIT_BCA = 0x0550,
    ASSET_W_ED_WAIT_BCA = 0x0551,
    ASSET_W_ED_WAVE_BCA = 0x0552,
    ASSET_W_ENTRY_WAIT_BCA = 0x0553,
    ASSET_W_ENTRY_WAIT_END_BCA = 0x0554,
    ASSET_W_FIRST_CHANGE_BCA = 0x0555,
    ASSET_W_KEY_GET_BCA = 0x0556,
    ASSET_W_LIE_END_BCA = 0x0557,
    ASSET_W_LIE_WAIT_BCA = 0x0558,
    ASSET_W_OP_LOOK_LUIGI_BCA = 0x0559,
    ASSET_W_OP_NOD_BCA = 0x055a,
    ASSET_W_OP_POINT_BCA = 0x055b,
    ASSET_W_OP_TURN_BCA = 0x055c,
    ASSET_W_SLEEP_END_BCA = 0x055d,
    ASSET_W_SLEEP_START_BCA = 0x055e,
    ASSET_W_SLEEP_TO_LIE_BCA = 0x055f,
    ASSET_W_SLEEP_WAIT_BCA = 0x0560,
    ASSET_W_TX_DAMAGE_START_BTP = 0x0561,
    ASSET_W_TX_DAMAGE_WAIT_BTP = 0x0562,
    ASSET_W_TX_ED_AMAZED_BTP = 0x0563,
    ASSET_W_TX_GAS_WAIT_BTP = 0x0564,
    ASSET_W_TX_LIE_END_BTP = 0x0565,
    ASSET_W_TX_LIE_WAIT_BTP = 0x0566,
    ASSET_W_TX_RETURN_DOWN_BTP = 0x0567,
    ASSET_W_TX_SLEEP_END_BTP = 0x0568,
    ASSET_W_TX_SLEEP_START_BTP = 0x0569,
    ASSET_W_TX_SLEEP_TO_LIE_BTP = 0x056a,
    ASSET_W_TX_SLEEP_WAIT_BTP = 0x056b,
    ASSET_Y_ED_LOOKUP_WAIT_BCA = 0x056c,
    ASSET_Y_ED_LOOK_CAM_BCA = 0x056d,
    ASSET_Y_ED_SHY_TO_WAIT_BCA = 0x056e,
    ASSET_Y_ED_SHY_WAIT_BCA = 0x056f,
    ASSET_Y_ED_TURN_BCA = 0x0570,
    ASSET_Y_ED_WAIT_BCA = 0x0571,
    ASSET_Y_EGG_RUN_BCA = 0x0572,
    ASSET_Y_EGG_WAIT_BCA = 0x0573,
    ASSET_Y_LIE_END_BCA = 0x0574,
    ASSET_Y_LIE_WAIT_BCA = 0x0575,
    ASSET_Y_OP_LIE_TO_SIT_BCA = 0x0576,
    ASSET_Y_OP_SIT_TO_STAND_BCA = 0x0577,
    ASSET_Y_OP_SIT_WAIT_BCA = 0x0578,
    ASSET_Y_OP_STAND_WAIT_BCA = 0x0579,
    ASSET_Y_SLEEP_END_BCA = 0x057a,
    ASSET_Y_SLEEP_START_BCA = 0x057b,
    ASSET_Y_SLEEP_TO_LIE_BCA = 0x057c,
    ASSET_Y_SLEEP_WAIT_BCA = 0x057d,
    ASSET_Y_TX_DAMAGE_START_BTP = 0x057e,
    ASSET_Y_TX_DAMAGE_WAIT_BTP = 0x057f,
    ASSET_Y_TX_GAS_WAIT_BTP = 0x0580,
    ASSET_Y_TX_LIE_END_BTP = 0x0581,
    ASSET_Y_TX_LIE_WAIT_BTP = 0x0582,
    ASSET_Y_TX_RETURN_DOWN_BTP = 0x0583,
    ASSET_Y_TX_SLEEP_END_BTP = 0x0584,
    ASSET_Y_TX_SLEEP_START_BTP = 0x0585,
    ASSET_Y_TX_SLEEP_TO_LIE_BTP = 0x0586
};

extern "C" void func_0203b9b4(int *p, int v);

/* daPly_c's random state, seeded to 1234 rather than LevelRng's default 1. */
inline LevelRng::LevelRng(int seed) {
    func_0203b9b4(&value, seed);
}

/* The objects this file constructs at startup, in construction order:
 * mwcc emits __sinit_d_a_ply_methods.cpp from these definitions, with one
 * __register_global_object node per handle and the random state. Their .bss
 * homes are the ROM addresses their names carry. */
LevelRng data_ov002_0210e160(1234);
ModelFile data_ov002_0210e6f8(ASSET_B_MARIO_ALL_BMD);
ModelFile data_ov002_0210e648(ASSET_B_MARIO_BODY_BMD);
ModelFile data_ov002_0210eae8(ASSET_B_MARIO_HEAD_CAP_BMD);
ModelFile gLuigiHeadCapModelFile(0x807e);
ModelFile gLuigiHeadNocapModelFile(0x807f);
ModelFile gLuigiModelModelFile(0x8080);
ModelFile gMarioHeadCapModelFile(0x8081);
ModelFile gMarioHeadNocapModelFile(0x8082);
ModelFile gMarioModelModelFile(0x8083);
ModelFile gWarioHeadCapModelFile(0x80b8);
ModelFile gWarioHeadNocapModelFile(0x80b9);
ModelFile data_ov002_0210e780(ASSET_WARIO_METAL_MODEL_BMD);
ModelFile gWarioModelModelFile(0x80ba);
ModelFile gWingModelModelFile(0x80bd);
ModelFile gYoshiCubeEggModelFile(0x80c0);
ModelFile gYoshiEggModelFile(0x80c1);
ModelFile gYoshiHeadModelFile(0x80c2);
ModelFile gYoshiHeadFillModelFile(0x80c3);
ModelFile gYoshiModelModelFile(0x80c4);
AnimFile g2jmp1AnimationFile(0x801d);
AnimFile g2jmp2AnimationFile(0x801e);
AnimFile g2jmpedAnimationFile(0x801f);
AnimFile gLEdAmazedAnimationFile(ASSET_L_ED_AMAZED_BCA);
AnimFile gLEdCapOffAnimationFile(ASSET_L_ED_CAP_OFF_BCA);
AnimFile gLEdCapOffWaitAnimationFile(ASSET_L_ED_CAP_OFF_WAIT_BCA);
AnimFile gLEdLookMWaitAnimationFile(ASSET_L_ED_LOOK_M_WAIT_BCA);
AnimFile gLEdLookMarioAnimationFile(ASSET_L_ED_LOOK_MARIO_BCA);
AnimFile gLEdLookupWaitAnimationFile(ASSET_L_ED_LOOKUP_WAIT_BCA);
AnimFile gLEdWaitAnimationFile(ASSET_L_ED_WAIT_BCA);
AnimFile gLEntryWaitAnimationFile(ASSET_L_ENTRY_WAIT_BCA);
AnimFile gLEntryWaitEndAnimationFile(ASSET_L_ENTRY_WAIT_END_BCA);
AnimFile gLFirstChangeAnimationFile(ASSET_L_FIRST_CHANGE_BCA);
AnimFile gLLieEndAnimationFile(ASSET_L_LIE_END_BCA);
AnimFile gLLieWaitAnimationFile(ASSET_L_LIE_WAIT_BCA);
AnimFile gLOpLookWarioAnimationFile(ASSET_L_OP_LOOK_WARIO_BCA);
AnimFile gLOpNodAnimationFile(ASSET_L_OP_NOD_BCA);
AnimFile gLOpTurnAnimationFile(ASSET_L_OP_TURN_BCA);
AnimFile gLRunAnimationFile(0x8020);
AnimFile gLSleepEndAnimationFile(ASSET_L_SLEEP_END_BCA);
AnimFile gLSleepStartAnimationFile(ASSET_L_SLEEP_START_BCA);
AnimFile gLSleepToLieAnimationFile(ASSET_L_SLEEP_TO_LIE_BCA);
AnimFile gLSleepWaitAnimationFile(ASSET_L_SLEEP_WAIT_BCA);
AnimFile gLWaitAnimationFile(0x8029);
AnimFile gLWalkAnimationFile(0x802a);
AnimFile gMEntryWaitAnimationFile(ASSET_M_ENTRY_WAIT_BCA);
AnimFile gMEntryWaitEndAnimationFile(ASSET_M_ENTRY_WAIT_END_BCA);
AnimFile gWCarryLostAnimationFile(0x802b);
AnimFile gWCarryPoseAnimationFile(0x802c);
AnimFile gWCarryStartAnimationFile(0x802d);
AnimFile gWCarryThrowAnimationFile(0x802e);
AnimFile gWCarryWaitAnimationFile(0x802f);
AnimFile gWEdAmazedWairAnimationFile(ASSET_W_ED_AMAZED_WAIR_BCA);
AnimFile gWEdCapOffAnimationFile(ASSET_W_ED_CAP_OFF_BCA);
AnimFile gWEdCapOffWaitAnimationFile(ASSET_W_ED_CAP_OFF_WAIT_BCA);
AnimFile gWEdLookupWaitAnimationFile(ASSET_W_ED_LOOKUP_WAIT_BCA);
AnimFile gWEdWaitAnimationFile(ASSET_W_ED_WAIT_BCA);
AnimFile gWEdWaveAnimationFile(ASSET_W_ED_WAVE_BCA);
AnimFile gWEntryWaitAnimationFile(ASSET_W_ENTRY_WAIT_BCA);
AnimFile gWEntryWaitEndAnimationFile(ASSET_W_ENTRY_WAIT_END_BCA);
AnimFile gWFirstChangeAnimationFile(ASSET_W_FIRST_CHANGE_BCA);
AnimFile gWGswingEndAnimationFile(0x8030);
AnimFile gWGswingPoseAnimationFile(0x8031);
AnimFile gWGswingStartAnimationFile(0x8032);
AnimFile gWGswingThrowAnimationFile(0x8033);
AnimFile gWKeyGetAnimationFile(ASSET_W_KEY_GET_BCA);
AnimFile gWLieEndAnimationFile(ASSET_W_LIE_END_BCA);
AnimFile gWLieWaitAnimationFile(ASSET_W_LIE_WAIT_BCA);
AnimFile gWOpLookLuigiAnimationFile(ASSET_W_OP_LOOK_LUIGI_BCA);
AnimFile gWOpNodAnimationFile(ASSET_W_OP_NOD_BCA);
AnimFile gWOpPointAnimationFile(ASSET_W_OP_POINT_BCA);
AnimFile gWOpTurnAnimationFile(ASSET_W_OP_TURN_BCA);
AnimFile gWRunAnimationFile(0x8034);
AnimFile gWSleepEndAnimationFile(ASSET_W_SLEEP_END_BCA);
AnimFile gWSleepStartAnimationFile(ASSET_W_SLEEP_START_BCA);
AnimFile gWSleepToLieAnimationFile(ASSET_W_SLEEP_TO_LIE_BCA);
AnimFile gWSleepWaitAnimationFile(ASSET_W_SLEEP_WAIT_BCA);
AnimFile gWWaitAnimationFile(0x803b);
AnimFile gWWalkAnimationFile(0x803c);
AnimFile gYEatAnimationFile(0x803d);
AnimFile gYEatFailAnimationFile(0x803e);
AnimFile gYEatOutAnimationFile(0x803f);
AnimFile gYEatSuccessAnimationFile(0x8040);
AnimFile gYEdLookCamAnimationFile(ASSET_Y_ED_LOOK_CAM_BCA);
AnimFile gYEdLookupWaitAnimationFile(ASSET_Y_ED_LOOKUP_WAIT_BCA);
AnimFile gYEdShyToWaitAnimationFile(ASSET_Y_ED_SHY_TO_WAIT_BCA);
AnimFile gYEdShyWaitAnimationFile(ASSET_Y_ED_SHY_WAIT_BCA);
AnimFile gYEdTurnAnimationFile(ASSET_Y_ED_TURN_BCA);
AnimFile gYEdWaitAnimationFile(ASSET_Y_ED_WAIT_BCA);
AnimFile gYEggRunAnimationFile(ASSET_Y_EGG_RUN_BCA);
AnimFile gYEggWaitAnimationFile(ASSET_Y_EGG_WAIT_BCA);
AnimFile gYEntryWaitAnimationFile(0x8041);
AnimFile gYEntryWaitEndAnimationFile(0x8042);
AnimFile gYHeadEatAnimationFile(0x8043);
AnimFile gYHeadEatFailAnimationFile(0x8044);
AnimFile gYHeadEatOutAnimationFile(0x8045);
AnimFile gYHeadEatSuccessAnimationFile(0x8046);
AnimFile gYLayEggAnimationFile(0x8047);
AnimFile gYLieEndAnimationFile(ASSET_Y_LIE_END_BCA);
AnimFile gYLieWaitAnimationFile(ASSET_Y_LIE_WAIT_BCA);
AnimFile gYOpLieToSitAnimationFile(ASSET_Y_OP_LIE_TO_SIT_BCA);
AnimFile gYOpSitToStandAnimationFile(ASSET_Y_OP_SIT_TO_STAND_BCA);
AnimFile gYOpSitWaitAnimationFile(ASSET_Y_OP_SIT_WAIT_BCA);
AnimFile gYOpStandWaitAnimationFile(ASSET_Y_OP_STAND_WAIT_BCA);
AnimFile gYRunAnimationFile(0x8048);
AnimFile gYSleepEndAnimationFile(ASSET_Y_SLEEP_END_BCA);
AnimFile gYSleepStartAnimationFile(ASSET_Y_SLEEP_START_BCA);
AnimFile gYSleepToLieAnimationFile(ASSET_Y_SLEEP_TO_LIE_BCA);
AnimFile gYSleepWaitAnimationFile(ASSET_Y_SLEEP_WAIT_BCA);
AnimFile gYVsHandUpAnimationFile(0x8419);
AnimFile gYVsHandupWaitAnimationFile(0x841a);
AnimFile gYVsLoseAAnimationFile(0x841b);
AnimFile gYVsLoseBAnimationFile(0x841c);
AnimFile gYVsLoseCAnimationFile(0x841d);
AnimFile gYVsWait1PAnimationFile(0x841e);
AnimFile gYVsWait1PEndAnimationFile(0x841f);
AnimFile gYVsWait2PAnimationFile(0x8420);
AnimFile gYVsWait2PEndAnimationFile(0x8421);
AnimFile gYVsWait3PAnimationFile(0x8422);
AnimFile gYVsWait3PEndAnimationFile(0x8423);
AnimFile gYVsWait4PAnimationFile(0x8424);
AnimFile gYVsWait4PEndAnimationFile(0x8425);
AnimFile gYVsWinWaitAnimationFile(0x8426);
AnimFile gYWaitAnimationFile(0x8050);
AnimFile gYWalkAnimationFile(0x8051);
AnimFile gAttack1AnimationFile(0x8052);
AnimFile gAttack2AnimationFile(0x8053);
AnimFile gAttack3AnimationFile(0x8054);
AnimFile gBMarioStartAnimationFile(ASSET_B_MARIO_START_BCA);
AnimFile gBackJumpAnimationFile(0x8055);
AnimFile gBackJumpEndAnimationFile(0x8056);
AnimFile gBkdwnAnimationFile(0x8057);
AnimFile gBrakeAnimationFile(0x8058);
AnimFile gBrendAnimationFile(0x8059);
AnimFile gBroadJumpAnimationFile(0x805a);
AnimFile gBroadJumpEndAnimationFile(0x805b);
AnimFile gCarryLostAnimationFile(0x805c);
AnimFile gCarryPoseAnimationFile(0x805d);
AnimFile gCarryStartAnimationFile(0x805e);
AnimFile gCarryThrowAnimationFile(0x805f);
AnimFile gCarryWaitAnimationFile(0x8060);
AnimFile gCarryWalkAnimationFile(0x8061);
AnimFile gColdWaitAnimationFile(ASSET_COLD_WAIT_BCA);
AnimFile gColdWaitEndAnimationFile(ASSET_COLD_WAIT_END_BCA);
AnimFile gColdWaitStartAnimationFile(ASSET_COLD_WAIT_START_BCA);
AnimFile gCrawlAnimationFile(0x8062);
AnimFile gCrawlEndAnimationFile(0x8063);
AnimFile gCrawlStartAnimationFile(0x8064);
AnimFile gDamageStartAnimationFile(ASSET_DAMAGE_START_BCA);
AnimFile gDamageWaitAnimationFile(ASSET_DAMAGE_WAIT_BCA);
AnimFile gDoorPullAnimationFile(ASSET_DOOR_PULL_BCA);
AnimFile gDoorPushAnimationFile(ASSET_DOOR_PUSH_BCA);
AnimFile gDrownDieAnimationFile(ASSET_DROWN_DIE_BCA);
AnimFile gEDownAnimationFile(ASSET_E_DOWN_BCA);
AnimFile gEShockAnimationFile(0x8065);
AnimFile gEdCapOffAnimationFile(ASSET_ED_CAP_OFF_BCA);
AnimFile gEdCapOffWaitAnimationFile(ASSET_ED_CAP_OFF_WAIT_BCA);
AnimFile gEdFlyAnimationFile(ASSET_ED_FLY_BCA);
AnimFile gEdFlyStartAnimationFile(ASSET_ED_FLY_START_BCA);
AnimFile gEdKissToPoseAnimationFile(ASSET_ED_KISS_TO_POSE_BCA);
AnimFile gEdKissWaitAnimationFile(ASSET_ED_KISS_WAIT_BCA);
AnimFile gEdLookLeftAnimationFile(ASSET_ED_LOOK_LEFT_BCA);
AnimFile gEdLookLeftEndAnimationFile(ASSET_ED_LOOK_LEFT_END_BCA);
AnimFile gEdLookLeftWaitAnimationFile(ASSET_ED_LOOK_LEFT_WAIT_BCA);
AnimFile gEdNodAnimationFile(ASSET_ED_NOD_BCA);
AnimFile gEdPutupWaitAnimationFile(ASSET_ED_PUTUP_WAIT_BCA);
AnimFile gEdWaitAnimationFile(ASSET_ED_WAIT_BCA);
AnimFile gEdWaveAnimationFile(ASSET_ED_WAVE_BCA);
AnimFile gEntryReplyAnimationFile(0x8066);
AnimFile gEntryReplyEndAnimationFile(0x8067);
AnimFile gFallDieAnimationFile(ASSET_FALL_DIE_BCA);
AnimFile gFallSandAnimationFile(ASSET_FALL_SAND_BCA);
AnimFile gFirejmpAnimationFile(0x8068);
AnimFile gFirstChangeAnimationFile(ASSET_FIRST_CHANGE_BCA);
AnimFile gFjpendAnimationFile(0x8069);
AnimFile gFlyPoseAnimationFile(0x806a);
AnimFile gGasDieAnimationFile(ASSET_GAS_DIE_BCA);
AnimFile gGasWaitAnimationFile(ASSET_GAS_WAIT_BCA);
AnimFile gHCarryStartAnimationFile(ASSET_H_CARRY_START_BCA);
AnimFile gHCarryThrowAnimationFile(ASSET_H_CARRY_THROW_BCA);
AnimFile gHCarryWaitAnimationFile(ASSET_H_CARRY_WAIT_BCA);
AnimFile gHCarryWalkAnimationFile(ASSET_H_CARRY_WALK_BCA);
AnimFile gHandstandEndAnimationFile(0x806b);
AnimFile gHandstandJumpAnimationFile(0x806c);
AnimFile gHandstandStartAnimationFile(0x806d);
AnimFile gHandstandWaitAnimationFile(0x806e);
AnimFile gHangJumpUpAnimationFile(0x806f);
AnimFile gHangStartAnimationFile(0x8070);
AnimFile gHangUpAnimationFile(0x8071);
AnimFile gHangWaitAnimationFile(0x8072);
AnimFile gHipatAnimationFile(0x8073);
AnimFile gHipedAnimationFile(0x8074);
AnimFile gHipsrAnimationFile(0x8075);
AnimFile gJfdwnAnimationFile(0x8076);
AnimFile gJmpedAnimationFile(0x8077);
AnimFile gJumpAnimationFile(0x8078);
AnimFile gJumpToFlyAnimationFile(0x8079);
AnimFile gKeyGetAnimationFile(ASSET_KEY_GET_BCA);
AnimFile gKeyOpenAnimationFile(ASSET_KEY_OPEN_BCA);
AnimFile gLaendAnimationFile(0x807a);
AnimFile gLandAnimationFile(0x807b);
AnimFile gLieEndAnimationFile(ASSET_LIE_END_BCA);
AnimFile gLieWaitAnimationFile(ASSET_LIE_WAIT_BCA);
AnimFile gLoseAnimationFile(0x807c);
AnimFile gLostAnimationFile(0x807d);
AnimFile gMonkeyLToRAnimationFile(0x8084);
AnimFile gMonkeyRToLAnimationFile(0x8085);
AnimFile gMonkeyStartAnimationFile(0x8086);
AnimFile gMonkeyWaitLAnimationFile(0x8087);
AnimFile gMonkeyWaitRAnimationFile(0x8088);
AnimFile gNCarryLostAnimationFile(ASSET_N_CARRY_LOST_BCA);
AnimFile gNCarryPoseAnimationFile(ASSET_N_CARRY_POSE_BCA);
AnimFile gNCarryPutAnimationFile(ASSET_N_CARRY_PUT_BCA);
AnimFile gNCarryStartAnimationFile(ASSET_N_CARRY_START_BCA);
AnimFile gNCarryWaitAnimationFile(ASSET_N_CARRY_WAIT_BCA);
AnimFile gNCarryWalkAnimationFile(ASSET_N_CARRY_WALK_BCA);
AnimFile gOpGoAnimationFile(ASSET_OP_GO_BCA);
AnimFile gOpWaitAnimationFile(ASSET_OP_WAIT_BCA);
AnimFile gPKoopaHWaitAnimationFile(ASSET_P_KOOPA_H_WAIT_BCA);
AnimFile gPKoopaHoldAnimationFile(ASSET_P_KOOPA_HOLD_BCA);
AnimFile gPKoopaThrowAnimationFile(ASSET_P_KOOPA_THROW_BCA);
AnimFile gPaddle1AnimationFile(ASSET_PADDLE_1_BCA);
AnimFile gPaddle2AnimationFile(ASSET_PADDLE_2_BCA);
AnimFile gPaddleCarryAnimationFile(ASSET_PADDLE_CARRY_BCA);
AnimFile gPaddleEndAnimationFile(ASSET_PADDLE_END_BCA);
AnimFile gPushAnimationFile(0x8089);
AnimFile gPutonCapAnimationFile(0x808a);
AnimFile gPutonTCapAnimationFile(ASSET_PUTON_T_CAP_BCA);
AnimFile gReturnDownAnimationFile(ASSET_RETURN_DOWN_BCA);
AnimFile gReturnNocapAnimationFile(ASSET_RETURN_NOCAP_BCA);
AnimFile gReturnStarAnimationFile(ASSET_RETURN_STAR_BCA);
AnimFile gRideAnimationFile(0x808b);
AnimFile gRideStartAnimationFile(0x808c);
AnimFile gRollAnimationFile(0x808d);
AnimFile gRollJumpAnimationFile(0x808e);
AnimFile gRollJumpEndAnimationFile(0x808f);
AnimFile gRollKickAnimationFile(0x8090);
AnimFile gRunAnimationFile(0x8091);
AnimFile gSDieAnimationFile(ASSET_S_DIE_BCA);
AnimFile gScaleUpAnimationFile(ASSET_SCALE_UP_BCA);
AnimFile gSdownAnimationFile(0x8092);
AnimFile gSdropHeadAnimationFile(ASSET_SDROP_HEAD_BCA);
AnimFile gSdropHeadEndAnimationFile(ASSET_SDROP_HEAD_END_BCA);
AnimFile gSdropHeadWaitAnimationFile(ASSET_SDROP_HEAD_WAIT_BCA);
AnimFile gSdropHipAnimationFile(ASSET_SDROP_HIP_BCA);
AnimFile gSdropHipEndAnimationFile(ASSET_SDROP_HIP_END_BCA);
AnimFile gSdropHipWaitAnimationFile(ASSET_SDROP_HIP_WAIT_BCA);
AnimFile gSdropLegAnimationFile(ASSET_SDROP_LEG_BCA);
AnimFile gSdropLegEndAnimationFile(ASSET_SDROP_LEG_END_BCA);
AnimFile gSdropLegWaitAnimationFile(ASSET_SDROP_LEG_WAIT_BCA);
AnimFile gSdropWaitAnimationFile(ASSET_SDROP_WAIT_BCA);
AnimFile gSdropWalkAnimationFile(ASSET_SDROP_WALK_BCA);
AnimFile gSfbdnAnimationFile(0x8093);
AnimFile gSffdnAnimationFile(0x8094);
AnimFile gShfDieAnimationFile(ASSET_SHF_DIE_BCA);
AnimFile gShfdnAnimationFile(0x8095);
AnimFile gShootAnimationFile(ASSET_SHOOT_BCA);
AnimFile gShootToFlyAnimationFile(ASSET_SHOOT_TO_FLY_BCA);
AnimFile gSldctAnimationFile(0x8096);
AnimFile gSleepEndAnimationFile(ASSET_SLEEP_END_BCA);
AnimFile gSleepStartAnimationFile(ASSET_SLEEP_START_BCA);
AnimFile gSleepToLieAnimationFile(ASSET_SLEEP_TO_LIE_BCA);
AnimFile gSleepWaitAnimationFile(ASSET_SLEEP_WAIT_BCA);
AnimFile gSlidingKickAnimationFile(0x8097);
AnimFile gSlidingKickEndAnimationFile(0x8098);
AnimFile gSlipAnimationFile(0x8099);
AnimFile gSlipedAnimationFile(0x809a);
AnimFile gSlpbkAnimationFile(0x809b);
AnimFile gSlplaAnimationFile(0x809c);
AnimFile gSoftStepAnimationFile(0x809d);
AnimFile gSpinJumpAnimationFile(0x809e);
AnimFile gSpinJumpEndAnimationFile(0x809f);
AnimFile gSquatEndAnimationFile(0x80a0);
AnimFile gSquatStartAnimationFile(0x80a1);
AnimFile gSquatWaitAnimationFile(0x80a2);
AnimFile gStarGetAnimationFile(0x80a3);
AnimFile gStarOpenAnimationFile(ASSET_STAR_OPEN_BCA);
AnimFile gStruggleAnimationFile(0x80a4);
AnimFile gSuHipatAnimationFile(ASSET_SU_HIPAT_BCA);
AnimFile gSuHipedAnimationFile(ASSET_SU_HIPED_BCA);
AnimFile gSuHipsrAnimationFile(ASSET_SU_HIPSR_BCA);
AnimFile gSuJumpAnimationFile(ASSET_SU_JUMP_BCA);
AnimFile gSuJumpEndAnimationFile(ASSET_SU_JUMP_END_BCA);
AnimFile gSuRunAnimationFile(ASSET_SU_RUN_BCA);
AnimFile gSuWaitAnimationFile(ASSET_SU_WAIT_BCA);
AnimFile gSuWalkAnimationFile(ASSET_SU_WALK_BCA);
AnimFile gSuWalkEndAnimationFile(ASSET_SU_WALK_END_BCA);
AnimFile gSuWalkStartAnimationFile(ASSET_SU_WALK_START_BCA);
AnimFile gSwimAnimationFile(ASSET_SWIM_BCA);
AnimFile gSwimAttackAnimationFile(ASSET_SWIM_ATTACK_BCA);
AnimFile gSwimCarryAnimationFile(ASSET_SWIM_CARRY_BCA);
AnimFile gSwimDamageAnimationFile(ASSET_SWIM_DAMAGE_BCA);
AnimFile gSwimDieAnimationFile(ASSET_SWIM_DIE_BCA);
AnimFile gSwimInAnimationFile(ASSET_SWIM_IN_BCA);
AnimFile gSwimStarGetAnimationFile(ASSET_SWIM_STAR_GET_BCA);
AnimFile gSwimThrowAnimationFile(ASSET_SWIM_THROW_BCA);
AnimFile gSwimWaitAnimationFile(ASSET_SWIM_WAIT_BCA);
AnimFile gTjmp1AnimationFile(0x80a5);
AnimFile gTjmp2AnimationFile(0x80a6);
AnimFile gTreeClimbAnimationFile(0x80a7);
AnimFile gTreePoseAnimationFile(0x80a8);
AnimFile gTreeStartAnimationFile(0x80a9);
AnimFile gTreeWaitAnimationFile(0x80aa);
AnimFile gTrnedAnimationFile(0x80ab);
AnimFile gTurnAnimationFile(0x80ac);
AnimFile gWaitAnimationFile(0x80b3);
AnimFile gWalkAnimationFile(0x80b4);
AnimFile gWallWaitAnimationFile(0x80b5);
AnimFile gWallWalkLAnimationFile(0x80b6);
AnimFile gWallWalkRAnimationFile(0x80b7);
AnimFile gWinAnimationFile(0x80bb);
AnimFile gWingFlutterAnimationFile(0x80bc);
AnimFile gWjmpAnimationFile(0x80be);
AnimFile gWsldAnimationFile(0x80bf);
TexSeqFile gLTxBkdwnTextureSequenceFile(0x8021);
TexSeqFile gLTxBodytransTextureSequenceFile(0x8022);
TexSeqFile data_ov002_0210e8e8(ASSET_L_TX_DAMAGE_START_BTP);
TexSeqFile data_ov002_0210e540(ASSET_L_TX_DAMAGE_WAIT_BTP);
TexSeqFile data_ov002_0210e958(ASSET_L_TX_ED_AMAZED_BTP);
TexSeqFile gLTxFirejmpTextureSequenceFile(0x8023);
TexSeqFile gLTxFjpendTextureSequenceFile(0x8024);
TexSeqFile data_ov002_0210ea70(ASSET_L_TX_GAS_WAIT_BTP);
TexSeqFile gLTxHeadtransTextureSequenceFile(0x8025);
TexSeqFile gLTxJfdwnTextureSequenceFile(0x8026);
TexSeqFile data_ov002_0210e460(ASSET_L_TX_LIE_END_BTP);
TexSeqFile data_ov002_0210e910(ASSET_L_TX_LIE_WAIT_BTP);
TexSeqFile data_ov002_0210e2f0(ASSET_L_TX_RETURN_DOWN_BTP);
TexSeqFile gLTxSdownTextureSequenceFile(0x8027);
TexSeqFile data_ov002_0210e600(ASSET_L_TX_SLEEP_END_BTP);
TexSeqFile data_ov002_0210ec98(ASSET_L_TX_SLEEP_START_BTP);
TexSeqFile data_ov002_0210ea88(ASSET_L_TX_SLEEP_TO_LIE_BTP);
TexSeqFile data_ov002_0210eca8(ASSET_L_TX_SLEEP_WAIT_BTP);
TexSeqFile gLTxWaitTextureSequenceFile(0x8028);
TexSeqFile gWTxBkdwnTextureSequenceFile(0x8035);
TexSeqFile data_ov002_0210ea30(ASSET_W_TX_DAMAGE_START_BTP);
TexSeqFile data_ov002_0210e660(ASSET_W_TX_DAMAGE_WAIT_BTP);
TexSeqFile data_ov002_0210eb10(ASSET_W_TX_ED_AMAZED_BTP);
TexSeqFile gWTxFirejmpTextureSequenceFile(0x8036);
TexSeqFile gWTxFjpendTextureSequenceFile(0x8037);
TexSeqFile data_ov002_0210eb38(ASSET_W_TX_GAS_WAIT_BTP);
TexSeqFile gWTxJfdwnTextureSequenceFile(0x8038);
TexSeqFile data_ov002_0210eb58(ASSET_W_TX_LIE_END_BTP);
TexSeqFile data_ov002_0210e6a0(ASSET_W_TX_LIE_WAIT_BTP);
TexSeqFile data_ov002_0210e3e0(ASSET_W_TX_RETURN_DOWN_BTP);
TexSeqFile gWTxSdownTextureSequenceFile(0x8039);
TexSeqFile data_ov002_0210e6b8(ASSET_W_TX_SLEEP_END_BTP);
TexSeqFile data_ov002_0210eb90(ASSET_W_TX_SLEEP_START_BTP);
TexSeqFile data_ov002_0210e620(ASSET_W_TX_SLEEP_TO_LIE_BTP);
TexSeqFile data_ov002_0210e3e8(ASSET_W_TX_SLEEP_WAIT_BTP);
TexSeqFile gWTxWaitTextureSequenceFile(0x803a);
TexSeqFile gYTxBkdwnTextureSequenceFile(0x8049);
TexSeqFile data_ov002_0210e6e0(ASSET_Y_TX_DAMAGE_START_BTP);
TexSeqFile data_ov002_0210ebc8(ASSET_Y_TX_DAMAGE_WAIT_BTP);
TexSeqFile gYTxFirejmpTextureSequenceFile(0x804a);
TexSeqFile gYTxFjpendTextureSequenceFile(0x804b);
TexSeqFile data_ov002_0210e708(ASSET_Y_TX_GAS_WAIT_BTP);
TexSeqFile gYTxJfdwnTextureSequenceFile(0x804c);
TexSeqFile data_ov002_0210ec00(ASSET_Y_TX_LIE_END_BTP);
TexSeqFile data_ov002_0210ec10(ASSET_Y_TX_LIE_WAIT_BTP);
TexSeqFile data_ov002_0210e728(ASSET_Y_TX_RETURN_DOWN_BTP);
TexSeqFile gYTxSdownTextureSequenceFile(0x804d);
TexSeqFile data_ov002_0210e738(ASSET_Y_TX_SLEEP_END_BTP);
TexSeqFile data_ov002_0210ec40(ASSET_Y_TX_SLEEP_START_BTP);
TexSeqFile data_ov002_0210e250(ASSET_Y_TX_SLEEP_TO_LIE_BTP);
TexSeqFile gYTxSleepWaitTextureSequenceFile(0x804e);
TexSeqFile gYTxWaitTextureSequenceFile(0x804f);
TexSeqFile gTxBkdwnTextureSequenceFile(0x80ad);
TexSeqFile data_ov002_0210e788(ASSET_TX_DAMAGE_START_BTP);
TexSeqFile data_ov002_0210e450(ASSET_TX_DAMAGE_WAIT_BTP);
TexSeqFile data_ov002_0210e270(ASSET_TX_ED_KISS_TO_POSE_BTP);
TexSeqFile data_ov002_0210e458(ASSET_TX_ED_KISS_WAIT_BTP);
TexSeqFile gTxFirejmpTextureSequenceFile(0x80ae);
TexSeqFile gTxFjpendTextureSequenceFile(0x80af);
TexSeqFile data_ov002_0210e7e8(ASSET_TX_GAS_WAIT_BTP);
TexSeqFile gTxJfdwnTextureSequenceFile(0x80b0);
TexSeqFile data_ov002_0210e800(ASSET_TX_LIE_END_BTP);
TexSeqFile data_ov002_0210e1d0(ASSET_TX_LIE_WAIT_BTP);
TexSeqFile data_ov002_0210e4b8(ASSET_TX_RETURN_DOWN_BTP);
TexSeqFile gTxSdownTextureSequenceFile(0x80b1);
TexSeqFile data_ov002_0210e4d0(ASSET_TX_SLEEP_END_BTP);
TexSeqFile data_ov002_0210e1e0(ASSET_TX_SLEEP_START_BTP);
TexSeqFile data_ov002_0210e4e8(ASSET_TX_SLEEP_TO_LIE_BTP);
TexSeqFile data_ov002_0210e1e8(ASSET_TX_SLEEP_WAIT_BTP);
TexSeqFile gTxWaitTextureSequenceFile(0x80b2);

/* The states, each its Init, Main and Cleanup handlers. The initializer
 * copies every pointer to member from its .data constant. */
daPly_c::State data_ov002_0211013c = {&daPly_c::St_Walk_Init, &daPly_c::St_Walk_Main, 0};
daPly_c::State daPly_c::ST_WAIT = {&daPly_c::St_Wait_Init, &daPly_c::St_Wait_Main,
                                   &daPly_c::St_Wait_Cleanup};
daPly_c::State data_ov002_02110184 = {&daPly_c::St_TurnAround_Init, &daPly_c::St_TurnAround_Main,
                                      0};
daPly_c::State data_ov002_0211019c = {&daPly_c::St_Jump_Init, &daPly_c::St_Jump_Main, 0};
daPly_c::State data_ov002_021101b4 = {&daPly_c::St_Fall_Init, &daPly_c::St_Fall_Main, 0};
daPly_c::State data_ov002_021101e4 = {&daPly_c::St_SideFlip_Init, &daPly_c::St_SideFlip_Main, 0};
daPly_c::State data_ov002_021101fc = {&daPly_c::St_SlideKickRecover_Init,
                                      &daPly_c::St_SideFlip_Main, 0};
daPly_c::State data_ov002_02110214 = {&daPly_c::St_Fly_Init, &daPly_c::St_Fly_Main, 0};
daPly_c::State daPly_c::ST_OWL = {&daPly_c::St_Owl_Init, &daPly_c::St_Owl_Main,
                                  &daPly_c::St_Owl_Cleanup};
daPly_c::State data_ov002_02110274 = {&daPly_c::St_WindCarry_Init, &daPly_c::St_WindCarry_Main, 0};
daPly_c::State data_ov002_0211028c = {&daPly_c::St_Balloon_Init, &daPly_c::St_Balloon_Main,
                                      &daPly_c::St_Balloon_Cleanup};
daPly_c::State data_ov002_021102bc = {&daPly_c::St_TornadoSpin_Init, &daPly_c::St_TornadoSpin_Main,
                                      0};
daPly_c::State data_ov002_021102d4 = {&daPly_c::St_Cannon_Init, &daPly_c::St_Cannon_Main,
                                      &daPly_c::St_Cannon_Cleanup};
daPly_c::State data_ov002_02110304 = {&daPly_c::St_Shell_Init, &daPly_c::St_Shell_Main,
                                      &daPly_c::St_Shell_Cleanup};
daPly_c::State data_ov002_0211031c = {&daPly_c::St_StomachSlide_Init,
                                      &daPly_c::St_StomachSlide_Main, 0};
daPly_c::State data_ov002_02110334 = {&daPly_c::St_ButtSlide_Init, &daPly_c::St_ButtSlide_Main, 0};
daPly_c::State data_ov002_02110364 = {&daPly_c::St_HoldLight_Init, &daPly_c::St_HoldLight_Main,
                                      &daPly_c::St_HoldLight_Cleanup};
daPly_c::State data_ov002_02110394 = {&daPly_c::St_HoldHeavy_Init, &daPly_c::St_HoldHeavy_Main, 0};
daPly_c::State data_ov002_021103ac = {&daPly_c::St_WallSlide_Init, &daPly_c::St_WallSlide_Main, 0};
daPly_c::State data_ov002_021103dc = {&daPly_c::St_WallJump_Init, &daPly_c::St_WallJump_Main, 0};
daPly_c::State data_ov002_021103f4 = {&daPly_c::St_SlopeJump_Init, &daPly_c::St_SlopeJump_Main, 0};
daPly_c::State data_ov002_02110424 = {&daPly_c::St_Land_Init, &daPly_c::St_Land_Main, 0};
daPly_c::State data_ov002_0211043c = {&daPly_c::St_OnWall_Init, &daPly_c::St_OnWall_Main, 0};
daPly_c::State data_ov002_02110454 = {&daPly_c::St_Spin_Init, &daPly_c::St_Spin_Main,
                                      &daPly_c::St_Spin_Cleanup};
daPly_c::State data_ov002_02110484 = {&daPly_c::St_CrazedCrate_Init, &daPly_c::St_CrazedCrate_Main,
                                      &daPly_c::St_CrazedCrate_Cleanup};
daPly_c::State data_ov002_0211049c = {&daPly_c::St_WaitQuicksand_Init,
                                      &daPly_c::St_WaitQuicksand_Main, 0};
daPly_c::State data_ov002_021104cc = {&daPly_c::St_JumpQuicksand_Init,
                                      &daPly_c::St_JumpQuicksand_Main, 0};
daPly_c::State data_ov002_021104e4 = {&daPly_c::St_Crouch_Init, &daPly_c::St_Crouch_Main, 0};
daPly_c::State data_ov002_02110514 = {&daPly_c::St_Crawl_Init, &daPly_c::St_Crawl_Main, 0};
daPly_c::State data_ov002_0211052c = {&daPly_c::St_BackFlip_Init, &daPly_c::St_SideFlip_Main, 0};
daPly_c::State data_ov002_0211055c = {&daPly_c::St_LongJump_Init, &daPly_c::St_LongJump_Main, 0};
daPly_c::State data_ov002_02110574 = {&daPly_c::St_PunchKick_Init, &daPly_c::St_PunchKick_Main, 0};
daPly_c::State data_ov002_021105a4 = {&daPly_c::St_GroundPound_Init, &daPly_c::St_GroundPound_Main,
                                      &daPly_c::St_GroundPound_Cleanup};
daPly_c::State data_ov002_021105bc = {&daPly_c::St_Dive_Init, &daPly_c::St_StomachSlide_Main, 0};
daPly_c::State data_ov002_021105d4 = {&daPly_c::St_Throw_Init, &daPly_c::St_Throw_Main, 0};
daPly_c::State data_ov002_021105ec = {&daPly_c::St_GrabBowserTail_Init,
                                      &daPly_c::St_GrabBowserTail_Main,
                                      &daPly_c::St_GrabBowserTail_Cleanup};
daPly_c::State data_ov002_02110604 = {&daPly_c::St_SwingPlayer_Init, &daPly_c::St_SwingPlayer_Main,
                                      &daPly_c::St_SwingPlayer_Cleanup};
daPly_c::State data_ov002_0211061c = {&daPly_c::St_SweepKick_Init, &daPly_c::St_SweepKick_Main, 0};
daPly_c::State data_ov002_02110634 = {&daPly_c::St_SlideKick_Init, &daPly_c::St_SlideKick_Main, 0};
daPly_c::State data_ov002_0211064c = {&daPly_c::St_CameraZoom_Init, &daPly_c::St_CameraZoom_Main,
                                      &daPly_c::St_CameraZoom_Cleanup};
daPly_c::State data_ov002_02110664 = {&daPly_c::St_Null_Init, &daPly_c::St_Null_Main,
                                      &daPly_c::St_Null_Cleanup};
daPly_c::State data_ov002_0211067c = {&daPly_c::St_Swim_Init, &daPly_c::St_Swim_Main,
                                      &daPly_c::St_Swim_Cleanup};
daPly_c::State data_ov002_02110694 = {&daPly_c::St_WaterJump_Init, &daPly_c::St_SideFlip_Main, 0};
daPly_c::State data_ov002_021106ac = {&daPly_c::St_MetalWaterGround_Init,
                                      &daPly_c::St_MetalWaterGround_Main,
                                      &daPly_c::St_Swim_Cleanup};
daPly_c::State data_ov002_021106c4 = {&daPly_c::St_MetalWaterWater_Init,
                                      &daPly_c::St_MetalWaterWater_Main, &daPly_c::St_Swim_Cleanup};
daPly_c::State data_ov002_021106dc = {&daPly_c::St_Climb_Init, &daPly_c::St_Climb_Main,
                                      &daPly_c::St_Climb_Cleanup};
daPly_c::State data_ov002_021106f4 = {&daPly_c::St_Headstand_Init, &daPly_c::St_Headstand_Main,
                                      &daPly_c::St_Climb_Cleanup};
daPly_c::State data_ov002_0211070c = {&daPly_c::St_WallJump_Init, &daPly_c::St_WallJump_Main, 0};
daPly_c::State data_ov002_02110724 = {&daPly_c::St_HeadstandJump_Init, &daPly_c::St_SideFlip_Main,
                                      0};
daPly_c::State data_ov002_0210ffec = {&daPly_c::St_LedgeHang_Init, &daPly_c::St_LedgeHang_Main,
                                      &daPly_c::St_LedgeHang_Cleanup};
daPly_c::State data_ov002_02110004 = {&daPly_c::St_LedgeGrab_Init, &daPly_c::St_LedgeGrab_Main, 0};
daPly_c::State data_ov002_0211001c = {&daPly_c::St_CeilingGrate_Init,
                                      &daPly_c::St_CeilingGrate_Main, 0};
daPly_c::State data_ov002_02110034 = {&daPly_c::St_YoshiPower_Init, &daPly_c::St_YoshiPower_Main,
                                      &daPly_c::St_YoshiPower_Cleanup};
daPly_c::State data_ov002_0211004c = {&daPly_c::St_Swallow_Init, &daPly_c::St_Swallow_Main, 0};
daPly_c::State data_ov002_02110064 = {&daPly_c::St_InYoshiMouth_Init,
                                      &daPly_c::St_InYoshiMouth_Main,
                                      &daPly_c::St_InYoshiMouth_Cleanup};
daPly_c::State data_ov002_0211007c = {&daPly_c::St_SmallLaunchUp_Init,
                                      &daPly_c::St_SmallLaunchUp_Main, 0};
daPly_c::State data_ov002_02110094 = {&daPly_c::St_Hurt_Init, &daPly_c::St_Hurt_Main,
                                      &daPly_c::St_Hurt_Cleanup};
daPly_c::State data_ov002_021100ac = {&daPly_c::St_HurtWater_Init, &daPly_c::St_HurtWater_Main, 0};
daPly_c::State data_ov002_021100c4 = {&daPly_c::St_Electrocute_Init, &daPly_c::St_Electrocute_Main,
                                      0};
daPly_c::State data_ov002_021100dc = {&daPly_c::St_BurnFire_Init, &daPly_c::St_BurnFire_Main, 0};
daPly_c::State data_ov002_021100f4 = {&daPly_c::St_BurnLava_Init, &daPly_c::St_BurnLava_Main, 0};
daPly_c::State data_ov002_0211010c = {&daPly_c::St_DeadHit_Init, &daPly_c::St_DeadHit_Main, 0};
daPly_c::State data_ov002_02110124 = {&daPly_c::St_DeadPit_Init, &daPly_c::St_DeadPit_Main, 0};
daPly_c::State data_ov002_0211016c = {&daPly_c::St_Grabbed_Init, &daPly_c::St_Grabbed_Main,
                                      &daPly_c::St_Grabbed_Cleanup};
daPly_c::State data_ov002_021101cc = {&daPly_c::St_Thrown_Init, &daPly_c::St_Thrown_Main,
                                      &daPly_c::St_Thrown_Cleanup};
daPly_c::State data_ov002_0211022c = {&daPly_c::St_NoControl_Init, &daPly_c::St_NoControl_Main,
                                      &daPly_c::St_NoControl_Cleanup};
daPly_c::State data_ov002_0211025c = {&daPly_c::St_DebugFly_Init, &daPly_c::St_DebugFly_Main, 0};
daPly_c::State data_ov002_021102a4 = {&daPly_c::St_Teleport_Init, &daPly_c::St_Teleport_Main, 0};
daPly_c::State data_ov002_021102ec = {&daPly_c::St_Squish_Init, &daPly_c::St_Squish_Main,
                                      &daPly_c::St_Squish_Cleanup};
daPly_c::State data_ov002_0211034c = {&daPly_c::St_DizzyStars_Init, &daPly_c::St_DizzyStars_Main,
                                      &daPly_c::St_DizzyStars_Cleanup};
daPly_c::State data_ov002_0211037c = {&daPly_c::St_Bonk_Init, &daPly_c::St_Bonk_Main, 0};
daPly_c::State data_ov002_021103c4 = {&daPly_c::St_BowserEarthquake_Init,
                                      &daPly_c::St_BowserEarthquake_Main, 0};
daPly_c::State data_ov002_0211040c = {&daPly_c::St_StuckInGround_Init,
                                      &daPly_c::St_StuckInGround_Main, 0};
daPly_c::State data_ov002_0211046c = {&daPly_c::St_Talk_Init, &daPly_c::St_Talk_Main,
                                      &daPly_c::St_Talk_Cleanup};
daPly_c::State data_ov002_021104b4 = {&daPly_c::St_LevelEnter_Init, &daPly_c::St_LevelEnter_Main,
                                      &daPly_c::St_LevelEnter_Cleanup};
daPly_c::State data_ov002_021104fc = {&daPly_c::St_Respawn_Init, &daPly_c::St_Respawn_Main, 0};
daPly_c::State data_ov002_02110544 = {&daPly_c::St_OpeningWakeUp_Init,
                                      &daPly_c::St_OpeningWakeUp_Main, 0};
daPly_c::State data_ov002_0211058c = {&daPly_c::St_EndingFly_Init, &daPly_c::St_EndingFly_Main, 0};

/* The cap palette ramps RotateToonTable and BlendToonTable work on. */
ColorRamp data_ov002_02110804;

/* daPly_c handler tables; the second is indexed by mNoCtrlKind, the third by
 * mStateWork. Entries that copy a PlayerFreePmf name a free handler. */
void (daPly_c::*data_ov002_0211073c[4])() = {
    data_ov002_02109f0c.pmf,
    data_ov002_0210a47c.pmf,
    data_ov002_0210a10c.pmf,
    &daPly_c::UpdateYoshiFlutter,
};
void (daPly_c::*data_ov002_02110884[20])() = {
    data_ov002_02109dfc.pmf,
    data_ov002_0210a264.pmf,
    data_ov002_0210a244.pmf,
    data_ov002_0210a23c.pmf,
    &daPly_c::StartNoControlFacingCamera,
    &daPly_c::func_ov002_020c9d1c,
    &daPly_c::func_ov002_020c9cc0,
    &daPly_c::StartEnterDoor,
    &daPly_c::func_ov002_020c9c00,
    &daPly_c::StartBooCageJump,
    &daPly_c::StartEnterStarDoor,
    &daPly_c::StartUnlockKeyDoor,
    &daPly_c::StartWaitBeforeWalk,
    &daPly_c::StartMegaGrow,
    &daPly_c::StartUnlockStarDoor,
    &daPly_c::StartPutOnCap,
    &daPly_c::func_ov002_020c98a4,
    &daPly_c::func_ov002_020c9840,
    &daPly_c::StartHeadTrackTarget,
    &daPly_c::StartWaitForBigDoor,
};
void (daPly_c::*data_ov002_0211075c[7])() = {
    &daPly_c::UpdateLevelEnterFall, &daPly_c::UpdateLevelEnterLanding,
    &daPly_c::FinishLevelEnter,     &daPly_c::func_ov002_020c7194,
    data_ov002_0210a334.pmf,        &daPly_c::func_ov002_020c70ac,
    &daPly_c::func_ov002_020c6fe4,
};
/* Reconstructed source-style name: SM64DS proves daPly_c through RTTI,
 * allocation size, vtable identity, and the PLAYER registry profile;
 * later EAD lineage supplies classInit. Exact original spelling is not
 * preserved. Historical alias: Player_Spawn. Defined last so it ends the
 * object at 0x020e6c0c under defer_codegen off. */
daPly_c *daPly_c_classInit() {
    return new daPly_c;
}

/* Super Mario 64's sJumboStarKeyframes: the jumbo star flight's path.
   After the take-off it circles the origin at radius ~4000 for two laps,
   climbing from y 713 to 2300. AnimSplinePoll blends four consecutive rows
   and advances by speed / 1000; the three speed-0 rows end the flight. The
   N64 table is the same but for its first row, {20, 0, 678, -2916}. */
EndingFlyPoint gJumboStarKeyframes[27] = {
    {20, 0, 713, -2970},      {30, 0, 680, -3500},      {40, 1000, 700, -4000},
    {50, 2500, 750, -3500},   {50, 3500, 800, -2000},   {50, 4000, 850, 0},
    {50, 3500, 900, 2000},    {50, 2000, 950, 3500},    {50, 0, 1000, 4000},
    {50, -2000, 1050, 3500},  {50, -3500, 1100, 2000},  {50, -4000, 1150, 0},
    {50, -3500, 1200, -2000}, {50, -2000, 1250, -3500}, {50, 0, 1300, -4000},
    {50, 2000, 1350, -3500},  {50, 3500, 1400, -2000},  {50, 4000, 1450, 0},
    {50, 3500, 1500, 2000},   {50, 2000, 1600, 3500},   {50, 0, 1700, 4000},
    {50, -2000, 1800, 3500},  {50, -3500, 1900, 2000},  {30, -4000, 2000, 0},
    {0, -3500, 2100, -2000},  {0, -2000, 2200, -3500},  {0, 0, 2300, -4000},
};
