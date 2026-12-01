/* Sequence-player low-level core: byte-stream cache/readers, track and player
 * initialization, per-tick player update. These thirteen contiguous rows end at
 * the SNDi_SetTrackParam hole; the middle API rows and high-level control rows
 * of the sequence player remain separate because the three IPA-shaped rows in
 * between have no genuine-C expression under the pinned compiler.
 *
 * SM64-specific layout facts, derived from retail disassembly:
 *  - struct SNDPlayer is 0x24 bytes, but unlike HG the player flags are plain
 *    bytes: active at +0 (whole-byte tests/stores), paused at +1, playerId at
 *    +2 (HG has bitfield flags at +0 and playerId at +1).
 *  - struct SNDTrack is the HG 0x40-byte layout with the bitfield flags byte,
 *    except that nothing ever reads or writes offset +1 (no panRange init in
 *    InitTrack, no panRange use in UpdateTrackChannel).
 *  - PlayerSeqMain (fn_02384C1C) takes only the player; there is no playNotes
 *    argument and no prepared flag in SND_StartSeq/SND_SeqMain.
 *
 * Source order is reverse retail placement order, as required for mwccarm's
 * .text input-section order.  Extern symbols outside the span keep their
 * repo fn_023xxxxx names; data objects use typed views of the syms.txt names.
 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

#define SND_PLAYER_COUNT_ 16
#define SND_TRACK_COUNT_PER_PLAYER_ 16
#define SND_INVALID_TRACK_INDEX_ 0xFF

struct SNDBankData;

struct SNDLfoParam {
    u16 data[3];
};

struct SNDTrack {
    struct {
        u8 active : 1;
        u8 noteWait : 1;
        u8 muted : 1;
        u8 tie : 1;
        u8 noteFinishWait : 1;
        u8 portamento : 1;
        u8 cmp : 1;
        u8 channelMask : 1;
    } flags;                    // 0x00
    u8 pad01;                   // 0x01 (HG panRange; never touched in this build)
    u16 program;                // 0x02
    u8 volume;                  // 0x04
    u8 expression;              // 0x05
    s8 pitchBend;               // 0x06
    u8 bendRange;               // 0x07
    s8 pan;                     // 0x08
    s8 extPan;                  // 0x09
    s16 extFader;               // 0x0A
    s16 extPitch;               // 0x0C
    u8 envAttack;               // 0x0E
    u8 envDecay;                // 0x0F
    u8 envSustain;              // 0x10
    u8 envRelease;              // 0x11
    u8 priority;                // 0x12
    s8 transpose;               // 0x13
    u8 portamentoKey;           // 0x14
    u8 portamentoTime;          // 0x15
    s16 sweepPitch;             // 0x16
    struct SNDLfoParam mod;     // 0x18
    u16 channelMask;            // 0x1E
    s32 wait;                   // 0x20
    const u8 *base;             // 0x24
    const u8 *cur;              // 0x28
    const u8 *posCallStack[3];  // 0x2C
    u8 loopCount[3];            // 0x38
    u8 callStackDepth;          // 0x3B
    struct SNDExChannel *channelLLHead; // 0x3C
}; // size = 0x40

struct SNDPlayer {
    u8 active;                  // 0x00 plain byte in this build
    u8 paused;                  // 0x01 plain byte in this build
    u8 playerId;                // 0x02 (HG: +1)
    u8 pad03;                   // 0x03
    u8 prio;                    // 0x04
    u8 volume;                  // 0x05
    s16 extFader;               // 0x06
    u8 tracks[SND_TRACK_COUNT_PER_PLAYER_]; // 0x08
    u16 tempo;                  // 0x18
    u16 tempoRatio;             // 0x1A
    u16 tempoCounter;           // 0x1C
    u8 pad1E[2];                // 0x1E
    struct SNDBankData *bank;   // 0x20
}; // size = 0x24

struct SNDExChannel {
    u8 pad00[0x22];
    u8 priority;                // 0x22
    u8 pad23[0x2D];
    struct SNDExChannel *channelLLNext; // 0x50
};

struct SNDWork {
    u8 channels[0x540];
    struct SNDPlayer players[SND_PLAYER_COUNT_]; // 0x540
    struct SNDTrack tracks[32];                  // 0x780
};

struct SNDSharedWork {
    u32 finishedCommandTag;     // 0x0
    u32 playerStatus;           // 0x4
    u8 pad08[0x18];             // 0x8
    struct {
        s16 localVars[16];      // +0x00
        u32 tickCounter;        // +0x20
    } players[SND_PLAYER_COUNT_]; // 0x20, stride 0x24
    s16 globalVars[16];
};

/* The sequence byte cache: bounds plus a 16-byte window, addressed as one
 * object at 0x038075A8 (the byte window base 0x038075B0 is +8 inside it). */
