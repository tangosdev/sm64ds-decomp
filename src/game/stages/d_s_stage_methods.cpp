//cpp
/* dScStage_c -- the playable level scene, arm9.
 *
 * .text 0x02023688..0x0202e118, in ROM order: the destructor pair; the VE_
 * (VS exit), LC_ (level clear) and PS_ (pause screen) groups; the stage's
 * free-function layer (level loading and the player/minigame start paths,
 * the per-level tables and their setters, minimap areas, the Event bit
 * accessors, star/cannon queries, the wipe-fader helpers); the class's
 * rendering, resource and input members (graph callbacks, RenderModel*,
 * LoadModel/LoadFog/LoadSkybox, Render, Behavior, CheckInput,
 * CleanupResources, InitResources, LoadGraphics2D); the level-overlay loaders;
 * and the factory dScStage_c_classInit last, the way every scene TU ends.
 * UpdateMessage (0x0201cb7c) sits with the message code and is not part of
 * this range. The free functions are C++ linkage; symbols.txt records
 * the Itanium names.
 *
 * _ZTS10dScStage_c 0x02092170. _ZTI10dScStage_c 0x02092158, base word
 * _ZTI8dScene_c. _ZTV10dScStage_c 0x020921c0. The out-of-line destructor is
 * the key function. Under `#pragma defer_codegen off` it emits D1
 * (0x02023688), D0 (0x020236f0), then a base-object D2 the cartridge does
 * not carry; the factory's inlined `new` adds dScene_c's and dBase_c's D2,
 * which the cartridge does not carry either (manifest compiler_only_output).
 */

// leftovers:
// - RenderNumber keeps a local extern spelled over the member's mask-emitting
//   parameter conversions. InitResources calls LoadGraphics2D with the comparison
//   itself as the bool, which is what the ROM passes.
// - LoadTextureTransformers spells `new` as an explicit operator new call
//   plus a null-guarded constructor call, a form from before the allocator
//   was named _Znwm, when a new-expression could not link; the fader array passes dFdWipe_c's constructor and destructor by address.
// - CheckCameraInput keeps `#pragma opt_strength_reduction off`; PS_Update keeps
//   `#pragma opt_common_subs off` (switched back on after it), the
//   stale-tmpv levers in PS_Update's case 0xa and the `aa` staging in its
//   case-1 star scroll. The data_ov001_ and data_ov002_ handles keep
//   linker names.
/* Runtime asset handles resolved through the overlay 0 file table. */
enum dScStage_c_AssetId { ASSET_D_2D_UPR_COURSE_CLEAR_MESSAGE_NCL_BIN = 0x025a };

#include "KuppaScript.h"
#include "types.h"
#include "nitro/gx/gx_bgcnt.h"
#include "private/controller_input.h"
#include "LinkSettings.h"
#include "dFdBrightness_c.h"
#include "dFdColor_c.h"
#include "dScStage_c.h"
#include "LVL_Overlay.h"
#include "Timer.h"
#include "decl_common.h"
#include "Sound.h"
#include "PlayerInput.h"
#include "nitro/fx/fx.h"
#include "nitro/fx/fx_trig.h"
#include "daPly_c.h"
#include "nitro/gx/g2.h"
#include "nitro/hw/registers.h"
#include "nitro/hw/mmap_global.h"
#include "dScene_c.h"
#include "Event.h"
#include "dExtSimpleModel_c.h"
#include "dCamera_c.h"
#include "dPa_c.h"
#include "Fog.h"
#include "SharedFilePtr.h"
#include "dBgW.h"
#include "dFdWipe_c.h"
#include "SaveData.h"
#include "nitro/gx/g3x.h"
#include "dExtAnmTexSRT_c.h"
#include "dExtFrameCtrl_c.h"
#include "dExtShadowModel_c.h"
#include "dCc_c.h"
#include "OAM.h"
#include "Message.h"
#include "Memory.h"
#include "Heap.h"
#include "nitro/gx/gx.h"
#include "nitro/gx/gx_load.h"
#include "GX.h"
#include "cstd.h"
#include "daMugenBGM_c.h"
#include "Matrix2x2.h"
#include "math/CalcLib.h"
#include "dGraph_c.h"
#include "dClipper.h"
#include "LevelRng.h"
#include "nitro/fx/fx_cp.h"
#include "msl/string.h"
#include "nitro/mi/memory.h"

struct OamAttr;

/* Definition order is the static-init order. The callback's implicit
   constructor stores the base vptr, then this vtable, and leaves the matrix
   and affine words zero. dClipper's virtual destructor is what makes mwcc
   register it; the callback has none. */
dScStage_c::graphCallback_c sStageGraphCallback;
dClipper gClipper;

extern "C" int IsButtonInputValid(void);
extern "C" int SublevelToLevel(int lv);
extern "C" int GetOwnerLanguage(void);
extern "C" void GiveLives(int n);
extern "C" void Deallocate(void *ptr);
int CanLocalPlayerPause(void);
void SetControllerMode(unsigned char m);
int IsStarCollected(int lv, int star);
extern "C" {
void SetBg2Offset(int x, int y);
void SetBg3Offset(int x, int y);
void SetBg1Offset(int x, int y);
void SetSubBg0Offset(int x, int y);
void SetSubBg1Offset(int x, int y);
void *LoadFile(int handle);
unsigned int LoadCompressedFileAt(int id, void *dst);
int GetSoundMode(void);
void SetSoundMode(int m);
void TurnBacklightOn(void);
void TurnBacklightOff(void);

extern int gFrameStep;
extern u8 gBacklightEnabled;
extern u8 data_0208ee40;
extern s16 gPlayerHealth[];
/* The actor update mask for the next frame. While it is non-zero, only actors
   whose mFlags share a bit with it run their behaviour (dActor_c::
   BeforeBehavior tests gActorUpdateMask, which Behavior copies from this word
   at the top of every frame; writers that need it at once copy it themselves).
   Cutscenes set their own bit, and pausing is refused while any bit is set.
   ACTOR_UPDATE_MASK_STAGE_ENDING (dActor_c.h) is set with the fade out of
   every exit: VE_Init, LC_Update's exit choice, and the pause screen's exit
   and save-and-quit paths. */
extern unsigned int gNextActorUpdateMask;
extern unsigned int gActorUpdateMask;
extern const u8 data_020755b8[];
/* Kept (#821 r79): the bound read through an inline ButtonTileCount(idx), the loop as a while
   on it, and *(data_02075610 + idx) are all 0x148 against 0x154. */
extern volatile int data_02075610[];
extern u16 data_020755cc[];
extern u16 data_020755c0[];
extern u16 data_020755c4[];
extern s16 data_020756d0[];
extern u8 data_0209d660;
/* The main engine's enabled layers, the same byte for DISPCNT bits 8..12:
   CommitDisplayState commits it every VBlank. BG0 is the 3D scene, BG3 the message
   text and OBJ the top-screen sprites. */
extern u8 gMainScreenLayers;
/* The sub engine's enabled layers, DISPCNT_SUB bits 8..12 shifted down to bit
   0 (DISPLAY_LAYER_*, nitro/hw/registers.h); every writer copies it in with
   `<< 8`. On the stage, BG3 is the map picture and OBJ every bottom-screen
   sprite. */
extern u8 gSubScreenLayers;
extern Timer gRaceTimer;
extern int data_0209fc68;
extern int gGlobalTimer;
extern u8 gVsExitingCourse;
extern u8 gMeterCounterSlideState;
extern u8 gZoomButtonActiveTimer;
extern OamAttr *data_ov001_020abd98[];
extern OamAttr *data_ov001_020ac218[];
extern OamAttr *data_ov001_020ac64c[];
extern OamAttr *data_ov001_020acb68[];
}

/* The level-state globals the stage's free functions below read and write: the
   level/entrance/star selection, the per-player lives, coins and stars, the
   area, minimap and overlay tables. Byte flags sit in the stage's .bss block
   at 0x0209f1ec..0x0209f5e8 together with the pause-screen state above. */
/* One array member, not four words: C++ scalarizes a struct copy of four
   named fields, and the ROM's copy is a single ldm/stm block move. */
struct MinimapDesc {
    u32 w[4];
};
/* SetNextLevel's return table: level, return level, entrance. */
struct LevelReturnEntry {
    s8 level;
    s8 returnLevel;
    u8 entrance;
};
struct OvTbl {
    unsigned int t[7];
};
/* The object at gSceneFader; only its slot-5 and slot-7 queries are called
   from this file. */
/* The level record sLevelInfo points at, as far as this file and dMap_c
   read it: the per-area table at +0x10 and its count at +0x14. Each area
   entry carries its texture animation and the minimap GetMinimapID falls
   back to when no minimap-change record applies. */
struct LevelTexAnim {
    int x;
    BTA_File *bta;
    s8 minimapId; /* 0x08 */
    char pad[3];
};
struct LevelInfo {
    char pad[8];
    u16 modelFile; /* 0x08 -- LoadModel passes it to LoadAndSetFile */
    char pad_0a[2];
    /* GetMinimapTilesFile; dMap_c decompresses it into the minimap BG3 characters. */
    u16 minimapTilesFile; /* 0x0c */
    /* GetMinimapPaletteFile; dMap_c loads it as the minimap BG extended palette. */
    u16 minimapPaletteFile; /* 0x0e */
    LevelTexAnim *entries;  /* 0x10 */
    unsigned char count;    /* 0x14 */
    /* Bit 0: StartWithFarCamera. */
    u8 cameraFlags; /* 0x15 */
    /* GetLevelMinimapScale; dMap_c stores it as mScale. */
    s16 minimapScale; /* 0x16 */
};

extern "C" {
extern int OVERLAY_60_ID;
extern int OVERLAY_98_ID;
extern int OVERLAY_102_ID;
extern const char VS_STAR_SPAWN_ORDERS[][0xC];
extern const u8 data_020755bc[];
extern u16 data_020755e0[7];
extern u16 data_020755f0[7];
extern u16 data_02075600[7];
extern u16 data_02075620[];
extern struct LevelReturnEntry data_02075638[];
extern s16 data_020756b0[];
extern SharedFilePtr *const data_020756f0[12];
extern const unsigned char data_02075768[];
extern u8 data_02075769[];
extern s8 data_0207576a[];
extern const OvTbl sActorBankOverlayIds[];
extern const int sLevelOverlayIds[];
extern const unsigned char sLevelActorBanks[][7];
extern u8 data_0208a0e0;
/* Where the stage goes next. Each destination is a sublevel, an entrance
   and a star; the crash screen prints the current three as "StageNo",
   "PlayerID" (the entrance) and "LayerNo" (the star), and gCurrentAreaId as
   "RoomNo". LoadLevel and SetNextLevel fill the gNext* set; InitResources
   moves it into the current set and resets gNextSublevel to -1, so a
   non-negative gNextSublevel means a level change is pending. LoadLevel with
   a return entrance records the sublevel being left as gReturnSublevel, and
   SetNextLevel (the exit path) sends the player back there. The checkpoint
   set keeps a destination reached from level 6, 7 or 0xb while a return is
   set; a later LoadLevel with a return entrance into the same level
   resumes at it. */
/* The cartridge gives each of these a four-byte slot; the byte-sized ones
   keep s8/u8 because that is the width every reader loads. */
s8 gNextSublevel = -1;
u8 gNextHatCharacter = 0xff;
s8 gCheckpointSublevel = -1;
s8 gReturnSublevel = -1;
s8 gCurrentAreaId = -1;
s8 gLastCourseSublevel = 6;
u8 gPlayerHatCharacters[4] = {0, 1, 2, 3};
int gLevelMaxY = 0x7fffffff;
int sLoadedLevelOverlay = -1;
unsigned int gStarCameraSettings = 0x44444444;
int gLevelMinY = (int)0x80000000;
extern u16 *data_0209214c[];
extern LevelInfo *data_02092208[];
extern s32 data_0209cef0;
/* The scene's graph callback: the scene registers its own object here and
   clears it on the way out. The frame calls its four slots: GraphCallback0 at
   the frame start (BeginDisplayFrame), GraphCallback1 before the frame wait
   (RunGraphCallback1), GraphCallback2 and GraphCallback3 in the VBlank IRQ
   (CommitDisplayState, func_02019100). dGraph_c::callback_c is the ROM-proven base
   of every scene's nested graphCallback_c (include/dGraph_c.h). */
extern dGraph_c::callback_c *gGraphCallback;
/* The stage's .bss, 0x0209f1ec..0x0209f5b8: the pause, VS-exit and
   level-clear screens' state, the level and player globals the free
   functions keep, and the per-level tables. mwcc sorts a TU's objects by
   size, so the run ascends from bytes to the death table. The graph callback
   and dClipper (defined above) and the compiler's destructor-registration
   node for dClipper sit between the tables. */
/* The pause page to show next: PS_Update moves it into sPauseState at the
   top of each frame. */
static u8 sNextPauseState;
u8 gNextStarId;
/* Set once RenderVsModeNewStar has played sound 0x2c in the current blink
   of the "new star" banner; cleared in each off phase and when the banner is
   armed, so the sound repeats once per blink. */
static u8 sVsNewStarSoundPlayed;
u8 gNumViewObjs;
static u8 data_0209f1fc;
u8 gReturnEntranceId;
u8 gVsTimeUp;
/* How many stars of gVsStarSpawnOrder have been collected: InitResources
   zeroes it, daStar_c bumps it when a star that waited for its marker is
   collected, and daStar_c and daKrb_c compare their star id against
   gVsStarSpawnOrder[gNumVsStarsCollected]. */
u8 gNumVsStarsCollected;
u8 gLevelClearActive;
/* Counts down from 3 frames after a pause arrow is touched; PS_Update clears
   sPressedPauseArrow when it reaches 0. */
static u8 sPauseArrowPressTimer;
static u8 sNumEntranceObjs;
/* Set when the pause was opened with SELECT rather than START. */
static u8 sPausedWithSelect;
/* How many players this stage runs with: InitResources copies it from
   data_0208a0e0 (1 at boot; dScEntry_c::EnterMatchLoading can set 4), and
   the player loops run to it. */
u8 gNumPlayers;
u8 gCurrentStarId;
u8 data_0209f224;
u8 gCollectedStarId;
static u8 sMenuWaitTimer;
static u8 data_0209f230;
/* The sound mode shown on the options page (0..2): seeded from GetSoundMode
   when the page opens, stepped by the arrows (each step applied with
   SetSoundMode) and applied again on OK. */
static u8 sSelectedSoundMode;
/* The pause arrow drawn pressed in, 0 for none. On the course page 1 is the
   left arrow and 2 the right (PS_Render moves that arrow two pixels out); the
   sound-options page sets 2 for its left arrow and 1 for its right. */
static u8 sPressedPauseArrow;
/* Another options-page countdown: PS_Update repaints the page when it
   reaches 0, like sSoundBoxFlashTimer and sBacklightFlashTimer. Nothing in the
   ROM sets it non-zero (its only other access is PS_Init's clear), and the
   runtime pass did not confirm a role, so it keeps its placeholder name. */
static u8 data_0209f23c;
/* Set when the OK/Back row was the button pressed: when sMenuHighlightDelay
   runs out PS_Update repaints that row instead of the big buttons. Pressing a
   big button or opening a page clears it. */
static u8 sOkBackRowPressed;
/* Frames until the selected big button's highlight is redrawn. Touching or
   confirming the button that is already selected sets it to 4 frames, and
   UpdateMenuButtons, PS_UpdateOkAndBackButtons and PS_UpdateSaveMenu draw the
   highlight palette only once it is 0, so the press blinks. Each update loop
   repaints the buttons when it reaches 0. */
static u8 sMenuHighlightDelay;
/* The pause page shown, the switch PS_Update runs. */
static u8 sPauseState;
static u8 sCheckpointEntranceId;
/* This console's player: InitResources stores GetLocalPlayerId(), the local
   player number, so the HUD, the pause screen and the camera index the
   per-player arrays (gPlayers, gPlayerHealth, gNumStageStars) by it. */
u8 gLocalPlayerId;
u8 data_0209f254;
static u8 sNumFogObjs;
static u8 sNumMinimapScaleObjs;
static u8 sLevelClearCoinCount;
u8 gCurrentEntranceId;
static u8 sNextEntranceId;
static u8 sReturnState;
static u8 sCheckpointStarId;
u8 data_0209f274;
static u8 sLevelOverlaysPreloaded;
static u8 sBuzzerSoundJustPlayed;
static u8 sStopMusicDuringFade;
/* Non-zero while a talk or event is pointing the player at the Touch Screen:
   dMeter_c::Render then calls RenderBouncingArrows, which draws the three
   down-arrows along the foot of the top screen. Every writer that sets it
   also plays sound 0x24 -- the intro Lakitu partway through message 0x182,
   the 0x74a sign, the red Bob-omb buddy, a cap icon flashing on the map, the
   end of a teleport -- and clears it once that is over. InitResources clears
   it on stage load. */
u8 gShowTouchScreenArrows;
u8 gShowRedCoinMarkers;
u8 data_0209f28c;
static u8 sVsExitScreenStep;
/* Non-zero from VE_Init (the VS time-up exit screen: exit text, both screens
   dimmed) until the next InitResources; sVsExitScreenStep above is that
   screen's step (0 waiting for a choice, 1 chosen, 2 scene fade started).
   Every "is play suspended" test ORs it with gGamePaused (pause) and
   gLevelClearActive, so while it is set the HUD, camera, actor behaviour and
   button input all stand still. */
u8 gVsExitScreenActive;
/* StartMinigameMenu's argument: ExitMinigameMenu loads the rec room when it
   is set and fades to the main menu otherwise. */
static u8 sReturnToRecRoom;
/* Which of the two buttons along the foot of the controls and options pages
   is selected while sSelectedMenuButton is on that row: 0 the left (OK) and 1
   the right (Back). PS_UpdateOkAndBackButtons highlights button i when this is
   i; choosing 1 returns to the previous pause page. It is a selection, not a
   "pressed" flag. */
static u8 sBackButtonSelected;
/* Set when opening the pause stopped a running gRaceTimer; PS_Cleanup
   restarts the timer and clears it. */
static u8 sPausedDuringTimer;
/* The small touch button (arrow or mode box, 1..5) last pressed on the
   controls and options pages: pressing it again needs a new pen-down edge, so
   a held pen does not repeat. */
static u8 sLastSmallButton;
static u8 sLevelClearPaletteTimer;
u8 gNewStarCollected;
static u8 sLevelClearNewRecord;
/* How many big buttons the current menu has (2 to 4); UpdateMenuButtons
   repaints that many from sMenuButtonTileOffsets. On the controls page a
   sSelectedMenuButton equal to it means the bottom OK/Back row. */
static u8 sNumMenuButtons;
/* The save screen's countdown, shared by the pause and level-clear save
   menus: set to 120, the file is saved at 120 and the "saved" text shown at
   60; the menu moves on at 0. */
static u8 sSaveMenuTimer;
u8 gVsCountdown;
u8 gLevelSpecificSetting;
/* Non-zero while the pause screen is up. dActor_c::BeforeBehavior, the
   camera, the meter and the map stand still while it is set. */
u8 gGamePaused;
/* The course the pause screen shows stars and the coin record for, stepped by
   the course arrows. 0xf is the castle: the total star count, with no
   star/coin line. */
static u8 sPauseDisplayedCourse;
/* Set to 4 frames when a backlight button is touched without changing the
   backlight, or when the toggle flips it. PS_UpdateOptionsMenu draws the
   selected backlight button with the highlight palette (0x6000) only while it
   is 0, so the press blinks; PS_Update repaints the page when it reaches 0. */
static u8 sBacklightFlashTimer;
static u8 sNumTeleportDestObjs;
u8 gLevelClearStep;
/* 0 in the adventure (StartFile), 1 in VS (PrepareVsMode), 2 while the
   ending's fall-in-front-of-the-castle cutscene runs: KuppaScript sets it when
   it resumes sCutsceneEndingMarioFall and clears it when that script ends. */
u8 gGameMode;
/* The controller mode chosen on the controls page (0..2), seeded from the
   player's record, saved through SetControllerMode, and the index of the
   callout-text sprite PS_Render draws. */
static u8 sSelectedControllerMode;
/* The selected big button of the pause, VS-exit and course-clear menus (the
   cursor row on the controls page). The menus read it when the selection is
   confirmed. */
static u8 sSelectedMenuButton;
/* Set to 8 when an arrow steps the sound mode. While it is non-zero
   PS_UpdateOptionsMenu draws the SOUND box with palette 0x5000 instead of the
   highlight 0x6000, and PS_Update repaints the page when it reaches 0. */
static u8 sSoundBoxFlashTimer;
u8 gNumMinimapTileObjs;
/* The backlight button drawn selected on the options page: 0 the left (on)
   and 1 the right (off). Seeded from gBacklightEnabled ^ 1 when the page opens;
   touching a button sets it, and the toggle flips it. The buttons show it only
   when PS_UpdateOptionsMenu repaints the page. */
static u8 sSelectedBacklightButton;
/* Set when no course 0..14 has a star yet: the pause screen then shows only
   the castle total (sPauseDisplayedCourse 0xf) and neither draws nor reads
   the course arrows. */
static u8 sCourseArrowsHidden;
/* The lives count: SetPlayerGlobals starts it at 4, GiveLives clamps it to
   0..100, KillPlayer and HitDeathPlane go to game over at 0, and
   dMeter_c::RenderLifeCount draws it. */
s8 gNumLives;
s8 gCurrentSublevel;
u8 gPrevReturnState;
/* Frames the pause screen ignores input for: PS_Init and PS_Cleanup set it
   to 0xf and Behavior counts it down; the pages return while it is
   non-zero, and the pause cannot be opened again until it is 0. */
static u16 sPauseInputLockout;
/* Frames left on the current VS start-countdown number (40 each); gVsCountdown
   is the number. When the number reaches 0 it is rearmed once more, and
   RenderVsModeCountdown draws the closing banner while it runs. */
static u16 sVsCountdownTimer;
/* Frames left on the VS "new star appeared" banner: FUN_0202a130 sets 180,
   RenderVsModeNewStar counts it down and blinks the banner. */
static u16 sVsNewStarTimer;
s8 gNumRedCoins[4];
/* gNumRedCoins + 1 and gNumStageStars + 1: NumRedCoins and NumVsStarsObtained
   load each sum's second element through its own literal. */
extern s8 data_0209f30d;
/* Stars collected in this stage, one count per player: the silver stars of a
   course (shown as that many star icons on the HUD; the next silver star's
   sound is 0x19 + it) and each player's stars in a VS match. */
s8 gNumStageStars[4];
extern s8 data_0209f311;
static StageArea *sAreas;
/* The stage's camera: LoadEntranceObjects spawns it (profile 0x14c) once the
   players are placed, and CleanupResources clears it. */
dCamera_c *gCamera;
struct FogObjEntry {
    u8 enabled;
    u8 red;
    u8 green;
    u8 blue;
    u16 nearv;
    u16 farv;
};

static char *sFogObjs;
/* The level model's components, kept by LoadModel and cleared by
   CleanupResources; CopyTexPalFromLevelModel reads it. */
static int sLevelModelData;
static dFdWipe_c *sWipes;
static LVL_Overlay::StandardEntry *sEntranceObjs;
s32 gWaterHeight;
static void *sTeleportDestObjs;
u16 *gMinimapTileObjs;
void *gUnusedType13Objs;
/* The castle rabbit with the star key: daMip_c rabbit 7 registers itself
   while save flags1 bit 0x40 is clear, and dMap_c blinks its icon on the
   map under the same test. */
dActor_c *gCastleKeyRabbit;
static LevelInfo *sLevelInfo;
/* The row of VS_STAR_SPAWN_ORDERS the stars appear in: InitResources picks
   row func_0203dad4() % 6. */
u8 *gVsStarSpawnOrder;
static short *sMinimapScaleObjs;
static s32 sEventFlags;
/* Per player: 1 while the pen is held on a camera button. CheckCameraInput
   sets it; player touch control and dMap_c ignore the pen while it is set. */
u8 gCameraPressState[4];
static void *sViewObjs;
short gNumCoins[4];
/* Each big button's offset, in screen entries, into the sub engine's BG1
   map; the menu that opens sets them with sNumMenuButtons. */
static u16 sMenuButtonTileOffsets[4];
/* Per player: the camera-button mask (0x100 or 0x200) the pen held last
   frame, so CheckCameraInput reports a press only when it changes. */
static u16 sCameraTouchMasks[4];
/* Per cap slot (gMapCapIconActors, nine of them): the character whose cap it is,
   0 Mario, 1 Luigi, 2 Wario. ClaimMapCapIconSlot stores its caller's byte when it
   claims the slot, and dMap_c::Render picks the map icon by it. */
u8 gMapCapIconCharacters[9];
/* Per STAR_MARKERS slot: the marker type SetStarMarker stores. dMap_c::Render
   draws types 0..3 from OAM::MM_STAR_MARKERS (type 3 does not blink); type 4
   draws no star marker, only a red-coin icon while gShowRedCoinMarkers is
   set. */
u8 gStarMarkerTypes[12];
/* The live players, one per gNumPlayers slot; LevelObjects fills it. */
daPly_c *gPlayers[4];
/* The level's spike bombs (daKirai_c), registered by AddSpikeBomb and
   removed by ClearSpikeBomb; dMap_c draws an icon for each. */
dActor_c *gSpikeBombs[8];
/* The graph callback's minimap descriptor, its +4. */
extern MinimapDesc data_0209f3c8;
/* The cap slots: the actor whose cap each of the nine holds, 0 when free.
   ClaimMapCapIconSlot claims one, dCapIcon_c::Unlink frees it. */
int gMapCapIconActors[9];
/* The map's star markers, twelve slots: SetStarMarker stores the actor and
   gStarMarkerTypes its type; InitResources clears them. */
dActor_c *STAR_MARKERS[12];
/* The per-player input records. CheckInput fills them from the pad and the
   touch screen each frame and ResetInput clears them; the player, camera,
   meter and map read them. */
ControllerInput data_0209f498[4];
/* The actor death table: a 16-word bit row per level part, indexed by an
   actor's deathTableID. InitResources clears it only when the course
   changes, so it survives a reload of the same course. */
static u32 sActorDeathTable[3][16];
extern dFdBrightness_c *gSceneFader;
extern dFdColor_c gSceneColorFader;
extern int gRunningKuppaScript;

/* gGameMode is 0 in the adventure (StartFile stores it), 1 in VS
   (PrepareVsMode) and 2 in the castle-fall cutscene. These int-returning
   predicates are what make the ROM materialize 0/1 before testing it. */
static inline int IsVsMode() {
    return gGameMode == 1;
}

static inline int IsGameMode(int mode) {
    return gGameMode == mode;
}

static inline int IsCastleFallCutsceneRunning() {
    return gGameMode == 2;
}

static inline int IsKuppaScriptRunning() {
    return gRunningKuppaScript != 0;
}

static inline int IsLevelEntryDone(daPly_c *player) {
    return player->mLevelEntryDone != 0;
}

/* The stylus is down this frame and was not last frame. */
static inline int IsTouchJustBegun(int slot) {
    return gTouchInfo[slot].held != 0 && gTouchInfo[slot].edge != 0;
}

extern u8 data_0209fcc8;
extern PadData gButtonInputs[];
extern u16 data_020a0e5a[];
extern u16 gVsTimerTickTimer;
}

