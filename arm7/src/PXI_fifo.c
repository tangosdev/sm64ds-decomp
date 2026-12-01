/* PXI FIFO transport (ARM7). */
extern int OS_DisableInterrupts(void);
extern int OS_RestoreInterrupts(int);
/* Genuine names per nitrosdk pxi_fifo.c (callback table element type is
 * pinned by the fifo register/dispatch code paths). */
static unsigned short FifoCtrlInit;
static int FifoRecvCallbackTable[32];
#define word_3807000 FifoCtrlInit
#define unk_3807004 FifoRecvCallbackTable
extern unsigned int OS_SetIrqFunction(unsigned int, int);
extern int OS_EnableIrqMask(int);
extern int OS_SpinWait(int);

typedef unsigned int u32;
typedef volatile unsigned short vu16;
typedef volatile unsigned int vu32;

typedef union PXIFifoMessage {
    u32 raw;
    struct {
        u32 tag: 5;
        u32 err: 1;
        u32 data: 26;
    } e;
} PXIFifoMessage;

typedef struct {
    unsigned int idx:5;
    unsigned int b5:1;
    unsigned int rest:26;
} irq_bits_t;

typedef union {
    unsigned int w;
    irq_bits_t b;
} irq_word_t;

typedef void (*irq_handler_t)(unsigned int, unsigned int, unsigned int);

static inline int PXIi_SetToFifo(u32 data) {
    int enabled;

    if (*(vu16 *)0x4000184 & 0x4000) {
        *(vu16 *)0x4000184 |= 0xC000;
        return -1;
    }
    enabled = OS_DisableInterrupts();
    if (*(vu16 *)0x4000184 & 2) {
        OS_RestoreInterrupts(enabled);
        return -2;
    }
    *(vu32 *)0x4000188 = data;
    OS_RestoreInterrupts(enabled);
    return 0;
}


int PXI_Init(void);
int PXI_SetFifoRecvCallback(int a1, int a2);
int PXI_SendWordByFifo(int fifotag, u32 data, int err);

void PXIi_HandlerRecvFifoNotEmpty(void);

/* 0x0238313C */
int PXI_Init(void) {
    int v0 = OS_DisableInterrupts();
    if (word_3807000 == 0) {
        int v1;
        int *p;
        int v3;
        volatile unsigned short *v4;
        word_3807000 = 1;
        v1 = 0;
        p = (int *)0x27FFC00;
        p[227] = 0;
        do
            unk_3807004[v1++] = 0;
        while (v1 < 32);
        OS_SetIrqFunction(0x40000, (int)&PXIi_HandlerRecvFifoNotEmpty);
        OS_EnableIrqMask(0x40000);
        *(volatile unsigned short *)0x4000184 = 0xC408;
        v3 = 8;
        v4 = (volatile unsigned short *)0x4000180;
        while (v3 >= 0) {
            *v4 = v3 << 8;
            OS_SpinWait(0x3E8);
            if ((*v4 & 0xF) != v3)
                v3 = 8;
            --v3;
        }
    }
    return OS_RestoreInterrupts(v0);
}

/* 0x023830C8 */
int PXI_SetFifoRecvCallback(int a1, int a2) {
    int v = OS_DisableInterrupts();
    int *p = (int *)0x27FFC00;
    unk_3807004[a1] = a2;
    if (a2 != 0)
        p[227] |= 1 << a1;
    else
        p[227] &= ~(1 << a1);
    return OS_RestoreInterrupts(v);
}

/* 0x02383024 */
int PXI_SendWordByFifo(int fifotag, u32 data, int err) {
    PXIFifoMessage fifomsg;

    fifomsg.e.tag = fifotag;
    fifomsg.e.err = err;
    fifomsg.e.data = data;
    return PXIi_SetToFifo(fifomsg.raw);
}

/* 0x02382F04 */
void PXIi_HandlerRecvFifoNotEmpty(void) {
    irq_word_t v;
    int v2;
    while (1) {
        if (*(volatile unsigned short *)0x4000184 & 0x4000) {
            *(volatile unsigned short *)0x4000184 |= 0xC000;
            v2 = -3;
        } else {
            int lk = OS_DisableInterrupts();
            if (*(volatile unsigned short *)0x4000184 & 0x100) {
                OS_RestoreInterrupts(lk);
                v2 = -4;
            } else {
                v.w = *(volatile unsigned int *)0x4100000;
                OS_RestoreInterrupts(lk);
                v2 = 0;
            }
        }
        if (v2 == -4)
            break;
        if (v2 == -3)
            continue;
        if (v.b.idx == 0)
            continue;
        {
            irq_handler_t h = (irq_handler_t)unk_3807004[v.b.idx];
            if (h != 0) {
                h(v.b.idx, v.b.rest, v.b.b5);
                continue;
            }
        }
        if (v.b.b5 != 0)
            continue;
        v.w |= 0x20;
        if (*(volatile unsigned short *)0x4000184 & 0x4000) {
            *(volatile unsigned short *)0x4000184 |= 0xC000;
            continue;
        }
        {
            int lk = OS_DisableInterrupts();
            if (*(volatile unsigned short *)0x4000184 & 2) {
                OS_RestoreInterrupts(lk);
                continue;
            }
            *(volatile unsigned int *)0x4000188 = v.w;
            OS_RestoreInterrupts(lk);
        }
    }
}

