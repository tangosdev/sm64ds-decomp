//cpp
/* Sound -- the game's public sound API and the state block behind it.
 *
 * Run 0x02011654..0x02013548: the 16-bucket sound-object registry at
 * data_0209b53c (find/alloc/link/unlink/sweep), the voice-group loaders,
 * the banked Play wrappers, the music-layer state machine, and the boot
 * init and per-frame update entry points Sound_Init/func_020132d8.
 * include/Sound.h models the namespace.
 *
 * leftovers:
 * - Sound::Play is defined void; PlayBank0's caller harvests r0 through a
 *   cast of its address (the same return-split the shards carried).
 *   Play2D returns Player_PlaySoundEffect's result, which its tail call
 *   leaves in r0.
 * - ChangeMusicVolume is Sound::ChangeMusicVolume(unsigned int, int). The
 *   second value is a 0x1000-scaled volume, spelled fx32 in the header.
 * - `int dd = (int)(((long long)d))' in Sound_PlayIfNotActiveWithParams is load-bearing
 *   (#821 r97): `int dd = d;`, passing d itself, and x and p declared at
 *   their first set are each 5 words off.
 */
#include "types.h"
#include "Sound.h"
#include "private/watchdog_alarm.h"
#include "Memory.h"
#include "math/Approach.h"
#include "nnsys/snd/player.h"
#include "private/sound_positional.h"
#include "daPly_c.h"

/* SoundEngine's sound heap, opaque here. */
struct SndHeap;
typedef void (*SndHeapDisposeCallback)(void *mem, u32 size, u32 data1, u32 data2);

/* Foreign callees. */
extern "C" int NNS_SndArcPlayerStartSeqArc(void *a, u32 b, int c);
extern "C" int NNS_SndArcPlayerStartSeqArcEx(NNSSndHandle *handle, int b, int c, int d, int e,
                                             int f);
extern "C" u32 NNS_SndHeapGetFreeSize(struct SndHeap *heap);
extern "C" void NNS_SndHeapLoadState(struct SndHeap *heap, int level);
extern "C" void *NNS_SndHeapAlloc(struct SndHeap *heap, u32 size, SndHeapDisposeCallback callback,
                                  u32 data1, u32 data2);
extern "C" int func_0203d974(void);
extern "C" s32 NNS_SndHeapSaveState(struct SndHeap *heap);
extern "C" int func_0203d7d4(int a);
extern "C" void NNS_SndPlayerStopSeqByPlayerNo(int a, int b);
extern "C" void NNS_SndPlayerPauseByPlayerNo(int a, int b);
extern "C" void NNS_SndPlayerStopSeq(NNSSndHandle *handle, int z);
struct data_020a5bb8_t;
extern "C" void NNS_SndHandleInit(NNSSndHandle *p);
extern "C" void NNS_SndInit(void);
extern "C" struct SndHeap *NNS_SndHeapCreate(u32 addr, u32 size);
extern "C" void NNS_SndArcInit(data_020a5bb8_t *arc, const char *path, struct SndHeap *heap,
                               int loadSymbols);
extern "C" int NNS_SndArcPlayerSetup(struct SndHeap *heap);
extern "C" void NNS_SndCaptureCreateThread(int arg);
extern "C" {

extern void NNS_SndCaptureStartOutputEffect(void *a, int b, int mode);
}

extern "C" int NNS_SndArcLoadGroup(unsigned int id, struct SndHeap *heap);
extern "C" int NNS_SndArcPlayerStartSeq(void *g, unsigned int x);
extern "C" {

extern void ResetMusicTrackVolumes(void);
extern void SetMusicTrackMode(NNSSndHandle *handle, int v);
extern void FadeMusicToTrackMode(void *p, int s);
}

extern void UpdateMusicTrackVolumes(NNSSndHandle *p);
extern "C" void NNS_SndMain(void);
extern "C" void *NNS_SndArcGetSeqArcParam(int a, int idx);
extern "C" void NNS_SndCaptureChangeOutputEffect(int self);
extern "C" void EndSleep(void);
extern "C" void BeginSleep(void);

/* In-TU functions, declared once so callers ahead of their definitions link. */
extern void Sound_MoveVolume(NNSSndHandle *handle, int vol, int mode);
extern int Sound_LoadGroup(void *a, struct SndHeap *heap);
extern void Sound_Init(void);
extern int Sound_UpdateMusicTrackMode(void);
extern void Sound_UpdateMusicVolume(void);
extern void Sound_SetTrackParams(NNSSndHandle *handle, int flags, int c, int d, int e);
extern void Sound_Play2DWithParams(int a0, int a1, int a2, int a3, int a4, int a5);
extern int Sound_ScreenXToPan(int a);
extern void SetVolumeAndPanForSound(NNSSndHandle *handle, int type, int code, const Vector3 *arg);
extern int Sound_StartSeq(NNSSndHandle *handle, int x);
extern void Sound_StopPlayerAndSceneEffects(void);
extern void Sound_ResetMusicState(void);
struct SndRegTable;
struct SndRegEntry;
extern void SndRegTable_StopUnused(void *base);
extern void *SndRegTable_Find(SndRegTable *table, int id);
extern void SndRegTable_Link(SndRegTable *table, SndRegEntry *n);
extern int SndRegTable_Remove(char *table, char *n);
extern int Player_PlaySoundEffect(NNSSndHandle *handle, int seqArcNo, int index);
extern int Sound_PlayIfNotActive(int a, int b, int c, short d);

