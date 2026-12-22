//cpp
/**
 * The positional sound emitter (SOUND_OBJ), actor 0x167.
 *
 * One actor per sub-sound: the spawn param (0-6) picks a row of the
 * seven-entry sound table (sound ID, volume, counter limit, loop flag)
 * and a starter from the member-pointer table data_ov002_0211110c. At
 * most one instance runs: InitResources kills any other SOUND_OBJ while
 * the current sub-sound is a managed one.
 * Behavior re-runs the starter each frame; when it reports done, or
 * the sub-sound moved on, the actor destroys itself and restarts the
 * current sub-sound. While the music ducks below this sound's volume
 * the counter is held at its limit (every param but 6).
 *
 * Starter per param: 0 dActor_c::PlaySecretSound, 1 PlaySmallSecretSound,
 * 2 func_0200f7f0, 3/5/6 daSoundObj_c::func_ov002_020f9468, 4 func_ov002_020f93a8.
 * Slot 7 is unfilled, and row 7 of the sound table is the
 * _ZTV12daSoundObj_c header, so 7 is not a real param even though
 * InitResources only rejects above 7.
 *
 * daSoundObj_c_classInit is reconstructed (RTTI daSoundObj_c, SOUND_OBJ
 * registry). Retail does not store that spelling.
 *
 * Leftover: func_ov002_020f9468/020f93a8 and dActor_c::func_0200f7f0
 *   keep their placeholder names; the cartridge spells none of them.
 * Leftover: the file-level #pragma opt_loop_invariants off is
 *   load-bearing for the FindWithActorID loop (dropping it un-matches
 *   InitResources).
 * Leftover: g_profile_SOUND_OBJ is ov002 gap data outside this TU
 *   (S14), as is the sound table. The starter table is this file's.
 * Leftover: the data_* externs keep their linker spellings.
 *   gSubSoundID is the current sub-sound ID, owned by
 *   Sound::PlaySub (no verified name); MUSIC_VOLUME_LSL_12 and
 *   MESSAGE_SOUND_VOLUME_LSL_12 are in symbols/verified.tsv and
 *   renaming is symbols.txt.
 */

#include "daSoundObj_c.h"
#include "Sound.h"

/* opt_loop_invariants is set once, for the whole file. The one loop in
   the file is InitResources' FindWithActorID walk, whose 0x167 and
   PlaySub constants the ROM loads inside the loop. With loop-invariant
   motion on they are hoisted into callee-saved registers: 0x15c, not
   0x14c. Re-measured (#821 r17): the loop as a goto back-edge is also
   0x15c. */
/* Kept (#821 r79): a do-while with the combined test, continue on actor == this, and
   gSubSoundID re-read in the PlaySub call are 0x160, 0x15c and 0x150 against 0x14c. */
#pragma opt_loop_invariants off

/* One row of the 0xc-stride sound table: the four members InitResources
 * loads, in table order. */
struct SoundObjRow {
    s32 soundID;
    s32 volume;
    u16 counterLimit;
    bool loop;
    u8 pad_0b;
};
typedef char SoundObjRow_size_must_be_0x0c[
    sizeof(SoundObjRow) == 0x0c ? 1 : -1];

extern "C" {
extern SoundObjRow data_ov002_0210c080[]; /* 7 rows; row 7 is the _ZTV12daSoundObj_c header */
extern int gSubSoundID;                   /* current sub-sound ID, owned by Sound::PlaySub */
extern int gMusicVolume;                  /* MUSIC_VOLUME_LSL_12 */
extern int gSubVolume;                    /* MESSAGE_SOUND_VOLUME_LSL_12 */
}

/* A starter fades its sub-sound in, advancing *counter, and returns 1 once
   the sound has finished. */
typedef int (daSoundObj_c::*SoundObjStarter)(u16 *counter);

/* The starter per param. The first three are dActor_c's, which convert to
   daSoundObj_c member pointers with a zero this-adjust. As a namespace-scope
   aggregate of member pointers the table is .bss, filled by the file's
   __sinit from one .data {function, adjust} constant per entry. */