/* The free functions this file defines, declared ahead of their first use
   (the ones decl_common.h and the block above already declare are not
   repeated). */
struct ObjTeleport;
int IsActorOnCurrentMinimap(int x);
void UpdateMinimap(MinimapDesc *desc, u32 a, u32 b, u32 c, u32 d);
void StartEntranceFaderWipe(int index);
void StartExitCharacterWipe(void);
void FUN_020299f4(void);
void FUN_02029ab0(void);
void EnterBigBoosHaunt(void);
void HitDeathPlane(int arg);
void ExitLevel(void);
void SetNextLevel(int arg);
void SetNextStar(void);
void DeathTable_SetBit(s32 id);
u32 DeathTable_GetBit(s32 id);
void GiveVsStars(int idx, int delta);
void ClearSpikeBomb(int idx);
void SetStarMarker(int i, dActor_c *actor, int v2);
void CollectStarInCurLevel(s32 starID);
s32 IsStarCollectedInCurLevel(s32 starID);
signed char NumRedCoins(void);
int GiveRedCoins(int i, int amt);
short NumCoins(void);
void GiveCoins(int idx, int amount);
void InitControllerMode(int idx, u8 val);
int ClaimMapCapIconSlot(int a, unsigned char b);
int GetLevelMinimapScale(void);
int GetMinimapPaletteFile(void);
int GetMinimapTilesFile(void);
void HideArea(int idx);
void ShowArea(int idx);
unsigned char IsAreaShowing(int idx);
void LoadLevel(int levelID, u32 entranceID, int starID, u32 arg3, s8 returnState);
void StartMinigameMenu(u8 returnToRecRoom);
void PrepareVsMode(void);
int StartWithFarCamera(void);
unsigned char GetStarCameraSetting(int idx);
int GetMinimapScale(int idx);
void SetMinimapScaleObjs(short *table, int count);
int GetMinimapID(dActor_c *actor, int arg);
void SetMinimapTileObjs(u16 *table, int count);
void SetFogObjs(char *table, int count);
struct ObjTeleport *GetTeleportDestObj(int i);
void SetTeleportDestObjs(void *table, int count);
void SetViewObjs(void *table, int count);
void SetTouchScreenDelay(void);
void ResetInput(void);
int IsLevelTinyHugeIslandOutside(int level);
int IsLevelInsideCastle(int level);
int GetSoundGroupID(int group, int sub);
void PreloadLevelOverlays(int levelID);
s8 GetLevelPart(s32 level);
void OpenCannonInLevel(s8 levelID);
int IsCannonOpenInLevel(s8 levelID);
void CollectStarInLevel(s8 levelID, s32 starID);
int IsStarCollectedInLevel(s8 levelID, s32 starID);
void SpawnHundredCoinStar(char *a);
void UnloadLevelOverlays(int levelID);
void LoadLevelOverlays(int level);
void LoadOrUnloadObjectOverlays(void (*fn)(int), int levelID);

// Outside extern "C" so the namespace mangles to _ZN8Particle9RenderAllEv.
namespace Particle {
void RenderAll();
}

// The Sound entry points InitResources and CleanupResources call that no
// header declares yet.
namespace Sound {
void ResetPlayerVoiceGroup();
void LoadGroupAndSetBank(int group, int bank);
void SetMusic(u32 player, u32 music);
}


#pragma defer_codegen off

/* Destroy through dScStage_c's own three fields -- dBgW_Kc at 0x91c, dExtSimpleModel_c at
 * 0x86c, dPa_c at 0x50 -- in reverse declaration order, then
 * dScene_c (now inline-defined in dScene_c.h, so its vptr store and dBase_c's
 * inline in turn), then fBase_c's subobject destructor, called rather than
 * inlined because fBase_c's is not. The deleting variant destroys the same
 * chain and then hands the object back through dScene_c's inline operator
 * delete -- declared there rather than on dBase_c, because mwcc only inlines
 * it when found on the class itself or its IMMEDIATE base, which for
 * dScStage_c is dScene_c. One definition emits both. */
dScStage_c::~dScStage_c() {}

void dScStage_c::VE_Update() {
    u8 t = sMenuHighlightDelay;
    u8 t2;
    u8 s;
    if (t != 0) {
        sMenuHighlightDelay = t - gFrameStep;
        if (sMenuHighlightDelay == 0) {
            dScStage_c::UpdateMenuButtons(0);
        }
    }
    t2 = sMenuWaitTimer;
    if (t2 != 0) {
        sMenuWaitTimer = t2 - gFrameStep;
        return;
    }
    s = sVsExitScreenStep;
    switch (s) {
    case 0: {
        int ok = 0;
        u8 idx2;
        u8 a;
        if (gTouchInfo[gActivePlayerSlot].held) {
            if (gTouchInfo[gActivePlayerSlot].edge)
                ok = 1;
        }
        if (ok == 0) {
            if (IsButtonInputValid() == 0)
                return;
        }
        idx2 = gActivePlayerSlot;
        a = gTouchInfo[idx2].x;
        if (((u8)(a - 8) < 240 && (u8)(gTouchInfo[idx2].y - 56) < 32) ||
            IsButtonInputValid() != 0) {
            if (sSelectedMenuButton == 0) {
                sMenuHighlightDelay = gFrameStep << 2;
            }
            sSelectedMenuButton = 0;
            sMenuWaitTimer = gFrameStep << 3;
            dScStage_c::UpdateMenuButtons(0);
            sVsExitScreenStep = 1;
            gVsExitingCourse = 1;
            func_02012790(0x9a);
            if ((u8)(gTouchInfo[gActivePlayerSlot].x - 40) < 176)
                return;
            return;
        } else {
            u8 idx3 = gActivePlayerSlot;
            if ((u8)(gTouchInfo[idx3].x - 8) >= 240)
                return;
            if ((u8)(gTouchInfo[idx3].y - 104) >= 32)
                return;
            if (sSelectedMenuButton == 1) {
                sMenuHighlightDelay = gFrameStep << 2;
            }
            sSelectedMenuButton = 1;
            dScStage_c::UpdateMenuButtons(0);
            sMenuWaitTimer = gFrameStep << 3;
            sVsExitScreenStep = 1;
            gVsExitingCourse = 1;
            func_02012790(0x9b);
            if ((u8)(gTouchInfo[gActivePlayerSlot].x - 8) < 240)
                return;
            return;
        }
    }
    case 1: {
        if (sSelectedMenuButton == 0) {
            dScene_c::StartSceneFade(6, 1, 0);
        } else {
            dScene_c::StartSceneFade(1, 0, 0);
        }
        sVsExitScreenStep = 2;
        gMainScreenLayers &= ~DISPLAY_LAYER_BG2;
        gSubScreenLayers &= ~3;
        G2_BlendNone();
        G2S_BlendNone();
        break;
    }
    }
}
void dScStage_c::VE_Init() {
    unsigned int a;
    unsigned int b;

    a = gMainScreenLayers ^ DISPLAY_LAYER_OBJ;
    b = gSubScreenLayers ^ DISPLAY_LAYER_OBJ;
    G2S_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x8800,
                      GX_BG_CHARBASE_0x00000, GX_BG_EXTPLTT_01);
    G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x8000,
                         GX_BG_CHARBASE_0x10000);
    Message::DisplayVsExitText(0x1f);
    sMenuButtonTileOffsets[0] = 0xe0;
    sMenuButtonTileOffsets[1] = 0x1a0;
    sNumMenuButtons = 2;
    sSelectedMenuButton = 0;
    dScStage_c::UpdateMenuButtons(true);
    SetBg2Offset(0, 0);
    SetSubBg0Offset(0, 0);
    SetSubBg1Offset(0, 0);
    gMainScreenLayers |= DISPLAY_LAYER_BG2;
    gSubScreenLayers |= 3;
    gNextActorUpdateMask |= ACTOR_UPDATE_MASK_STAGE_ENDING;
    gActorUpdateMask = gNextActorUpdateMask;
    gVsExitScreenActive = 1;
    sVsExitScreenStep = 0;
    G2_SetBlendBrightness(a | 0x20, -7);
    G2S_SetBlendBrightness(b | 0x20, -7);
}
void dScStage_c::RenderBouncingArrows() {
    int r4;
    unsigned char A;
    if (gFrameStep == 1) {
        r4 = (gGlobalTimer & 0x10) ? 0xae : 0xb0;
    } else {
        r4 = (gGlobalTimer & 8) ? 0xae : 0xb0;
    }
    A = gGamePaused;
    if ((A == 0 && gShowTouchScreenArrows != 0 && !IsVsMode()) ||
        (A != 0 && (unsigned char)(sPauseState + 0xf7) <= 2u)) {
        OAM::Render(0, OAM::BOUNCING_ARROW, 64, r4, -1, -1, 0x1000, 0x1000, 0, -1);
        OAM::Render(0, OAM::BOUNCING_ARROW, 128, r4, -1, -1, 0x1000, 0x1000, 0, -1);
        OAM::Render(0, OAM::BOUNCING_ARROW, 192, r4, -1, -1, 0x1000, 0x1000, 0, -1);
    } else {
        OAM::Render(0, OAM::BOUNCING_ARROW, 12, r4, -1, -1, 0x1000, 0x1000, 0, -1);
        OAM::Render(0, OAM::BOUNCING_ARROW, 244, r4, -1, -1, 0x1000, 0x1000, 0, -1);
    }
}
void dScStage_c::LC_Render() {
    sLevelClearPaletteTimer = sLevelClearPaletteTimer + gFrameStep;
    if (sLevelClearPaletteTimer >= 12)
        sLevelClearPaletteTimer = 0;

    if (gLevelClearActive == 0)
        return;

    {
        void *p = LoadFile(ASSET_D_2D_UPR_COURSE_CLEAR_MESSAGE_NCL_BIN);
        GX_LoadOBJPltt(((char *)p + (((unsigned int)sLevelClearPaletteTimer >> 2) << 5)), 0x1c0,
                       0x10);
        Deallocate(p);
    }

    if (SublevelToLevel(gLastCourseSublevel) >= 0xf &&
        SublevelToLevel(gLastCourseSublevel) < 0x15) {
        if (GetOwnerLanguage() == 5)
            OAM::Render(0, &OAM::LC_CONGRATULATIONS_ES, 128, 56, -1, -1, 0x1000, 0x1000, 0, -1);
        else if (GetOwnerLanguage() == 4)
            OAM::Render(0, &OAM::LC_CONGRATULATIONS_IT, 128, 56, -1, -1, 0x1000, 0x1000, 0, -1);
        else if (GetOwnerLanguage() == 3)
            OAM::Render(0, &OAM::LC_CONGRATULATIONS_DE, 128, 56, -1, -1, 0x1000, 0x1000, 0, -1);
        else if (GetOwnerLanguage() == 2)
            OAM::Render(0, &OAM::LC_CONGRATULATIONS_FR, 128, 56, -1, -1, 0x1000, 0x1000, 0, -1);
        else
            OAM::Render(0, &OAM::LC_CONGRATULATIONS, 128, 56, -1, -1, 0x1000, 0x1000, 0, -1);
    }

    if (sLevelClearNewRecord != 0) {
        if (gLevelClearActive != 0 && SublevelToLevel(gLastCourseSublevel) >= 0xf) {
            if (GetOwnerLanguage() == 5)
                OAM::Render(0, &OAM::LC_HIGH_SCORE_ES, 128, 112, -1, -1, 0x1000, 0x1000, 0, -1);
            else if (GetOwnerLanguage() == 4)
                OAM::Render(0, &OAM::LC_HIGH_SCORE_IT, 128, 112, -1, -1, 0x1000, 0x1000, 0, -1);
            else if (GetOwnerLanguage() == 3)
                OAM::Render(0, &OAM::LC_HIGH_SCORE_DE, 128, 112, -1, -1, 0x1000, 0x1000, 0, -1);
            else if (GetOwnerLanguage() == 2)
                OAM::Render(0, &OAM::LC_HIGH_SCORE_FR, 128, 112, -1, -1, 0x1000, 0x1000, 0, -1);
            else
                OAM::Render(0, &OAM::LC_HIGH_SCORE, 128, 112, -1, -1, 0x1000, 0x1000, 0, -1);
        } else {
            if (GetOwnerLanguage() == 5)
                OAM::Render(0, &OAM::LC_HIGH_SCORE_ES, 128, 128, -1, -1, 0x1000, 0x1000, 0, -1);
            else if (GetOwnerLanguage() == 4)
                OAM::Render(0, &OAM::LC_HIGH_SCORE_IT, 128, 128, -1, -1, 0x1000, 0x1000, 0, -1);
            else if (GetOwnerLanguage() == 3)
                OAM::Render(0, &OAM::LC_HIGH_SCORE_DE, 128, 128, -1, -1, 0x1000, 0x1000, 0, -1);
            else if (GetOwnerLanguage() == 2)
                OAM::Render(0, &OAM::LC_HIGH_SCORE_FR, 128, 128, -1, -1, 0x1000, 0x1000, 0, -1);
            else
                OAM::Render(0, &OAM::LC_HIGH_SCORE, 128, 128, -1, -1, 0x1000, 0x1000, 0, -1);
        }
    }

    if (gLevelClearStep == 3)
        RenderBouncingArrows();
}
void dScStage_c::LC_Update() {
    if (sMenuHighlightDelay != 0) {
        sMenuHighlightDelay = sMenuHighlightDelay - gFrameStep;
        if (sMenuHighlightDelay == 0)
            dScStage_c::UpdateMenuButtons(0);
    }
    if (sMenuWaitTimer != 0) {
        sMenuWaitTimer = sMenuWaitTimer - gFrameStep;
        return;
    }

    switch (gLevelClearStep) {
    case 0:
        G2S_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x6800,
                          GX_BG_CHARBASE_0x00000, GX_BG_EXTPLTT_01);
        Message::DisplayLevelClearText(0x27a, SublevelToLevel(gLastCourseSublevel));
        sMenuButtonTileOffsets[0] = 0xa0;
        sMenuButtonTileOffsets[1] = 0x140;
        sMenuButtonTileOffsets[2] = 0x1e0;
        sNumMenuButtons = 3;
        sLevelClearNewRecord = 0;
        sSelectedMenuButton = 0;
        dScStage_c::UpdateMenuButtons(1);
        SetBg3Offset(0, 0);
        gMainScreenLayers |= DISPLAY_LAYER_BG3;
        sLevelClearCoinCount = 0;
        gLevelClearStep = 1;
        sStopMusicDuringFade = 0;
        if (gNumCoins[0] != 0)
            return;
        if (gNewStarCollected != 0) {
            Sound::PlaySub(0x23, 0x14, 0x7f, 0x15666, 0);
            sStopMusicDuringFade = 1;
        }
        sMenuWaitTimer = 30;
        return;
    case 1: {
        int level = SublevelToLevel(gLastCourseSublevel);
        if (gNumCoins[0] > sLevelClearCoinCount) {
            sLevelClearCoinCount += 1;
            if (sLevelClearCoinCount % 50 == 0) {
                GiveLives(1);
                Sound::PlayBank3_2D(0x6e);
            }
            if (gNumCoins[0] == sLevelClearCoinCount) {
                if (gNewStarCollected != 0) {
                    Sound::PlaySub(0x23, 0x14, 0x7f, 0x15666, 0);
                    sStopMusicDuringFade = 1;
                }
                sMenuWaitTimer = 30;
                if (level < 0xf) {
                    u8 coins = sLevelClearCoinCount;
                    if (SaveData::GetCoinRecord(level) >= coins)
                        return;
                    SaveData::SetCoinRecordIfHigher(level, coins);
                    sLevelClearNewRecord = 1;
                    func_02012790(0x22);
                    return;
                }
                if (level < 0xf)
                    return;
                if (level >= 0x15)
                    return;
                func_02012790(0x22);
                Sound::PlaySub(0x23, 0x14, 0x7f, 0x15666, 0);
                sStopMusicDuringFade = 1;
                return;
            }
            func_02012790(0x15);
            return;
        }
        if (sLevelClearCoinCount == 0 && level >= 0xf && level < 0x15) {
            Sound::PlaySub(0x23, 0x14, 0x7f, 0x15666, 0);
            sStopMusicDuringFade = 1;
        }
        sMenuWaitTimer = 60;
        gNumCoins[0] = 0;
        gLevelClearStep = 2;
        return;
    }
    case 2: {
        int t6;
        int t5;
        if (SublevelToLevel(gCurrentSublevel) == 0x1d) {
            G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16,
                                 GX_BG_SCRBASE_0x9000, GX_BG_CHARBASE_0x10000);
        } else {
            G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16,
                                 GX_BG_SCRBASE_0x8000, GX_BG_CHARBASE_0x10000);
        }
        gNumCoins[0] = 0;
        t6 = gMainScreenLayers ^ (DISPLAY_LAYER_BG3 | DISPLAY_LAYER_OBJ);
        t5 = gSubScreenLayers ^ DISPLAY_LAYER_OBJ;
        SetBg2Offset(0, 0);
        SetSubBg0Offset(0, 0);
        SetSubBg1Offset(0, 0);
        gMainScreenLayers |= DISPLAY_LAYER_BG2;
        gSubScreenLayers |= 3;
        G2_SetBlendBrightness(t6 | 0x20, -7);
        G2S_SetBlendBrightness(t5 | 0x20, -7);
        gLevelClearStep = 3;
        return;
    }
    case 3: {
        {
            int touched = 0;
            u8 slot = gActivePlayerSlot;
            if (gTouchInfo[slot].held != 0) {
                if (gTouchInfo[slot].edge != 0)
                    touched = 1;
            }
            if (!touched) {
                if (IsButtonInputValid() == 0)
                    return;
            }
        }
        {
            u8 slot = gActivePlayerSlot;
            if (((u8)(gTouchInfo[slot].x - 8) < 240 && (u8)(gTouchInfo[slot].y - 40) < 32) ||
                (sSelectedMenuButton == 0 && IsButtonInputValid() != 0)) {
                if (sSelectedMenuButton == 0)
                    sMenuHighlightDelay = gFrameStep << 2;
                sSelectedMenuButton = 0;
                dScStage_c::UpdateMenuButtons(0);
                sMenuWaitTimer = gFrameStep << 3;
                func_02012790(0x57);
                gLevelClearStep = 4;
                if ((u8)(gTouchInfo[gActivePlayerSlot].x - 8) < 240)
                    return;
                return;
            }
        }
        {
            u8 slot = gActivePlayerSlot;
            if (((u8)(gTouchInfo[slot].x - 8) < 240 && (u8)(gTouchInfo[slot].y - 80) < 32) ||
                (sSelectedMenuButton == 1 && IsButtonInputValid() != 0)) {
                if (sSelectedMenuButton == 1)
                    sMenuHighlightDelay = gFrameStep << 2;
                sSelectedMenuButton = 1;
                dScStage_c::UpdateMenuButtons(0);
                sMenuWaitTimer = gFrameStep << 3;
                func_02012790(0x58);
                gLevelClearStep = 4;
                if ((u8)(gTouchInfo[gActivePlayerSlot].x - 8) < 240)
                    return;
                return;
            }
        }
        {
            u8 slot = gActivePlayerSlot;
            if (!((u8)(gTouchInfo[slot].x - 8) < 240 && (u8)(gTouchInfo[slot].y - 120) < 32) &&
                (sSelectedMenuButton != 2 || IsButtonInputValid() == 0))
                return;
            if (sSelectedMenuButton == 2)
                sMenuHighlightDelay = gFrameStep << 2;
            sSelectedMenuButton = 2;
            dScStage_c::UpdateMenuButtons(0);
            sMenuWaitTimer = gFrameStep << 3;
            func_02012790(0x59);
            gLevelClearStep = 6;
            if ((u8)(gTouchInfo[gActivePlayerSlot].x - 8) < 240)
                return;
            return;
        }
    }
    case 4:
        G2S_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x7000,
                          GX_BG_CHARBASE_0x00000, GX_BG_EXTPLTT_01);
        gLevelClearStep = 5;
        gMainScreenLayers &= ~DISPLAY_LAYER_BG2;
        Message::DisplaySaveStatusText(0x295);
        sSaveMenuTimer = 120;
        return;
    case 5:
        if (sSaveMenuTimer == 0)
            return;
        if (sSaveMenuTimer == 120) {
            SaveData::SaveCurrentFile();
        } else if (sSaveMenuTimer == 60) {
            Message::DisplaySaveStatusText(0x296);
        }
        sSaveMenuTimer = sSaveMenuTimer - gFrameStep;
        if (sSaveMenuTimer == 0)
            gLevelClearStep = 6;
        return;
    case 6:
        if (sStopMusicDuringFade != 0) {
            Sound::PlaySub(0x23, 0x7f, 0, 0x15666, 0);
            sStopMusicDuringFade = 0;
        }
        gMainScreenLayers &= ~(DISPLAY_LAYER_BG2 | DISPLAY_LAYER_BG3);
        gSubScreenLayers &= ~3;
        G2_BlendNone();
        if (sSelectedMenuButton != 1) {
            gMeterCounterSlideState = 5;
        } else {
            dScene_c::StartSceneFade(1, 0, 0);
            gMeterCounterSlideState = 0;
            Sound::StopLoadedMusic_Layer1(10);
            {
                int t = gNextActorUpdateMask | ACTOR_UPDATE_MASK_STAGE_ENDING;
                gNextActorUpdateMask = t;
                gActorUpdateMask = t;
            }
        }
        sSelectedMenuButton = 0;
        gLevelClearStep = 0;
        sLevelClearNewRecord = 0;
        gLevelClearActive = 0;
        return;
    default:
        return;
    }
}
/* Kept, measured (#821, 2026-11-16): without opt_strength_reduction off this
 * is 0x450 against the ROM's 0x460, with the loop's gTouchInfo[i] and
 * sCameraTouchMasks[i] reads reduced to walking pointers. Reading the mode
 * through cam->mode at either site alone leaves 0x450; at both 0x440, where
 * the ROM forms data_0209f498[i] with mla. Looping to the cached player
 * count 0x450. */