/* Module state. Volumes are 0..0x7f; the current ones are 20.12 fixed point
   and ramp toward their targets by one shared step (Sound_UpdateMusicVolume,
   func_020132d8). The "sub" channel is the second sequence Sound::PlaySub
   starts on its own handle, ducking the music while it plays. */

/* While no volumes are saved, -1. Sound::PauseMusic and Sound_LowerMusicVolume save
   both targets here and duck them to 0x40; Sound::UnpauseMusic and
   Sound_RestoreMusicVolume put them back. */
static signed char sSavedMusicVolume = -1;
static signed char sSavedSubVolume = -1;

/* The bank Sound::LoadGroupAndSetBank last set; Player_PlaySoundEffect
   starts a type-3 sequence with it. */
static signed char sCurrentBank = -1;

static signed char sMusicVolumeTarget = 0x7f;

/* The sequence Sound::PlaySub started on sSubHandle, -1 when none. The player
   and daSoundObj_c read it. */
int gSubSoundID = -1;

/* While not -1, Sound_UpdateMusicTrackMode uses it as sublevel 8's track mode;
   daMugenBGM_c sets it. */
int gMusicTrackModeOverride = -1;

/* The track mode Sound_UpdateMusicTrackMode last picked for the music handle (the mode
   SetMusicTrackMode and FadeMusicToTrackMode take). */
static int sMusicTrackMode = -1;

/* The music each layer's LoadAndSetMusic asked for, -1 when none. */
static int sLayer1Music = -1;
static int sLayer2Music = -1;
static int sLayer3Music = -1;

static signed char sSubVolumeTarget;

/* Raised and dropped again by the lid-close handler UpdateLidSleep. While it
   is set, Sound_MoveVolume moves every volume to 0 at once. */
unsigned char gSoundMuted;

/* The voice group Sound_LoadPlayerVoiceGroup loaded, 0 when none. */
static unsigned char sPlayerVoiceGroup;

/* The group Sound::LoadGroupAndSetBank loaded. */
static unsigned char sLoadedGroup;

/* Set once Sound_Init has brought sound up. */
unsigned char gSoundInitialized;

static int data_0209b484;
static int data_0209b488;
static int data_0209b48c;
int gMusicVolume;
static int sVolumeRampStep;

/* The sound heap Sound_Init carves out of a 0x100000-byte block. */
static struct SndHeap *sSndHeap;

int gSubVolume;

/* Sequence handles. */
static NNSSndHandle sMusicHandle;
static NNSSndHandle data_0209b4a4;

static int data_0209b4a8;

/* The music now playing on sMusicHandle; daSetSE_c reads it. */
int gCurrentMusicID;

static NNSSndHandle sSubHandle;

/* The sound archive Sound_Init opens. */
static char sSndArc[0x88];

extern int data_0209baa0;
extern unsigned char gLocalPlayerId;
extern signed char gCurrentSublevel;
extern daPly_c *gPlayers[];
extern signed char gCurrentAreaId;
/* Sound bank offsets, one byte per bank. */
extern const unsigned char data_02075250[8] = {
    0, 64, 128, 192, 192, 0, 0, 0,
};
/* The eleven sound-player numbers Sound_StopPlayerAndSceneEffects stops; the twelfth byte is
   padding. */
extern const u8 data_02075258[12] = {
    2, 3, 4, 5, 6, 7, 8, 9, 10, 17, 15, 0,
};

typedef struct {
    int playerID;
    int maxSeq;
} SoundPlayerDefault;

/* What RestoreSoundPlayers restores and DisableSoundPlayersForCredits zeroes:
   each sound player's playable sequence count. */
static SoundPlayerDefault sPlayerSeqLimits[10] = {
    {9, 6}, {10, 3}, {15, 1}, {17, 5}, {18, 1}, {19, 1}, {28, 1}, {13, 3}, {2, 2}, {3, 1},
};

/* The sound-object registry: a counter/cursor header, a fixed 0x40-entry pool
 * of 0x14-byte nodes at +0x8, and 16 hash-bucket heads at +0x508 chaining the
 * live entries by id&0xf. */
typedef struct SndRegEntry {
    int id;                        /* unique id; 0 marks a free slot */
    short fadeFrames;              /* 0x04 - fade-out passed to NNS_SndPlayerStopSeq */
    unsigned char inUse;           /* in-use flag checked by the sweeps */
    unsigned char pad7[1];
    NNSSndHandle handle;      /* 0x08 */
    struct SndRegEntry *prev; /* 0x0c - bucket chain, toward the head */
    struct SndRegEntry *next; /* 0x10 - bucket chain, away from the head */

    void Start(int a1, int a2, int a3, short a5);
    void StartAt(int a1, int a2, int a3, const Vector3 *s0, short s1);
    void StartAtSpeed(int a1, int a2, int a3, const Vector3 *s0, int s1, short s2);
    int Stop();
} SndRegEntry;

void SndRegTable_Clear(void *vc);