SoundObjStarter data_ov002_0211110c[7] = {
    &dActor_c::PlaySecretSound,         &dActor_c::PlaySmallSecretSound,
    &dActor_c::func_0200f7f0,           &daSoundObj_c::func_ov002_020f9468,
    &daSoundObj_c::func_ov002_020f93a8, &daSoundObj_c::func_ov002_020f9468,
    &daSoundObj_c::func_ov002_020f9468,
};

daSoundObj_c *daSoundObj_c_classInit() {
    return new daSoundObj_c();
}

int daSoundObj_c::InitResources()
{
    dActor_c *actor;
    int current;

    if (param1 > 7)
        return 0;

    mSoundID = data_ov002_0210c080[param1].soundID;
    mVolume = data_ov002_0210c080[param1].volume;
    mCounterLimit = data_ov002_0210c080[param1].counterLimit;
    mLoop = data_ov002_0210c080[param1].loop;

    actor = 0;
    current = gSubSoundID;

    /* 0x21 is tested twice, first and last: both compares are in the ROM,
       and dropping the duplicate un-matches InitResources. */
    if (current == 0x20 || current == 0x29 || current == 0x21 || current == 0x1e || current == 0x50 ||
        (current >= 0x19 && current <= 0x1d) || current == 0x4f || current == 0x22 || current == 0x2a || current == 0x21)
    /* while(1)/break is the ROM's loop shape: for and
       assignment-in-condition forms both un-match InitResources. */
    while (1) {
        actor = FindWithActorID(0x167, actor);
        if (actor == 0)
            break;
        if (actor != this) {
            actor->MarkForDestruction();
            Sound::PlaySub(current, 127, 0, 0x7f000, 0);
        }
    }

    mCounter = 0;
    mAreaId = -1;
    return 1;
}

int daSoundObj_c::Behavior()
{
    int done = (this->*data_ov002_0211110c[param1])(&mCounter);
    if (done != 0 || mSoundID != gSubSoundID || (mCounter > 10 && gSubVolume <= 127)) {
        MarkForDestruction();
        if (gSubSoundID != 0x22) {
            Sound::PlaySub(gSubSoundID, 127, 0, 0x7f000, 0);
        }
    }
    if (param1 != 6) {
        if (gMusicVolume < mVolume)
            mCounter = mCounterLimit;
    }
    return 1;
}

/* kPoolDist is the tree's existing spelling for this literal, not coined here:
   src/runtime/actor/d_actor.cpp (dActor_c's three secret-chime starters)
   gives the same 0x8777 the same name. Its sibling 0xcb33 in func_ov002_020f93a8 has no such
   precedent and is left bare. */
static const int kPoolDist = 0x8777;

int daSoundObj_c::func_ov002_020f9468(u16 *counter) {
    /* The starter shape PlaySecretSound, PlaySmallSecretSound and
       func_0200f7f0 share: the pool fallback is an else-if, so the
       steady-state branch falls through to the one `return 0`. */
    if (*counter < mCounterLimit - 15) {
        int vol = mVolume;
        Sound::PlaySub(mSoundID, vol, 127, (127 - vol) << 12, mLoop);
        *counter += 1;
    } else if (Sound::PlaySub(mSoundID, 127, 0, kPoolDist, mLoop)) {
        return 1;
    }
    return 0;
}

int daSoundObj_c::func_ov002_020f93a8(u16 *counter) {
    if (counter[0] < mCounterLimit) {
        int vol = mVolume;
        if (Sound::PlaySub(mSoundID, vol, 127, ((127 - vol) << 12) / 5, 1) != 0)
            mCounterLimit = 1;
        counter[0]++;
    } else if (mCounterLimit == 0) {
        if (Sound::PlaySub(mSoundID, 127, 0, 0xcb33, 1) != 0)
            return 1;
    }
    return 0;
}