#pragma opt_strength_reduction off
void dScStage_c::CheckCameraInput() {
    ControllerInput *cam = data_0209f498;
    if ((u8)(gVsExitScreenActive | (gGamePaused | gLevelClearActive)) == 0 && data_0209d660 == 0) {
        int i = 0;
        int n1 = gNumPlayers;
        if (n1 > 0) {
            u8 *st = gCameraPressState;
            do {
                cam->pressed = 0;
                cam->held = 0;
                if (gTouchInfo[i].held != 0) {
                    if (gCamera->mFlags & 0x1000) {
                        // cam->mode here builds 32 bytes shorter; the indexed read is the ROM shape.
                        u8 state = data_0209f498[i].mode;
                        if ((state == 0 && ((gTouchInfo[i].x <= 88 && gTouchInfo[i].y >= 138) ||
                                            (gTouchInfo[i].x >= 167 && gTouchInfo[i].y >= 138))) ||
                            (state == 2 && gTouchInfo[i].x >= 167 && gTouchInfo[i].y >= 154)) {
                            if (IsTouchJustBegun(i) || *st == 1) {
                                u16 mask;
                                if ((state == 0 && gTouchInfo[i].x < 43) ||
                                    (gTouchInfo[i].x >= 167 && gTouchInfo[i].x < 209))
                                    mask = 0x200;
                                else if ((state == 0 && gTouchInfo[i].x >= 48 &&
                                          gTouchInfo[i].x <= 88) ||
                                         gTouchInfo[i].x >= 214)
                                    mask = 0x100;
                                else {
                                    mask = sCameraTouchMasks[i];
                                    if (mask == 0)
                                        mask = 0x200;
                                }
                                if (IsTouchJustBegun(i))
                                    cam->pressed |= mask;
                                else
                                    cam->pressed |= mask & (mask ^ sCameraTouchMasks[i]);
                                sCameraTouchMasks[i] = mask;
                                cam->held |= mask;
                                *st = 1;
                            }
                        } else if (*st == 1) {
                            *st = 0;
                            sCameraTouchMasks[i] = 0;
                        }
                    }
                } else {
                    if (*st == 1)
                        *st = 0;
                    sCameraTouchMasks[i] = 0;
                }
                {
                    u8 state2 = data_0209f498[i].mode;
                    if (state2 != 0) {
                        if (IsTouchJustBegun(i) &&
                            ((state2 == 1 && gTouchInfo[i].x >= 215 && gTouchInfo[i].y >= 141) ||
                             (state2 == 2 && gTouchInfo[i].x >= 215 && gTouchInfo[i].y >= 115 &&
                              gTouchInfo[i].y < 151))) {
                            gZoomButtonActiveTimer = 16;
                            cam->pressed |= 0x8000;
                            *st = 2;
                            cam->touching = 0;
                        } else if (*st == 2) {
                            if ((state2 == 1 && gTouchInfo[i].x >= 213 && gTouchInfo[i].y >= 141) ||
                                (state2 == 2 && gTouchInfo[i].x >= 213 && gTouchInfo[i].y >= 115 &&
                                 gTouchInfo[i].y < 151)) {
                                cam->touching = 0;
                            } else {
                                *st = 0;
                            }
                        }
                    }
                }
                i++;
                cam++;
                st++;
            } while (i < gNumPlayers);
        }
    } else {
        int i = 0;
        u8 *st;
        int n = gNumPlayers;
        if (n > 0) {
            st = gCameraPressState;
            do {
                cam->pressed = 0;
                cam->held = 0;
                *st = 0;
                i++;
                cam++;
                st++;
            } while (i < n);
        }
    }
}
#pragma opt_strength_reduction on
void dScStage_c::RenderNumber(unsigned char num, int x, int y, bool b, int p5) {
    int leading = 0;
    Matrix2x2 *mtx = 0;
    int i;

    for (i = 0; i < 3; i++) {
        int digit = num / data_020755b8[i];
        if (digit != 0 || leading != 0 || i == 2) {
            if (b == 0) {
                OAM::Render(true, OAM::NUMBERS[digit], x, y, p5, -1, mtx);
            } else {
                OAM::Render(false, OAM::NUMBERS[digit], x, y, p5, -1, 0);
            }
            leading = 1;
            x += 9;
        }
        num = num % data_020755b8[i];
    }
}
void dScStage_c::PS_Render() {
    if (CanLocalPlayerPause() != 0 && gPlayerHealth[gLocalPlayerId] != 0 && sPauseState != 0xb &&
        sPauseState != 0xe && sPauseState != 0xf && (sPauseState < 7U || sPauseState > 8U)) {
        dScStage_c::RenderBouncingArrows();
    }

    if (IsVsMode() && data_0209fc68 == 0) {
        OAM::Render(0, &OAM::VS_PAUSE, 128, 96, -1, -1, 0x1000, 0x1000, 0, -1);
    } else if (sPauseState == 1 || (SublevelToLevel(gCurrentSublevel) == 0x1d &&
                                    (sPauseState < 7U || sPauseState > 8U))) {
        int star;
        unsigned char x;
        unsigned char starCount;
        int shown;
        int missing;
        shown = 0;
        missing = 0;
        starCount = CountStarsCollectedInLevelToDisplay(sPauseDisplayedCourse);
        if (IsStarCollected(sPauseDisplayedCourse, 0) != 0) {
            starCount -= 1;
        }
        if (sPauseState == 1 && sCourseArrowsHidden == 0) {
            if (sPressedPauseArrow == 1) {
                OAM::Render(0, &OAM::ARROW_POINTING_LEFT, 18, 96, -1, -1, 0x1000, 0x1000, 0, -1);
                OAM::RenderSub(&OAM::ARROW_POINTING_LEFT, 18, 16);
            } else {
                OAM::Render(0, &OAM::ARROW_POINTING_LEFT, 20, 96, -1, -1, 0x1000, 0x1000, 0, -1);
                OAM::RenderSub(&OAM::ARROW_POINTING_LEFT, 20, 16);
            }
            if (sPressedPauseArrow == 2) {
                OAM::Render(0, &OAM::ARROW_POINTING_RIGHT, 238, 96, -1, -1, 0x1000, 0x1000, 0, -1);
                OAM::RenderSub(&OAM::ARROW_POINTING_RIGHT, 238, 16);
            } else {
                OAM::Render(0, &OAM::ARROW_POINTING_RIGHT, 236, 96, -1, -1, 0x1000, 0x1000, 0, -1);
                OAM::RenderSub(&OAM::ARROW_POINTING_RIGHT, 236, 16);
            }
        }
        if (sPauseDisplayedCourse != 0xf) {
            x = 80;
            star = 1;
            if (starCount != 0) {
                do {
                    if (IsStarCollected(sPauseDisplayedCourse, star) != 0) {
                        OAM::Render(false, &OAM::MM_SMALL_STAR, x, 96, -1, -1, 0);
                        shown = (shown + 1) & 0xff;
                    } else {
                        OAM::Render(false, &OAM::SMALL_STAR_EMPTY, x, 96, -1, -1, 0);
                        missing = 1;
                    }
                    x += 16;
                    star += 1;
                } while (shown != starCount);
            }
            if (missing == 0 && starCount != 7) {
                OAM::Render(false, &OAM::SMALL_STAR_EMPTY, x, 96, -1, -1, 0);
            }
            unsigned char coinRecord = SaveData::GetCoinRecord(sPauseDisplayedCourse);
            OAM::Render(false, &OAM::COIN, 112, 112, -1, -1, 0);
            OAM::Render(false, &OAM::TIMES, 128, 120, -1, -1, 0);
            RenderNumber(coinRecord, 136, 112, 1, 8);
            if (IsStarCollected(sPauseDisplayedCourse, 0) != 0) {
                OAM::Render(false, &OAM::MM_SMALL_STAR, 176, 120, -1, -1, 0);
            }
        } else {
            OAM::Render(false, &OAM::MM_SMALL_STAR, 112, 96, -1, -1, 0);
            OAM::Render(false, &OAM::TIMES, 128, 96, -1, -1, 0);
            RenderNumber(CountStarsCollectedInLevelToDisplay(0x1d), 136, 88, 1, 8);
        }
    } else if (gMainScreenLayers & DISPLAY_LAYER_BG3) {
        if (sPauseDisplayedCourse < 0xfU) {
            unsigned char r4v = CountStarsCollectedInLevelToDisplay(sPauseDisplayedCourse);
            OAM::Render(false, &OAM::MM_SMALL_STAR, 88, 140, -1, -1, 0);
            OAM::Render(false, &OAM::TIMES, 104, 140, -1, -1, 0);
            RenderNumber(r4v, 112, 132, 1, 1);
            unsigned char r4v2 = SaveData::GetCoinRecord(sPauseDisplayedCourse);
            OAM::Render(false, &OAM::COIN, 136, 132, -1, -1, 0);
            OAM::Render(false, &OAM::TIMES, 152, 140, -1, -1, 0);
            RenderNumber(r4v2, 160, 132, 1, 1);
        }
        if (sPauseState == 0xb) {
            OAM::RenderSub(&OAM::PAUSE, 128, 96);
        }
    }

    unsigned char f248b = sPauseState;
    if ((unsigned char)(f248b + 0xf9) <= 1) {
        if (sSelectedMenuButton == 3) {
            if (sBackButtonSelected == 0) {
                if (GetOwnerLanguage() == 5) {
                    OAM::Render(true, &OAM::TINY_STAR, 70, ((sSelectedMenuButton * 5) + 6) * 8, -1,
                                -1, 0);
                } else if (GetOwnerLanguage() == 3) {
                    OAM::Render(true, &OAM::TINY_STAR, 78, ((sSelectedMenuButton * 5) + 6) * 8, -1,
                                -1, 0);
                } else {
                    OAM::Render(true, &OAM::TINY_STAR, 86, ((sSelectedMenuButton * 5) + 6) * 8, -1,
                                -1, 0);
                }
            } else {
                OAM::Render(true, &OAM::TINY_STAR, 206, ((sSelectedMenuButton * 5) + 6) * 8, -1, -1,
                            0);
            }
        } else {
            OAM::Render(true, &OAM::TINY_STAR, 38, ((sSelectedMenuButton * 5) + 6) * 8, -1, -1, 0);
        }
        if (GetOwnerLanguage() == 5) {
            OAM::Render(0, data_ov001_020abd98[sSelectedControllerMode], 128, 96, -1, -1, 0x1000,
                        0x1000, 0, -1);
            return;
        }
        if (GetOwnerLanguage() == 4) {
            OAM::Render(0, data_ov001_020ac218[sSelectedControllerMode], 128, 96, -1, -1, 0x1000,
                        0x1000, 0, -1);
            return;
        }
        if (GetOwnerLanguage() == 3) {
            OAM::Render(0, data_ov001_020ac64c[sSelectedControllerMode], 128, 96, -1, -1, 0x1000,
                        0x1000, 0, -1);
            return;
        }
        if (GetOwnerLanguage() == 2) {
            OAM::Render(0, data_ov001_020acb68[sSelectedControllerMode], 128, 96, -1, -1, 0x1000,
                        0x1000, 0, -1);
            return;
        }
        OAM::Render(0, OAM::CONTROLLER_MODE_TEXTS[sSelectedControllerMode], 128, 96, -1, -1, 0x1000,
                    0x1000, 0, -1);
        return;
    }

    if (f248b != 0xa) {
        return;
    }

    if (sSelectedMenuButton == 2) {
        if (sBackButtonSelected == 0) {
            if (GetOwnerLanguage() == 5) {
                OAM::Render(true, &OAM::TINY_STAR, 70, 168, -1, -1, 0);
            } else if (GetOwnerLanguage() == 3) {
                OAM::Render(true, &OAM::TINY_STAR, 78, 168, -1, -1, 0);
            } else {
                OAM::Render(true, &OAM::TINY_STAR, 86, 168, -1, -1, 0);
            }
        } else {
            OAM::Render(true, &OAM::TINY_STAR, 206, 168, -1, -1, 0);
        }
    } else {
        OAM::Render(true, &OAM::TINY_STAR, 14, ((sSelectedMenuButton * 6) + 7) * 8, -1, -1, 0);
    }

    if (sPressedPauseArrow == 2) {
        OAM::Render(true, &OAM::SMALL_ARROW_POINTING_LEFT, 98, 56, -1, -1, 0);
    } else {
        OAM::Render(true, &OAM::SMALL_ARROW_POINTING_LEFT, 100, 56, -1, -1, 0);
    }

    if (sPressedPauseArrow == 1) {
        OAM::Render(true, &OAM::SMALL_ARROW_POINTING_RIGHT, 246, 56, -1, -1, 0);
        return;
    }
    OAM::Render(true, &OAM::SMALL_ARROW_POINTING_RIGHT, 244, 56, -1, -1, 0);
}
/* Lever (notes 6au): TWO coupled changes that only work together.
 *   1. the array object is declared `extern volatile int data_02075610[];`
 *   2. there is NO named pointer local -- the array is indexed INLINE in the loop bound.
 * A named pointer local puts the base in mwcc's address-constant class, which is colored
 * after every normal web and lands it in r7; that alone was the whole 9-word miss, and it
 * dominates even if the pointer is itself volatile. A plain inline access rematerializes
 * the base in normal birth order but into a scratch register and caches the bound, which
 * drops the tail reload and comes out three words SHORT. The volatile forces the bound to
 * be re-read every iteration (the ROM reloads at +0xc0 and +0x114), which keeps the base
 * live across the inner loop so it must take a callee-saved register -- but via the
 * normal-birth path, not the address-constant class. Result ptr r5 / 0x1000 r6 / idx r7,
 * exactly the ROM. Do NOT reintroduce a named pointer and do NOT drop the volatile;
 * either one alone regresses. Link-verified: VERIFIED, 0 diffs, 0 blind.
 */
void dScStage_c::PS_UpdateOkAndBackButtons(bool b) {
    int sl;
    int i;
    int base;
    int data_0x1000;
    int idx;
    int data_0x2000;
    int j;

    if (GetOwnerLanguage() == 5 || GetOwnerLanguage() == 3)
        base = 2;
    else
        base = 0;

    for (i = 0; i < 2; i++) {
        data_0x2000 = 0x2000;
        data_0x1000 = 0x1000;

        if (b) {
            sl = data_0x1000;
        } else {
            int v;
            if (sNumMenuButtons == sSelectedMenuButton && sBackButtonSelected == i &&
                sMenuHighlightDelay == 0)
                v = data_0x2000;
            else
                v = data_0x1000;
            sl = (u16)v;
        }

        idx = i + base;
        u16 *scr = (u16 *)G2S_GetBG1ScrPtr() + data_020755cc[idx];
        for (j = 0; j < data_02075610[idx]; j++) {
            scr[0] = (scr[0] & 0x3ff) | sl;
            scr[0x20] = (scr[0x20] & 0x3ff) | sl;
            scr[0x40] = (scr[0x40] & 0x3ff) | sl;
            scr[0x60] = (scr[0x60] & 0x3ff) | sl;
            scr++;
        }
    }
}
void dScStage_c::PS_UpdateSaveMenu(bool b) {
    u16 v;
    int i;
    for (i = 0; i < 2; i++) {
        int j;
        u16 *p;
        if (b != 0) {
            v = 0x1000;
        } else {
            unsigned int t;
            if (sSelectedMenuButton == i && sMenuHighlightDelay == 0)
                t = 0x2000;
            else
                t = 0x1000;
            v = t;
        }
        p = (u16 *)G2S_GetBG1ScrPtr() + data_020755c8[i];
        for (j = 0; j < 10; j++) {
            p[0] = (p[0] & 0x3ff) | v;
            p[0x20] = (p[0x20] & 0x3ff) | v;
            p[0x40] = (p[0x40] & 0x3ff) | v;
            p[0x60] = (p[0x60] & 0x3ff) | v;
            p++;
        }
    }
}
void dScStage_c::PS_UpdateOptionsMenu() {
    int i;
    int j;
    int counter;
    u16 sel;
    u16 *scr;
    u16 v;

    sel = (sSoundBoxFlashTimer != 0) ? 0x5000 : 0x6000;
    scr = (u16 *)G2S_GetBG1ScrPtr() + 0xae;
    for (j = 0; j < 15; j++) {
        scr[0] = (scr[0] & 0x3ff) | sel;
        scr[0x20] = (scr[0x20] & 0x3ff) | sel;
        scr[0x40] = (scr[0x40] & 0x3ff) | sel;
        scr[0x60] = (scr[0x60] & 0x3ff) | sel;
        scr++;
    }

    for (j = 0; j < 2; j++) {
        scr = (u16 *)G2S_GetBG1ScrPtr() + data_020755c0[j];
        v = (sSelectedMenuButton == j) ? 0x4000 : 0x3000;
        counter = 0;
        for (; counter < 10; counter++) {
            scr[0] = (scr[0] & 0x3ff) | v;
            scr[0x20] = (scr[0x20] & 0x3ff) | v;
            scr++;
        }
    }

    for (i = 0; i < 2; i++) {
        scr = (u16 *)G2S_GetBG1ScrPtr() + data_020755c4[i];
        v = (sSelectedBacklightButton == i && sBacklightFlashTimer == 0) ? 0x6000 : 0x5000;
        counter = 0;
        for (; counter < 7; counter++) {
            scr[0] = (scr[0] & 0x3ff) | v;
            scr[0x20] = (scr[0x20] & 0x3ff) | v;
            scr[0x40] = (scr[0x40] & 0x3ff) | v;
            scr[0x60] = (scr[0x60] & 0x3ff) | v;
            scr++;
        }
    }
}
void dScStage_c::UpdateMenuButtons(bool b) {
    int i;
    for (i = 0; i < sNumMenuButtons; i++) {
        unsigned int v;
        int j;
        u16 *p;
        p = (u16 *)G2S_GetBG1ScrPtr() + sMenuButtonTileOffsets[i];
        if (b == 0) {
            if (sSelectedMenuButton == i && sMenuHighlightDelay == 0) {
                v = 0x2000;
            } else {
                v = 0x1000;
            }
            /* Kept (#821 r82): without this no-op narrowing, or with v
               retyped u16, UpdateMenuButtons is 0x140 of 0x148. */
            v = (u16)v;
        } else {
            v = 0x1000;
        }
        if (gGamePaused != 0) {
            u8 t = (sPauseState + 0xf9);
            if (t <= 1) {
                v = (u16)(v + 0x4000);
            }
        }
        for (j = 0; j < 32; j++) {
            p[0] = (p[0] & 0x3ff) | v;
            p[0x20] = (p[0x20] & 0x3ff) | v;
            p[0x40] = (p[0x40] & 0x3ff) | v;
            p[0x60] = (p[0x60] & 0x3ff) | v;
            p++;
        }
    }
}
/* Static, like the rest of the PS_ group: restarts the timer, unpauses or
 * stops the music and clears the blend registers, all through globals. */
void dScStage_c::PS_Cleanup() {
    if (sPausedDuringTimer) {
        gRaceTimer.StartTimer();
        sPausedDuringTimer = 0;
    }
    gMainScreenLayers &= ~(DISPLAY_LAYER_BG1 | DISPLAY_LAYER_BG2 | DISPLAY_LAYER_BG3);
    gSubScreenLayers &= ~3;
    if (sStopMusicDuringFade == 0)
        Sound::UnpauseMusic();
    else
        Sound::StopLoadedMusic_Layer1(60);
    sPauseInputLockout = 0xf;
    G2_BlendNone();
    G2S_BlendNone();
    sStopMusicDuringFade = 0;
    gGamePaused = 0;
}
// Pen-down edge on a held touch.
static inline int IsTouchPressed(u8 held, u8 slot) {
    return held != 0 && gTouchInfo[slot].edge != 0;
}
/* Pause-screen update. */
/* Kept, measured (#821, 2026-11-16): without opt_common_subs off the body is
 * 0x30a8 against 0x30ac, 33 hunks and 2907 of 3115 words aligned. */
/* Kept (#821 r79): the back-button test as IsTouchPressed(a0, slot) or as a0 != 0 && edge != 0
   brings PS_Update to its 0x30ac but 916 words off, against 765 for the nested ifs without the
   pragma. */