typedef struct SndRegTable {
    int counter;                 /* 0x00 - handed out as the unique id */
    unsigned char cursor;        /* 0x04 - round-robin cursor into entries */
    unsigned char pad5[3];
    SndRegEntry entries[64];     /* 0x08 */
    SndRegEntry *buckets[16];    /* 0x508 - chain heads by id&0xf */

    int PlayAt(int a1, int a2, const Vector3 *a3, short s1);
    int Play(int a1, int a2, short a3);
    void InitHandles();
    int PlayAtSpeed(int a1, int a2, const Vector3 *a3, int s0, short s1);

    SndRegTable() {
        SndRegTable_Clear(this);
    }
} SndRegTable;

SndRegTable data_0209b53c;

void Sound_MoveVolume(NNSSndHandle *handle, int b, int c) {
    if (gSoundMuted != 0) {
        c = b = 0;
    }
    NNS_SndPlayerMoveVolume(handle, b, c);
}

int Sound_LoadGroup(void *a, struct SndHeap *heap) {
    int s = WatchdogAlarm_Suspend(&gWatchdog);
    int r = NNS_SndArcLoadGroup((u32)a, heap);
    WatchdogAlarm_Reset(&gWatchdog);
    WatchdogAlarm_SetSuspended(&gWatchdog, s);
    return r;
}

void func_020134c8(void) {
    /* arity split (banked): caller passes 0, def is (void) */
    ((void (*)(int))Sound_Init)(0);
}

void Sound_Init(void) {
    const char *path;
    NNS_SndInit();
    sSndHeap = NNS_SndHeapCreate((u32)Memory::Allocate(0x100000), 0x100000);
    path = "/data/sound_data.sdat";
    WatchdogAlarm_Reset(&gWatchdog);
    NNS_SndArcInit((data_020a5bb8_t *)&sSndArc, path, sSndHeap, 0);
    WatchdogAlarm_Reset(&gWatchdog);
    NNS_SndArcPlayerSetup(func_0203d974() == 0 ? sSndHeap : 0);
    if (func_0203d974() == 0) {
        WatchdogAlarm_Reset(&gWatchdog);
        Sound_LoadGroup((void *)1, sSndHeap);
        WatchdogAlarm_Reset(&gWatchdog);
    }
    NNS_SndHandleInit(&sMusicHandle);
    NNS_SndHandleInit(&sSubHandle);
    NNS_SndHandleInit(&data_0209b4a4);
    data_0209b53c.InitHandles();
    InitSoundSlots(&sSndArc);
    NNS_SndCaptureCreateThread(2);
    NNS_SndCaptureStartOutputEffect(&data_0209baa0, 0x1000, 0);
    gSoundInitialized = 1;
}

extern "C" void func_020132d8(void) {
    if (gSoundInitialized == 0)
        return;
    Sound_UpdateMusicVolume();
    if (gSubSoundID >= 0) {
        ApproachLinear(gSubVolume, sSubVolumeTarget << 0xc, sVolumeRampStep);
        Sound_MoveVolume(&sSubHandle, gSubVolume >> 0xc, 0);
        if (gSubVolume == 0) {
            gSubSoundID = -1;
            NNS_SndPlayerStopSeq(&sSubHandle, 0);
        }
    }
    int s = Sound_UpdateMusicTrackMode();
    if (s >= 0) {
        FadeMusicToTrackMode(&sMusicHandle, s);
    }
    UpdateMusicTrackVolumes(&sMusicHandle);
    NNS_SndMain();
    SndRegTable_StopUnused(&data_0209b53c);
}

namespace Sound {

void LoadAndSetMusic_Layer1(int j)
{
    sMusicTrackMode = -1;
    gMusicTrackModeOverride = -1;
    data_0209b48c = 0;
    if (j < 0) {
        NNS_SndPlayerStopSeq(&sMusicHandle, 0);
    } else {
        if (!(gSubSoundID >= 0 && gCurrentMusicID >= 0 && sLayer1Music == j))
            Sound_StartSeq(&sMusicHandle, j);
        Sound_MoveVolume(&sMusicHandle, 0x7f, 0);
        NNS_SndPlayerStopSeq(&sSubHandle, 0);
    }
    gCurrentMusicID = j;
    sLayer1Music = j;
    Sound_ResetMusicState();
}

}

int Sound_UpdateMusicTrackMode(void) {
    daPly_c *player = gPlayers[gLocalPlayerId];
    int state;
    int flag;
    int result;

    if (player == 0)
        return -1;
    flag = (player->mIsUnderwater != 0);
    state = gCurrentSublevel;
    result = -1;
    if (state == 8) {
        result = gMusicTrackModeOverride;
        if (result < 0) {
            if (flag)
                result = 0;
            else
                result = 1;
        }
    } else if (state == 9) {
        result = flag ? 1 : 2;
    } else if (state == 0x12) {
        if (gCurrentAreaId == 0)
            result = 1;
        else
            result = flag ? 0 : 2;
    } else if (state == 0xc) {
        if (gCurrentAreaId == 0)
            data_0209b48c = Sound_PlayIfNotActive(data_0209b48c, 3, 0x18d, 0);
        result = (gCurrentAreaId == 0) ? 4 : 3;
    } else if (state == 0xd) {
        result = (player->mPos.y < -0x1c2000) ? 5 : 6;
    } else if (state == 0x15) {
        result = (player->mPos.y < 0) ? 5 : 6;
    }
    if (result >= 0 && result != sMusicTrackMode) {
        sMusicTrackMode = result;
        return result;
    }
    return -1;
}

