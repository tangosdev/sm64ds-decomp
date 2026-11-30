/* Sequence player control row, typed genuine C (SM64DS 2004-vintage layout:
 * player active/paused/playerId are plain bytes, playerId at +2). */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;

struct SNDBankData;
struct SNDPlayer {
    u8 active;      /* 0x00: plain byte in this 2004 build */
    u8 paused;
    u8 playerId;
    u8 pad03;
    u8 prio;
    u8 volume;
    s16 extFader;
    u8 tracks[16];
    u16 tempo;
    u16 tempoRatio;
    u16 tempoCounter;
    u8 pad1E[2];
    struct SNDBankData *bank;
};
struct SNDWork {
    u8 channels[0x540];
    struct SNDPlayer players[16];
};
extern struct SNDWork SNDi_Work;
extern void fn_0238592C(struct SNDPlayer *player); /* FinishPlayer */

void SND_InvalidateBank(const void *start, const void *end) {
    int i;
    for (i = 0; i < 16; i++) {
        struct SNDPlayer *player = SNDi_Work.players + i;
        if (player->active && (u32)start <= (u32)player->bank && (u32)player->bank <= (u32)end)
            fn_0238592C(player);
    }
}

