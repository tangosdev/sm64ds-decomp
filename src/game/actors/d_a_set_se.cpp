//cpp
/**
 * The level's ambient sound emitter (SET_SE).
 *
 * One actor sustains one positional sound picked by its spawn param.
 * InitResources masks param1 into the sound table and records whether
 * level ambience is silenced; Behavior re-issues the sound every frame
 * through Sound::PlayLong, which recycles mSoundHandle instead of
 * stacking voices. Params 1-4 select the above-water set (0x100-0x103),
 * muted while the underwater music (0x32-0x34) plays or the camera is
 * submerged. On level 8 the actor only spawns once star 1 is collected
 * and play has moved past it.
 *
 * daSetSE_c_classInit is reconstructed (RTTI daSetSE_c, SET_SE registry).
 * Retail does not store that spelling.
 *
 * NOTES:
 * - The data_* externs keep their linker spellings. Their verified names
 *   (LEVEL_ID, STAR_ID, CURRENT_GAMEMODE, CAMERA, SAVE_DATA,
 *   RUNNING_KUPPA_SCRIPT, WATERFALL_SOUNDS_DISABLED) are in
 *   symbols/verified.tsv; renaming them is a symbols.txt change.
 *   gCurrentMusicID is the current music ID, written by
 *   Sound::SetMusic/LoadAndSetMusic and cleared by StopLoadedMusic.
 * - g_profile_SET_SE is ov002 gap data outside this TU (S14), as are the
 *   sound table and the WATERFALL_SOUNDS_DISABLED flag this TU reads and
 *   writes.
 * - InitResources tests through the int-returning IsGameMode and
 *   IsKuppaScriptRunning (#821 r87): direct tests, bool locals and inline
 *   bool predicates all miss the ROM.
 */

#include "daSetSE_c.h"
#include "SpawnInfo.h"
#include "dCamera_c.h"
#include "Sound.h"
#include "SaveData.h"

/* Sound ids indexed by param1. Ten entries; a following zero word is the vtable preamble. */
int data_ov002_0210b498[] = {
    0x18d, 0x100, 0x101, 0x102, 0x103, 0x81, 0x89, 0x9c, 0x9d, 0x9e,
};
extern int gWaterfallSoundsDisabled[];
extern int gCurrentMusicID;        /* current music ID */
extern dCamera_c *gCamera;         /* CAMERA */
extern s8 gCurrentSublevel;        /* LEVEL_ID */
extern u8 gCurrentStarId;          /* STAR_ID */
extern u8 gGameMode;               /* CURRENT_GAMEMODE */
extern int gRunningKuppaScript;    /* RUNNING_KUPPA_SCRIPT */

int IsStarCollectedInLevel(s8 levelID, int starID);

/* gGameMode is 0 in the adventure (StartFile stores it), 1 in VS and 2 in
   the castle-fall cutscene. These int-returning predicates are what make the
   ROM materialize 0/1 before testing it. */
static inline int IsGameMode(int mode) {
    return gGameMode == mode;
}

static inline int IsKuppaScriptRunning() {
    return gRunningKuppaScript != 0;
}

daSetSE_c *daSetSE_c_classInit() {
    return new daSetSE_c();
}

extern "C" SpawnInfo<daSetSE_c> g_profile_SET_SE = {
    daSetSE_c_classInit,
    0x015e,     /* behavior priority */
    0x015e,     /* render priority */
    0x64800000, /* actorFlags */
    0,
    0x00001000,
    0,
    0,
};

int daSetSE_c::InitResources()
{
    int disabled;

    if (gCurrentSublevel == 8 && (gCurrentStarId == 1 || IsStarCollectedInLevel(8, 1) == 0))
        return 0;

    /* The int local is load-bearing: a u32 temporary or `param1 &= 0xf`
       makes CW materialize this + 0x08 into its own base register, where
       the ROM loads and stores [this + 0x08] directly. */
    int soundID = param1 & 15;
    param1 = soundID;

    /* The same test as Message.cpp's and dMap_c's: the adventure, before
       the intro is done, with no cutscene script running. */
    if (IsGameMode(0) && (gSaveBlock.file.flags2 & FILE_FLAGS2_INTRO_DONE) == 0 &&
        !IsKuppaScriptRunning())
        disabled = 1;
    else
        disabled = 0;

    gWaterfallSoundsDisabled[0] = disabled;
    return 1;
}

int daSetSE_c::Behavior()
{
    u32 effect;
    int music;
    dCamera_c *cam;

    if (gWaterfallSoundsDisabled[0] != 0)
        return 1;

    effect = param1;
    if (effect >= 1 && effect <= 4) {
        cam = gCamera;
        music = gCurrentMusicID;
        if (music == 0x32 || music == 0x33 || music == 0x34 ||
            cam->IsUnderwater())
            return 1;
    }

    mSoundHandle = Sound::PlayLong(mSoundHandle, 3, data_ov002_0210b498[param1], mCamSpacePos, 0);
    return 1;
}

int daSetSE_c::Render()
{
    return 1;
}

void daSetSE_c::OnPendingDestroy()
{
}

int daSetSE_c::CleanupResources()
{
    return 1;
}