namespace Sound {

void StopLoadedMusic_Layer1(unsigned int arg)
{
    gCurrentMusicID = ~0u;
    NNS_SndPlayerStopSeq(&sMusicHandle, arg);
}

void PauseMusic(void)
{
    int state = gCurrentSublevel;
    if (state == 2 || state == 5 || state == 4 || state == 0x32) {
        if (sSavedMusicVolume < 0) {
            sSavedMusicVolume = sMusicVolumeTarget;
            sSavedSubVolume = sSubVolumeTarget;
            sMusicVolumeTarget = 0x40;
            sSubVolumeTarget = 0x40;
            sVolumeRampStep = 0xc999;
        }
    } else {
        NNS_SndPlayerPauseByPlayerNo(0, 1);
        NNS_SndPlayerPauseByPlayerNo(1, 1);
    }
    Sound_StopPlayerAndSceneEffects();
    NNS_SndPlayerStopSeqByPlayerNo(0xd, 1);
}

void UnpauseMusic(void)
{
    signed char s = gCurrentSublevel;
    if (s == 2 || s == 5 || s == 4 || s == 0x32) {
        signed char saved = sSavedMusicVolume;
        if (saved < 0) return;
        sMusicVolumeTarget = saved;
        signed char saved2 = sSavedSubVolume;
        sSubVolumeTarget = saved2;
        sSavedMusicVolume = -1;
        return;
    }
    NNS_SndPlayerPauseByPlayerNo(0, 0);
    NNS_SndPlayerPauseByPlayerNo(1, 0);
}

}

extern "C" void Sound_LowerMusicVolume(void) {
    if (sSavedMusicVolume >= 0)
        return;
    sSavedMusicVolume = sMusicVolumeTarget;
    sSavedSubVolume = sSubVolumeTarget;
    sMusicVolumeTarget = 0x40;
    sSubVolumeTarget = 0x40;
    sVolumeRampStep = 0xc999;
}

void Sound_RestoreMusicVolume(void) {
    signed char v = sSavedMusicVolume;
    if (v < 0) return;
    sMusicVolumeTarget = v;
    sSubVolumeTarget = sSavedSubVolume;
    sSavedMusicVolume = -1;
}

void Sound_StopMinigameMusicAndEffects(void *c) {
    NNS_SndPlayerStopSeqByPlayerNo(0, (int)c);
    NNS_SndPlayerStopSeqByPlayerNo(1, (int)c);
    NNS_SndPlayerStopSeqByPlayerNo(0xe, (int)c);
    NNS_SndPlayerStopSeqByPlayerNo(0x15, (int)c);
    NNS_SndPlayerStopSeqByPlayerNo(0x1f, (int)c);
}

void Sound_StopMinigameEffects(int a) {
    NNS_SndPlayerStopSeqByPlayerNo(0xe, a);
}

void Sound_UpdateMusicVolume(void) {
    ApproachLinear(gMusicVolume, sMusicVolumeTarget << 12, sVolumeRampStep);
    Sound_MoveVolume(&sMusicHandle, gMusicVolume >> 12, 0);
}

namespace Sound {
int ChangeMusicVolume(unsigned int a, int b) {
    sMusicVolumeTarget = a;
    sVolumeRampStep = b;
    return gMusicVolume == (sMusicVolumeTarget << 12);
}
}

namespace Sound {
bool PlaySub(unsigned int a, unsigned int b, unsigned int c, int d, int e) {
    int x;
    if (c == 0) {
        /* e is a word-sized flag: retail tests it with a full-word ldr, never ldrb. */
        if (!e) {
            x = gSubSoundID;
            if ((x >= 0 && x != a) ||
                (gSubVolume == 0 && sMusicVolumeTarget == b && gMusicVolume == (b << 12)))
                return true;
        }
    } else {
        x = gSubSoundID;
        if (x < 0 || e) {
            if (x != a) {
                gSubSoundID = a;
                if (a != 0x35 && a != 0x36) {
                    if (a != 0x2e)
                        gSubVolume = c & 0xff;
                }
                Sound_StartSeq(&sSubHandle, a);
            }
        } else if (x != a) {
            return false;
        }
    }
    sMusicVolumeTarget = (signed char)b;
    sSubVolumeTarget = (signed char)c;
    sVolumeRampStep = d;
    return gMusicVolume == (b << 12) && gSubVolume == (c << 12);
}
}