typedef struct SeqCache {
    const u8 *start;
    const u8 *end;
    u32 words[4];
} SeqCache;

SeqCache sSeqDataCache;
extern struct SNDWork SNDi_Work;
extern struct SNDSharedWork *SNDi_SharedWork;

/* same-module functions outside the experimental span */
extern void fn_0238592C(struct SNDPlayer *player);              /* FinishPlayer */
extern void fn_023857E0(struct SNDTrack *track, struct SNDPlayer *player); /* UpdateTrackChannel: 2 args in this build, no release use */
extern int fn_02384C1C(struct SNDPlayer *player);               /* PlayerSeqMain */
extern s16 *fn_02384BD8(struct SNDPlayer *player, int index);   /* GetVariablePtr */
/* other sound-library functions */
extern int fn_02384508(struct SNDExChannel *chn);               /* SND_IsExChannelActive */
extern void fn_02384524(struct SNDExChannel *chn, int release); /* SND_SetExChannelRelease */
extern void fn_02384518(struct SNDExChannel *chn);              /* SND_ReleaseExChannel */
extern void fn_023843C0(struct SNDExChannel *chn);              /* SND_FreeExChannel */
extern void fn_02384124(struct SNDLfoParam *param);             /* SND_InitLfoParam */
extern int fn_02383828(void);                                   /* SND_CalcRandom */

void InitCache(const u8 *pos);
int CacheReadByte(const u8 *pos);
int ReadByte(struct SNDTrack *track);
u32 Read16(struct SNDTrack *track);
u32 Read24(struct SNDTrack *track);
int ReadVarLen(struct SNDTrack *track);
int ReadArg(struct SNDTrack *track, struct SNDPlayer *player, int type);
void InitTrack(struct SNDTrack *track);
void StartTrack(struct SNDTrack *track, const u8 *base, u32 offset);
void InitPlayer(struct SNDPlayer *player, struct SNDBankData *bank);
void ReleaseTrackChannelAll(struct SNDTrack *track, struct SNDPlayer *player, int release);
int PlayerSeqTick(struct SNDPlayer *player);
struct SNDTrack *GetPlayerTrack(struct SNDPlayer *player, int index);

/* ===== row 02385EF0: InitCache ===== */
void InitCache(const u8 *pos) {
    const u32 *src = (const u32 *)((u32)pos & ~3u);
    sSeqDataCache.start = (const u8 *)src;
    sSeqDataCache.end = (const u8 *)src + 16;
    sSeqDataCache.words[0] = src[0];
    sSeqDataCache.words[1] = src[1];
    sSeqDataCache.words[2] = src[2];
    sSeqDataCache.words[3] = src[3];
}

/* ===== row 02385EA0: CacheReadByte ===== */
int CacheReadByte(const u8 *pos) {
    if ((u32)pos < (u32)sSeqDataCache.start || (u32)pos >= (u32)sSeqDataCache.end)
        InitCache(pos);
    return ((const u8 *)sSeqDataCache.words)[(u32)pos - (u32)sSeqDataCache.start];
}

/* ===== row 02385E78: ReadByte ===== */
int ReadByte(struct SNDTrack *track) {
    int value = CacheReadByte(track->cur);
    ++track->cur;
    return value;
}

/* ===== row 02385E20: Read16 ===== */
u32 Read16(struct SNDTrack *track) {
    int lo = CacheReadByte(track->cur);
    ++track->cur;
    u32 result = (u16)(lo | (CacheReadByte(track->cur) << 8));
    ++track->cur;
    return result;
}

/* ===== row 02385DB4: Read24 ===== */
u32 Read24(struct SNDTrack *track) {
    int b0 = CacheReadByte(track->cur);
    ++track->cur;
    int pair = b0 | (CacheReadByte(track->cur) << 8);
    ++track->cur;
    int result = pair | (CacheReadByte(track->cur) << 16);
    ++track->cur;
    return result;
}

/* ===== row 02385D74: ReadVarLen ===== */
int ReadVarLen(struct SNDTrack *track) {
    int acc = 0;
    int byte;
    do {
        byte = CacheReadByte(track->cur);
        ++track->cur;
        acc = (byte & 0x7F) | (acc << 7);
    } while (byte & 0x80);
    return acc;
}