#pragma opt_common_subs off
void dScStage_c::PS_Update() {
    u8 found;
    u8 changed;
    s32 pressed;

    if (sPauseArrowPressTimer != 0) {
        sPauseArrowPressTimer = sPauseArrowPressTimer - gFrameStep;
        if (sPauseArrowPressTimer == 0)
            sPressedPauseArrow = 0;
    }
    if (sSoundBoxFlashTimer != 0) {
        sSoundBoxFlashTimer = sSoundBoxFlashTimer - gFrameStep;
        if (sSoundBoxFlashTimer == 0)
            dScStage_c::PS_UpdateOptionsMenu();
    }
    if (sMenuHighlightDelay != 0) {
        sMenuHighlightDelay = sMenuHighlightDelay - gFrameStep;
        if (sMenuHighlightDelay == 0) {
            u8 st = sPauseState;
            if (st == 8 || st == 0xa) {
                if (sOkBackRowPressed != 0) {
                    sOkBackRowPressed = 0;
                    dScStage_c::PS_UpdateOkAndBackButtons(0);
                } else if (st == 8) {
                    dScStage_c::UpdateMenuButtons(0);
                }
            } else if ((u8)(st + 0xef) <= 1) {
                dScStage_c::PS_UpdateSaveMenu(0);
            } else {
                dScStage_c::UpdateMenuButtons(0);
            }
        }
    }
    if (sBacklightFlashTimer != 0) {
        sBacklightFlashTimer = sBacklightFlashTimer - gFrameStep;
        if (sBacklightFlashTimer == 0)
            dScStage_c::PS_UpdateOptionsMenu();
    }
    if (data_0209f23c != 0) {
        data_0209f23c = data_0209f23c - gFrameStep;
        if (data_0209f23c == 0)
            dScStage_c::PS_UpdateOptionsMenu();
    }
    if (sMenuWaitTimer != 0) {
        sMenuWaitTimer = sMenuWaitTimer - gFrameStep;
        return;
    }

    {
        u8 nxt = sNextPauseState;
        u8 cur = sPauseState;
        if (cur != nxt)
            sPauseState = nxt;
    }

    switch (sPauseState) {
    case 0: {
        u8 i;
        G2S_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x6000,
                          GX_BG_CHARBASE_0x00000, GX_BG_EXTPLTT_01);
        G2_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x9000,
                         GX_BG_CHARBASE_0x10000, GX_BG_EXTPLTT_01);
        G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x8000,
                             GX_BG_CHARBASE_0x10000);
        i = 0;
        do {
            if (CountStarsCollectedInLevelToDisplay(i) != 0)
                break;
            i = (i + 1);
        } while (i < 0xf);
        if (i == 0xf) {
            sPauseDisplayedCourse = i;
            sCourseArrowsHidden = 1;
        } else {
            if (SublevelToLevel(gLastCourseSublevel) >= 0xf) {
                sPauseDisplayedCourse = 0xf;
            } else {
                sPauseDisplayedCourse = SublevelToLevel(gLastCourseSublevel);
            }
            sCourseArrowsHidden = 0;
        }
        Message::Display(data_020756d0[sPauseDisplayedCourse]);
        sMenuButtonTileOffsets[0] = 0x80;
        sMenuButtonTileOffsets[1] = 0x120;
        sMenuButtonTileOffsets[2] = 0x1c0;
        sMenuButtonTileOffsets[3] = 0x260;
        sNumMenuButtons = 4;
        sSelectedMenuButton = 0;
        dScStage_c::UpdateMenuButtons(1);
        sOkBackRowPressed = 0;
        dScStage_c::PS_UpdateOkAndBackButtons(1);
        SetBg1Offset(0, 0);
        SetBg2Offset(0, 0);
        SetBg3Offset(0, 0);
        SetSubBg0Offset(0, 0);
        SetSubBg1Offset(0, 0);
        gMainScreenLayers |= DISPLAY_LAYER_BG1 | DISPLAY_LAYER_BG2 | DISPLAY_LAYER_BG3;
        gSubScreenLayers |= 3;
        sNextPauseState = 1;
        return;
    }
    case 1: {
        if (sPauseInputLockout != 0)
            return;
        {
            int touched = 0;
            u8 slot = gActivePlayerSlot;
            if (gTouchInfo[slot].held != 0) {
                if (gTouchInfo[slot].edge != 0)
                    touched = 1;
            }
            if (!touched) {
                if (IsButtonInputValid() == 0)
                    return;
            }
        }
        {
            u8 slot = gActivePlayerSlot;
            if (((u8)(gTouchInfo[slot].x - 8) < 240 && (u8)(gTouchInfo[slot].y - 32) < 32) ||
                (sSelectedMenuButton == 0 && IsButtonInputValid() != 0)) {
                if (sSelectedMenuButton == 0)
                    sMenuHighlightDelay = gFrameStep << 2;
                sSelectedMenuButton = 0;
                sMenuWaitTimer = gFrameStep << 3;
                dScStage_c::UpdateMenuButtons(0);
                gGamePaused = 2;
                func_02012790(3);
                if ((u8)(gTouchInfo[gActivePlayerSlot].x - 40) < 176)
                    return;
                return;
            }
        }
        {
            u8 slot = gActivePlayerSlot;
            if (((u8)(gTouchInfo[slot].x - 8) < 240 && (u8)(gTouchInfo[slot].y - 72) < 32) ||
                (sSelectedMenuButton == 1 && IsButtonInputValid() != 0)) {
                if (sSelectedMenuButton == 1)
                    sMenuHighlightDelay = gFrameStep << 2;
                sSelectedMenuButton = 1;
                dScStage_c::UpdateMenuButtons(0);
                sMenuWaitTimer = gFrameStep << 3;
                sNextPauseState = 7;
                func_02012790(0x53);
                if ((u8)(gTouchInfo[gActivePlayerSlot].x - 8) < 240)
                    return;
                return;
            }
        }
        {
            u8 slot = gActivePlayerSlot;
            if (((u8)(gTouchInfo[slot].x - 8) < 240 && (u8)(gTouchInfo[slot].y - 112) < 32) ||
                (sSelectedMenuButton == 2 && IsButtonInputValid() != 0)) {
                if (sSelectedMenuButton == 2)
                    sMenuHighlightDelay = gFrameStep << 2;
                sSelectedMenuButton = 2;
                dScStage_c::UpdateMenuButtons(0);
                sMenuWaitTimer = gFrameStep << 3;
                sNextPauseState = 9;
                func_02012790(0x54);
                if ((u8)(gTouchInfo[gActivePlayerSlot].x - 8) < 240)
                    return;
                return;
            }
        }
        {
            u8 slot = gActivePlayerSlot;
            if (((u8)(gTouchInfo[slot].x - 8) < 240 && (u8)(gTouchInfo[slot].y - 152) < 32) ||
                (sSelectedMenuButton == 3 && IsButtonInputValid() != 0)) {
                if (sSelectedMenuButton == 3)
                    sMenuHighlightDelay = gFrameStep << 2;
                sSelectedMenuButton = 3;
                sMenuWaitTimer = gFrameStep << 3;
                dScStage_c::UpdateMenuButtons(0);
                sNextPauseState = 0xc;
                func_02012790(0x55);
                if ((u8)(gTouchInfo[gActivePlayerSlot].x - 40) < 176)
                    return;
                return;
            }
        }
        if (sCourseArrowsHidden != 0)
            return;
        {
            found = 0;
            changed = 0;
            do {
                u8 sl2;
                u8 a;
                u8 vx;
                pressed = 0;
                sl2 = gActivePlayerSlot;
                {
                    u8 aa = gTouchInfo[sl2].held;
                    a = aa;
                }
                if ((a != 0) && (gTouchInfo[sl2].edge != 0)) {
                    pressed = 1;
                }
                if ((pressed != 0) && ((vx = gTouchInfo[sl2].x) < 56U) &&
                    (gTouchInfo[sl2].y < 32U)) {
                    sPauseDisplayedCourse = (sPauseDisplayedCourse - 1);
                    changed = 1;
                    if (sPauseDisplayedCourse == 0xFF)
                        sPauseDisplayedCourse = 0xF;
                    /* Kept (#821 r84): sPauseArrowPressTimer stored directly -> 8 bytes shorter.
                       Kept (#821 r93): the ROM keeps a dead `cmp #0x38` on vx here; the same
                       test as a ?: or if/else around two identical stores folds it (8 short). */
                    {
                        u8 *p0 = &sPauseArrowPressTimer;
                        u8 *p1 = &sPauseArrowPressTimer;
                        u8 *p = ((vx & 0xff) < 56) ? p0 : p1;
                        sPressedPauseArrow = 1;
                        *p = (gFrameStep * 3);
                    }
                } else {
                    if (IsTouchPressed(a, sl2)) {
                        if (((u8)(gTouchInfo[sl2].x - 200) < 56U) && (gTouchInfo[sl2].y < 32U)) {
                            sPauseDisplayedCourse = (sPauseDisplayedCourse + 1);
                            sPressedPauseArrow = 2;
                            changed = 1;
                            if (sPauseDisplayedCourse == 0x10) {
                                sPauseDisplayedCourse = 0;
                            }
                            sPauseArrowPressTimer = (gFrameStep * 3);
                        }
                    }
                }
                if ((sPauseDisplayedCourse == 0xF) ||
                    (CountStarsCollectedInLevelToDisplay(sPauseDisplayedCourse) != 0)) {
                    found = 1;
                    if (sPressedPauseArrow == 1) {
                        func_02012790(0x51);
                    } else if (sPressedPauseArrow == 2) {
                        func_02012790(0x52);
                    }
                }
            } while (found == 0);
        }
        if (changed == 0)
            return;
        Message::DisplayText(data_020756d0[sPauseDisplayedCourse]);
        return;
    }
    case 2: {
        G2S_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x6000,
                          GX_BG_CHARBASE_0x00000, GX_BG_EXTPLTT_01);
        G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x8000,
                             GX_BG_CHARBASE_0x10000);
        sNextPauseState = 3;
        sPauseDisplayedCourse = SublevelToLevel(gCurrentSublevel);
        Message::DisplayPauseText(0x277, sPauseDisplayedCourse);
        sMenuButtonTileOffsets[0] = 0x60;
        sMenuButtonTileOffsets[1] = 0x100;
        sMenuButtonTileOffsets[2] = 0x1a0;
        sMenuButtonTileOffsets[3] = 0x240;
        sNumMenuButtons = 4;
        sSelectedMenuButton = 0;
        dScStage_c::UpdateMenuButtons(1);
        SetBg3Offset(0, 0);
        gMainScreenLayers |= DISPLAY_LAYER_BG3;
        if (CanLocalPlayerPause() != 0 && gPlayerHealth[gLocalPlayerId] != 0) {
            SetBg2Offset(0, 0);
            SetSubBg0Offset(0, 0);
            SetSubBg1Offset(0, 0);
            gMainScreenLayers |= DISPLAY_LAYER_BG2;
            gSubScreenLayers |= 3;
            return;
        }
        sNextPauseState = 0xb;
        return;
    }
    case 3: {
        if (sPauseInputLockout != 0)
            return;
        {
            int touched = 0;
            u8 slot = gActivePlayerSlot;
            if (gTouchInfo[slot].held != 0) {
                if (gTouchInfo[slot].edge != 0)
                    touched = 1;
            }
            if (!touched) {
                if (IsButtonInputValid() == 0)
                    return;
            }
        }
        {
            u8 slot = gActivePlayerSlot;
            if (((u8)(gTouchInfo[slot].x - 8) < 240 && (u8)(gTouchInfo[slot].y - 24) < 32) ||
                (sSelectedMenuButton == 0 && IsButtonInputValid() != 0)) {
                if (sSelectedMenuButton == 0)
                    sMenuHighlightDelay = gFrameStep << 2;
                sSelectedMenuButton = 0;
                dScStage_c::UpdateMenuButtons(0);
                sMenuWaitTimer = gFrameStep << 3;
                gGamePaused = 2;
                func_02012790(3);
                if ((u8)(gTouchInfo[gActivePlayerSlot].x - 8) < 240)
                    return;
                return;
            }
        }
        {
            u8 slot = gActivePlayerSlot;
            if (((u8)(gTouchInfo[slot].x - 8) < 240 && (u8)(gTouchInfo[slot].y - 64) < 32) ||
                (sSelectedMenuButton == 1 && IsButtonInputValid() != 0)) {
                if (sSelectedMenuButton == 1)
                    sMenuHighlightDelay = gFrameStep << 2;
                sSelectedMenuButton = 1;
                dScStage_c::UpdateMenuButtons(0);
                sMenuWaitTimer = gFrameStep << 3;
                sNextPauseState = 7;
                func_02012790(0x53);
                if ((u8)(gTouchInfo[gActivePlayerSlot].x - 8) < 240)
                    return;
                return;
            }
        }
        {
            u8 slot = gActivePlayerSlot;
            if (((u8)(gTouchInfo[slot].x - 8) < 240 && (u8)(gTouchInfo[slot].y - 104) < 32) ||
                (sSelectedMenuButton == 2 && IsButtonInputValid() != 0)) {
                if (sSelectedMenuButton == 2)
                    sMenuHighlightDelay = gFrameStep << 2;
                sSelectedMenuButton = 2;
                dScStage_c::UpdateMenuButtons(0);
                sMenuWaitTimer = gFrameStep << 3;
                sNextPauseState = 9;
                func_02012790(0x54);
                if ((u8)(gTouchInfo[gActivePlayerSlot].x - 8) < 240)
                    return;
                return;
            }
        }
        {
            u8 slot = gActivePlayerSlot;
            if (!((u8)(gTouchInfo[slot].x - 8) < 240 && (u8)(gTouchInfo[slot].y - 144) < 32) &&
                (sSelectedMenuButton != 3 || IsButtonInputValid() == 0))
                return;
            if (sSelectedMenuButton == 3)
                sMenuHighlightDelay = gFrameStep << 2;
            sSelectedMenuButton = 3;
            dScStage_c::UpdateMenuButtons(0);
            sMenuWaitTimer = gFrameStep << 3;
            sNextPauseState = 0x13;
            func_02012790(0x56);
            return;
        }
    }
    case 4: {
        G2S_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x6800,
                          GX_BG_CHARBASE_0x00000, GX_BG_EXTPLTT_01);
        G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x8000,
                             GX_BG_CHARBASE_0x10000);
        sNextPauseState = 5;
        Message::DisplayPauseTextVS(0);
        sMenuButtonTileOffsets[0] = 0xa0;
        sMenuButtonTileOffsets[1] = 0x140;
        sMenuButtonTileOffsets[2] = 0x1e0;
        sNumMenuButtons = 3;
        sSelectedMenuButton = 0;
        dScStage_c::UpdateMenuButtons(1);
        if (CanLocalPlayerPause() == 0) {
            sNextPauseState = 0xb;
            return;
        }
        SetBg2Offset(0, 0);
        SetBg3Offset(0, 0);
        gMainScreenLayers |= DISPLAY_LAYER_BG2;
        gMainScreenLayers &= ~DISPLAY_LAYER_BG3;
        SetSubBg0Offset(0, 0);
        SetSubBg1Offset(0, 0);
        gSubScreenLayers |= 3;
        return;
    }
    case 5: {
        if (sPauseInputLockout != 0)
            return;
        {
            int touched = 0;
            u8 slot = gActivePlayerSlot;
            if (gTouchInfo[slot].held != 0) {
                if (gTouchInfo[slot].edge != 0)
                    touched = 1;
            }
            if (!touched) {
                if (IsButtonInputValid() == 0)
                    return;
            }
        }
        {
            u8 slot = gActivePlayerSlot;
            if (((u8)(gTouchInfo[slot].x - 8) < 240 && (u8)(gTouchInfo[slot].y - 40) < 32) ||
                (sSelectedMenuButton == 0 && IsButtonInputValid() != 0)) {
                if (sSelectedMenuButton == 0)
                    sMenuHighlightDelay = gFrameStep << 2;
                sSelectedMenuButton = 0;
                dScStage_c::UpdateMenuButtons(0);
                sMenuWaitTimer = gFrameStep << 3;
                gGamePaused = 2;
                func_02012790(3);
                if ((u8)(gTouchInfo[gActivePlayerSlot].x - 8) < 240)
                    return;
                return;
            }
        }
        {
            u8 slot = gActivePlayerSlot;
            if (((u8)(gTouchInfo[slot].x - 8) < 240 && (u8)(gTouchInfo[slot].y - 80) < 32) ||
                (sSelectedMenuButton == 1 && IsButtonInputValid() != 0)) {
                if (sSelectedMenuButton == 1)
                    sMenuHighlightDelay = gFrameStep << 2;
                sSelectedMenuButton = 1;
                dScStage_c::UpdateMenuButtons(0);
                sMenuWaitTimer = gFrameStep << 3;
                sNextPauseState = 0x13;
                gVsExitingCourse = 1;
                func_02012790(0x56);
                return;
            }
        }
        {
            u8 slot = gActivePlayerSlot;
            if (!((u8)(gTouchInfo[slot].x - 8) < 240 && (u8)(gTouchInfo[slot].y - 120) < 32) &&
                (sSelectedMenuButton != 2 || IsButtonInputValid() == 0))
                return;
            if (sSelectedMenuButton == 2)
                sMenuHighlightDelay = gFrameStep << 2;
            sSelectedMenuButton = 2;
            dScStage_c::UpdateMenuButtons(0);
            sMenuWaitTimer = gFrameStep << 3;
            sNextPauseState = 6;
            gVsExitingCourse = 1;
            func_02012790(0x55);
            return;
        }
    }
    case 6: {
        dScene_c::StartSceneFade(1, 0, 0);
        gNextActorUpdateMask |= ACTOR_UPDATE_MASK_STAGE_ENDING;
        gActorUpdateMask = gNextActorUpdateMask;
        sStopMusicDuringFade = 1;
        dScStage_c::PS_Cleanup();
        return;
    }
    case 7: {
        G2S_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x7800,
                          GX_BG_CHARBASE_0x00000, GX_BG_EXTPLTT_01);
        if (sPausedWithSelect != 0) {
            if (GetOwnerLanguage() == 5) {
                LoadCompressedFileAt(0xb001, G2S_GetBG1ScrPtr());
            } else if (GetOwnerLanguage() == 4) {
                LoadCompressedFileAt(0xac01, G2S_GetBG1ScrPtr());
            } else if (GetOwnerLanguage() == 3) {
                LoadCompressedFileAt(0xa801, G2S_GetBG1ScrPtr());
            } else if (GetOwnerLanguage() == 2) {
                LoadCompressedFileAt(0xa401, G2S_GetBG1ScrPtr());
            } else {
                LoadCompressedFileAt(0xa001, G2S_GetBG1ScrPtr());
            }
        } else {
            if (GetOwnerLanguage() == 5) {
                LoadCompressedFileAt(0xb009, G2S_GetBG1ScrPtr());
            } else if (GetOwnerLanguage() == 4) {
                LoadCompressedFileAt(0xac09, G2S_GetBG1ScrPtr());
            } else if (GetOwnerLanguage() == 3) {
                LoadCompressedFileAt(0xa809, G2S_GetBG1ScrPtr());
            } else if (GetOwnerLanguage() == 2) {
                LoadCompressedFileAt(0xa409, G2S_GetBG1ScrPtr());
            } else {
                LoadCompressedFileAt(0xa009, G2S_GetBG1ScrPtr());
            }
        }
        sMenuButtonTileOffsets[0] = 0x80;
        sMenuButtonTileOffsets[1] = 0x120;
        sMenuButtonTileOffsets[2] = 0x1c0;
        sNumMenuButtons = 3;
        sNextPauseState = 8;
        {
            u8 cur = data_0209f498[gActivePlayerSlot].mode;
            sSelectedControllerMode = cur;
            sSelectedMenuButton = cur;
        }
        dScStage_c::UpdateMenuButtons(0);
        Message::DisplayControllerModeText(0x280);
        REG_BG2CNT = (((sSelectedControllerMode + 0xd) << 8) | (REG_BG2CNT & 0x43)) | 0x10;
        SetSubBg0Offset(0, 0);
        SetSubBg1Offset(0, 0);
        G2S_SetBG0Offset(0, 0);
        G2S_SetBG1Offset(0, 0);
        sBackButtonSelected = 0;
        sOkBackRowPressed = 0;
        dScStage_c::PS_UpdateOkAndBackButtons(1);
        SetBg2Offset(0, 0);
        gMainScreenLayers &= ~DISPLAY_LAYER_BG1;
        gMainScreenLayers |= DISPLAY_LAYER_BG2;
        gMainScreenLayers &= ~DISPLAY_LAYER_BG3;
        gSubScreenLayers |= 3;
        return;
    }
    case 8: {
        u8 slot;
        u8 ty;
        u8 tx;
        u8 relx;
        u8 firstw;
        if (sPauseInputLockout != 0)
            return;
        if (gTouchInfo[gActivePlayerSlot].held == 0) {
            if (IsButtonInputValid() == 0)
                return;
        }
        if (GetOwnerLanguage() == 5) {
            slot = gActivePlayerSlot;
            firstw = 0x64;
            tx = gTouchInfo[slot].x;
            relx = (tx - 0x44);
        } else if (GetOwnerLanguage() == 3) {
            slot = gActivePlayerSlot;
            firstw = 0x74;
            tx = gTouchInfo[slot].x;
            relx = (tx - 0x3c);
        } else {
            slot = gActivePlayerSlot;
            firstw = 0x54;
            tx = gTouchInfo[slot].x;
            relx = (tx - 0x4c);
        }
        ty = gTouchInfo[slot].y;
        if ((u8)(ty - 0x1e) < 0x24) {
            if ((u8)(ty - 0x20) >= 0x20)
                return;
            if (sLastSmallButton == 1) {
                int t = 0;
                if (gTouchInfo[slot].held != 0) {
                    if (gTouchInfo[slot].edge != 0)
                        t = 1;
                }
                if (t == 0)
                    return;
            }
            sLastSmallButton = 1;
            G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16,
                                 GX_BG_SCRBASE_0x6800, GX_BG_CHARBASE_0x10000);
            sMenuHighlightDelay = gFrameStep << 2;
            {
                u8 a = gTouchInfo[slot].held;
                if (a == 0 || (IsTouchPressed(a, slot) && sSelectedControllerMode == 0)) {
                    sSelectedControllerMode = 0;
                    SetControllerMode(0);
                    sMenuWaitTimer = gFrameStep << 3;
                    func_02012790(0x116);
                    gGamePaused = 2;
                } else {
                    sSelectedControllerMode = 0;
                    sOkBackRowPressed = 0;
                    dScStage_c::PS_UpdateOkAndBackButtons(0);
                    func_02012790(0x5b);
                }
                sSelectedMenuButton = 0;
                dScStage_c::UpdateMenuButtons(0);
                return;
            }
        } else if ((u8)(ty - 0x46) < 0x24) {
            if ((u8)(ty - 0x48) >= 0x20)
                return;
            if (sLastSmallButton == 2) {
                int t = 0;
                if (gTouchInfo[slot].held != 0) {
                    if (gTouchInfo[slot].edge != 0)
                        t = 1;
                }
                if (t == 0)
                    return;
            }
            sLastSmallButton = 2;
            G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16,
                                 GX_BG_SCRBASE_0x7000, GX_BG_CHARBASE_0x10000);
            sMenuHighlightDelay = gFrameStep << 2;
            {
                u8 a = gTouchInfo[slot].held;
                if (a == 0 || (IsTouchPressed(a, slot) && sSelectedControllerMode == 1)) {
                    sSelectedControllerMode = 1;
                    SetControllerMode(1);
                    sMenuWaitTimer = gFrameStep << 3;
                    func_02012790(0x116);
                    gGamePaused = 2;
                } else {
                    sSelectedControllerMode = 1;
                    sOkBackRowPressed = 0;
                    dScStage_c::PS_UpdateOkAndBackButtons(0);
                    func_02012790(0x5b);
                }
                sSelectedMenuButton = 1;
                dScStage_c::UpdateMenuButtons(0);
                return;
            }
        } else if ((u8)(ty - 0x6e) < 0x24) {
            if ((u8)(ty - 0x70) >= 0x20)
                return;
            if (sLastSmallButton == 3) {
                int t = 0;
                if (gTouchInfo[slot].held != 0) {
                    if (gTouchInfo[slot].edge != 0)
                        t = 1;
                }
                if (t == 0)
                    return;
            }
            sLastSmallButton = 3;
            G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16,
                                 GX_BG_SCRBASE_0x7800, GX_BG_CHARBASE_0x10000);
            sMenuHighlightDelay = gFrameStep << 2;
            {
                u8 a = gTouchInfo[slot].held;
                if (a == 0 || (IsTouchPressed(a, slot) && sSelectedControllerMode == 2)) {
                    sSelectedControllerMode = 2;
                    SetControllerMode(2);
                    sMenuWaitTimer = gFrameStep << 3;
                    func_02012790(0x116);
                    gGamePaused = 2;
                } else {
                    sSelectedControllerMode = 2;
                    sOkBackRowPressed = 0;
                    dScStage_c::PS_UpdateOkAndBackButtons(0);
                    func_02012790(0x5b);
                }
                sSelectedMenuButton = 2;
                dScStage_c::UpdateMenuButtons(0);
                return;
            }
        } else {
            int t = 0;
            u8 a0 = gTouchInfo[slot].held;
            if (a0 != 0) {
                if (gTouchInfo[slot].edge != 0)
                    t = 1;
            }
            if ((t != 0 && relx < firstw && (u8)(ty - 152) < 32) ||
                (sPausedWithSelect == 0 && IsTouchPressed(a0, slot) && (u8)(tx - 216) < 32 &&
                 (u8)(ty - 152) < 32) ||
                IsButtonInputValid() != 0) {
                if (relx < firstw && (u8)(gTouchInfo[gActivePlayerSlot].y - 152) < 32 &&
                    IsButtonInputValid() != 0) {
                    sBackButtonSelected = 0;
                } else {
                    u8 slot2 = gActivePlayerSlot;
                    if ((u8)(gTouchInfo[slot2].x - 216) < 32 &&
                        (u8)(gTouchInfo[slot2].y - 152) < 32) {
                        sBackButtonSelected = 1;
                    }
                }
                sSelectedMenuButton = 3;
                SetControllerMode(sSelectedControllerMode);
                sOkBackRowPressed = 1;
                sMenuHighlightDelay = gFrameStep << 2;
                dScStage_c::PS_UpdateOkAndBackButtons(0);
                sMenuWaitTimer = gFrameStep << 3;
                if (sBackButtonSelected == 0) {
                    gGamePaused = 2;
                    func_02012790(0x116);
                    return;
                }
                func_02012790(0x5c);
                if (SublevelToLevel(gCurrentSublevel) == 0x1d) {
                    sNextPauseState = 0;
                } else {
                    sNextPauseState = 2;
                }
                return;
            }
            sLastSmallButton = 0;
            return;
        }
    }
    case 9: {
        G2S_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x8000,
                          GX_BG_CHARBASE_0x00000, GX_BG_EXTPLTT_01);
        sNextPauseState = 0xa;
        sSelectedSoundMode = GetSoundMode();
        sSelectedBacklightButton = gBacklightEnabled ^ 1;
        data_0209f1fc = data_0208ee40;
        sPressedPauseArrow = 0;
        Message::DisplayOptionsMenuText(sSelectedSoundMode + 0x284);
        sNumMenuButtons = 2;
        sSelectedMenuButton = 0;
        dScStage_c::PS_UpdateOptionsMenu();
        sBackButtonSelected = 0;
        sOkBackRowPressed = 0;
        dScStage_c::PS_UpdateOkAndBackButtons(1);
        if (SublevelToLevel(gCurrentSublevel) == 0x1d) {
            gMainScreenLayers &= ~DISPLAY_LAYER_BG1;
        } else {
            gMainScreenLayers &= ~DISPLAY_LAYER_BG2;
        }
        SetSubBg0Offset(0, 0);
        SetSubBg1Offset(0, 0);
        return;
    }
    case 0xa: {
        u8 slot;
        u8 ty;
        u8 tx;
        u8 relx;
        u8 firstw;
        if (gTouchInfo[gActivePlayerSlot].held == 0) {
            if (IsButtonInputValid() == 0)
                return;
        }
        if (GetOwnerLanguage() == 5) {
            slot = gActivePlayerSlot;
            firstw = 0x70;
            tx = gTouchInfo[slot].x;
            relx = (tx - 0x40);
        } else if (GetOwnerLanguage() == 3) {
            slot = gActivePlayerSlot;
            firstw = 0x60;
            tx = gTouchInfo[slot].x;
            relx = (tx - 0x48);
        } else {
            slot = gActivePlayerSlot;
            firstw = 0x50;
            tx = gTouchInfo[slot].x;
            relx = (tx - 0x50);
        }
        if ((u8)(tx - 0x5a) < 0x14) {
            ty = gTouchInfo[slot].y;
            if ((u8)(ty - 46) < 20) {
                if ((u8)(tx - 0x5c) >= 0x10)
                    return;
                if ((u8)(ty - 0x30) >= 0x10)
                    return;
                if (sLastSmallButton == 1) {
                    int t = 0;
                    if (gTouchInfo[slot].held != 0) {
                        if (gTouchInfo[slot].edge != 0)
                            t = 1;
                    }
                    if (t == 0)
                        return;
                }
                sLastSmallButton = 1;
                sSelectedSoundMode = sSelectedSoundMode - 1;
                if (sSelectedSoundMode == 0xff)
                    sSelectedSoundMode = 2;
                sPressedPauseArrow = 2;
                sPauseArrowPressTimer = gFrameStep * 3;
                sSelectedMenuButton = 0;
                Message::DisplayOptionsMenuText(sSelectedSoundMode + 0x284);
                sSoundBoxFlashTimer = 8;
                dScStage_c::PS_UpdateOptionsMenu();
                SetSoundMode(sSelectedSoundMode);
                func_02012790(0x64);
                if ((u8)(gTouchInfo[gActivePlayerSlot].x - 92) < 16)
                    return;
                return;
            }
        }
        {
            u8 ty2;
            int t6;
            int tmpv;
            if (((u8)(tx - 234) < 20 && (u8)((ty2 = gTouchInfo[slot].y) - 46) < 20) ||
                ((u8)(tmpv = tx - 110) < 124 && (u8)((ty2 = gTouchInfo[slot].y) - 38) < 36) ||
                ((u8)(t6 = tx - 6) < 60 && (u8)((ty2 = gTouchInfo[slot].y) - 38) < 36)) {
                if (!((u8)(tx - 0xec) < 0x10 && (u8)(ty2 - 0x30) < 0x10) &&
                    !((u8)(tx - 0x70) < 0x78 && (u8)(ty2 - 40) < 32) &&
                    ((u8)(tx - 8) >= 0x38 || (u8)(ty2 - 0x28) >= 0x20))
                    return;
                if (sLastSmallButton == 2) {
                    int t = 0;
                    if (gTouchInfo[slot].held != 0) {
                        if (gTouchInfo[slot].edge != 0)
                            t = 1;
                    }
                    if (t == 0)
                        return;
                }
                sLastSmallButton = 2;
                sSelectedSoundMode = sSelectedSoundMode + 1;
                if (sSelectedSoundMode == 3)
                    sSelectedSoundMode = 0;
                sPressedPauseArrow = 1;
                sPauseArrowPressTimer = gFrameStep * 3;
                sSelectedMenuButton = 0;
                SetSoundMode(sSelectedSoundMode);
                func_02012790(0x64);
                sSoundBoxFlashTimer = 8;
                dScStage_c::PS_UpdateOptionsMenu();
                Message::DisplayOptionsMenuText(sSelectedSoundMode + 0x284);
                {
                    u8 s3 = gActivePlayerSlot;
                    u8 x3 = gTouchInfo[s3].x;
                    if ((u8)(x3 - 0xec) < 0x10) {
                        if ((u8)(gTouchInfo[s3].y - 40) < 16)
                            return;
                    }
                    if ((u8)(x3 - 0x70) < 0x78) {
                        if ((u8)(gTouchInfo[s3].y - 32) < 32)
                            return;
                    }
                    if ((u8)(x3 - 8) < 0x38)
                        return;
                    return;
                }
            }
            if ((u8)tmpv < 0x3c) {
                u8 ty2b = gTouchInfo[slot].y;
                if ((u8)(ty2b - 0x56) < 0x24) {
                    tmpv = tx - 0x70;
                    if ((u8)tmpv >= 0x38)
                        return;
                    tmpv = ty2b - 0x58;
                    if ((u8)tmpv >= 0x20)
                        return;
                    if (sLastSmallButton == 3) {
                        int t = 0;
                        if (gTouchInfo[slot].held != 0) {
                            if (gTouchInfo[slot].edge != 0)
                                t = 1;
                        }
                        if (t == 0)
                            return;
                    }
                    sLastSmallButton = 3;
                    if (sSelectedBacklightButton != 0) {
                        func_02012790(0x66);
                        TurnBacklightOn();
                    } else {
                        sBacklightFlashTimer = gFrameStep << 2;
                        func_02012790(0x67);
                    }
                    sSelectedBacklightButton = 0;
                    sSelectedMenuButton = 1;
                    dScStage_c::PS_UpdateOptionsMenu();
                    if ((u8)(gTouchInfo[gActivePlayerSlot].x - 112) < 56)
                        return;
                    return;
                }
            }
            if ((u8)(tx - 0xae) < 0x3c) {
                u8 ty3 = gTouchInfo[slot].y;
                if ((u8)(ty3 - 0x56) < 0x24) {
                    tmpv = tx - 0xb0;
                    if ((u8)tmpv >= 0x38)
                        return;
                    tmpv = ty3 - 0x58;
                    if ((u8)tmpv >= 0x20)
                        return;
                    if (sLastSmallButton == 4) {
                        int t = 0;
                        if (gTouchInfo[slot].held != 0) {
                            if (gTouchInfo[slot].edge != 0)
                                t = 1;
                        }
                        if (t == 0)
                            return;
                    }
                    sLastSmallButton = 4;
                    if (sSelectedBacklightButton == 0) {
                        func_02012790(0x66);
                        TurnBacklightOff();
                    } else {
                        sBacklightFlashTimer = gFrameStep << 2;
                        func_02012790(0x67);
                    }
                    sSelectedBacklightButton = 1;
                    sSelectedMenuButton = 1;
                    dScStage_c::PS_UpdateOptionsMenu();
                    if ((u8)(gTouchInfo[gActivePlayerSlot].x - 176) < 56)
                        return;
                    return;
                }
            }
            if ((u8)t6 < 0x4c) {
                u8 ty4 = gTouchInfo[slot].y;
                if ((u8)(ty4 - 0x56) < 0x24) {
                    tmpv = tx - 8;
                    if ((u8)tmpv >= 0x48)
                        return;
                    tmpv = ty4 - 0x58;
                    if ((u8)tmpv >= 0x20)
                        return;
                    if (sLastSmallButton == 5) {
                        int t = 0;
                        if (gTouchInfo[slot].held != 0) {
                            if (gTouchInfo[slot].edge != 0)
                                t = 1;
                        }
                        if (t == 0)
                            return;
                    }
                    sLastSmallButton = 5;
                    if (sSelectedMenuButton != 1) {
                        sSelectedMenuButton = 1;
                        dScStage_c::PS_UpdateOptionsMenu();
                    }
                    sSelectedBacklightButton = sSelectedBacklightButton ^ 1;
                    if (sSelectedBacklightButton == 0) {
                        TurnBacklightOn();
                    } else {
                        TurnBacklightOff();
                    }
                    sBacklightFlashTimer = gFrameStep << 2;
                    dScStage_c::PS_UpdateOptionsMenu();
                    func_02012790(0x66);
                    return;
                }
            }
            {
                int t = 0;
                if (gTouchInfo[slot].held != 0) {
                    if (gTouchInfo[slot].edge != 0)
                        t = 1;
                }
                if (t == 0 || !((relx < firstw && (u8)(gTouchInfo[slot].y - 152) < 32) ||
                                ((u8)(tx - 216) < 32 && (u8)(gTouchInfo[slot].y - 152) < 32))) {
                    if (IsButtonInputValid() == 0)
                        return;
                }
                if ((relx < firstw && (u8)(gTouchInfo[gActivePlayerSlot].y - 152) < 32) ||
                    IsButtonInputValid() != 0) {
                    sBackButtonSelected = 0;
                } else {
                    u8 s4 = gActivePlayerSlot;
                    if ((u8)(gTouchInfo[s4].x - 216) < 32 && (u8)(gTouchInfo[s4].y - 152) < 32) {
                        sBackButtonSelected = 1;
                    }
                }
                sSelectedMenuButton = 2;
                sMenuWaitTimer = gFrameStep << 3;
                dScStage_c::PS_UpdateOptionsMenu();
                sOkBackRowPressed = 1;
                sMenuHighlightDelay = gFrameStep << 2;
                dScStage_c::PS_UpdateOkAndBackButtons(0);
                if (sBackButtonSelected == 0) {
                    SetSoundMode(sSelectedSoundMode);
                    if (data_0209f1fc != 0) {
                        data_0208ee40 = 1;
                    } else {
                        data_0208ee40 = 0;
                    }
                    gGamePaused = 2;
                    func_02012790(0x116);
                    return;
                }
                func_02012790(0x5d);
                if (SublevelToLevel(gCurrentSublevel) == 0x1d) {
                    sNextPauseState = 0;
                } else {
                    sNextPauseState = 2;
                }
                return;
            }
        }
    }
    case 0xb: {
        if (IsButtonInputValid() == 0)
            return;
        sMenuHighlightDelay = gFrameStep << 2;
        gGamePaused = 2;
        func_02012790(3);
        return;
    }
    case 0xc: {
        G2S_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x6800,
                          GX_BG_CHARBASE_0x00000, GX_BG_EXTPLTT_01);
        Message::DisplaySaveMenuText(0x290);
        sMenuButtonTileOffsets[0] = 0xa0;
        sMenuButtonTileOffsets[1] = 0x140;
        sMenuButtonTileOffsets[2] = 0x1e0;
        sNumMenuButtons = 3;
        sSelectedMenuButton = 0;
        dScStage_c::UpdateMenuButtons(1);
        SetSubBg0Offset(0, 0);
        SetSubBg1Offset(0, 0);
        sNextPauseState = 0xd;
        return;
    }
    case 0xd: {
        {
            int touched = 0;
            u8 slot = gActivePlayerSlot;
            if (gTouchInfo[slot].held != 0) {
                if (gTouchInfo[slot].edge != 0)
                    touched = 1;
            }
            if (!touched) {
                if (IsButtonInputValid() == 0)
                    return;
            }
        }
        {
            u8 slot = gActivePlayerSlot;
            if (((u8)(gTouchInfo[slot].x - 8) < 240 && (u8)(gTouchInfo[slot].y - 40) < 32) ||
                (sSelectedMenuButton == 0 && IsButtonInputValid() != 0)) {
                if (sSelectedMenuButton == 0)
                    sMenuHighlightDelay = gFrameStep << 2;
                sSelectedMenuButton = 0;
                dScStage_c::UpdateMenuButtons(0);
                sMenuWaitTimer = gFrameStep << 3;
                gGamePaused = 2;
                func_02012790(3);
                if ((u8)(gTouchInfo[gActivePlayerSlot].x - 8) < 240)
                    return;
                return;
            }
        }
        {
            u8 slot = gActivePlayerSlot;
            if (((u8)(gTouchInfo[slot].x - 8) < 240 && (u8)(gTouchInfo[slot].y - 80) < 32) ||
                (sSelectedMenuButton == 1 && IsButtonInputValid() != 0)) {
                if (sSelectedMenuButton == 1)
                    sMenuHighlightDelay = gFrameStep << 2;
                sSelectedMenuButton = 1;
                dScStage_c::UpdateMenuButtons(0);
                sMenuWaitTimer = gFrameStep << 3;
                sNextPauseState = 0xe;
                func_02012790(0x5e);
                if ((u8)(gTouchInfo[gActivePlayerSlot].x - 8) < 240)
                    return;
                return;
            }
        }
        {
            u8 slot = gActivePlayerSlot;
            if (!((u8)(gTouchInfo[slot].x - 8) < 240 && (u8)(gTouchInfo[slot].y - 120) < 32) &&
                (sSelectedMenuButton != 2 || IsButtonInputValid() == 0))
                return;
            if (sSelectedMenuButton == 2)
                sMenuHighlightDelay = gFrameStep << 2;
            sSelectedMenuButton = 2;
            dScStage_c::UpdateMenuButtons(0);
            sMenuWaitTimer = gFrameStep << 3;
            sNextPauseState = 0x10;
            func_02012790(0x5f);
            if ((u8)(gTouchInfo[gActivePlayerSlot].x - 8) < 240)
                return;
            return;
        }
    }
    case 0xe: {
        G2S_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x7000,
                          GX_BG_CHARBASE_0x00000, GX_BG_EXTPLTT_01);
        sNextPauseState = 0xf;
        Message::DisplaySaveStatusText(0x295);
        gMainScreenLayers &= ~DISPLAY_LAYER_BG1;
        sSaveMenuTimer = 120;
        return;
    }
    case 0xf: {
        if (sSaveMenuTimer == 0)
            return;
        if (sSaveMenuTimer == 120)
            SaveData::SaveCurrentFile();
        if (sSaveMenuTimer == 60)
            Message::DisplaySaveStatusText(0x296);
        sSaveMenuTimer = sSaveMenuTimer - gFrameStep;
        if (sSaveMenuTimer != 0)
            return;
        if (sSelectedMenuButton != 1) {
            gGamePaused = 2;
            return;
        }
        dScene_c::StartSceneFade(1, 0, 0);
        sStopMusicDuringFade = 1;
        dScStage_c::PS_Cleanup();
        gNextActorUpdateMask |= ACTOR_UPDATE_MASK_STAGE_ENDING;
        gActorUpdateMask = gNextActorUpdateMask;
        Sound::StopLoadedMusic_Layer1(10);
        return;
    }
    case 0x10: {
        G2S_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x8800,
                          GX_BG_CHARBASE_0x00000, GX_BG_EXTPLTT_01);
        sNextPauseState = 0x11;
        Message::DisplayDontSaveText(0x297);
        sSelectedMenuButton = 1;
        dScStage_c::PS_UpdateSaveMenu(1);
        return;
    }
    case 0x11: {
        {
            int touched = 0;
            u8 slot = gActivePlayerSlot;
            if (gTouchInfo[slot].held != 0) {
                if (gTouchInfo[slot].edge != 0)
                    touched = 1;
            }
            if (!touched) {
                if (IsButtonInputValid() == 0)
                    return;
            }
        }
        {
            u8 slot;
            u8 tx;
            int rel;
            int rely;
            slot = gActivePlayerSlot;
            tx = gTouchInfo[slot].x;
            rel = tx - 0x28;
            if ((u8)rel < 0x50) {
                rely = gTouchInfo[slot].y - 152;
                if ((u8)rely < 0x20) {
                    if (sSelectedMenuButton == 0)
                        sMenuHighlightDelay = gFrameStep << 2;
                    if ((u8)rel < 0x50 && (u8)rely < 0x20) {
                        sMenuWaitTimer = gFrameStep << 3;
                        sNextPauseState = 0x12;
                        func_02012790(0x60);
                    } else {
                        func_02012790(0x51);
                    }
                    sSelectedMenuButton = 0;
                    dScStage_c::PS_UpdateSaveMenu(0);
                    return;
                }
            }
            {
                rel = tx - 0x88;
                if ((u8)rel >= 0x50)
                    return;
                {
                    rely = gTouchInfo[slot].y - 152;
                    if ((u8)rely >= 0x20)
                        return;
                    if (sSelectedMenuButton == 1)
                        sMenuHighlightDelay = gFrameStep << 2;
                    if ((u8)rel < 0x50 && (u8)rely < 0x20) {
                        sMenuWaitTimer = gFrameStep << 3;
                        sNextPauseState = 0x12;
                        func_02012790(3);
                    } else {
                        func_02012790(0x52);
                    }
                    sSelectedMenuButton = 1;
                    dScStage_c::PS_UpdateSaveMenu(0);
                    return;
                }
            }
        }
    }
    case 0x12: {
        if (sSelectedMenuButton != 0) {
            gGamePaused = 2;
            return;
        }
        dScene_c::StartSceneFade(1, 0, 0);
        sStopMusicDuringFade = 1;
        dScStage_c::PS_Cleanup();
        gNextActorUpdateMask |= ACTOR_UPDATE_MASK_STAGE_ENDING;
        gActorUpdateMask = gNextActorUpdateMask;
        return;
    }
    case 0x13: {
        if (IsVsMode() && data_0209fc68 == 0) {
            dScene_c::StartSceneFade(6, 1, 0);
            sStopMusicDuringFade = 1;
            dScStage_c::PS_Cleanup();
            gNextActorUpdateMask |= ACTOR_UPDATE_MASK_STAGE_ENDING;
            gActorUpdateMask = gNextActorUpdateMask;
            return;
        }
        LoadLevelNoReturn(2, 0, -1, 0);
        gNextActorUpdateMask |= ACTOR_UPDATE_MASK_STAGE_ENDING;
        gActorUpdateMask = gNextActorUpdateMask;
        sStopMusicDuringFade = 1;
        gGamePaused = 2;
        return;
    }
    default:
        return;
    }
}
#pragma opt_common_subs on