namespace Sound {

void LoadAndSetMusic_Layer3(unsigned int musicId)
{
    sLayer3Music = musicId;
    Sound_StartSeq(&sMusicHandle, musicId);
}

void StopLoadedMusic_Layer3(void)
{
    int a = gCurrentMusicID;
    if (a < 0) {
        if (sLayer3Music < 0)
            return;
    }
    sLayer3Music = -1;
    int b = sLayer1Music;
    if (a == b) {
        int e440 = sLayer2Music;
        if (e440 >= 0) {
            Sound_StartSeq(&sMusicHandle, e440);
            return;
        }
    }
    if (a < 0 || b < 0)
        NNS_SndPlayerStopSeq(&sMusicHandle, 0);
    else
        Sound_StartSeq(&sMusicHandle, a);
}

void SetMusic(unsigned int j1, unsigned int j2)
{
    if (j1 != gLocalPlayerId)
        return;
    if (gCurrentMusicID < 0) {
        if (sLayer1Music >= 0)
            return;
    }
    int e = sLayer3Music;
    gCurrentMusicID = j2;
    if (e >= 0) return;
    Sound_StartSeq(&sMusicHandle, j2);
}

/* ONE parameter, although this symbol used to be spelled with two (`...Ejj`).
   The second was never read here, and every ROM call site passes a single
   argument -- `LDRB r0, [...]; BL`, r1 untouched. The extra `j` kept the symbol
   unspellable from C++: a truthful declaration mangled to ...Ej and matched
   nothing, so callers had to hand-spell the two-parameter name and pass one
   argument. The symbol is now ...Ej and include/Sound.h declares it. */
void EndMusic(unsigned int playerNo) {
    if (gCurrentMusicID < 0)
        return;
    if (playerNo != gLocalPlayerId)
        return;
    int e43c = sLayer1Music;
    int e444 = sLayer3Music;
    gCurrentMusicID = e43c;
    if (e444 >= 0) return;
    int e440 = sLayer2Music;
    if (e440 >= 0) {
        Sound_StartSeq(&sMusicHandle, e440);
        return;
    }
    if (e43c >= 0) {
        Sound_StartSeq(&sMusicHandle, e43c);
        return;
    }
    NNS_SndPlayerStopSeq(&sMusicHandle, 0);
}

void LoadAndSetMusic_Layer2(unsigned int j)
{
    int a = gCurrentMusicID;
    int b = sLayer1Music;
    sLayer2Music = j;
    if (a != b) return;
    Sound_StartSeq(&sMusicHandle, j);
}

void StopLoadedMusic_Layer2(void)
{
    int a = gCurrentMusicID;
    if (a < 0) {
        if (sLayer2Music < 0)
            return;
    }
    sLayer2Music = -1;
    if (a < 0) {
        NNS_SndPlayerStopSeq(&sMusicHandle, 0);
        return;
    }
    Sound_StartSeq(&sMusicHandle, a);
}

}

void Sound_SetTrackParams(NNSSndHandle *handle, int flags, int c, int d, int e) {
    if (flags & 1)
        NNS_SndPlayerSetTrackVolume(handle, 0xffff, c);
    if (flags & 2)
        NNS_SndPlayerSetTrackPitch(handle, 0xffff, d);
    if (flags & 4)
        NNS_SndPlayerSetTrackPan(handle, 0xffff, e - 0x40);
}

namespace Sound {

unsigned int Play2D(unsigned int j1, unsigned int j2) {
    return Player_PlaySoundEffect(&data_0209b4a4, j1, j2);
}
}

void Sound_Play2DWithParams(int a0, int a1, int a2, int a3, int a4, int a5) {
    Player_PlaySoundEffect(&data_0209b4a4, a0, a1);
    Sound_SetTrackParams(&data_0209b4a4, a2, a3, a4, a5);
}

void Sound_Play2DWithPan(int r0, int r1, int r2, int r3) {
    Player_PlaySoundEffect(&data_0209b4a4, r0, r1);
    NNS_SndPlayerSetTrackPan(&data_0209b4a4, r2, r3);
}

extern "C" unsigned int func_02012790(unsigned int a) {
    return Sound::Play2D(2, a);
}

extern "C" unsigned int func_0201277c(unsigned int a) {
    return Sound::Play2D(3, a);
}

namespace Sound {

unsigned int PlayBank3_2D(unsigned int a)
{
    return Play2D(3, a);
}

unsigned int PlayBank2_2D(unsigned int a)
{
    return Play2D(2, a);
}

}

extern "C" void Sound_PlayBank2AtScreenX(int a, int b) {
    Sound_Play2DWithParams(2, a, 4, 0, 0, Sound_ScreenXToPan(b));
}

int Sound_ScreenXToPan(int a) {
    int r = a * 0x4c / 0x100000 + 0x1a;
    if (r < 0x1a) return 0x1a;
    if (r > 0x66) return 0x66;
    return r;
}

void Sound_PlayBank2WithParams(int a0, int a1, int a2, int a3, int s0) {
    Sound_Play2DWithParams(2, a0, a1, a2, a3, s0);
}

void func_02012694(unsigned int id, const Vector3 *v) {
    Sound::Play(3, id, *v);
}

extern "C" void func_0201267c(unsigned int id, const Vector3 *v) {
    Sound::Play(3, id, *v);
}

namespace Sound {

void PlayBank3(u32 id, const Vector3 &pos)
{
    Play(3, id, pos);
}

void PlayBank0(u32 id, const Vector3 &pos)
{
    Play(0, id, pos);
}

void Play(unsigned int j1, unsigned int j2, const Vector3 &v)
{
    char *s = (char *)NNS_SndArcGetSeqArcParam(j1, j2);
    int t = (unsigned char)s[5];
    if (t == 9 || t == 2) {
        SoundSlot *slot = AllocSoundSlot(&v, j1, j2);
        if (slot == 0)
            return;
        Player_PlaySoundEffect(&slot->handle, j1, j2);
        SetSlotVolumeAndPan(slot, &v);
        return;
    }
    if (IsSoundInRange(&v, j1, j2) == 0)
        return;
    Player_PlaySoundEffect(&data_0209b4a4, j1, j2);
    SetVolumeAndPanFromPos(&data_0209b4a4, &v);
}

}

