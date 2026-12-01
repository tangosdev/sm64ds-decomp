/* SND shared-work access (ARM7). mwccarm emits the functions in reverse source order. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef short s16;

struct SNDSharedWork {
    u32 finishedCommandTag;
    u32 playerStatus;
    u16 channelStatus;
    u16 captureStatus;
    u32 padding[5];
    struct {
        s16 localVars[16];
        u32 tickCounter;
    } players[16];
    s16 globalVars[16];
};

/* The ARM7-side sound driver work struct: 16 channels of 0x54, then the
 * player, track and alarm blocks tiling exactly up to the command queue.
 * Member layouts are pinned by the consumer TUs that type them. */
struct SNDWork {
    u8 channels[0x540];
    u8 players[0x240];
    u8 tracks[0x800];
    u8 alarm[0x200];
};

struct SNDSharedWork *SNDi_SharedWork;
struct SNDWork SNDi_Work;
extern int fn_02383520(int);
extern int fn_02383C90(int);

int fn_02386814(int a1, int a2, int a3) {
    int result = (int)SNDi_SharedWork + 0x24 * a1 + (a2 << 1);
    *(unsigned short *)(result + 32) = (unsigned short)a3;
    return result;
}

int fn_023867F8(int a1, int a2) {
    int result = (int)SNDi_SharedWork + (a1 << 1) + 0x200;
    *(unsigned short *)(result + 96) = (unsigned short)a2;
    return result;
}

#pragma opt_propagation off
int fn_02386758(void) {
    unsigned short channels = 0;
    unsigned short captures = channels;
    int result = (int)SNDi_SharedWork;
    int i;
    int one;
    if (result == 0)
        return result;
    i = 0;
    one = 1;
    do {
        if (fn_02383520(i))
            channels = (unsigned short)(channels | (one << i));
        ++i;
    } while (i < 16);
    if (fn_02383C90(0))
        captures = (unsigned short)(captures | 1);
    if (fn_02383C90(1))
        captures = (unsigned short)(captures | 2);
    *(unsigned short *)((int)SNDi_SharedWork + 8) = channels;
    result = (int)SNDi_SharedWork;
    *(unsigned short *)(result + 10) = captures;
    return result;
}
