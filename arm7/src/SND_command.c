/* SND command queue and dispatch (ARM7). mwccarm emits the functions in reverse source order. */

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef int s32;
typedef short s16;
typedef int BOOL;
typedef void *OSMessage;
typedef unsigned long long OSTick;

struct SNDCommand {
    struct SNDCommand *llNext;
    u32 id;
    u32 arg[4];
};

struct OSMessageQueue {
    u16 queueSend;
    u16 queueReceive;
    OSMessage *msgArray;
    s32 msgCount;
    s32 firstIndex;
    s32 usedCount;
};
struct SNDSharedWork { u32 finishedCommandTag; };

struct OSMessageQueue sMsgQueue;
static OSMessage sMsgBuffer[8];
extern struct SNDSharedWork *SNDi_SharedWork;        /* 0x038075C0 */
extern unsigned char SNDi_Work[];                    /* 0x038075C4 */

extern int OS_ReceiveMessage(struct OSMessageQueue *, OSMessage *, s32);   /* OS_ReceiveMessage */
extern int OS_SendMessage(struct OSMessageQueue *, OSMessage, s32);     /* OS_SendMessage */
extern void OS_InitMessageQueue(struct OSMessageQueue *, void *, s32);       /* OS_InitMessageQueue */
extern int OS_DisableInterrupts(void);                                        /* OS_DisableInterrupts */
extern void OS_RestoreInterrupts(int);                                        /* OS_RestoreInterrupts */
extern void PXI_SetFifoRecvCallback(int, void (*)(int, u32, BOOL));              /* PXI_SetFifoRecvCallback */
extern void fn_02383B54(void);                                       /* SND_SendWakeupMessage */
extern void fn_023862C0(int, const void *, u32, void *);             /* SND_StartSeq */
extern void fn_02386260(int);                                        /* SND_StopSeq */
extern void fn_02386204(int, BOOL);                                  /* SND_PauseSeq */
extern void SNDi_SetPlayerParam(int, u32, u32, int);
extern void fn_02385F2C(int, u32, u32, u32, u8);                     /* SNDi_SetTrackParam */
extern void fn_02386170(int, u32, BOOL);                             /* SND_SetTrackMute */
extern void fn_02386100(int, u32, u32);                              /* SND_SetTrackAllocatableChannel */
extern void fn_02386814(int, int, s16);                              /* SND_SetPlayerLocalVariable */
extern void fn_023867F8(int, s16);                                   /* SND_SetPlayerGlobalVariable */
extern void fn_02383770(int, void *, int, int, int, int, int, int, int, int); /* SND_SetupChannelPcm */
extern int fn_023836E0(int, int, int, int, int, int);                /* SND_SetupChannelPsg */
extern int fn_02383658(int, int, int, int, int);                     /* SND_SetupChannelNoise */
extern void fn_02383CA8(int, int, void *, int, int, int, int);       /* SND_SetupCapture */
extern int fn_02386970(s32, OSTick, OSTick, u32);                    /* SND_SetupAlarm */
extern void fn_02383634(int, int);                                   /* SND_StopChannel */
extern void fn_02386864(int);                                        /* SND_StopAlarm */
extern void fn_023868A8(int);                                        /* SND_StartAlarm */
extern void fn_0238353C(int, int);                                   /* SND_SetChannelPan */
extern void fn_023835B0(int, int, int);                              /* SND_SetChannelVolume */
extern void fn_02383598(int, int);                                   /* SND_SetChannelTimer */
extern void fn_023834BC(int);                                        /* SNDi_SetSurroundDecay */
extern void fn_02383364(int);                                        /* SND_SetMasterVolume */
extern void fn_0238332C(int, int, int, int);                         /* SND_SetOutputSelector */
extern void fn_02384200(u32, u32);                                   /* SND_LockChannel */
extern void fn_023841C4(u32, u32);                                   /* SND_UnlockChannel */
extern void fn_023842F8(u32, u32);                                   /* SND_StopUnlockedChannel */
extern void fn_02382CC8(void *, void *, u32);                        /* driver-info copy */
extern void fn_02386068(void *, void *);                             /* SND_InvalidateSeq */
extern void SND_InvalidateBank(void *, void *);
extern void fn_02384148(void *, void *);                             /* SND_InvalidateWave */
extern void fn_02386758(void);                                       /* SND_UpdateSharedWork */

static void fn_023869F8(u32 channelMask, u32 captureMask, u32 alarmMask, s32 hold);
static void fn_02386ABC(u32 channelMask, u32 captureMask, u32 alarmMask, s32 unused);
static void fn_02386BB4(u32 channelMask, int pan);
static void fn_02386BFC(u32 channelMask, int vol, int shift);
static void fn_02386C54(u32 channelMask, int timer);
static void fn_02386C9C(void);
static void fn_02386CB4(int tag, u32 data, BOOL error);