/* Can the current player pause? Forwards to daPly_c::CanPause on the active
 * entry of the live player list (gPlayers, indexed by gLocalPlayerId).
 * dScStage_c polls it before opening the pause menu. */

int CanLocalPlayerPause(void) {
    return gPlayers[gLocalPlayerId]->CanPause();
}

/* Open the pause screen: clear the pause-menu state, pick the first page from
 * the level-clear/VS/castle situation, pause the music and darken both
 * screens. Static, like the rest of the pause-screen family -- dScStage_c::
 * Behavior calls it with nothing in r0. */
void dScStage_c::PS_Init() {
    int isVsMode;
    u8 specialPauseState;
    u8 mainLayers;
    u8 subLayers;
    int mainBlendTargets;
    int subBlendTargets;

    subLayers = gSubScreenLayers;
    if (subLayers & 4) {
        gSubScreenLayers = subLayers & ~4;
        subLayers = gSubScreenLayers;
        GXS_SetVisiblePlane(subLayers);
    }

    specialPauseState = sPausedWithSelect;
    mainLayers = gMainScreenLayers;
    isVsMode = 0;

    sPauseState = 0;
    sSelectedMenuButton = 0;
    sPauseDisplayedCourse = 0;
    data_0209f230 = 0;
    sCourseArrowsHidden = 0;
    sPauseArrowPressTimer = 0;
    sMenuWaitTimer = 0;
    sOkBackRowPressed = 0;
    sPressedPauseArrow = 0;
    sBacklightFlashTimer = 0;
    sPauseInputLockout = 0xf;
    data_0209f23c = 0;
    sMenuHighlightDelay = 0;
    sBackButtonSelected = 0;
    sStopMusicDuringFade = 0;

    mainBlendTargets = mainLayers ^ 0x10;
    subBlendTargets = subLayers ^ DISPLAY_LAYER_OBJ;

    if (specialPauseState != 0) {
        sNextPauseState = 7;
    } else {
        if (gGameMode == 1)
            isVsMode = 1;
        if (isVsMode != 0 && data_0209fc68 == 0) {
            sNextPauseState = 4;
        } else {
            if (SublevelToLevel(gCurrentSublevel) == 0x1d)
                sNextPauseState = 0;
            else
                sNextPauseState = 2;
        }
    }

    Sound::PauseMusic();
    G2_SetBlendBrightness(mainBlendTargets | 0x20, -7);
    G2S_SetBlendBrightness(subBlendTargets | 0x20, -7);
}

int IsActorOnCurrentMinimap(int x) {
    if (!IsCastleFallCutsceneRunning()) {
        unsigned char saved = *&gCurrentMinimapID;
        int r = GetMinimapID((dActor_c *)x, -1);
        if (r == saved)
            return 1;
    }
    return 0;
}

extern "C" int IsButtonInputValid(void) {
    int mode;
    int val;

    if (((gGamePaused | gLevelClearActive | gVsExitScreenActive) & 0xff) == 0 && gVsTimeUp == 0 &&
        gVsExitScreenActive == 0) {
        mode = gSaveBlock.file.controllerMode;
        if (mode == 0) {
            val = data_020a0e5a[gActivePlayerSlot * 2];
            if (val & 0xf)
                return 1;
        }
        if (mode == 1) {
            val = data_020a0e5a[gActivePlayerSlot * 2];
            if (val & 0xc0f)
                return 1;
        }
        if (mode == 2) {
            val = data_020a0e5a[gActivePlayerSlot * 2];
            if (val & 0xcff)
                return 1;
        }
        return 0;
    }
    val = data_020a0e5a[gActivePlayerSlot * 2];
    if (val & 0xc) {
        sBuzzerSoundJustPlayed = 0;
        return 1;
    }
    if (val & ~0xc) {
        if (sBuzzerSoundJustPlayed == 0) {
            func_02012790(0xe);
            sBuzzerSoundJustPlayed = 1;
        }
    } else {
        sBuzzerSoundJustPlayed = 0;
    }
    return 0;
}

/* Vtable slot 2. Every dispatcher calls it as `ldr r1,[r0]; ldr r1,[r1,#8];
   blx r1` with r0 = the callback object. The matrix at +0x4 stays zero until
   UpdateMinimap; the static initializer does not seed it. */
int dScStage_c::graphCallback_c::GraphCallback2() {
    G2S_SetBG3Affine(&matrix, originX, originY, targetX, targetY);
    return 1;
}

/* Vtable slot 1 of dScStage_c::graphCallback_c: render every particle. */
int dScStage_c::graphCallback_c::GraphCallback1() {
    Particle::RenderAll();
    return 1;
}

/* Copy a 16-byte descriptor into the callback object's matrix (+0x4) and store
   the four affine params after it. The object is one 0x24-byte object; the
   symbols.txt row data_0209f3c8 at the matrix stays only because dsd needs a
   symbol at every relocs.txt target, and the copy's pool word points there.
   The MinimapDesc cast stays because the ROM's copy is
   a single ldm/stm block move and a struct copy of four named fields
   scalarizes. */
void UpdateMinimap(MinimapDesc *desc, u32 a, u32 b, u32 c, u32 d) {
    *(MinimapDesc *)(&sStageGraphCallback.matrix) = *desc;
    sStageGraphCallback.originX = a;
    sStageGraphCallback.originY = b;
    sStageGraphCallback.targetX = c;
    sStageGraphCallback.targetY = d;
}

/* The fader wipe array. dScStage_c::InitResources fills sWipes with
   __cxa_vec_new(7, 0x60, 8, &dFdWipe_cC1, &dFdWipe_cD1): seven objects of 0x60,
   which is sizeof(dFdWipe_c). dScStage_c::CleanupResources tears the array
   down and zeroes it. */
void StartEntranceFaderWipe(int index) {
    dFdWipe_c *f = &sWipes[index];
    dScene_c::SetFaders(f);
    f->SetToEnd();
}

/* Start the exit wipe for the current character (per-character wipe table). */
void StartExitCharacterWipe(void) {
    StartExitFaderWipe(data_020755bc[gSaveBlock.file.mCharacter]);
}

extern "C" void StartExitFaderWipe(int index) {
    dFdWipe_c *f = &sWipes[index];
    dScene_c::SetFaders(f);
    f->SetToStart();
}

extern "C" void FUN_02029934(void) {
    dFdBrightness_c *o = gSceneFader;
    if (o->IsBetweenStartAndEnd() == 0) {
        gTransitionFader = 0;
        G2_BlendNone();
    }
}

/* Wipe slot 6 (sWipes[6], 0x240 bytes in) seen through its fader vtable: slots
   3/4 (SetBackwardTime/SetForwardTime) are called here with two arguments,
   slots 8/9 are SetToEnd/SetToStart. */
struct WipeFader {
    virtual void w0();
    virtual void w1();
    virtual void w2();
    virtual void w3(int, int);
    virtual void w4(int, int);
    virtual void w5();
    virtual void w6();
    virtual void w7();
    virtual void w8();
    virtual void w9();
};
extern "C" void FUN_02029980(void) {
    if (gSceneFader->IsBetweenStartAndEnd() != 0)
        return;
    dFdWipe_c *wipe = sWipes + 6;
    WipeFader *o2 = (WipeFader *)wipe;
    gTransitionFader = wipe;
    o2->w8();
    o2->w3(30, 0);
}

void FUN_020299f4(void) {
    if (gSceneFader->IsBetweenStartAndEnd() != 0)
        return;
    dFdWipe_c *wipe = sWipes + 6;
    WipeFader *o2 = (WipeFader *)wipe;
    gTransitionFader = wipe;
    o2->w9();
    o2->w4(30, 0);
}

extern "C" void FUN_02029a68(void) {
    if (gTransitionFader == sWipes + 6) {
        gTransitionFader = 0;
        G2_BlendNone();
    }
    data_0209f274 = 0;
}

/* One entry past the six wipes' 0x240 bytes: two words at +0x4/+0x8. */
typedef struct WipeEntry {
    u32 pad0;
    u32 field4;
    u32 field8;
} WipeEntry;

void FUN_02029ab0(void) {
    WipeEntry *entry;
    dScene_c::SetAndStopColorFader();
    dFdWipe_c *wipe = sWipes + 6;
    entry = (WipeEntry *)wipe;
    gTransitionFader = wipe;
    entry->field4 = 0xc00;
    entry->field8 = 0;
    data_0209f274 = 1;
}

void EnterBigBoosHaunt(void) {
    LoadLevel(0xc, 0, 0, 0, 0);
}

/* Kill the player: if lives remain, go to the next level with reason 2,
   otherwise trigger a game-over scene fade. Then play the death sound. */
extern "C" void KillPlayer(void) {
    if (gNumLives != 0)
        SetNextLevel(2);
    else
        dScene_c::StartSceneFade(8, 0, 0);
    StartExitFaderWipe(4);
    func_02012790(0x18);
}

/* The player hit a death plane: either restart (SetNextLevel) or trigger a
   scene fade, then always exit with StartExitFaderWipe. */
void HitDeathPlane(int arg) {
    if (gNumLives != 0 || arg == 0)
        SetNextLevel(arg);
    else
        dScene_c::StartSceneFade(8, 0, 0);
    StartExitFaderWipe(6);
}

/* Exit the current level: next level 1 (the castle grounds), then the exit
   wipe. */
void ExitLevel(void) {
    SetNextLevel(1);
    StartExitCharacterWipe();
}

void SetNextLevel(int arg) {
    int v = gCurrentSublevel;
    unsigned int i;
    struct LevelReturnEntry *p;

    if (v == 0x22) {
        if (arg != 1) {
            gReturnSublevel = 1;
            gReturnEntranceId = 0xa;
        }
    } else {
        p = data_02075638;
        for (i = 0; i < 8; i++) {
            if (v == p->level) {
                gReturnSublevel = p->returnLevel;
                gReturnEntranceId = p->entrance;
                break;
            }
            p++;
        }
    }

    if (gReturnSublevel < 0 || SublevelToLevel(v) == 0x1d) {
        gNextSublevel = 1;
        sNextEntranceId = 0xd;
    } else {
        gNextSublevel = gReturnSublevel;
        sNextEntranceId = gReturnEntranceId;
    }

    gReturnSublevel = -1;
    gNextStarId = gCurrentStarId;
    SetNextStar();
    sReturnState = arg;
}

void SetNextStar(void) {
    int level = SublevelToLevel(gNextSublevel);
    if (gNextStarId == 1)
        return;
    if (IsVsMode())
        return;
    if (level != -1) {
        if (level <= 0xe)
            return;
        if (level == 0x13)
            return;
    }
    gNextStarId = 1;
}

/* The actor death table: one 16-word row of bits per level part, indexed by
   an actor's deathTableID. */
extern "C" void DeathTable_ClearBit(s32 id) {
    if (id < 0)
        return;
    s32 level = GetLevelPart(gCurrentSublevel);
    u32 *table = sActorDeathTable[level];
    u32 bitMask = ~(1u << (id & 0x1f));
    s32 word = id >> 5;
    table[word] = table[word] & bitMask;
}

void DeathTable_SetBit(s32 id) {
    if (id < 0)
        return;
    s32 level = GetLevelPart(gCurrentSublevel);
    u32 *table = sActorDeathTable[level];
    s32 word = id >> 5;
    u32 val = table[word];
    u32 bitMask = 1u << (id & 0x1f);
    table[word] = val | bitMask;
}

u32 DeathTable_GetBit(s32 id) {
    if (id < 0)
        return 0;
    s32 level = GetLevelPart(gCurrentSublevel);
    u32 *table = sActorDeathTable[level];
    s32 word = id >> 5;
    s32 bit = id & 0x1f;
    u32 bitMask = 1u << bit;
    return table[word] & bitMask;
}

/* The event-flag bitfield accessors: Clear/Set/Get over the one-word event
   table sEventFlags. */
namespace Event {

s32 ClearBit(u32 bit) {
    return sEventFlags &= ~(1 << bit);
}

void SetBit(u32 bit) {
    sEventFlags |= 1 << bit;
}

s32 GetBit(u32 bit) {
    return sEventFlags & (1 << bit);
}

}

void dScStage_c::RenderVsModeNewStar() {
    u16 timer = sVsNewStarTimer;
    if (timer == 0)
        return;
    if (gVsTimeUp != 0)
        return;
    sVsNewStarTimer = timer - gFrameStep;
    if (sVsNewStarTimer % 60 >= 10) {
        if (GetOwnerLanguage() == 5)
            OAM::Render(0, &OAM::VS_NEW_STAR_APPEARED_ES, 128, 48, -1, -1, 0x1000, 0x1000, 0, -1);
        else if (GetOwnerLanguage() == 4)
            OAM::Render(0, &OAM::VS_NEW_STAR_APPEARED_IT, 128, 48, -1, -1, 0x1000, 0x1000, 0, -1);
        else if (GetOwnerLanguage() == 3)
            OAM::Render(0, &OAM::VS_NEW_STAR_APPEARED_DE, 128, 48, -1, -1, 0x1000, 0x1000, 0, -1);
        else if (GetOwnerLanguage() == 2)
            OAM::Render(0, &OAM::VS_NEW_STAR_APPEARED_FR, 128, 48, -1, -1, 0x1000, 0x1000, 0, -1);
        else
            OAM::Render(0, &OAM::VS_NEW_STAR_APPEARED, 128, 48, -1, -1, 0x1000, 0x1000, 0, -1);
        if (sVsNewStarSoundPlayed != 0)
            return;
        func_02012790(0x2c);
        sVsNewStarSoundPlayed = 1;
        return;
    }
    sVsNewStarSoundPlayed = 0;
}

extern "C" void FUN_0202a130(void) {
    if (gVsCountdown != 0)
        return;
    sVsNewStarTimer = 180;
    sVsNewStarSoundPlayed = 0;
}

void dScStage_c::RenderVsModeCountdown() {
    int count = 0;
    int i;
    for (i = 0; i < 4; i++) {
        if (gPlayers[i]) {
            if (IsLevelEntryDone(gPlayers[i]) == 1)
                count++;
        }
    }
    if ((gSceneFader)->IsAtStart() == 0)
        return;
    if (count < data_0209fc50)
        return;
    if (gVsCountdown != 0) {
        if (GetOwnerLanguage() == 5)
            OAM::Render(0, &OAM::VS_GET_THE_STAR_ES, 128, 48, -1, -1, 0x1000, 0x1000, 0, -1);
        else if (GetOwnerLanguage() == 4)
            OAM::Render(0, &OAM::VS_GET_THE_STAR_IT, 128, 48, -1, -1, 0x1000, 0x1000, 0, -1);
        else if (GetOwnerLanguage() == 3)
            OAM::Render(0, &OAM::VS_GET_THE_STAR_DE, 128, 48, -1, -1, 0x1000, 0x1000, 0, -1);
        else if (GetOwnerLanguage() == 2)
            OAM::Render(0, &OAM::VS_GET_THE_STAR_FR, 128, 48, -1, -1, 0x1000, 0x1000, 0, -1);
        else
            OAM::Render(0, &OAM::VS_GET_THE_STAR, 128, 48, -1, -1, 0x1000, 0x1000, 0, -1);
        OAM::Render(0, OAM::VS_RED_NUMBERS[3 - gVsCountdown], 128, 80, -1, -1, 0x1000, 0x1000, 0,
                    -1);
        return;
    }
    if (sVsCountdownTimer == 0)
        return;
    if (GetOwnerLanguage() == 5)
        OAM::Render(0, &OAM::VS_GO_ES, 128, 80, -1, -1, 0x1000, 0x1000, 0, -1);
    else if (GetOwnerLanguage() == 4)
        OAM::Render(0, &OAM::VS_GO_IT, 128, 80, -1, -1, 0x1000, 0x1000, 0, -1);
    else if (GetOwnerLanguage() == 3)
        OAM::Render(0, &OAM::VS_GO_DE, 128, 80, -1, -1, 0x1000, 0x1000, 0, -1);
    else if (GetOwnerLanguage() == 2)
        OAM::Render(0, &OAM::VS_GO_FR, 128, 80, -1, -1, 0x1000, 0x1000, 0, -1);
    else
        OAM::Render(0, &OAM::VS_GO, 128, 80, -1, -1, 0x1000, 0x1000, 0, -1);
}

extern "C" s32 NumVsStarsObtained(void) {
    int i = 1;
    signed char sum = gNumStageStars[0];
    signed char *p;
    if (i >= gNumPlayers)
        return sum;
    p = &data_0209f311;
    do {
        sum = (sum + *p);
        i++;
        p++;
    } while (i < gNumPlayers);
    return sum;
}

void GiveVsStars(int idx, int delta) {
    gNumStageStars[idx] += delta;
}

/* dScStage_c::IsPauseDisabled() at 0x0202c8f8. Static: reads only globals, and no
 * caller sets up an object. */