extern "C" void Sound_PlayAtSpeed(int a, int b, const Vector3 *c, int d) {
    int r4 = func_02048a18(b, d);
    if (IsSoundInRange(c, a, r4) == 0)
        return;
    Player_PlaySoundEffect(&data_0209b4a4, a, r4);
    SetVolumePitchAndPanFromPosAndSpeed(&data_0209b4a4, c, d);
}

int Sound_PlayIfNotActive(int a, int b, int c, short d) {
    SndRegEntry *o = (SndRegEntry *)SndRegTable_Find(&data_0209b53c, a);
    if (o) {
        o->inUse = 1;
        return o->id;
    }
    return data_0209b53c.Play(b, c, d);
}

int Sound_PlayIfNotActiveWithParams(int a, int b, int c, int d, int e, int f, int g, short h) {
    int dd = (int)(((long long)d));
    int x;
    SndRegEntry *p;

    x = Sound_PlayIfNotActive(a, b, c, h);
    p = (SndRegEntry *)SndRegTable_Find(&data_0209b53c, x);
    if (p != 0)
        Sound_SetTrackParams(&p->handle, dd, e, f, g);
    return x;
}

void SetVolumeAndPanForSound(NNSSndHandle *handle, int type, int code, const Vector3 *arg) {
    if (type == 3 && code >= 0x100 && code <= 0x103) {
        SetBirdAndFallVolumeAndPan(handle, arg);
        return;
    }
    if (type == 3 && code == 0x18d) {
        SetTeresaVolumeAndPan(handle, arg);
        return;
    }
    if (type == 3 && code == 0x81) {
        SetBirdAndFallVolumeAndPan(handle, arg);
        return;
    }
    SetVolumeAndPanFromPos(handle, arg);
}

namespace Sound {

int PlayLong(u32 handle, u32 a, u32 b, const Vector3 &pos, s16 e)
{
    if (IsSoundInRange(&pos, a, b) == 0)
        return 0;

    SndRegEntry *slot = (SndRegEntry *)SndRegTable_Find(&data_0209b53c, handle);
    if (slot) {
        slot->inUse = 1;
        SetVolumeAndPanForSound(&slot->handle, a, b, &pos);
        return slot->id;
    }

    return data_0209b53c.PlayAt(a, b, &pos, e);
}

}

extern "C" int Sound_PlayBank2IfNotActive(int handle, int sound, short arg) {
    return Sound_PlayIfNotActive(handle, 2, sound, arg);
}

extern "C" int Sound_PlayLongAtSpeed(int a0, int a1, int a2, const Vector3 *a3, int a4, short a5) {
    SndRegEntry *p;
    if (IsSoundInRange(a3, a1, a2) == 0)
        return 0;
    p = (SndRegEntry *)SndRegTable_Find(&data_0209b53c, a0);
    if (p != 0) {
        p->inUse = 1;
        SetVolumeAndPanFromPosAndSpeed(&p->handle, a3, a4);
        return p->id;
    }
    return data_0209b53c.PlayAtSpeed(a1, a2, a3, a4, a5);
}

extern "C" int Sound_PlayLongWithPitch(int handle, int a1, int a2, int a3, int s0,
                                       const Vector3 *s1, short s2) {
    SndRegEntry *e;
    if (IsSoundInRange(s1, a1, a2) == 0)
        return 0;
    e = (SndRegEntry *)SndRegTable_Find(&data_0209b53c, handle);
    if (e != 0) {
        NNSSndHandle *slot = &e->handle;
        e->inUse = 1;
        SetVolumeAndPanFromPos(slot, s1);
        NNS_SndPlayerSetTrackPitch(slot, a3, s0);
        return e->id;
    } else {
        int n = data_0209b53c.PlayAt(a1, a2, s1, s2);
        SndRegEntry *e2 = (SndRegEntry *)SndRegTable_Find(&data_0209b53c, n);
        if (e2 != 0)
            NNS_SndPlayerSetTrackPitch(&e2->handle, a3, s0);
        return n;
    }
}

unsigned int Sound_PlayCharVoice2D(unsigned int a, unsigned int b) {
    return Sound::Play2D(1, b + data_02075250[a]);
}

namespace Sound {

unsigned int PlayCharVoice(unsigned int a, unsigned int b, const Vector3 &v)
{
    return ((unsigned int (*)(unsigned int, unsigned int, const Vector3 &))Play)(
        1, b + data_02075250[a], v);
}

}

int Sound_PlayLongCharVoice(unsigned int p0, unsigned int p1, unsigned int p2, const Vector3 *p3,
                            short p4) {
    p2 += data_02075250[p1];
    return Sound::PlayLong(p0, 1, p2, *p3, p4);
}

namespace Sound {

void LoadGroupAndSetBank(int a, int b)
{
    if (func_0203d974() != 0) {
        if (a != 0x2f) return;
        func_0203d7d4(Sound_LoadGroup((void *)a, sSndHeap));
        sCurrentBank = b;
        sLoadedGroup = a;
        return;
    }
    if (a == 0) {
        Sound_LoadGroup((void *)a, sSndHeap);
        data_0209b4a8 = NNS_SndHeapSaveState(sSndHeap);
    } else if (sLoadedGroup != a) {
        NNS_SndHeapLoadState(sSndHeap, data_0209b4a8);
        Sound_LoadGroup((void *)a, sSndHeap);
        data_0209b484 = NNS_SndHeapSaveState(sSndHeap);
    }
    sCurrentBank = b;
    sLoadedGroup = a;
    sPlayerVoiceGroup = 0;
}

void LoadInitialGroup(int group)
{
    LoadGroupAndSetBank(group, 0x20);
}

void UnsetPlayerVoiceGroup(void)
{
    sPlayerVoiceGroup = 0;
}

}

