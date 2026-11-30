/* snd_seq.c top-of-file public control API fragment: SND_SetTrackMute,
 * SND_PauseSeq, SND_StopSeq, SND_StartSeq, SND_SeqMain, SND_SetSeqAuxPanning.
 * Genuine descending order, no pragmas; see proto_work/sndseq_monolith/.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;

#define SND_PLAYER_NUM 16
#define SND_TRACK_NUM 32
#define SND_TRACK_NUM_PER_PLAYER 16
#define SND_INVALID_TRACK_INDEX 0xff

struct SNDBankData;

typedef struct SNDPlayer {
    u8 active_flag;             // 0x00 plain byte in this build
    u8 pause_flag;              // 0x01 plain byte in this build
    u8 myNo;                    // 0x02
    u8 pad03;
    u8 prio;
    u8 volume;
    s16 extFader;
    u8 tracks[SND_TRACK_NUM_PER_PLAYER];
    u16 tempo;
    u16 tempo_ratio;
    u16 tempo_counter;
    u8 pad1E[2];
    struct SNDBankData *bank;
} SNDPlayer; // size = 0x24

typedef struct SNDTrack {
    u8 active_flag : 1;
    u8 note_wait : 1;
    u8 mute_flag : 1;
    u8 tie_flag : 1;
    u8 note_finish_wait : 1;
    u8 porta_flag : 1;
    u8 cmp_flag : 1;
    u8 channel_mask_flag : 1;
    u8 pad01[0x1D];
    u16 channel_mask;           // 0x1E
    u8 pad20[4];
    const u8 *base;             // 0x24
    const u8 *cur;              // 0x28
    u8 pad2C[0x14];
} SNDTrack; // size = 0x40

typedef struct SNDWork {
    u8 channels[0x540];
    SNDPlayer players[SND_PLAYER_NUM]; // 0x540
    SNDTrack tracks[SND_TRACK_NUM];    // 0x780
} SNDWork;

typedef struct SNDSharedWork {
    u32 finishedCommandTag;
    u32 playerStatus;
} SNDSharedWork;

extern SNDWork SNDi_Work;
extern SNDSharedWork *SNDi_SharedWork;

/* fragment-A statics in the genuine file; extern across the fragment boundary */
extern void FinishPlayer(SNDPlayer *player_p);
extern void InitPlayer(SNDPlayer *player_p, struct SNDBankData *bank_p);
extern int AllocTrack(void);
extern void InitTrack(SNDTrack *track_p);
extern void StartTrack(SNDTrack *track_p, const u8 *seqBase, u32 seqOffset);
extern void InitCache(const u8 *ptr);
extern int ReadByte(SNDTrack *track_p);
extern u32 Read16(SNDTrack *track_p);
extern SNDTrack *GetPlayerTrack(SNDPlayer *player_p, int trackNo);
extern void ReleaseTrackChannelAll(SNDTrack *track_p, SNDPlayer *player_p, int release);
extern int PlayerSeqTick(SNDPlayer *player_p);
extern void UpdatePlayerChannel(SNDPlayer *player_p);

#define SND_SEQ_PLAYER_PAUSE_RELEASE 127

/* ===== row 0238647C: SND_SeqInit ===== */
void SND_SeqInit(void) {
    int playerNo;
    int trackNo;
    SNDPlayer *player_p;

    playerNo = 0;
    do {
        player_p = &SNDi_Work.players[playerNo];
        player_p->active_flag = 0;
        player_p->myNo = (u8)playerNo;
        playerNo += 1;
    } while (playerNo < SND_PLAYER_NUM);
    trackNo = 0;
    do {
        SNDi_Work.tracks[trackNo].active_flag = 0;
        trackNo += 1;
    } while (trackNo < SND_TRACK_NUM);
}