int dScStage_c::IsPauseDisabled() {
    daPly_c *p = gPlayers[0];
    if (p != 0 && p->HasControl() == 0)
        return 1;
    return 0;
}

/* The level's eight spike-bomb slots (daKirai_c's mSlotIndex). */
void ClearSpikeBomb(int idx) {
    if (idx < 0)
        return;
    if (idx < 8)
        gSpikeBombs[idx] = 0;
}

extern "C" int AddSpikeBomb(dActor_c *p) {
    int i;
    for (i = 0; i < 8; i++) {
        if (gSpikeBombs[i] == 0) {
            gSpikeBombs[i] = p;
            return i;
        }
    }
    return -1;
}

void SetStarMarker(int i, dActor_c *actor, int v2) {
    STAR_MARKERS[i] = actor;
    gStarMarkerTypes[i] = v2;
}

extern "C" void OpenCannonInCurLevel(void) {
    OpenCannonInLevel(gCurrentSublevel);
}

extern "C" int IsCannonOpenInCurLevel(void) {
    return IsCannonOpenInLevel(gCurrentSublevel);
}

void CollectStarInCurLevel(s32 starID) {
    CollectStarInLevel(gCurrentSublevel, starID);
}

s32 IsStarCollectedInCurLevel(s32 starID) {
    return IsStarCollectedInLevel(gCurrentSublevel, starID);
}

signed char NumRedCoins(void) {
    int i = 1;
    signed char sum = gNumRedCoins[0];
    signed char *p;
    if (i >= gNumPlayers)
        return sum;
    p = &data_0209f30d;
    do {
        sum = (sum + *p);
        i++;
        p++;
    } while (i < gNumPlayers);
    return sum;
}

int GiveRedCoins(int i, int amt) {
    signed char *p = &gNumRedCoins[i];
    gNumRedCoins[i] = (gNumRedCoins[i] + amt);
    int v = gNumRedCoins[i];
    if (v > 0x63) {
        v = 0x63;
        *p = v;
        return v;
    }
    if (v < 0) {
        v = 0;
        *p = v;
        return v;
    }
    return v;
}

short NumCoins(void) {
    int i = 1;
    int n = gNumPlayers;
    short *p = gNumCoins;
    short sum = p[0];
    if (n <= 1)
        return sum;
    do {
        sum = sum + p[i];
        i++;
    } while (i < n);
    return sum;
}

void GiveCoins(int idx, int amount) {
    short *p = gNumCoins;
    short cur = p[idx];
    short v = cur + amount;
    p[idx] = v;
    v = p[idx];
    if (v > 255) {
        p[idx] = 255;
    } else if (v < 0) {
        p[idx] = 0;
    }
    SpawnHundredCoinStar((char *)gPlayers[idx]);
}

/* Returns the clamped health, which daPly_c::GiveHealth hands straight back. */
extern "C" int GiveHealth(int idx, int amt) {
    int v;
    gPlayerHealth[idx] += amt;
    v = gPlayerHealth[idx];
    if (v > 0x880) {
        v = 0x880;
        gPlayerHealth[idx] = v;
        return v;
    }
    if (v < 0) {
        v = 0;
        gPlayerHealth[idx] = v;
    }
    return v;
}

extern "C" void SetLevelYBounds(int a, int b) {
    gLevelMinY = a;
    gLevelMaxY = b;
    gLevelMinY -= 0x64000;
    gLevelMaxY += 0x64000;
}

/* The save file keeps the active player's controller mode at
   gSaveBlock+0x42 (FileSaveData::controllerMode, include/SaveBlock.h). */
void InitControllerMode(int idx, u8 val) {
    data_0209f498[idx].mode = val;
    if (idx == gActivePlayerSlot)
        gSaveBlock.file.controllerMode = val;
}

void SetControllerMode(unsigned char mode) {
    data_0209f498[gActivePlayerSlot].mode = mode;
    gSaveBlock.file.controllerMode = mode;
}

int ClaimMapCapIconSlot(int a, unsigned char b) {
    int i;
    for (i = 0; i < 9; i++) {
        if (gMapCapIconActors[i] == 0) {
            gMapCapIconActors[i] = a;
            gMapCapIconCharacters[i] = b;
            return i;
        }
    }
    return -1;
}

/* Member, not static: LoadSkybox reaches it with r0 still holding `this` and
 * no argument set up. The body reads the level record through the global at
 * 0x0209f340 rather than through a field, so the bytes cannot show the
 * `this` -- the call site is the evidence. */
int dScStage_c::GetSkyboxID() {
    unsigned int *p = (unsigned int *)sLevelInfo;
    return (p[6] >> 4) & 0x1f;
}

int GetLevelMinimapScale(void) {
    return sLevelInfo->minimapScale;
}

int GetMinimapPaletteFile(void) {
    return sLevelInfo->minimapPaletteFile;
}

int GetMinimapTilesFile(void) {
    return sLevelInfo->minimapTilesFile;
}

/* sAreas points at mAreas (InitResources stores it). In each
   0xc-byte area record, HideArea/ShowArea toggle mShowing, and
   mBlockList heads a sorted list of these minimap-change
   records, threshold at +0, next at +0xc (the link CleanupResources walks
   when it frees them). GetMinimapID walks next from the head and answers
   minimapId for the first record whose height an actor is above. */
struct MinimapChangeNode {
    int height; /* 0x00 */
    /* 0xf from the loader becomes -1. */
    s8 minimapId; /* 0x04 */
    char pad5[3];
    /* Only LoadMinimapChangeObject reads it, to find the new list head. */
    struct MinimapChangeNode *prev; /* 0x08 */
    struct MinimapChangeNode *next; /* 0x0c */
};

void LoadMinimapChangeObject(int idx, fx32 val, s8 h) {
    struct MinimapChangeNode *nn = (MinimapChangeNode *)::operator new(sizeof(MinimapChangeNode));
    StageArea *e = &sAreas[idx];
    struct MinimapChangeNode *cur = (MinimapChangeNode *)e->mBlockList;
    struct MinimapChangeNode *prev = cur;
    if (cur != 0) {
        for (;;) {
            prev = cur;
            if (val > cur->height)
                break;
            cur = cur->next;
            if (cur == 0)
                break;
        }
    }
    nn->next = prev;
    if (prev == 0) {
        nn->prev = 0;
    } else {
        nn->prev = prev->prev;
        prev->prev = nn;
    }
    if (nn->prev == 0)
        e->mBlockList = nn;
    {
        int hh = h;
        nn->height = val;
        if (hh == 0xf)
            hh = -1;
        nn->minimapId = hh;
    }
}

void HideArea(int idx) {
    sAreas[idx].mShowing = 0;
}

void ShowArea(int idx) {
    sAreas[idx].mShowing = 1;
}

unsigned char IsAreaShowing(int idx) {
    return sAreas[idx].mShowing;
}

extern "C" void ChangeArea(int areaID) {
    if (gCurrentAreaId >= 0)
        HideArea(gCurrentAreaId);
    gCurrentAreaId = areaID;
    ShowArea(areaID);
}

extern "C" void GiveLives(int delta) {
    int v = gNumLives + delta;
    if (v < 0)
        v = 0;
    else if (v > 0x64)
        v = 0x64;
    gNumLives = v;
}

/* The four register parameters are spelled wide because LoadLevelNoReturn
   (int, u32, u32, u32 in decl_common.h) forwards its own four with no
   narrowing; the stack-passed returnState is read back with ldrsb, so it is
   a signed byte. */
void LoadLevel(int levelID, u32 entranceID, int starID, u32 loadMode, s8 returnState) {
    int cur;
    int chk;

    if (gNextSublevel < 0) {
        dScene_c::SetAndStopColorFader();
        gSceneColorFader.color = 0;
    }
    gNextSublevel = levelID;
    sNextEntranceId = entranceID;
    if (starID < 0)
        gNextStarId = gCurrentStarId;
    else
        gNextStarId = starID;
    SetNextStar();
    sReturnState = loadMode;
    if (returnState >= 0) {
        gReturnSublevel = gCurrentSublevel;
        gReturnEntranceId = returnState;
        chk = gCheckpointSublevel;
        if (chk < 0)
            return;
        cur = SublevelToLevel(gNextSublevel);
        chk = SublevelToLevel(chk);
        if (cur != chk) {
            gCheckpointSublevel = -1;
            return;
        }
        gNextSublevel = gCheckpointSublevel;
        sNextEntranceId = sCheckpointEntranceId;
        gNextStarId = sCheckpointStarId;
    } else {
        cur = SublevelToLevel(gCurrentSublevel);
        if (gReturnSublevel >= 0 && (cur == 6 || cur == 7 || cur == 0xb)) {
            gCheckpointSublevel = gNextSublevel;
            sCheckpointEntranceId = sNextEntranceId;
            sCheckpointStarId = gNextStarId;
        } else {
            gCheckpointSublevel = -1;
        }
    }
}

extern "C" void LoadLevelNoReturn(int levelID, u32 entranceID, u32 starID, u32 loadMode) {
    LoadLevel(levelID, entranceID, starID, loadMode, -1);
    gReturnSublevel = -1;
    gCheckpointSublevel = -1;
}

/* Initialise the player globals: lives, health, controller mode. */
extern "C" void SetPlayerGlobals(void) {
    gNumLives = 4;
    s32 i = 0;
    do {
        u8 mode = gSaveBlock.file.controllerMode;
        gPlayerHealth[i] = 0x880;
        InitControllerMode(i, mode);
        i++;
    } while (i < 4);
    /* A signed byte here: decl_common.h types it unsigned for its other readers.
       Measured (#821 r68): declared signed char, dScStarSel_c's two stores
       lose the `and #0xff` they share with gPlayerHatCharacters[0]. */
    /* Kept (#821 r76): no block-copy or type lever (r72-r75) applies to this scalar pin; the r68
       measurement above stands.
       Kept (#821 r80): getter tried -> a store with no read to route; `= -1` and `= 0xff` emit
       mov r3,#0xff, not mvn r3,#0. */
    *(s8 *)&gNextHatCharacter = -1;
    data_0209f254 = 0;
}

/* Leave the minigame menu, either back to the rec room or fading to the main
   menu. */
extern "C" void ExitMinigameMenu(void) {
    if (sReturnToRecRoom) {
        LoadLevelNoReturn(0x32, 4, 1, 0);
        gCurrentSublevel = 6;
        dScene_c::StartSceneFade(3, 0, 0x7fff);
    } else {
        dScene_c::StartSceneFade(1, 0, 0);
    }
}

/* Start the minigame menu scene; the argument says whether to return to the
   rec room afterwards. */
void StartMinigameMenu(u8 returnToRecRoom) {
    sReturnToRecRoom = returnToRecRoom;
    dScene_c::SetAndStopColorFader();
    dScene_c::StartSceneFade(5, 0, 0x7fff);
}

/* Set up VS mode: mark the game mode, initialise the player globals, start
   the scene fade, then reset the save data to its defaults. */
void PrepareVsMode(void) {
    gGameMode = 1;
    SetPlayerGlobals();
    dScene_c::StartSceneFade(3, 0, 0x7fff);
    SaveData::SetDefaultValues(&gSaveBlock.file);
}

extern "C" void func_0202ae74(void) {
    StartFile(1, 0);
}

/* Start a single-player file: clear the game mode, load the level, set the
   player globals, copy the current character to gPlayerHatCharacters, one player,
   clear the star/level flags, then start the scene fade. */
extern "C" void StartFile(s8 levelID, u8 entranceID) {
    gGameMode = 0;
    LoadLevelNoReturn(levelID, entranceID, 1, 0);
    SetPlayerGlobals();
    gPlayerHatCharacters[0] = gSaveBlock.file.mCharacter;
    SetNumPlayers(1);
    gLastCourseSublevel = 6;
    gCollectedStarId = 0;
    dScene_c::StartSceneFade(3, 0, 0x7fff);
}

int StartWithFarCamera(void) {
    return (sLevelInfo->cameraFlags & 1) != 0;
}

unsigned char GetStarCameraSetting(int idx) {
    return (gStarCameraSettings >> (idx * 4)) & 0xf;
}

int GetMinimapScale(int idx) {
    if (idx >= 0) {
        if (idx < sNumMinimapScaleObjs)
            return sMinimapScaleObjs[idx];
    }
    return 0xa00;
}

/* The six table setters below each store a pointer and its count. Each is
   called by one LevelObjects loader with that object type's table:
   LoadMinimapScaleObjects, LoadMinimapTileObjects, LoadFogObjects,
   LoadTeleportDestObjects, LoadViewObjects and LoadEntranceObjects.
   InitResources zeroes every count but the entrances' before the level's
   objects load. */
void SetMinimapScaleObjs(short *table, int count) {
    sMinimapScaleObjs = table;
    sNumMinimapScaleObjs = count;
}

/* The minimap for an actor: its area's height bands, read at the actor's
   height, or the level's own map when the area has none. */
int GetMinimapID(dActor_c *actor, int arg) {
    int idx = actor->mAreaId;
    StageArea *areas;
    int val;
    struct MinimapChangeNode *node;
    if (idx < 0)
        idx = gCurrentAreaId;
    areas = sAreas;
    if (areas != 0) {
        node = (MinimapChangeNode *)areas[idx].mBlockList;
        if (node != 0) {
            val = actor->mPos.y;
            while (node != 0) {
                int d = val - node->height;
                if (d > 0) {
                    if (arg >= 0 && d < 0xc8000)
                        return arg;
                    break;
                }
                node = node->next;
            }
            if (node != 0)
                return node->minimapId;
        }
    }
    return sLevelInfo->entries[idx].minimapId;
}

void SetMinimapTileObjs(u16 *table, int count) {
    gMinimapTileObjs = table;
    gNumMinimapTileObjs = count;
}

void SetFogObjs(char *table, int count) {
    sFogObjs = table;
    sNumFogObjs = count;
}

/* The level's teleport destinations, eight bytes apart. */
struct ObjTeleport {
    int a;
    int b;
};
struct ObjTeleport *GetTeleportDestObj(int i) {
    return (ObjTeleport *)sTeleportDestObjs + i;
}

void SetTeleportDestObjs(void *table, int count) {
    sTeleportDestObjs = table;
    sNumTeleportDestObjs = count;
}

/* The level's camera view records, 0xe bytes apart. */
struct ViewObj {
    unsigned char d[0xe];
};
struct ViewObj *GetViewObj(int idx) {
    return &((ViewObj *)sViewObjs)[idx];
}

void SetViewObjs(void *table, int count) {
    sViewObjs = table;
    gNumViewObjs = count;
}

void LVL_Overlay::StandardEntry::SetEntranceObjs(int count) {
    sEntranceObjs = this;
    sNumEntranceObjs = count;
}

/* Ask the level record which skybox to use and, if there is one, allocate a
 * dExtSimpleModel_c, construct it and load the file for that ID. mSkyboxModel is typed in
 * include/dScStage_c.h because of this store and the virtual destroy in
 * CleanupResources.
 */
void dScStage_c::LoadSkybox() {
    u32 skyboxID = GetSkyboxID();
    if (!skyboxID)
        return;
    mSkyboxModel = new dExtSimpleModel_c;
    u16 fileID = data_02075620[skyboxID - 1];
    mSkyboxModel->LoadAndSetFile(fileID, 0, 2);
}

struct Inner {
    char pad[0x30];
    u16 count;
    u8 *ids;
    char pad38[0x8];
};

struct Component {
    char pad[0x24];
    u32 flags;
    char pad28[0x8];
};

/* Local view of the real ModelComponents (include/dExtModel_c.h): `sub` is that
   type's `modelFile` (offset 0x0); `components` is its `materials` (offset
   0x4, 0x30-byte records). */
struct LocalModelComponents {
    void *sub;             // offset 0x0 -> *(sub+8) is Inner*
    Component *components; // offset 0x4
};

void dScStage_c::RenderModelTransparent() {
    ModelComponents *components = &mModel.data;
    BMD_Bone *bone = components->modelFile->bones;
    StageArea *area = mAreas;
    int areaIndex;
    for (areaIndex = 0; areaIndex < sLevelInfo->count; areaIndex++, area++, bone++) {
        if (area->mShowing != 0) {
            u8 *materialIds = bone->materialIds;
            u16 materialIndex;
            for (materialIndex = 0; materialIndex < bone->numMaterials; materialIndex++) {
                BMD_Material *material = &components->materials[*materialIds];
                if ((material->flags & 0x1f0000) != 0x1f0000)
                    material->flags &= ~0x80000000;
                else
                    material->flags |= 0x80000000;
                materialIds++;
            }
        }
    }
    mModel.Render(&data_020755d4);
}

void dScStage_c::RenderModel() {
    ModelComponents *components = &mModel.data;
    BMD_Bone *bone = components->modelFile->bones;
    StageArea *area = mAreas;
    int areaIndex;

    for (areaIndex = 0; areaIndex < sLevelInfo->count; areaIndex++) {
        u8 showing = area->mShowing;
        u8 *materialIds = bone->materialIds;

        if (showing != 0) {
            u16 materialIndex;
            for (materialIndex = 0; materialIndex < bone->numMaterials; materialIndex++) {
                u8 materialId = *materialIds;
                BMD_Material *material = &components->materials[materialId];
                materialIds++;
                u32 flagsTest = material->flags;
                if ((flagsTest & 0x1f0000) == 0x1f0000) {
                    u32 *flags = &material->flags;
                    *flags &= ~0x80000000;
                } else {
                    u32 *flags = &material->flags;
                    *flags |= 0x80000000;
                }
            }
            if (area->mTransformer != 0)
                area->mTransformer->Update(mModel.data);
        } else {
            u16 materialIndex;
            for (materialIndex = 0; materialIndex < bone->numMaterials; materialIndex++) {
                u8 materialId = *materialIds;
                BMD_Material *material = &components->materials[materialId];
                material->flags |= 0x80000000;
                materialIds++;
            }
        }

        area++;
        bone++;
    }

    mModel.Render(&data_020755d4);
}

/* Copy each material's texture/palette parameters from the level model's
   material of the same texture and palette names; returns 0 if any material
   found no partner. The level model's pair is the one LoadModel leaves in
   sLevelModelData. */
struct Tex {
    char *name;
    char pad[0x10];
}; /* stride 0x14 */
struct Pal {
    char *name;
    char pad[0xc];
}; /* stride 0x10 */

struct TexPalEntry {
    u32 texIdx;      /* 0x00 */
    u32 palIdx;      /* 0x04 */
    char pad1[0x14]; /* 0x08 */
    u32 f1c;         /* 0x1c */
    u32 f20;         /* 0x20 */
    char pad2[0xc];  /* 0x24 */
}; /* 0x30 */

struct TexPalModel {
    char pad0[0x18];
    struct Tex *texArr; /* 0x18 */
    char pad1[4];       /* 0x1c */
    struct Pal *palArr; /* 0x20 */
    u32 count;          /* 0x24 */
};

struct Arg {
    struct TexPalModel *model;   /* 0x00 */
    struct TexPalEntry *entries; /* 0x04 */
};

extern "C" int CopyTexPalFromLevelModel(void *p) {
    struct Arg *arg = (struct Arg *)p;
    struct Arg *level = (struct Arg *)sLevelModelData;
    int ret = 1;
    struct TexPalEntry *sbase = level->entries;
    struct TexPalModel *a = arg->model;
    struct Tex *atex = a->texArr;
    struct TexPalModel *sm = level->model;
    struct Tex *mtex = sm->texArr;
    struct Pal *mpal = sm->palArr;
    struct Pal *apal = a->palArr;
    struct TexPalEntry *e = arg->entries;
    u32 i;

    for (i = 0; i < a->count; i++) {
        char *texName = atex[e->texIdx].name;
        char *palName = apal[e->palIdx].name;
        struct TexPalEntry *s = sbase;
        int found = 0;
        u32 j;
        for (j = 0; j < sm->count; j++) {
            if (strcmp(texName, mtex[s->texIdx].name) == 0 &&
                strcmp(palName, mpal[s->palIdx].name) == 0) {
                e->f1c = s->f1c;
                e->f20 = s->f20;
                found = 1;
            }
            s++;
        }
        if (!found)
            ret = 0;
        e++;
    }
    return ret;
}

void dScStage_c::LoadTextureTransformers() {
    struct LevelTexAnim *entry = sLevelInfo->entries;
    StageArea *area = mAreas;
    BMD_File *modelFile = mModel.data.modelFile;
    int areaIndex;
    for (areaIndex = 0; areaIndex < sLevelInfo->count; areaIndex++) {
        if (entry->bta) {
            dExtAnmTexSRT_c::Prepare(*modelFile, *entry->bta);
            area->mTransformer = new dExtAnmTexSRT_c;
            area->mTransformer->SetFile(*entry->bta, 0, 0x1000, 0);
        }
        entry++;
        area++;
    }
}

void dScStage_c::LoadModel() {
    mModel.LoadAndSetFile(sLevelInfo->modelFile, 1, -1);
    BMD_File *modelFile;
    unsigned int materialCount;
    BMD_Material *material;
    unsigned int materialIndex;
    ModelComponents *components;

    components = &mModel.data;
    modelFile = components->modelFile;
    material = components->materials;
    materialCount = modelFile->numMaterials;
    materialIndex = 0;
    while (materialIndex < materialCount) {
        unsigned int flags = material->flags;
        materialIndex++;
        if ((flags & 0x1f0000) != 0x1f0000) {
            material->flags = (flags & ~0x3f000000) | 0x13000000;
        }
        material++;
    }
    sLevelModelData = (int)components;
}

void dScStage_c::RenderFog() {
    Fog *fog = 0;
    if (gCurrentSublevel == 5)
        fog = daMugenBGM_c::GetActiveFog();
    if (fog == 0) {
        dCamera_c *camera = gCamera;
        fog = mFog;
        if (camera->IsUnderwater())
            fog++;
    }
    G3X_SetFog(fog->mEnabled, 0, fog->mShift, fog->mOffset);
    G3X_SetFogColor(fog->mColor, 31);
    G3X_SetFogTable(fog);
}

/* dScStage_c::LoadFog. Lays down two default ramps -- a shallow one in mFog[0] and
   a steeper one in mFog[1] -- then lets the level's own fog records, if it has
   any, overwrite them through Fog::Init. */
void dScStage_c::LoadFog() {
    unsigned char normalDensity = 0;
    unsigned char underwaterDensity = 0x28;
    int densityIndex;
    for (densityIndex = 0; densityIndex < 32; densityIndex++) {
        mFog[0].mDensity[densityIndex] = normalDensity;
        mFog[1].mDensity[densityIndex] = underwaterDensity;
        normalDensity += 4;
        underwaterDensity += 2;
    }
    mFog[0].mEnabled = 0;
    mFog[1].mEnabled = 1;
    mFog[1].mShift = 6;
    mFog[1].mOffset = 0;
    mFog[1].mColor = 0x6000;
    if (sNumFogObjs == 0) {
        return;
    }
    {
        FogObjEntry *fogRecord = (FogObjEntry *)sFogObjs;
        Fog *fog = mFog;
        int fogIndex;
        for (fogIndex = 0; fogIndex < sNumFogObjs; fogIndex++) {
            if (fogRecord->enabled != 1) {
                fog->mEnabled = 0;
            } else {
                unsigned short color = ((fogRecord->red >> 3) | ((fogRecord->green >> 3) << 5)) |
                                       ((fogRecord->blue >> 3) << 10);
                fog->Init(color, fogRecord->nearv, fogRecord->farv);
            }
            fogRecord++;
            fog++;
        }
    }
}

/* Static: five globals, no object. */
int dScStage_c::CanPause() {
    if (!IsVsMode())
        return 1;
    if (data_0209fc68 != 0)
        return 0;
    if (gVsCountdown != 0 || (gVsTimerTickTimer == 0 && gVsTimeUp != 0))
        return 0;
    return 1;
}

/* dScStage_c::OnPendingDestroy() at 0x0202b8a0
 * fBase_c vtable slot 12 (0x30), called when the dScStage_c scene is marked for
 * destruction, before CleanupResources(). dScStage_c overrides it with an empty body
 * -- no teardown work needed at this point.
 * `this` is dScStage_c* (dScStage_c derives from dScene_c <- dBase_c <- fBase_c).
 */

void dScStage_c::OnPendingDestroy() {
}

void func_020391f0(void);
extern "C" void func_0203083c(void);
void CapIconMgr_Update(void);
int dScStage_c::Render() {
    if (((gVsExitScreenActive | (gGamePaused | gLevelClearActive)) & 0xff) == 0) {
        StageArea *area = mAreas;
        int areaIndex;
        for (areaIndex = 0; areaIndex < sLevelInfo->count; areaIndex++, area++) {
            if (area->mShowing != 0 && area->mTransformer != 0)
                area->mTransformer->Advance();
        }
        mParticle.Update();
    }
    func_020391f0();
    RenderFog();
    {
        dExtSimpleModel_c *skybox = mSkyboxModel;
        if (skybox != 0) {
            Matrix4x3 *transform = &skybox->mat4x3;
            Vector3 *cameraPosition = &gCamera->pos;
            transform->t.x = cameraPosition->x >> 3;
            transform->t.y = cameraPosition->y >> 3;
            transform->t.z = cameraPosition->z >> 3;
            mSkyboxModel->Render(0);
        }
    }
    RenderModel();
    dExtShadowModel_c::RenderAll();
    RenderModelTransparent();
    {
        if (IsVsMode()) {
            if (data_0209fc9c == 0 && gGamePaused == 0) {
                RenderVsModeCountdown();
                RenderVsModeNewStar();
                if (gVsExitScreenActive != 0 && sVsExitScreenStep != 2)
                    RenderBouncingArrows();
            }
            func_0203083c();
        }
    }
    dCc_c::Process();
    CapIconMgr_Update();
    {
        int positionXor = 0;
        int wingBits = 0;
        int playerIndex = 0;
        int playerCount = gNumPlayers;
        for (; playerIndex < playerCount; playerIndex++) {
            daPly_c *player = gPlayers[playerIndex];
            if (player != 0) {
                u8 hasWings = player->mHasWings;
                Vector3 *position = &player->mPos;
                positionXor ^= (u8)(position->z ^ (position->x ^ position->y));
                wingBits |= (u8)((hasWings & 1) << playerIndex);
            }
        }
        /* The link's desync check (LinkSettings.h). Both indices are
           the same byte on the cartridge, so the wing bits overwrite the
           position XOR before it is ever sent. */
        SetLinkByte(LINK_BYTE_SYNC_POSITION, positionXor);
        SetLinkByte(LINK_BYTE_SYNC_WINGS, wingBits);
    }
    if (gGamePaused != 0) {
        PS_Render();
    } else if (gLevelClearActive != 0 && gLevelClearStep != 0) {
        int coinCounterY = (SublevelToLevel(gLastCourseSublevel) < 0xf) ? 128 : 112;
        if (sLevelClearNewRecord != 0)
            coinCounterY += 16;
        OAM::Render(0, &OAM::COIN, 104, coinCounterY, -1, -1, 0);
        OAM::Render(0, &OAM::TIMES, 120, coinCounterY + 8, -1, -1, 0);
        RenderNumber(sLevelClearCoinCount, 128, coinCounterY, 1, 8);
    }
    LC_Render();
    return 1;
}

