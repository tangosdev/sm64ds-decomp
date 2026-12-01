/* snd_seq.c mid-API fragment: SND_InvalidateBank + SNDi_SetPlayerParam.
 * Contiguous genuine-C fragment of the sequence player around the proven
 * compiler-wall holes; see proto_work/sndseq_monolith/SNDSEQ_MONOLITH_REPORT.md.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;

struct SNDBankData;

struct SNDPlayer {
    u8 active;                  // 0x00 plain byte in this build
    u8 paused;                  // 0x01 plain byte in this build
    u8 playerId;                // 0x02 (4.x reference: +1)
    u8 pad03;
    u8 prio;
    u8 volume;
    s16 extFader;
    u8 tracks[16];
    u16 tempo;
    u16 tempoRatio;
    u16 tempoCounter;
    u8 pad1E[2];
    struct SNDBankData *bank;   // 0x20
}; // size = 0x24

struct SNDWork {
    u8 channels[0x540];
    struct SNDPlayer players[16];   // 0x540
};

extern struct SNDWork SNDi_Work;

/* same-TU static in the genuine file; extern across the fragment boundary */
extern void FinishPlayer(struct SNDPlayer *player);

void SND_InvalidateBank(const void *start, const void *end) {
    int i;
    for (i = 0; i < 16; i++) {
        struct SNDPlayer *player = SNDi_Work.players + i;
        if (player->active && (u32)start <= (u32)player->bank && (u32)player->bank <= (u32)end)
            FinishPlayer(player);
    }
}

void SNDi_SetPlayerParam(int player, u32 offset, u32 value, int size) {
    struct SNDPlayer *ply = SNDi_Work.players + player;
    switch (size) {
    case 1:
        *(u8 *)((u8 *)ply + offset) = (u8)value;
        break;
    case 2:
        *(u16 *)((u8 *)ply + offset) = (u16)value;
        break;
    case 4:
        *(u32 *)((u8 *)ply + offset) = value;
        break;
    }
}