/* ===== row 023863F0: SND_SeqMain ===== */
void SND_SeqMain(int doPeriodicProc) {
    SNDPlayer *player_p;
    int playerNo;
    u32 playerStatus;

    playerStatus = 0;
    playerNo = (int)playerStatus;
    do {
        player_p = &SNDi_Work.players[playerNo];
        if (player_p->active_flag != 0) {
            if (doPeriodicProc != 0 && player_p->pause_flag == 0)
                PlayerSeqTick(player_p);
            UpdatePlayerChannel(player_p);
            if (player_p->active_flag != 0)
                playerStatus |= 1 << playerNo;
        }
        ++playerNo;
    } while (playerNo < SND_PLAYER_NUM);
    if (SNDi_SharedWork != 0)
        SNDi_SharedWork->playerStatus = playerStatus;
}

/* ===== row 023862C0: SND_StartSeq (fuses 4.x Prepare/StartPrepared/Start) ===== */
void SND_StartSeq(int playerNo, const void *seqBase, u32 seqOffset, struct SNDBankData *bank_p) {
    SNDPlayer *player_p;
    SNDTrack *track_p;
    int trackNo;
    u32 trackBitMask;
    int trackID;
    int command;

    player_p = &SNDi_Work.players[playerNo];
    if (player_p->active_flag != 0)
        FinishPlayer(player_p);
    InitPlayer(player_p, bank_p);
    trackID = AllocTrack();
    if (trackID >= 0) {
        track_p = &SNDi_Work.tracks[trackID];
        InitTrack(track_p);
        StartTrack(track_p, (const u8 *)seqBase, seqOffset);
        player_p->tracks[0] = (u8)trackID;
        InitCache(track_p->cur);
        command = ReadByte(track_p);
        if (command != 0xFE) {
            --track_p->cur;
        } else {
            trackBitMask = (u32)((int)Read16(track_p) << 15) >> 16;
            trackNo = 1;
            while (trackBitMask != 0) {
                if ((trackBitMask & 1) != 0) {
                    trackID = AllocTrack();
                    if (trackID < 0)
                        break;
                    InitTrack(&SNDi_Work.tracks[trackID]);
                    player_p->tracks[trackNo] = (u8)trackID;
                }
                ++trackNo;
                trackBitMask = (u32)((int)trackBitMask << 15) >> 16;
            }
        }
        player_p->active_flag = 1;
        if (SNDi_SharedWork != 0)
            SNDi_SharedWork->playerStatus |= 1 << playerNo;
    }
}

/* ===== row 02386260: SND_StopSeq ===== */
void SND_StopSeq(int playerNo) {
    SNDPlayer *player_p = &SNDi_Work.players[playerNo];
    if (player_p->active_flag != 0) {
        FinishPlayer(player_p);
        if (SNDi_SharedWork != 0)
            SNDi_SharedWork->playerStatus &= ~(1 << playerNo);
    }
}

/* ===== row 02386204: SND_PauseSeq ===== */
void SND_PauseSeq(int playerNo, int flag) {
    SNDPlayer *player_p = &SNDi_Work.players[playerNo];
    player_p->pause_flag = (u8)flag;
    if (flag != 0) {
        int trackNo;
        for (trackNo = 0; trackNo < SND_TRACK_NUM_PER_PLAYER; trackNo++) {
            SNDTrack *track_p = GetPlayerTrack(player_p, trackNo);
            if (track_p != 0)
                ReleaseTrackChannelAll(track_p, player_p, SND_SEQ_PLAYER_PAUSE_RELEASE);
        }
    }
}

/* ===== row 02386170: SND_SetTrackMute ===== */
void SND_SetTrackMute(int playerNo, u32 trackBitMask, int mute) {
    SNDPlayer *player_p = &SNDi_Work.players[playerNo];
    SNDTrack *track_p;
    int trackNo;

    for (trackNo = 0; trackNo < SND_TRACK_NUM_PER_PLAYER && trackBitMask != 0; trackNo++, trackBitMask >>= 1) {
        if ((trackBitMask & 1) != 0) {
            track_p = GetPlayerTrack(player_p, trackNo);
            if (track_p != 0) {
                if (mute != 0)
                    ReleaseTrackChannelAll(track_p, player_p, 0x7F);
                track_p->mute_flag = (u8)mute;
            }
        }
    }
}