void UpdateOpenMessageVS();
void Sound_PauseMusicAndStopEffects();
void OpenMessageVS(int a);
extern "C" {
void func_020199a4();
void func_02019a58();
void func_02030a78();
}

/* State 6 is written by the wireless teardown path. */
static inline int HasConnectionError() {
    return data_0209fc68 == 6;
}

static inline u32 MaskOff(u32 x, u32 m) {
    return x & ~m;
}

int dScStage_c::Behavior() {
    gActorUpdateMask = gNextActorUpdateMask;
    CheckCameraInput();
    CheckInput();
    if (sPauseInputLockout != 0)
        sPauseInputLockout -= 1;
    if (gGamePaused == 2 && sMenuWaitTimer == 0)
        PS_Cleanup();
    KuppaScript::Process();
    if (gSceneFader->IsAtStart() == 0) {
        dExtShadowModel_c::CleanAll();
        return 1;
    }
    {
        if (!IsVsMode()) {
            UpdateMessage();
        } else {
            u8 c9c = data_0209fc9c;
            if (c9c != 0) {
                Message::UpdateOpenMessageVS();
                if (data_0209fcc8 >= 7u)
                    func_020199a4();
                return 1;
            }
            if (data_0209fc68 != 0) {
                if (HasConnectionError()) {
                    if (c9c == 0) {
                        func_02019a58();
                        func_02012790(0x123);
                        Sound_PauseMusicAndStopEffects();
                        func_02030a78();
                        Message::OpenMessageVS(0x13);
                    }
                    return 1;
                }
            }
            {
                int cnt = 0;
                int i;
                for (i = 0; i < 4; i++) {
                    daPly_c *p = gPlayers[i];
                    if (p != 0) {
                        if (IsLevelEntryDone(p) == 1)
                            cnt++;
                    }
                }
                if (cnt >= data_0209fc50) {
                    if (sVsCountdownTimer == 40 && gVsCountdown == 3)
                        func_02012790(0x2b);
                    if (gGamePaused == 0) {
                        if (sVsCountdownTimer != 0 || gVsCountdown != 0) {
                            sVsCountdownTimer -= gFrameStep;
                            if (sVsCountdownTimer == 0 && gVsCountdown != 0) {
                                gVsCountdown -= 1;
                                sVsCountdownTimer = 40;
                                if (gVsCountdown != 0) {
                                    func_02012790(0x2b);
                                } else {
                                    func_02012790(0x2a);
                                    Sound::LoadAndSetMusic_Layer1(0x4d);
                                }
                            }
                        }
                    }
                }
            }
            if (gVsTimerTickTimer == 0 && gVsTimeUp != 0) {
                if (data_0209fc68 == 0) {
                    if (gNextSublevel < 0 && gTransitionFader == 0) {
                        if (gVsExitScreenActive == 0 && sVsExitScreenStep == 0)
                            VE_Init();
                        else
                            VE_Update();
                    }
                } else {
                    dScene_c::StartSceneFade(7, 0, 0);
                    data_02092778 = 1;
                    gTransitionFader = 0;
                }
                Sound::StopLoadedMusic_Layer1(60);
            }
        }
    }
    if (gNextSublevel >= 0) {
        int lvl = SublevelToLevel(gNextSublevel);
        int lvl2 = SublevelToLevel(gCurrentSublevel);
        if (!IsCastleFallCutsceneRunning() && lvl <= 0xe && lvl != lvl2 &&
            gCheckpointSublevel < 0 && (gNextSublevel != 0xc || sNextEntranceId != 4)) {
            dScene_c::SetSceneToSpawn(4, 0);
        } else {
            dScene_c::SetSceneToSpawn(3, 0);
        }
        if ((IsLevelInsideCastle(gCurrentSublevel) == 0 ||
             IsLevelInsideCastle(gNextSublevel) == 0) &&
            (IsLevelTinyHugeIslandOutside(gCurrentSublevel) == 0 ||
             IsLevelTinyHugeIslandOutside(gNextSublevel) == 0)) {
            if (!IsCastleFallCutsceneRunning())
                Sound::StopLoadedMusic_Layer1(60);
        }
    } else if (gLevelClearActive != 0) {
        LC_Update();
    } else if (gGamePaused != 0) {
        PS_Update();
    } else {
        u32 pi = gActivePlayerSlot;
        u16 h1 = gButtonInputs[pi].held;
        if ((((h1 & 0x200) == 0 && (h1 & 0x100) == 0) || (gButtonInputs[pi].pressed & 8) == 0) &&
            data_0209d660 == 0 && gTransitionFader == 0 && CanPause() != 0 &&
            IsPauseDisabled() == 0 &&
            (u8)(gVsExitScreenActive | (gGamePaused | gLevelClearActive)) == 0 &&
            MaskOff(gNextActorUpdateMask, 0) == 0) {
            int isVsMode = IsVsMode();
            if ((isVsMode && data_0209fc68 == 0) ||
                (gSaveBlock.file.flags2 & FILE_FLAGS2_INTRO_DONE)) {
                if (!IsCastleFallCutsceneRunning()) {
                    if (!IsKuppaScriptRunning()) {
                        if (sPauseInputLockout == 0) {
                            u32 pj = gActivePlayerSlot;
                            int h2 = gButtonInputs[pj].pressed;
                            int t8 = h2 & 8;
                            if ((t8 != 0 && (gButtonInputs[pj].held & 4) == 0) ||
                                (!isVsMode && t8 == 0 && (h2 & 4) != 0)) {
                                gGamePaused = 1;
                                func_02012790(2);
                                if (gRaceTimer.mIsRunning != 0) {
                                    gRaceTimer.StopTimer();
                                    sPausedDuringTimer = 1;
                                }
                                if (gButtonInputs[gActivePlayerSlot].held & 4)
                                    sPausedWithSelect = 1;
                                else
                                    sPausedWithSelect = 0;
                                PS_Init();
                                PS_Update();
                            }
                        }
                    }
                }
            }
        }
    }
    if ((u8)(gVsExitScreenActive | (gGamePaused | gLevelClearActive)) == 0) {
        if ((gNextActorUpdateMask & ~0x20000000) == 0)
            dExtShadowModel_c::CleanAll();
    }
    return 1;
}

void dScStage_c::CheckInput() {
    if (!IsVsMode()) {
        if (IsCastleFallCutsceneRunning() || !(gSaveBlock.file.flags2 & FILE_FLAGS2_INTRO_DONE) ||
            (data_0209d660 == 0 && IsKuppaScriptRunning())) {
            {
                ControllerInput *control = data_0209f498;
                int playerIndex;
                for (playerIndex = 0; playerIndex < 4; playerIndex++) {
                    control->touching = 0;
                    control->delay = 0;
                    control->cnt = 0;
                    control->mag = 0;
                    control->nx = 0;
                    control->ny = 0;
                    control->ang = 0;
                    control->held = 0;
                    control->pressed = 0;
                    control++;
                }
            }
            return;
        }
    }
    ControllerInput *control = data_0209f498;
    int playerIndex = 0;
    int playerCount = gNumPlayers;
    int touchX;
    int touchY;
    u8 *playerInputState;
    if (playerCount <= 0)
        return;
    playerInputState = gCameraPressState;
    do {
        u32 held = gButtonInputs[playerIndex].held;
        u32 pressed = gButtonInputs[playerIndex].pressed;
        u8 touched = gTouchInfo[playerIndex].held;
        if ((touched != 0 && data_0209d660 != 0) || (*playerInputState != 1 && touched != 0)) {
            control->touching = 1;
            DecIfAbove0_Byte(&control->cnt);
            {
                int touchStarted =
                    (gTouchInfo[playerIndex].held != 0 && gTouchInfo[playerIndex].edge != 0);
                if (touchStarted != false) {
                    if (control->cnt != 0) {
                        int originY = gTouchInfo[playerIndex].y - control->dy;
                        int originX = gTouchInfo[playerIndex].x - control->dx;
                        if (originX < 0)
                            originX = 0;
                        else if (originX > 255)
                            originX = 255;
                        if (originY < 0)
                            originY = 0;
                        else if (originY > 191)
                            originY = 191;
                        control->tx = originX;
                        control->ty = originY;
                    } else {
                        control->delay = 5;
                    }
                }
            }
            if (DecIfAbove0_Byte(&control->delay) != 0) {
                control->tx = gTouchInfo[playerIndex].x;
                control->ty = gTouchInfo[playerIndex].y;
                control->mag = 0;
                control->nx = 0;
                control->ny = 0;
                control->ang = 0;
            } else {
                int deltaX;
                int deltaY;
                int distance;
                int maxDistance;
                touchX = gTouchInfo[playerIndex].x;
                touchY = gTouchInfo[playerIndex].y;
                deltaX = touchX - control->tx;
                deltaY = touchY - control->ty;
                control->dx = deltaX;
                control->dy = deltaY;
                {
                    s64 distanceSquared = (s64)deltaX * deltaX;
                    distanceSquared += (s64)deltaY * deltaY;
                    distance = cstd::sqrt(distanceSquared);
                }
                if (control->mode == 2)
                    maxDistance = 0x30;
                else
                    maxDistance = 0x24;
                if (distance > maxDistance) {
                    int scale = FX_Div(maxDistance, distance);
                    deltaX = FX_MUL(deltaX, scale);
                    control->tx = touchX - deltaX;
                    deltaY = FX_MUL(deltaY, scale);
                    control->ty = touchY - deltaY;
                    distance = maxDistance;
                } else if (distance < 4) {
                    distance = 0;
                }
                control->mag = (distance << 12) / maxDistance;
                control->nx = (deltaX << 12) / maxDistance;
                control->ny = (deltaY << 12) / maxDistance;
                control->ang = cstd::atan2(deltaX, deltaY);
            }
        } else {
            int touchEnded;
            int directionButtons;
            touchEnded = (touched == 0 && gTouchInfo[playerIndex].edge != 0);
            if (touchEnded != false)
                control->cnt = 5;
            DecIfAbove0_Byte(&control->cnt);
            control->touching = 0;
            directionButtons = 0;
            if (control->mode == 0)
                directionButtons = gButtonInputs[playerIndex].held & 0xf0;
            control->ang = data_020756b0[directionButtons >> 4];
            if (directionButtons != 0) {
                control->mag = 0x1000;
                control->nx = FX_SinIdx((u16)control->ang >> 4);
                control->ny = FX_CosIdx((u16)control->ang >> 4);
            } else {
                control->mag = 0;
                control->nx = 0;
                control->ny = 0;
            }
        }
        {
            if (!IsKuppaScriptRunning()) {
                u16 *buttonMap = data_0209214c[control->mode];
                u32 buttonIndex = 0;
                do {
                    if (held & 1)
                        control->held |= *buttonMap;
                    held >>= 1;
                    if (pressed & 1)
                        control->pressed |= *buttonMap;
                    pressed >>= 1;
                    buttonMap++;
                    buttonIndex++;
                } while (buttonIndex < 16);
                if (control->mode != 2 && (control->held & 0x300) == 0x300) {
                    control->held |= 0x4000;
                    if (control->pressed & 0x300) {
                        control->pressed |= 0x4000;
                    }
                }
            }
        }
        playerInputState++;
        playerIndex++;
        control++;
    } while (playerIndex < gNumPlayers);
}

/* Fills the density ramp from a near/far pair, then writes the fog registers.
   The ramp is walked with a running `p`, not `mDensity[i]`: MEASURED,
   the indexed spelling changes the function's size. */
void Fog::Init(unsigned short color, fx32 nearv, fx32 farv) {
    int dist;
    int step;
    int i;
    u8 *p;

    this->mEnabled = 1;
    dist = 0x28000 - (nearv << 4);
    this->mColor = color;
    this->mShift = 6;
    this->mOffset = 0;
    if (dist >= 0x80000)
        dist = 0x7ffff;
    step = (0x100000 - (farv << 4) - dist) >> 5;
    p = this->mDensity;
    for (i = 0; i < 32; i++) {
        if (dist <= 0) {
            *p = 0;
        } else if (dist > 0x80000) {
            *p = 0x7f;
        } else {
            *p = (dist >> 12);
        }
        p++;
        dist += step;
    }
}

void SetTouchScreenDelay(void) {
    ControllerInput *p = data_0209f498;
    int i;
    for (i = 0; i < gNumPlayers; i++) {
        p->delay = 5;
        p++;
    }
}

void ResetInput(void) {
    ControllerInput *p = data_0209f498;
    int i;
    for (i = 0; i < gNumPlayers; i++) {
        u8 mode;
        if (!IsVsMode())
            mode = p->mode;
        else
            mode = GetControllerMode(i);
        MI_CpuClear8(p, 0x18);
        p->mode = mode;
        p->delay = 5;
        p++;
    }
}

/* dScStage_c::CleanupResources() @ 0x0202c9a8 (arm9, size 0x264)
 * Releases the level file handles, tears down fader/mesh-collider/message
 * state and unloads the level overlays/archive. Returns 1.
 */
extern "C" {
void UnloadArchive(int);
}

/* Destroy through vtable slot 1 (D0). */
static inline void DestroyVirt(void **o) {
    if (o)
        ((void (*)(void *))((void **)o[0])[1])(o);
}

int dScStage_c::CleanupResources() {
    u32 fileIndex;

    for (fileIndex = 0; fileIndex < 12; fileIndex++)
        data_020756f0[fileIndex]->Release();

    {
        if (!IsCastleFallCutsceneRunning())
            Sound::ResetPlayerVoiceGroup();
    }
    KuppaScript::End();
    gGraphCallback = 0;

    {
        dExtSimpleModel_c *skybox = mSkyboxModel;
        if (skybox)
            delete skybox;
    }

    {
        StageArea *area = mAreas;
        int areaIndex;
        for (areaIndex = 0; areaIndex < sLevelInfo->count; areaIndex++, area++) {
            dExtAnmTexSRT_c *transformer = area->mTransformer;
            if (transformer)
                delete transformer;
            {
                MinimapChangeNode *block = (MinimapChangeNode *)area->mBlockList;
                while (block) {
                    MinimapChangeNode *next = block->next;
                    ::operator delete(block);
                    block = next;
                }
            }
        }
    }

    sLevelModelData = 0;
    sAreas = 0;
    dScene_c::SetAndStopColorFader();
    gTransitionFader = 0;
    delete[] sWipes;
    sWipes = 0;
    CleanCommonModelDataArr();
    mMeshCollider.Disable();
    dScStage_c::ResetMeshColliders();
    Deallocate(mMeshCollider.GetFile());
    UnloadLevelOverlays(gCurrentSublevel);
    if (gCurrentSublevel == 1)
        UnloadArchive(7);

    {
        int playerIndex;
        for (playerIndex = 0; playerIndex < 4; playerIndex++)
            gPlayers[playerIndex] = 0;
    }
    gCamera = 0;
    gGamePaused = 0;
    Message::ResetAllGlobals();

    {
        u8 mode = gGameMode;
        int resetSequenceCounts = 0;
        sSelectedMenuButton = 0;
        gLevelClearStep = 0;
        sMenuHighlightDelay = 0;
        sLevelClearNewRecord = 0;
        gLevelClearActive = 0;
        if (mode == 1)
            resetSequenceCounts = 1;
        if (resetSequenceCounts) {
            Sound::Player::SetPlayableSeqCount(2, 2);
            Sound::Player::SetPlayableSeqCount(3, 1);
        }
    }
    return 1;
}

// MATCHING. dScStage_c::InitResources @ 0x0202cc0c (arm9, size 0xa84), mwccarm 2004/b56.
//
// This function sat at a declared floor of 3-4 words for two campaigns. The residue was
// never an allocator preference: GetSoundGroupID takes TWO arguments and this file
// declared it with one. The callee (0x0202de24) reads r1 before it ever writes it --
// `cmp r1,#1`, `cmp r1,#4`, `cmp r1,#2` -- so the second argument is real, and
// GetSoundGroupID (later in this file) is defined as `(int group, int sub)`. A `bl` is
// byte-identical whether or not an argument is passed, so no byte gate, linkcheck or
// fdiff run could see the error.
//
// Passing gCurrentStarId (already loaded and compared at +0x514/+0x520) keeps that value
// live in r1 all the way to the call at +0x570. That blocks r1 for the `bank` web, so
// bank is coloured r2 (`mov r2,#0x36` at +0x524, `ldrb r2,[r1,r2]` at +0x580) and the
// join copy `mov r1,r2` at +0x584 becomes necessary -- all three residual words at once.
//
// The levers are coupled: the old draft's widening cast on the LoadGroupAndSetBank
// argument existed only to buy back the size the missing copy cost. With the copy
// restored it overshoots, so the plain spelling is the matching one.
//   (2-arg, plain) = MATCH   (2-arg, widened) = 1   (1-arg, plain) = 0xa80   (1-arg, widened) = 3
//
// The two pairs of stores below (gShowTouchScreenArrows/gVsExitScreenActive and
// gLevelClearStep/gLevelClearActive) are in ROM statement order.
// Swapping either pair is byte-identical -- the literal-pool words are relocations and
// therefore wildcards to the byte gate -- but sends each address to the wrong pool slot.
// match.py --strict-relocs is what distinguishes them; keep this order.
void ResetInput(void);
extern "C" int SublevelToLevel(int i);
extern "C" void Initialise3dGraphics(int arg);
extern "C" void InitialiseVramGlobals(void);
void ClearActiveMeshColliders(void);
int GetSoundGroupID(int level, int mode);
extern "C" void LoadDebugFont(void);
int IsLevelInsideCastle(int level);
int IsLevelTinyHugeIslandOutside(int level);
extern "C" int func_0203da3c(void);
extern "C" u32 func_0203dad4(void);
extern "C" {

void Enable3dEngines(void);
void UnloadArchive(int i);
void LoadTextNarcs(void);
int LoadArchive(int idx);
int func_020308a8(void);
void func_0203b9b4(int *p, int v);
}
void CapIconMgr_Reset(void);

int dScStage_c::InitResources() {

    if (mWaitingForLoad == 0) {
        if (IsVsMode()) {
            Sound::Player::SetPlayableSeqCount(2, 5);
            int sequenceCount = 3;
            Sound::Player::SetPlayableSeqCount(sequenceCount, sequenceCount);
        }
        dScene_c::Initialise3dGraphics();
        Enable3dEngines();
        gNumPlayers = data_0208a0e0;
        gLocalPlayerId = GetLocalPlayerId();
        ResetInput();
        gGamePaused = 0;

        int nextLevel = SublevelToLevel(gNextSublevel);
        int previousLevel = SublevelToLevel(gCurrentSublevel);
        u32 sublevelBit = ((u8)gNextSublevel + 0xDC) & 0xFF;
        int specialSublevel = 0;
        if (sublevelBit <= 0xD) {
            if ((1 << sublevelBit) & 0x2A15)
                specialSublevel = 1;
        }

        if (IsVsMode() || sReturnState == 2 || specialSublevel || nextLevel == 0x1D ||
            nextLevel != previousLevel) {
            int row = 0;
            sEventFlags = 0;
            do {
                int column = 0;
                do {
                    sActorDeathTable[row][column] = 0;
                    column += 1;
                } while (column < 16);
                row += 1;
            } while (row < 3);

            if ((s32)gNumPlayers > 0) {
                int count = gNumPlayers;
                int idx = 0;
                s8 *p1 = gNumRedCoins;
                s8 *vsStars = gNumStageStars;
                /* Sampled once, before the loop: IsVsMode() here, or IsGameMode(1)
                   tested inside the loop, is 12 bytes short or 12 long. */
                int vsModeCounters = IsGameMode(1);
                u8 loadMode = sReturnState;
                do {
                    if (vsModeCounters || (specialSublevel == 0 && loadMode != 1)) {
                        gNumCoins[idx] = 0;
                    }
                    *p1 = 0;
                    *vsStars = 0;
                    idx += 1;
                    p1 += 1;
                    vsStars += 1;
                } while (idx < count);
            }
        }

        gPrevReturnState = sReturnState;
        if (gPrevReturnState == 1) {
            gLastCourseSublevel = gCurrentSublevel;
            gCheckpointSublevel = -1;
        }

        s8 previousSublevel = gCurrentSublevel;
        gCurrentSublevel = gNextSublevel;
        gCurrentEntranceId = sNextEntranceId;
        gCurrentStarId = gNextStarId;
        gCurrentAreaId = -1;
        sAreas = mAreas;
        gWaterHeight = 0x80000000;
        data_0209f274 = 0;
        SublevelToLevel(gCurrentSublevel);

        s32 levelArchive = 0xBF;
        if (gCurrentSublevel == 0x33)
            levelArchive = 2;
        else if (gCurrentSublevel == 0x2B)
            levelArchive = 3;
        else if (gCurrentSublevel == 0x1D)
            levelArchive = 4;
        else if (gCurrentSublevel == 0x2A)
            levelArchive = 5;

        u32 archiveToUnload = 2;
        do {
            if (archiveToUnload != levelArchive) {
                UnloadArchive(archiveToUnload);
            }
            archiveToUnload += 1;
        } while (archiveToUnload <= 5);

        LoadTextNarcs();
        LoadArchive(0);
        if (gCurrentSublevel == 1) {
            mHeap::Heap_t *previousHeap = GAME_HEAP_PTR->SetDefault();
            LoadArchive(7);
            previousHeap->SetDefault();
        }
        if (levelArchive != 0xBF) {
            LoadArchive(levelArchive);
        }

        ::Initialise3dGraphics(0x1F);
        GX::DisableAllBanks();
        dScStage_c::SetVramBanks();

        GX_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_2D);
        GXS_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_2D);
        GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_3D);
        GXS_SetGraphicsMode(GX_BGMODE_3);
        GX_SetBGScrOffset(1);
        GX_SetPower(GX_POWER_ALL);
        GX_DispOn();
        GXS_DispOn();
        InitialiseVramGlobals();

        G2_SetBG1Priority(0);
        G2_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0xf800,
                         GX_BG_CHARBASE_0x1c000, GX_BG_EXTPLTT_01);
        G2_BG1Mosaic(false);
        gSubScreenLayers = 0x18;
        gVsTimeUp = 0;
        gGraphCallback = &sStageGraphCallback;
        gNextActorUpdateMask = 0;
        ClearActiveMeshColliders();
        KuppaScript::Reset();

        if (IsVsMode()) {
            gVsCountdown = 3;
            sVsCountdownTimer = 40;
            sVsNewStarTimer = 0;
        } else {
            gVsCountdown = 0;
            sVsCountdownTimer = 0;
        }

        {
            int i;
            for (i = 0; i < 12; i++) {
                STAR_MARKERS[i] = 0;
            }
        }
        {
            int i;
            for (i = 0; i < 9; i++) {
                gMapCapIconActors[i] = 0;
            }
        }
        CapIconMgr_Reset();
        {
            int i;
            for (i = 0; i < 8; i++) {
                gSpikeBombs[i] = 0;
            }
        }

        gNumViewObjs = 0;
        sNumTeleportDestObjs = 0;
        sNumFogObjs = 0;
        gNumMinimapTileObjs = 0;
        sNumMinimapScaleObjs = 0;
        gUnusedType13Objs = 0;
        gStarCameraSettings = 0x44444444;
        LoadLevelOverlays(gCurrentSublevel);

        if (!IsCastleFallCutsceneRunning()) {
            s8 sublevel = gCurrentSublevel;
            int soundGroup = 0;
            u8 bank = 0x36;
            if (gCurrentStarId == 2) {
                if (sublevel == 1 || sublevel == 0x33)
                    soundGroup = 0x2B;
                else if (sublevel == 0x1D)
                    soundGroup = 0x2E;
                else if (sublevel == 0x2A)
                    soundGroup = 0x2C;
                else if (sublevel == 0x2B)
                    soundGroup = 0x2D;
            }
            if (soundGroup == 0) {
                int idx = sublevel * 3;
                soundGroup = GetSoundGroupID(sublevel, gCurrentStarId);
                bank = data_02075769[idx];
            }
            Sound::LoadGroupAndSetBank(soundGroup, bank);
        }

        G2_SetBG0Priority(2);
        LoadGraphics2D(gGameMode == 1, gCurrentSublevel);

        {
            u32 i;
            for (i = 0; i < 12; i++) {
                dExtSimpleModel_c::LoadFile(*data_020756f0[i]);
            }
        }

        u16 *faderFileIds;
        if (IsVsMode() && levelArchive != 0xBF) {
            faderFileIds = data_02075600;
        } else if (gCurrentSublevel == 5) {
            faderFileIds = data_020755f0;
        } else {
            faderFileIds = data_020755e0;
        }

        sWipes = new dFdWipe_c[7];
        int faderIndex = 0;
        int faderOffset = 0;
        do {
            ((dFdWipe_c *)((char *)sWipes + faderOffset))->LoadAndSetFile(faderFileIds[faderIndex]);
            faderIndex += 1;
            faderOffset += 0x60;
        } while (faderIndex < 7);

        sLevelInfo = data_02092208[gCurrentSublevel];
        LoadModel();
        gFrameStep = 2;
        LVL_Overlay *level = (LVL_Overlay *)sLevelInfo;
        dScStage_c::LoadClsnAndObjects(*level, gCurrentEntranceId, mMeshCollider);

        if (!IsVsMode()) {
            if (!IsKuppaScriptRunning()) {
                if (!IsLevelInsideCastle(gCurrentSublevel) ||
                    !IsLevelInsideCastle(previousSublevel)) {
                    if (!IsLevelTinyHugeIslandOutside(gCurrentSublevel) ||
                        !IsLevelTinyHugeIslandOutside(previousSublevel)) {
                        if (gCurrentSublevel != 2 || (gSaveBlock.file.flags2 & 0x200)) {
                            Sound::LoadAndSetMusic_Layer1(data_0207576a[gCurrentSublevel * 3]);
                            u8 localPlayer = gLocalPlayerId;
                            if (gPlayers[localPlayer]->mHasWings != 0) {
                                Sound::SetMusic(localPlayer, 0x33);
                            }
                        }
                    }
                }
            }
        }

        if (func_0203da3c() != 2 && levelArchive != 0xBF) {
            UnloadArchive(levelArchive);
        }
        LoadDebugFont();
        LoadFog();
        LoadTextureTransformers();
        LoadSkybox();
        data_0209cef0 = 1;
        mParticle.Initialise();

        u8 f2fc = gPrevReturnState;
        gVsExitScreenActive = 0;
        sVsExitScreenStep = 0;
        gShowTouchScreenArrows = 0;
        sPauseInputLockout = 0;
        if (f2fc != 1) {
            gLevelClearActive = 0;
            gLevelClearStep = 0;
        }
        gMainScreenLayers = DISPLAY_LAYER_BG0 | DISPLAY_LAYER_OBJ;

        GX_SetVisiblePlane(DISPLAY_LAYER_BG0 | DISPLAY_LAYER_OBJ);
        if (!IsCastleFallCutsceneRunning()) {
            GXS_SetVisiblePlane(gSubScreenLayers);
        }
        dCc_c::listHead = 0;
        dExtShadowModel_c::CleanAll();
        gNextSublevel = -1;

        if (data_0209fc68 != 0) {
            mWaitingForLoad = 1;
        }
    }

    if (mWaitingForLoad != 0) {
        if (func_020308a8() == 0)
            return -1;
    }

    data_02092778 = 0;
    func_0203b9b4(&data_0209e650.value, func_0203dad4());
    gNumVsStarsCollected = 0;
    u32 idx = func_0203dad4() % 6;
    gVsStarSpawnOrder = (u8 *)VS_STAR_SPAWN_ORDERS[idx];

    return 1;
}

