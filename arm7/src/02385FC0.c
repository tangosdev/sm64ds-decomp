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