void fn_02387144(void) {
    OS_InitMessageQueue(&sMsgQueue, sMsgBuffer, 8);
    fn_02386C9C();
    SNDi_SharedWork = 0;
}

void fn_02386D08(void) {
    struct SNDCommand cmd;
    struct SNDCommand *cmd_ptr;
    OSMessage msg;

    while (OS_ReceiveMessage(&sMsgQueue, &msg, 0)) {
        cmd_ptr = (struct SNDCommand *)msg;

        while (cmd_ptr) {
            cmd = *cmd_ptr;

            switch (cmd.id) {
            case 0:
                fn_023862C0((int)cmd.arg[0], (const void *)cmd.arg[1],
                            cmd.arg[2], (void *)cmd.arg[3]);
                break;
            case 1:
                fn_02386260((int)cmd.arg[0]);
                break;
            case 2:
                fn_02386204((int)cmd.arg[0], (BOOL)cmd.arg[1]);
                break;
            case 3:
                SNDi_SetPlayerParam((int)cmd.arg[0], cmd.arg[1], cmd.arg[2], (int)cmd.arg[3]);
                break;
            case 4:
                fn_02385F2C((int)cmd.arg[0] & 0xFFFFFF,
                            cmd.arg[1], cmd.arg[2], cmd.arg[3],
                            (u8)(cmd.arg[0] >> 24));
                break;
            case 5:
                fn_02386170((int)cmd.arg[0], cmd.arg[1], (BOOL)cmd.arg[2]);
                break;
            case 6:
                fn_02386100((int)cmd.arg[0], cmd.arg[1], cmd.arg[2]);
                break;
            case 7:
                fn_02386814((int)cmd.arg[0], (int)cmd.arg[1], (s16)cmd.arg[2]);
                break;
            case 8:
                fn_023867F8((int)cmd.arg[0], (s16)cmd.arg[1]);
                break;
            case 9:
                fn_02386ABC(cmd.arg[0], cmd.arg[1], cmd.arg[2], (int)cmd.arg[3]);
                break;
            case 10:
                fn_023869F8(cmd.arg[0], cmd.arg[1], cmd.arg[2], (int)cmd.arg[3]);
                break;
            case 14:
                fn_02383CA8((int)(cmd.arg[2] >> 31u) & 1,
                            (int)(cmd.arg[2] >> 30u) & 1,
                            (void *)cmd.arg[0], (int)cmd.arg[1],
                            (int)(cmd.arg[2] >> 29u) & 1,
                            (int)(cmd.arg[2] >> 28u) & 1,
                            (int)(cmd.arg[2] >> 27u) & 1);
                break;
            case 15:
                fn_02386970((s32)cmd.arg[0], (OSTick)cmd.arg[1],
                            (OSTick)cmd.arg[2], (u32)cmd.arg[3]);
                break;
            case 16:
                fn_02386C54(cmd.arg[0], (int)cmd.arg[1]);
                break;
            case 17:
                fn_02386BFC(cmd.arg[0], (int)cmd.arg[1], (int)cmd.arg[2]);
                break;
            case 18:
                fn_02386BB4(cmd.arg[0], (int)cmd.arg[1]);
                break;
            case 11:
                fn_02383770((int)cmd.arg[0] & 0xFFFF,
                            (void *)(cmd.arg[1] & 0x7FFFFFFu),
                            (int)(cmd.arg[3] >> 24u) & 0x3,
                            (int)(cmd.arg[3] >> 26u) & 0x3,
                            (int)cmd.arg[3] & 0xFFFF,
                            (int)cmd.arg[2] & 0x3FFFFF,
                            (int)(cmd.arg[2] >> 24u) & 0x7F,
                            (int)(cmd.arg[2] >> 22u) & 0x3,
                            (int)(cmd.arg[0] >> 16u) & 0xFFFF,
                            (int)(cmd.arg[3] >> 16u) & 0x7F);
                break;
            case 12:
                fn_023836E0((int)cmd.arg[0], (int)cmd.arg[3],
                            (int)cmd.arg[1] & 0x7F, (int)(cmd.arg[1] >> 8u) & 0x3,
                            (int)(cmd.arg[2] >> 8u) & 0xFFFF, (int)cmd.arg[2] & 0x7F);
                break;
            case 13:
                fn_02383658((int)cmd.arg[0],
                            (int)cmd.arg[1] & 0x7F, (int)(cmd.arg[1] >> 8u) & 0x3,
                            (int)(cmd.arg[2] >> 8u) & 0xFFFF, (int)cmd.arg[2] & 0x7F);
                break;
            case 19:
                fn_023834BC((int)cmd.arg[0]);
                break;
            case 20:
                fn_02383364((int)cmd.arg[0]);
                break;
            case 21:
                fn_0238332C((int)cmd.arg[0], (int)cmd.arg[1],
                            (int)cmd.arg[2], (int)cmd.arg[3]);
                break;
            case 22:
                fn_02384200(cmd.arg[0], cmd.arg[1]);
                break;
            case 23:
                fn_023841C4(cmd.arg[0], cmd.arg[1]);
                break;
            case 24:
                fn_023842F8(cmd.arg[0], cmd.arg[1]);
                break;
            case 27:
                fn_02386068((void *)cmd.arg[0], (void *)cmd.arg[1]);
                break;
            case 28:
                SND_InvalidateBank((void *)cmd.arg[0], (void *)cmd.arg[1]);
                break;
            case 29:
                fn_02384148((void *)cmd.arg[0], (void *)cmd.arg[1]);
                break;
            case 25:
                SNDi_SharedWork = (struct SNDSharedWork *)cmd.arg[0];
                break;
            case 26:
                fn_02382CC8(SNDi_Work, (void *)cmd.arg[0], 0x1180);
                break;
            }

            cmd_ptr = cmd.llNext;
        }

        SNDi_SharedWork->finishedCommandTag++;
    }
}