/* Runtime asset handles resolved through the overlay 0 file table. */
enum ZN10dScStage_c14LoadGraphics2DEbi_AssetId {
    ASSET_D_2D_FRAMEWORK_PAGE_NSC_BIN = 0x022f,
    ASSET_D_2D_FRAMEWORK_SELECT_PAUSE_NSC_BIN = 0x0230,
    ASSET_D_2D_OP_BG_CL01_NCG_BIN = 0x0239,
    ASSET_D_2D_OP_BG_CL01_NSC_BIN = 0x023a,
    ASSET_D_2D_OP_BG_CL02_NSC_BIN = 0x023b,
    ASSET_D_2D_OP_BG_CL_NCL_BIN = 0x023c,
    ASSET_D_2D_OP_OBJ_CL_NCG_BIN = 0x023d,
    ASSET_D_2D_OP_OBJ_CL_NCL_BIN = 0x023e,
    ASSET_D_2D_UPR_TOUCH_TO_SELECT_NSC_BIN = 0x025c
};

extern "C" void LoadFont(u8 arg);
extern "C" int GetOwnerLanguage(void);
void LoadControllerModeText(int a);
void LoadFont3D(void);
extern "C" {
void SetBg0Offset(int a, int b);
u32 LoadCompressedFileAt(int fileID, void *target);
int LoadFileAt(int handle, void *dest);
void SetSubBg0Offset(int a, int b);
void SetSubBg1Offset(int a, int b);
void SetSubBg2Offset(int a, int b);
}

void dScStage_c::LoadGraphics2D(bool vsMode, int sublevel) {
    char *screenMap;
    char *subBg2Screen;

    G2_SetBG3Priority(0);
    G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x8800,
                         GX_BG_CHARBASE_0x00000);
    G2_BG3Mosaic(0);
    SetBg0Offset(0, 0);

    G2_SetBG2Priority(1);
    G2_BG2Mosaic(0);
    G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x6800,
                         GX_BG_CHARBASE_0x10000);

    if (vsMode == 0) {
        LoadFont(0);
        if (GetOwnerLanguage() == 5) {
            LoadCompressedFileAt(0xb00f, G2_GetBG2CharPtr());
        } else if (GetOwnerLanguage() == 4) {
            LoadCompressedFileAt(0xac0f, G2_GetBG2CharPtr());
        } else if (GetOwnerLanguage() == 3) {
            LoadCompressedFileAt(0xa80f, G2_GetBG2CharPtr());
        } else if (GetOwnerLanguage() == 2) {
            LoadCompressedFileAt(0xa40f, G2_GetBG2CharPtr());
        } else {
            LoadCompressedFileAt(0xa00f, G2_GetBG2CharPtr());
        }
        LoadFileAt(0x980b, (void *)HW_BG_PLTT);
        screenMap = (char *)G2_GetBG2ScrPtr();
        LoadCompressedFileAt(0x9808, screenMap);
        LoadCompressedFileAt(0x9809, screenMap + 0x800);
        LoadCompressedFileAt(0x980a, screenMap + 0x1000);
        LoadControllerModeText(0x280);
    } else {
        LoadFont3D();
    }

    if (IsGameMode(0) && (gSaveBlock.file.flags2 & FILE_FLAGS2_INTRO_DONE) == 0 &&
        !IsKuppaScriptRunning()) {
        G2S_SetBG0Priority(0);
        G2S_BG0Mosaic(0);
        G2S_SetBG0Control(GX_BG_SCRSIZE_TEXT_512x512, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x8000,
                          GX_BG_CHARBASE_0x00000, GX_BG_EXTPLTT_01);
        G2S_SetBG1Priority(0);
        G2S_BG1Mosaic(0);
        G2S_SetBG1Control(GX_BG_SCRSIZE_TEXT_512x512, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0xa000,
                          GX_BG_CHARBASE_0x00000, GX_BG_EXTPLTT_01);
        G2S_SetBG1Priority(0);
        G2S_BG1Mosaic(0);
        G2S_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0xc000,
                              GX_BG_CHARBASE_0x00000);

        LoadCompressedFileAt(ASSET_D_2D_OP_BG_CL01_NCG_BIN, G2S_GetBG0CharPtr());
        LoadFileAt(ASSET_D_2D_OP_BG_CL_NCL_BIN, (void *)HW_DB_BG_PLTT);
        LoadCompressedFileAt(ASSET_D_2D_OP_BG_CL02_NSC_BIN, G2S_GetBG0ScrPtr());
        LoadCompressedFileAt(ASSET_D_2D_OP_BG_CL01_NSC_BIN, G2S_GetBG1ScrPtr());
        LoadCompressedFileAt(ASSET_D_2D_OP_OBJ_CL_NCG_BIN, G2S_GetOBJCharPtr());
        LoadFileAt(ASSET_D_2D_OP_OBJ_CL_NCL_BIN, (void *)HW_DB_OBJ_PLTT);
        MI_CpuFill16(G2S_GetBG2ScrPtr(), 0x10d0, 0x800);
        gSubScreenLayers = 0x17;
        SetSubBg0Offset(0, 0);
        SetSubBg1Offset(0, 0);
        SetSubBg2Offset(0, 0);
        return;
    }

    G2S_SetBG0Priority(0);
    G2S_BG0Mosaic(0);
    G2S_SetBG0Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x9000,
                      GX_BG_CHARBASE_0x00000, GX_BG_EXTPLTT_01);
    G2S_SetBG1Priority(0);
    G2S_BG1Mosaic(0);
    G2S_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x6000,
                      GX_BG_CHARBASE_0x00000, GX_BG_EXTPLTT_01);
    G2S_SetBG2Priority(2);
    G2S_BG2Mosaic(0);
    G2S_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x9800,
                          GX_BG_CHARBASE_0x00000);

    if (GetOwnerLanguage() == 5) {
        LoadCompressedFileAt(0xb00d, G2S_GetBG0CharPtr());
    } else if (GetOwnerLanguage() == 4) {
        LoadCompressedFileAt(0xac0d, G2S_GetBG0CharPtr());
    } else if (GetOwnerLanguage() == 3) {
        LoadCompressedFileAt(0xa80d, G2S_GetBG0CharPtr());
    } else if (GetOwnerLanguage() == 2) {
        LoadCompressedFileAt(0xa40d, G2S_GetBG0CharPtr());
    } else {
        LoadCompressedFileAt(0xa00d, G2S_GetBG0CharPtr());
    }

    LoadFileAt(0x9807, (void *)HW_DB_BG_PLTT);
    screenMap = (char *)G2S_GetBG1ScrPtr();
    LoadCompressedFileAt(0x9804, screenMap + 0x800);
    LoadCompressedFileAt(0x9803, screenMap + 0x1000);

    if (GetOwnerLanguage() == 5) {
        LoadCompressedFileAt(0xb009, screenMap + 0x1800);
        LoadCompressedFileAt(0xb00b, screenMap + 0x2000);
    } else if (GetOwnerLanguage() == 4) {
        LoadCompressedFileAt(0xac09, screenMap + 0x1800);
        LoadCompressedFileAt(0xac0b, screenMap + 0x2000);
    } else if (GetOwnerLanguage() == 3) {
        LoadCompressedFileAt(0xa809, screenMap + 0x1800);
        LoadCompressedFileAt(0xa80b, screenMap + 0x2000);
    } else if (GetOwnerLanguage() == 2) {
        LoadCompressedFileAt(0xa409, screenMap + 0x1800);
        LoadCompressedFileAt(0xa40b, screenMap + 0x2000);
    } else {
        LoadCompressedFileAt(0xa009, screenMap + 0x1800);
        LoadCompressedFileAt(0xa00b, screenMap + 0x2000);
    }

    subBg2Screen = (char *)G2S_GetBG2ScrPtr();
    LoadCompressedFileAt(0x9805, subBg2Screen);
    LoadCompressedFileAt(0x9806, subBg2Screen + 0x1000);

    if (vsMode != 0) {
        if (data_0209fc68 != 0) {
            return;
        }
        if (GetOwnerLanguage() == 5) {
            LoadCompressedFileAt(0xb00f, G2_GetBG2CharPtr());
        } else if (GetOwnerLanguage() == 4) {
            LoadCompressedFileAt(0xac0f, G2_GetBG2CharPtr());
        } else if (GetOwnerLanguage() == 3) {
            LoadCompressedFileAt(0xa80f, G2_GetBG2CharPtr());
        } else if (GetOwnerLanguage() == 2) {
            LoadCompressedFileAt(0xa40f, G2_GetBG2CharPtr());
        } else {
            LoadCompressedFileAt(0xa00f, G2_GetBG2CharPtr());
        }
        LoadFileAt(0x980b, (void *)HW_BG_PLTT);
        LoadCompressedFileAt(ASSET_D_2D_UPR_TOUCH_TO_SELECT_NSC_BIN,
                             (char *)G2_GetBG2ScrPtr() + 0x1800);
        LoadCompressedFileAt(0x9801, screenMap + 0x2800);
        return;
    }

    if (SublevelToLevel(sublevel) == 0x1d) {
        MI_CpuClear16(screenMap, 0x40);
        LoadCompressedFileAt(ASSET_D_2D_FRAMEWORK_SELECT_PAUSE_NSC_BIN, screenMap + 0x40);
        LoadCompressedFileAt(ASSET_D_2D_FRAMEWORK_PAGE_NSC_BIN, (char *)G2_GetBG2ScrPtr() + 0x1800);
        LoadCompressedFileAt(ASSET_D_2D_UPR_TOUCH_TO_SELECT_NSC_BIN,
                             (char *)G2_GetBG2ScrPtr() + 0x2800);
        LoadCompressedFileAt(0x9802, screenMap + 0x2800);
        return;
    }

    LoadCompressedFileAt(ASSET_D_2D_UPR_TOUCH_TO_SELECT_NSC_BIN,
                         (char *)G2_GetBG2ScrPtr() + 0x1800);
    LoadCompressedFileAt(ASSET_D_2D_FRAMEWORK_SELECT_PAUSE_NSC_BIN, screenMap);
}

/* Slot 1 keeps the fader/sound reset and skips Scene's graphics setup.
 * The boolean result and this pointer pass through the ROM's tail call. */
bool dScStage_c::BeforeInitResources() {
    return ResetFadersAndSound();
}

int IsLevelTinyHugeIslandOutside(int level) {
    return level == 0x18 || level == 0x19;
}

int IsLevelInsideCastle(int level) {
    if (level == 2 || level == 4 || level == 5 || level == 0x32)
        return 1;
    return 0;
}

int GetSoundGroupID(int group, int sub) {
    unsigned char v = data_02075768[group * 3];
    if (group != 6)
        return v;
    if (sub == 1 || sub == 4)
        return 4;
    if (sub == 2)
        return 5;
    return v;
}

/* Unloads the per-level overlay (if any) then the object overlays. A free
 * C++ function: the ROM symbol is the compiler's mangling of
 * UnloadLevelOverlays(int). */
extern "C" void UnloadOverlay(int ovID);

void UnloadLevelOverlays(int levelID) {
    if (sLoadedLevelOverlay != -1) {
        UnloadOverlay(sLoadedLevelOverlay);
        sLoadedLevelOverlay = -1;
    }
    LoadOrUnloadObjectOverlays(UnloadOverlay, levelID);
}

/* The entry scene's early load: bring a level's overlays in before the
   stage starts, and leave sLevelOverlaysPreloaded set so the stage's own
   LoadLevelOverlays call only checks the overlay and clears it. Coined name. */
void PreloadLevelOverlays(int levelID) {
    LoadLevelOverlays(levelID);
    sLevelOverlaysPreloaded = 1;
}

void LoadLevelOverlays(int level) {
    if (sLevelOverlaysPreloaded) {
        if (sLoadedLevelOverlay != sLevelOverlayIds[level])
            OS_Terminate();
        sLevelOverlaysPreloaded = 0;
        return;
    }
    int ov = sLevelOverlayIds[level];
    if (ov != -1) {
        LoadOverlay(ov);
        sLoadedLevelOverlay = ov;
    }
    LoadOrUnloadObjectOverlays(LoadOverlay, level);
}

void LoadOrUnloadObjectOverlays(void (*fn)(int), int idx) {
    unsigned int i;
    if (IsVsMode())
        return;
    for (i = 0; i < 7; i++) {
        if (!IsVsMode() || i == 6) {
            unsigned char v = sLevelActorBanks[idx][i];
            if (v != 0) {
                fn(sActorBankOverlayIds[i].t[v]);
            }
        }
    }
    if (idx == 0x24 || idx == 0x26 || idx == 0x28) {
        fn((int)&OVERLAY_60_ID);
        return;
    }
    if (!IsVsMode()) {
        fn((int)&OVERLAY_98_ID);
    }
    fn((int)&OVERLAY_102_ID);
}

/* The STAGE registry factory. Every instruction falls out of the one `new`:
 * fBase_c::operator new(sizeof(dScStage_c)), fBase_c's C2, the inlined
 * dBase_c and dScene_c vptr stores and pauseFlags ORs, this class's vptr,
 * then the out-of-line constructors of mParticle, mModel and
 * mMeshCollider in member order. The null check is `new`'s own.
 * Reconstructed source-style name (later EAD lineage supplies classInit);
 * historical alias Stage_Spawn. */
dScStage_c *dScStage_c_classInit() {
    return new dScStage_c();
}

extern "C" {
/* The decimal divisors RenderNumber uses, the stage OAM/camera tables and the
   twelve-overlay pointer record, the six VS star spawn orders, and the stage
   sound records GetSoundGroupID and LoadAndSetMusic_Layer1 read. */
extern const u8 data_020755b8[4] = {
    0x64,
    0x0a,
    0x01,
    0x00,
};
extern const u8 data_020755bc[308] = {
    0x00, 0x01, 0x02, 0x03, 0xc3, 0x00, 0x83, 0x01, 0x6e, 0x01, 0x76, 0x01, 0x65, 0x02, 0x71, 0x02,
    0x6c, 0x02, 0x7b, 0x02, 0x6a, 0x02, 0x7b, 0x02, 0x00, 0xd0, 0x07, 0x00, 0x00, 0xd0, 0x07, 0x00,
    0x00, 0xd0, 0x07, 0x00, 0x05, 0x08, 0x04, 0x08, 0x07, 0x08, 0x08, 0x08, 0x03, 0x08, 0x06, 0x08,
    0xc5, 0x80, 0x00, 0x00, 0xc5, 0x80, 0xc5, 0x80, 0xc5, 0x80, 0xc5, 0x80, 0x03, 0x08, 0x06, 0x08,
    0xc5, 0x80, 0x00, 0x00, 0xc5, 0x80, 0xc5, 0x80, 0xc5, 0x80, 0xc5, 0x80, 0xc5, 0x80, 0xc5, 0x80,
    0xc5, 0x80, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00,
    0x04, 0x00, 0x00, 0x00, 0xf8, 0x07, 0xf9, 0x07, 0xfa, 0x07, 0xfb, 0x07, 0xfc, 0x07, 0xfd, 0x07,
    0xfe, 0x07, 0xff, 0x07, 0x00, 0x08, 0x01, 0x08, 0x02, 0x08, 0x00, 0x00, 0x23, 0x02, 0x0a, 0x25,
    0x04, 0x09, 0x27, 0x05, 0x09, 0x27, 0x05, 0x09, 0x2c, 0x32, 0x03, 0x2e, 0x0c, 0x04, 0x30, 0x05,
    0x0b, 0x0c, 0x03, 0x00, 0x01, 0x00, 0x02, 0x00, 0x04, 0x00, 0x08, 0x00, 0x10, 0x00, 0x20, 0x00,
    0x40, 0x00, 0x80, 0x00, 0x00, 0x04, 0x00, 0x40, 0x00, 0x80, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x02, 0x00, 0x04, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x40, 0x00, 0x01, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x04, 0x04, 0x00, 0x08, 0x00, 0x01, 0x00, 0x00, 0x40,
    0x02, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x00, 0xc0, 0x00, 0x40, 0x00, 0x80, 0x00, 0x60,
    0x00, 0xa0, 0x00, 0x60, 0x00, 0x00, 0x00, 0x20, 0x00, 0xe0, 0x00, 0x20, 0x00, 0x80, 0x00, 0x60,
    0x00, 0xa0, 0x00, 0x60, 0x96, 0x01, 0x97, 0x01, 0x98, 0x01, 0x99, 0x01, 0x9a, 0x01, 0x9b, 0x01,
    0x9c, 0x01, 0x9d, 0x01, 0x9e, 0x01, 0x9f, 0x01, 0xa0, 0x01, 0xa1, 0x01, 0xa2, 0x01, 0xa3, 0x01,
    0xa4, 0x01, 0xb3, 0x01,
};
/* The twelve overlay model files every stage loads and releases. */
extern ModelFile gCoinYellowPoly4ModelFile;
extern ModelFile gCoinYellowPoly32ModelFile;
extern ModelFile gCoinRedPoly4ModelFile;
extern ModelFile gCoinRedPoly32ModelFile;
extern ModelFile gMarioCapModelFile;
extern ModelFile gLuigiCapModelFile;
extern ModelFile gWarioCapModelFile;
extern ModelFile gYoshiEggModelFile;
extern ModelFile gYoshiCubeEggModelFile;
extern ModelFile gPowerStarModelFile;
extern ModelFile gTransparentStarModelFile;
extern ModelFile gNumberModelFile;
extern SharedFilePtr *const data_020756f0[12] = {
    &gCoinYellowPoly4ModelFile,  // 0x8006
    &gCoinYellowPoly32ModelFile, // 0x8005
    &gCoinRedPoly4ModelFile,     // 0x8008
    &gCoinRedPoly32ModelFile,    // 0x8007
    &gMarioCapModelFile,         // 0x8011
    &gLuigiCapModelFile,         // 0x8010
    &gWarioCapModelFile,         // 0x8014
    &gYoshiEggModelFile,         // 0x80c1
    &gYoshiCubeEggModelFile,     // 0x80c0
    &gPowerStarModelFile,        // 0x8015
    &gTransparentStarModelFile,  // 0x8017
    &gNumberModelFile,           // 0x8009
};
extern const char VS_STAR_SPAWN_ORDERS[6][12] = {
    {0, 1, 2, 3, 4, 0, 0, 0, 0, 0, 0, 0}, {0, 1, 3, 2, 4, 0, 0, 0, 0, 0, 0, 0},
    {0, 2, 1, 3, 4, 0, 0, 0, 0, 0, 0, 0}, {0, 2, 3, 1, 4, 0, 0, 0, 0, 0, 0, 0},
    {0, 3, 2, 1, 4, 0, 0, 0, 0, 0, 0, 0}, {0, 3, 1, 2, 4, 0, 0, 0, 0, 0, 0, 0},
};
extern const u8 data_02075768[156] = {
    0x03, 0x20, 0xff, 0x03, 0x20, 0xff, 0x03, 0x20, 0x39, 0x03, 0x20, 0xff, 0x03, 0x20, 0x39, 0x03,
    0x20, 0x39, 0x06, 0x21, 0x3a, 0x07, 0x22, 0x3a, 0x08, 0x23, 0x3b, 0x08, 0x23, 0x3b, 0x09, 0x24,
    0x3c, 0x09, 0x24, 0x41, 0x0a, 0x25, 0x3d, 0x0b, 0x28, 0x3e, 0x0c, 0x29, 0x3f, 0x0c, 0x29, 0x3f,
    0x0d, 0x2a, 0x3f, 0x0e, 0x2a, 0x3e, 0x0f, 0x2b, 0x3b, 0x10, 0x2d, 0x3c, 0x10, 0x2d, 0x3e, 0x11,
    0x2e, 0x3e, 0x12, 0x2f, 0x3a, 0x12, 0x2f, 0x41, 0x13, 0x30, 0x3a, 0x13, 0x30, 0x3a, 0x14, 0x30,
    0x3e, 0x15, 0x31, 0x41, 0x16, 0x32, 0x41, 0x18, 0x26, 0x41, 0x19, 0x26, 0x3b, 0x17, 0x26, 0x41,
    0x1d, 0x26, 0x41, 0x1c, 0x26, 0x3e, 0x20, 0x26, 0x41, 0x1a, 0x27, 0x40, 0x1b, 0x27, 0x42, 0x1e,
    0x2c, 0x40, 0x1f, 0x2c, 0x42, 0x21, 0x33, 0x40, 0x22, 0x33, 0x43, 0x03, 0x20, 0xff, 0x23, 0x34,
    0x41, 0x24, 0x35, 0x44, 0x28, 0x37, 0x3e, 0x28, 0x37, 0xff, 0x29, 0x37, 0x3d, 0x29, 0x37, 0xff,
    0x2a, 0x37, 0x3c, 0x2a, 0x37, 0xff, 0x03, 0x20, 0x39, 0x03, 0x20, 0xff,
};
extern const OvTbl sActorBankOverlayIds[7] = {
    {{0, 62, 63, 64, 65, 66, 67}}, {{0, 69, 70, 71, 72, 73, 74}}, {{0, 77, 78, 79, 80, 81, 82}},
    {{0, 84, 85, 86, 87, 0, 0}},   {{0, 89, 90, 91, 92, 0, 0}},   {{0, 94, 95, 96, 97, 0, 0}},
    {{0, 100, 101, 0, 0, 0, 0}},
};
extern const int sLevelOverlayIds[52] = {
    8,  9,  10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25,
    26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43,
    44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59,
};
extern const unsigned char sLevelActorBanks[52][7] = {
    {0, 0, 5, 1, 4, 0, 0}, {1, 1, 0, 2, 1, 1, 1}, {2, 0, 4, 2, 1, 1, 1}, {2, 0, 0, 2, 1, 0, 1},
    {0, 0, 4, 2, 1, 0, 1}, {0, 0, 4, 2, 1, 0, 1}, {1, 1, 2, 1, 3, 2, 1}, {1, 0, 3, 1, 3, 1, 1},
    {3, 0, 0, 1, 0, 1, 1}, {3, 0, 0, 0, 0, 0, 0}, {0, 4, 5, 1, 1, 1, 1}, {0, 0, 0, 0, 1, 0, 1},
    {2, 3, 4, 1, 1, 2, 1}, {4, 3, 4, 1, 1, 2, 1}, {3, 3, 4, 1, 0, 2, 0}, {3, 0, 4, 0, 1, 2, 1},
    {1, 2, 4, 1, 4, 3, 0}, {5, 2, 0, 1, 3, 0, 0}, {3, 2, 3, 1, 2, 1, 1}, {3, 2, 5, 1, 0, 1, 0},
    {0, 0, 5, 1, 0, 0, 0}, {1, 2, 1, 1, 2, 0, 0}, {1, 2, 4, 1, 3, 1, 1}, {0, 0, 0, 0, 0, 0, 0},
    {1, 2, 1, 1, 3, 1, 1}, {1, 2, 0, 1, 0, 1, 1}, {0, 2, 0, 1, 0, 0, 0}, {4, 2, 1, 1, 3, 0, 0},
    {1, 2, 1, 1, 3, 2, 0}, {0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 1, 1}, {0, 0, 0, 1, 0, 0, 0},
    {0, 2, 0, 1, 3, 2, 0}, {4, 0, 0, 1, 0, 0, 0}, {0, 0, 0, 1, 0, 0, 0}, {0, 2, 0, 1, 3, 2, 0},
    {0, 0, 0, 0, 1, 0, 0}, {3, 2, 4, 1, 3, 2, 0}, {0, 0, 0, 0, 1, 0, 0}, {1, 2, 3, 1, 3, 2, 0},
    {0, 0, 0, 0, 1, 0, 0}, {0, 0, 0, 0, 4, 0, 0}, {1, 0, 1, 1, 0, 0, 1}, {1, 0, 1, 1, 0, 0, 1},
    {3, 0, 1, 1, 3, 0, 0}, {6, 6, 0, 1, 1, 0, 0}, {2, 3, 0, 1, 1, 0, 1}, {2, 0, 0, 2, 1, 0, 0},
    {3, 0, 5, 1, 3, 0, 0}, {3, 5, 0, 0, 1, 0, 0}, {0, 0, 4, 2, 1, 0, 1}, {0, 0, 0, 2, 0, 0, 1},
};
}
