typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

typedef int OSIntrMode;
typedef u16 OSThreadQueue;

typedef struct OSThread {
    u8 opaque[0x78];
} OSThread;

typedef struct CardCommandArg {
    u32 result;
    u32 type;
    u32 id;
    u32 src;
    u32 dest;
    u32 len;
} CardCommandArg;

struct CardCommon;
typedef void (*CardTaskFunc)(struct CardCommon *);
typedef void (*CardCommandFunc)(struct CardCommon *);

typedef struct CardCommon {
    CardCommandArg *cmd;      /* +0x00 */
    u32 command;              /* +0x04 */
    u32 recv_count;           /* +0x08 */
    volatile s32 lock_owner;  /* +0x0c */
    s32 lock_ref;             /* +0x10 */
    OSThreadQueue lock_queue; /* +0x14 */
    u16 padding16;            /* +0x16 */
    u32 lock_target;          /* +0x18 */
    u32 src;                  /* +0x1c */
    u32 dst;                  /* +0x20 */
    u32 len;                  /* +0x24 */
    u32 dma;                  /* +0x28 */
    u32 req_type;             /* +0x2c */
    s32 req_retry;            /* +0x30 */
    CardTaskFunc task_func;   /* +0x34 */
    volatile u32 flag;        /* +0x38 */
    u32 priority;             /* +0x3c */
    OSThread thread;          /* +0x40..0xb7 */
    OSThread *cur_th;         /* +0xb8 */
    OSThreadQueue busy_q;     /* +0xbc */
    u16 paddingbe;            /* +0xbe */
} CardCommon;

extern CardCommon dword_38087A0;
extern void fn_0238811C(void);
extern void fn_02388118(void);
extern void fn_02388104(void);
extern void fn_023880E8(void);
extern void fn_023880C8(void);
extern void fn_02388120(void);
extern void fn_023880AC(void);
extern void fn_02388074(void);
extern void fn_02388090(void);
extern void fn_02388058(void);
extern void fn_02388044(void);

static CardCommandFunc const cardi_command_table[13] = {
    (CardCommandFunc)fn_0238811C,
    (CardCommandFunc)fn_02388118,
    (CardCommandFunc)fn_02388104,
    (CardCommandFunc)fn_023880E8,
    (CardCommandFunc)fn_023880C8,
    (CardCommandFunc)fn_02388120,
    (CardCommandFunc)fn_023880AC,
    (CardCommandFunc)fn_02388074,
    (CardCommandFunc)fn_02388090,
    (CardCommandFunc)fn_02388058,
    (CardCommandFunc)fn_02388120,
    (CardCommandFunc)fn_02388044,
    (CardCommandFunc)fn_02388120
};

extern OSIntrMode OS_DisableInterrupts(void);
extern int OS_RestoreInterrupts(OSIntrMode);
extern int OS_SleepThread(OSThreadQueue *);
extern int OS_WakeupThread(OSThreadQueue *);
extern int OS_WakeupThreadDirect(OSThread *);
extern int PXI_SendWordByFifo(int, u32, int);

#define CARD_STAT_BUSY 0x04
#define CARD_STAT_TASK 0x08
#define CARD_STAT_RECV 0x10

#define PXI_FIFO_TAG_FS 11
#define CARD_PXI_COMMAND_TERMINATE 1

void CARDi_TaskThread(void *argument) {
    CardCommon *const p = &dword_38087A0;
    (void)argument;

    for (;;) {
        int remote = 0;
        OSIntrMode irq = OS_DisableInterrupts();

        for (;;) {
            if (!(p->flag & CARD_STAT_BUSY)) {
                if (p->flag & CARD_STAT_RECV) {
                    p->flag |= CARD_STAT_BUSY;
                    p->flag &= ~CARD_STAT_RECV;
                    remote = 1;
                    break;
                }
            } else if (p->flag & CARD_STAT_TASK) {
                break;
            }
            p->cur_th = &p->thread;
            OS_SleepThread(0);
        }
        OS_RestoreInterrupts(irq);

        if (remote) {
            p->cmd->result = 0;
            cardi_command_table[p->command](p);
            while (PXI_SendWordByFifo(PXI_FIFO_TAG_FS, CARD_PXI_COMMAND_TERMINATE, 1) < 0) {
            }
            irq = OS_DisableInterrupts();
            p->flag &= ~(CARD_STAT_BUSY | CARD_STAT_TASK);
            OS_WakeupThread(&p->busy_q);
            if (p->flag & CARD_STAT_RECV) {
                OS_WakeupThreadDirect(&p->thread);
            }
            OS_RestoreInterrupts(irq);
        } else {
            p->task_func(p);
        }
    }
}