static void fn_02386CB4(int tag, u32 data, BOOL error) {
    int tok;

    (void)tag;
    (void)error;

    tok = OS_DisableInterrupts();
    if (data >= 0x2000000)
        (void)OS_SendMessage(&sMsgQueue, (OSMessage)data, 0);
    else if (data == 0)
        fn_02383B54();
    OS_RestoreInterrupts(tok);
}

static void fn_02386C9C(void) {
    PXI_SetFifoRecvCallback(7, fn_02386CB4);
}

static void fn_02386C54(u32 channelMask, int timer) {
    int i;

    i = 0;
    while (i < 16 && channelMask != 0) {
        if ((channelMask & 1) != 0)
            fn_02383598(i, timer);
        i = i + 1;
        channelMask >>= 1;
    }
}

static void fn_02386BFC(u32 channelMask, int vol, int shift) {
    int i;

    i = 0;
    while (i < 16 && channelMask != 0) {
        if ((channelMask & 1) != 0)
            fn_023835B0(i, vol, shift);
        i = i + 1;
        channelMask >>= 1;
    }
}

static void fn_02386BB4(u32 channelMask, int pan) {
    int i;

    i = 0;
    while (i < 16 && channelMask != 0) {
        if ((channelMask & 1) != 0)
            fn_0238353C(i, pan);
        i = i + 1;
        channelMask >>= 1;
    }
}

static void fn_02386ABC(u32 channelMask, u32 captureMask, u32 alarmMask, s32 unused) {
    int tok;
    int i;
    unsigned char *base;

    (void)unused;

    tok = OS_DisableInterrupts();
    base = (unsigned char *)0x04000403;
    i = 0;
    while (i < 16 && channelMask != 0) {
        if ((channelMask & 1) != 0)
            base[i << 4] |= 0x80;
        i = i + 1;
        channelMask >>= 1;
    }
    if ((captureMask & 1) != 0) {
        if ((captureMask & 2) != 0)
            *(volatile unsigned short *)0x04000508 |= 0x8080;
        else
            *(volatile unsigned char *)0x04000508 |= 0x80;
    } else if ((captureMask & 2) != 0) {
        *(volatile unsigned char *)0x04000509 |= 0x80;
    }
    i = 0;
    while (i < 8 && alarmMask != 0) {
        if ((alarmMask & 1) != 0)
            fn_023868A8(i);
        i = i + 1;
        alarmMask >>= 1;
    }
    OS_RestoreInterrupts(tok);
    fn_02386758();
}

static void fn_023869F8(u32 channelMask, u32 captureMask, u32 alarmMask, s32 hold) {
    int tok;
    int i;

    tok = OS_DisableInterrupts();
    i = 0;
    while (i < 8 && alarmMask != 0) {
        if ((alarmMask & 1) != 0)
            fn_02386864(i);
        i = i + 1;
        alarmMask >>= 1;
    }
    i = 0;
    while (i < 16 && channelMask != 0) {
        if ((channelMask & 1) != 0)
            fn_02383634(i, hold);
        i = i + 1;
        channelMask >>= 1;
    }
    if ((captureMask & 1) != 0)
        *(volatile unsigned char *)0x04000508 = 0;
    if ((captureMask & 2) != 0)
        *(volatile unsigned char *)0x04000509 = 0;
    OS_RestoreInterrupts(tok);
    fn_02386758();
}
