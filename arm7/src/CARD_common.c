/* CARD common control-block setup and command-list insertion. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef u16 OSThreadQueue;
typedef struct OSThread { u32 storage[30]; } OSThread;   /* 0x78 */

/* CARDiCommon of the retail ARM7 vintage.  The member order predates the
 * newer nitrosdk_ref layout, but the tail (the non-thread-infinity dummy and
 * the 32-byte-aligned backup cache page) is the genuine shape and exactly
 * tiles the retail bss through 0x03808980. */
typedef struct CARDiCommon {
    void *cmd;                         /* +0x00 */
    int command;                       /* +0x04 */
    u32 recv_step;                     /* +0x08 */
    volatile int lock_owner;           /* +0x0c */
    volatile int lock_ref;             /* +0x10 */
    OSThreadQueue lock_queue;          /* +0x14 */
    u16 padding16;                     /* +0x16 */
    int lock_target;                   /* +0x18 */
    u32 src;                           /* +0x1c */
    u32 dst;                           /* +0x20 */
    u32 len;                           /* +0x24 */
    u32 dma;                           /* +0x28 */
    int req_type;                      /* +0x2c */
    int req_retry;                     /* +0x30 */
    void (*task_func)(struct CARDiCommon *); /* +0x34 */
    volatile u32 flag;                 /* +0x38 */
    u32 priority;                      /* +0x3c */
    OSThread thread[1];                /* +0x40..0xb7 */
    OSThread *cur_th;                  /* +0xb8 */
    OSThreadQueue busy_q;              /* +0xbc */
    u16 paddingbe;                     /* +0xbe */
    u8 dummy[20];                      /* +0xc0 */
    u8 backup_cache_page_buf[256] __attribute__((aligned(32))); /* +0xe0 */
} CARDiCommon;

CARDiCommon cardi_common;
static u8 cardi_thread_stack[0x400];

extern int OS_CreateThread(int *, int, int, int *, int, int);
extern int OS_WakeupThreadDirect(int);
extern int PXI_SetFifoRecvCallback(int, void *);
extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int prev);
extern void OS_SetThreadPriority(void *p, int v);
extern void CARDi_TaskThread(void);
extern void CARDi_OnFifoRecv(void);

static inline void OS_InitThreadQueue(OSThreadQueue *queue) {
    *queue = 0;
}

int CARDi_InitCommon(void);
int CARD_SetThreadPriority(int la);

/* 0x02387264 */
int CARDi_InitCommon(void) {
    CARDiCommon *p = &cardi_common;

    p->lock_owner = -3;
    p->lock_ref = 0;
    p->lock_target = 0;
    p->cmd = 0;
    p->recv_step = 0;
    OS_InitThreadQueue(&p->lock_queue);
    OS_InitThreadQueue(&p->busy_q);
    p->priority = 4;
    OS_CreateThread((int *)p->thread, (int)CARDi_TaskThread, 0,
                    (int *)(cardi_thread_stack + sizeof(cardi_thread_stack)),
                    sizeof(cardi_thread_stack), p->priority);
    OS_WakeupThreadDirect((int)p->thread);
    return PXI_SetFifoRecvCallback(11, CARDi_OnFifoRecv);
}

/* 0x0238721C */
int CARD_SetThreadPriority(int la) {
    CARDiCommon *const p = &cardi_common;
    int prev;
    int old;

    prev = OS_DisableInterrupts();
    old = p->priority;
    p->priority = la;
    OS_SetThreadPriority((void *)p->thread, p->priority);
    OS_RestoreInterrupts(prev);
    return old;
}