/* ===== row 02385CCC: ReadArg ===== */
int ReadArg(struct SNDTrack *track, struct SNDPlayer *player, int type) {
    int result;
    int low;
    int high;
    int span;
    int rnd;
    s16 *row;

    switch (type) {
    case 0:
        result = ReadByte(track);
        break;
    case 1:
        result = Read16(track);
        break;
    case 2:
        result = ReadVarLen(track);
        break;
    case 4:
        low = ReadByte(track);
        row = fn_02384BD8(player, low);
        if (row != 0)
            result = *row;
        break;
    case 3:
        low = Read16(track) << 16;
        high = (s16)Read16(track);
        rnd = fn_02383828();
        span = (high - (low >> 16) + 1) * rnd;
        high = span >> 16;
        result = high + (low >> 16);
        break;
    }
    return result;
}

/* ===== row 02385BDC: InitTrack ===== */
void InitTrack(struct SNDTrack *track) {
    track->base = 0;
    track->cur = 0;
    track->flags.noteWait = 1;
    track->flags.muted = 0;
    track->flags.tie = 0;
    track->flags.noteFinishWait = 0;
    track->flags.portamento = 0;
    track->flags.cmp = 1;
    track->flags.channelMask = 0;
    track->callStackDepth = 0;
    track->program = 0;
    track->priority = 64;
    track->volume = 127;
    track->expression = 127;
    track->extFader = 0;
    track->pan = 0;
    track->extPan = 0;
    track->pitchBend = 0;
    track->extPitch = 0;
    track->envAttack = 255;
    track->envDecay = 255;
    track->envSustain = 255;
    track->envRelease = 255;
    track->bendRange = 2;
    track->portamentoKey = 60;
    track->portamentoTime = 0;
    track->sweepPitch = 0;
    track->transpose = 0;
    track->channelMask = 0xFFFF;
    fn_02384124(&track->mod);
    track->wait = 0;
    track->channelLLHead = 0;
}

/* ===== row 02385BC8: StartTrack ===== */
void StartTrack(struct SNDTrack *track, const u8 *base, u32 offset) {
    track->base = base;
    track->cur = track->base + offset;
}

/* ===== row 02385B24: InitPlayer ===== */
void InitPlayer(struct SNDPlayer *player, struct SNDBankData *bank) {
    int i;
    i = 0;
    player->paused = 0;
    player->bank = bank;
    player->tempo = 120;
    player->tempoRatio = 0x100;
    player->tempoCounter = 0;
    player->volume = 127;
    player->extFader = 0;
    player->prio = 64;
    do {
        player->tracks[i] = SND_INVALID_TRACK_INDEX_;
        i++;
    } while (i < 16);
    if (SNDi_SharedWork != 0) {
        int j = 0;
        *(u32 *)((u8 *)SNDi_SharedWork + 36 * player->playerId + 0x40) = 0;
        do {
            *(s16 *)((u8 *)SNDi_SharedWork + 36 * player->playerId + 2 * j + 0x20) = -1;
            j++;
        } while (j < 16);
    }
}

/* ===== row 02385AB0: ReleaseTrackChannelAll ===== */
void ReleaseTrackChannelAll(struct SNDTrack *track, struct SNDPlayer *player, int release) {
    struct SNDExChannel *chn;
    int level;

    chn = track->channelLLHead;
    fn_023857E0(track, player);
    level = release & 0xFF;
    while (chn != 0) {
        if (fn_02384508(chn) != 0) {
            if (release >= 0)
                fn_02384524(chn, level);
            chn->priority = 1;
            fn_02384518(chn);
        }
        fn_023843C0(chn);
        chn = chn->channelLLNext;
    }
    track->channelLLHead = 0;
}

/* ===== row 023859F8: PlayerSeqTick ===== */
int PlayerSeqTick(struct SNDPlayer *player) {
    int count = 0;
    int span;

    while (player->tempoCounter >= 0xF0) {
        player->tempoCounter -= 240;
        count++;
    }
    if (SNDi_SharedWork != 0)
        *(u32 *)((u8 *)SNDi_SharedWork + 0x40 + 36 * player->playerId) += count;
    while (count > 0) {
        if (fn_02384C1C(player)) {
            fn_0238592C(player);
            break;
        }
        count--;
    }
    {
        u16 *counter;
        span = player->tempo * player->tempoRatio;
        counter = &player->tempoCounter;
        span = *counter + (span >> 8);
        *counter = span;
    }
    return span;
}

/* ===== row 023859CC: GetPlayerTrack ===== */
struct SNDTrack *GetPlayerTrack(struct SNDPlayer *player, int index) {
    int track;

    if (index > SND_TRACK_COUNT_PER_PLAYER_ - 1)
        return 0;
    track = player->tracks[index];
    if (track == SND_INVALID_TRACK_INDEX_)
        return 0;
    return SNDi_Work.tracks + track;
}