void Sound_LoadPlayerVoiceGroup(void *self) {
    if (!func_0203d974()) {
        NNS_SndHeapLoadState(sSndHeap, data_0209b484);
        Sound_LoadGroup(self, sSndHeap);
        data_0209b488 = NNS_SndHeapSaveState(sSndHeap);
    }
    sPlayerVoiceGroup = (unsigned char)(int)self;
}

namespace Sound {

void ResetPlayerVoiceGroup(void)
{
    if (func_0203d974() == 0) {
        NNS_SndHeapLoadState(sSndHeap, data_0209b484);
    }
    sPlayerVoiceGroup = 0;
}

}

int Sound_LoadPlayerBgmGroup(void *c) {
    int x = func_0203d974();
    if (x != 0) return x;
    NNS_SndHeapLoadState(sSndHeap, data_0209b488);
    return Sound_LoadGroup(c, sSndHeap);
}

void *Sound_AllocRemainingHeap(int *out) {
    int r = NNS_SndHeapGetFreeSize(sSndHeap);
    void *block = NNS_SndHeapAlloc(sSndHeap, r, 0, 0, 0);
    if (out != 0)
        *out = r;
    return block;
}

int Player_PlaySoundEffect(NNSSndHandle *handle, int seqArcNo, int index) {
    if (gSoundInitialized == 0)
        return 1;
    if (seqArcNo != 3)
        return NNS_SndArcPlayerStartSeqArc(handle, seqArcNo, index);
    return NNS_SndArcPlayerStartSeqArcEx(handle, -1, sCurrentBank, -1, seqArcNo, index);
}

int Sound_StartSeq(NNSSndHandle *handle, int x) {
    int r4 = NNS_SndArcPlayerStartSeq(handle, x);
    if (r4 != 0 && handle == &sMusicHandle) {
        ResetMusicTrackVolumes();
        Sound_UpdateMusicTrackMode();
        if (sMusicTrackMode >= 0) {
            SetMusicTrackMode(handle, sMusicTrackMode);
        }
    }
    return r4;
}

extern "C" void Sound_BeginSleep(void) {
    BeginSleep();
}

extern "C" void Sound_EndSleep(void) {
    EndSleep();
}

extern "C" void Sound_ChangeOutputEffect(int self) {
    if (gSoundInitialized == 0)
        return;
    switch (self) {
    case 1:
        SetSceneVoiceCountSurround();
        break;
    case 2:
        SetSceneVoiceCountHeadphone();
        break;
    default:
        SetSceneVoiceCountNormal();
        break;
    }
    NNS_SndCaptureChangeOutputEffect(self);
}

extern "C" void Sound_SetRangeKpa(void) {
    SetSoundRangeKpa();
}

extern "C" void Sound_SetRangeBombking(void) {
    SetSoundRangeBombking();
}

void Sound_SetRangeBtn(void) {
    SetSoundRangeBtn();
}

extern "C" void Sound_SetRangeIwante(void) {
    SetSoundRangeIwante();
}

void Sound_SetRangeKuriKing(void) {
    Sound::SetSoundRangeKuriKing();
}

void Sound_SetRangeTrs(void) {
    SetSoundRangeTrs();
}

extern "C" void Sound_SetRangeKingDonketu(void) {
    Sound::SetSoundRangeKingDonketu();
}

extern "C" void Sound_ResetRange(void) {
    Sound::SetSoundRangeDefault();
}

void DisableSoundPlayersForCredits(void) {
    u32 i;
    s32 zero;
    zero = 0;
    for (i = 0; i < 10; i++)
        Sound::Player::SetPlayableSeqCount(sPlayerSeqLimits[i].playerID, zero);
}

void RestoreSoundPlayers(void) {
    u32 i;
    for (i = 0; i < 10; i++)
        Sound::Player::SetPlayableSeqCount(sPlayerSeqLimits[i].playerID,
                                           sPlayerSeqLimits[i].maxSeq);
}

void Sound_StopPlayerAndSceneEffects(void) {
    unsigned int i;
    unsigned char *p = (unsigned char *)data_02075258;
    for (i = 0; i < 11; i++) {
        NNS_SndPlayerStopSeqByPlayerNo(*p, 1);
        p = p + 1;
    }
}

void Sound_PauseMusicAndStopEffects(void) {
    NNS_SndPlayerPauseByPlayerNo(0, 1);
    NNS_SndPlayerPauseByPlayerNo(1, 1);
    Sound_StopPlayerAndSceneEffects();
}

void Sound_ResetMusicState(void) {
    int v = gSubSoundID;
    gMusicVolume = 0x7f000;
    sMusicVolumeTarget = 0x7f;
    sVolumeRampStep = 0x7f000;
    if (v >= 0) {
        gSubSoundID = -1;
        NNS_SndPlayerStopSeq(&sSubHandle, 0);
    }
    sLayer3Music = -1;
    sLayer2Music = -1;
    gSubVolume = 0;
    sSubVolumeTarget = 0;
    sSavedMusicVolume = -1;
}

void SndRegEntry::Start(int a1, int a2, int a3, short a5) {
    id = a1;
    fadeFrames = a5;
    inUse = 1;
    prev = 0;
    next = 0;
    Player_PlaySoundEffect(&handle, a2, a3);
}

void SndRegEntry::StartAt(int a1, int a2, int a3, const Vector3 *s0, short s1) {
    Start(a1, a2, a3, s1);
    SetVolumeAndPanForSound(&handle, a2, a3, s0);
}

void SndRegEntry::StartAtSpeed(int a1, int a2, int a3, const Vector3 *s0, int s1, short s2) {
    Start(a1, a2, a3, s2);
    SetVolumeAndPanFromPosAndSpeed(&handle, s0, s1);
}

int SndRegEntry::Stop() {
    NNS_SndPlayerStopSeq(&handle, fadeFrames);
    id = 0;
    return 0;
}

void SndRegTable_Clear(void *vc) {
    SndRegTable *c = (SndRegTable *)vc;
    int i;
    SndRegEntry *p = c->entries;
    do {
        p->id = 0;
        p++;
    } while (p != c->entries + 64);
    c->counter = 0;
    c->cursor = 0;
    for (i = 0; i < 16; i++) c->buckets[i] = 0;
}

void SndRegTable::InitHandles() {
    SndRegEntry *p = entries;
    int i;
    for (i = 0; i < 64; i++) {
        NNS_SndHandleInit(&p->handle);
        p++;
    }
}

void SndRegTable_StopUnused(void *vbase) {
    SndRegTable *base = (SndRegTable *)vbase;
    SndRegEntry *e = base->entries;
    int i;
    for (i = 0; i < 64; i++) {
        if (e->id) {
            if (e->inUse == 1) {
                e->inUse = 0;
            } else {
                SndRegTable_Remove((char *)base, (char *)e);
                base->cursor = (unsigned char)i;
            }
        }
        e++;
    }
}

void SndRegTable_StopAll(void *vbase) {
    SndRegTable *base = (SndRegTable *)vbase;
    SndRegEntry *e = base->entries;
    int i;
    for (i = 0; i < 64; i++) {
        if (e->id) {
            e->inUse = 0;
            SndRegTable_Remove((char *)base, (char *)e);
            base->cursor = (unsigned char)i;
        }
        e++;
    }
}

void *SndRegTable_Find(SndRegTable *table, int id) {
    if (id == 0) return 0;
    SndRegTable *reg = table;
    int idx = id & 0xf;
    SndRegEntry *node = reg->buckets[idx];
    while (node) {
        if (id == node->id)
            return node;
        node = node->next;
    }
    return 0;
}

int SndRegTable::Play(int a1, int a2, short a3) {
    int i = 0;
    do {
        if (entries[cursor].id == 0) {
            counter += 1;
            if (counter == 0) {
                counter += 1;
            }
            entries[cursor].Start(counter, a1, a2, a3);
            SndRegTable_Link(this, &entries[cursor]);
            return counter;
        }
        cursor = (cursor + 1) % 64;
    } while (++i < 64);
    return 0;
}

int SndRegTable::PlayAt(int a1, int a2, const Vector3 *a3, short s1) {
    int i;
    for (i = 0; i < 64; i++) {
        if (entries[cursor].id == 0) {
            counter += 1;
            if (counter == 0)
                counter += 1;
            entries[cursor].StartAt(counter, a1, a2, a3, s1);
            SndRegTable_Link(this, &entries[cursor]);
            return counter;
        }
        cursor = (cursor + 1) % 64;
    }
    return 0;
}

int SndRegTable::PlayAtSpeed(int a1, int a2, const Vector3 *a3, int s0, short s1) {
    SndRegTable *reg = this;
    int i;
    for (i = 0; i < 64; i++) {
        if (reg->entries[reg->cursor].id == 0) {
            reg->counter = reg->counter + 1;
            if (reg->counter == 0)
                reg->counter = reg->counter + 1;
            reg->entries[reg->cursor].StartAtSpeed(reg->counter, a1, a2, a3, s0, s1);
            SndRegTable_Link(this, &reg->entries[reg->cursor]);
            return reg->counter;
        }
        reg->cursor = (u8)((reg->cursor + 1) % 64);
    }
    return 0;
}

void SndRegTable_Link(SndRegTable *table, SndRegEntry *n) {
    SndRegTable *reg = table;
    SndRegEntry *e = n;
    int idx = e->id & 0xf;
    SndRegEntry *head = reg->buckets[idx];
    if (head == 0) {
        reg->buckets[idx] = e;
    } else {
        head->prev = e;
        e->next = reg->buckets[idx];
        reg->buckets[idx] = e;
    }
}

int SndRegTable_Remove(char *table, char *n) {
    SndRegTable *reg = (SndRegTable *)table;
    SndRegEntry *e = (SndRegEntry *)n;
    SndRegEntry *prev = e->prev;
    SndRegEntry *next = e->next;
    if (prev == 0) {
        int idx = e->id & 0xf;
        reg->buckets[idx] = next;
    } else {
        prev->next = next;
    }
    if (next) {
        next->prev = prev;
    }
    return ((SndRegEntry *)n)->Stop();
}

/* re-hosted arm9 data */
/* The sound driver's mixer state, SaveBlock and the save-file tables up to
   Timer's state; interior labels keep their symbols.txt addresses. */
u8 data_0209ba84[0x1348];
