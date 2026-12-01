/* Wireless TX control (Marionea TxCtrl.c-shaped translation unit): queue
 * control, TX-end callbacks, frame construction, element writers and TX
 * initialization. Source order is descending storage order because mwccarm
 * emits this translation unit's .text members in reverse source order.
 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef volatile unsigned short vu16;

extern const u16 BC_ADRS[3];

typedef struct WlTxFrame {
    u16 status;
    u16 clientBits;
    u16 retry;
    u16 reqRate;
    u16 rate;
    u16 length;
    u16 frameCtrl;
    u16 duration;
    u16 addr1[3];
    u16 addr2[3];
    u16 addr3[3];
    u16 seqCtrl;
    u16 body0;
    u16 body1;
    u16 body2;
} WlTxFrame;

typedef struct WlTxHeapFrame WlTxHeapFrame;

typedef struct WlTxDesc {
    u16 active;
    u16 pendingCount;
    u16 count;
    u16 unk_06;
    u8 *frame;
    WlTxHeapFrame *heapFrame;
    void (*callback)(void *frame, u32 result);
} WlTxDesc;

typedef struct WlTxCtrl {
    WlTxDesc txq[6];
    WlTxDesc beacon;
    u32 pendingFlags;
    void *mpState;
    u16 mpInterval;
    u16 mpPeriod;
    u16 mpBitmap;
    u16 mpAnsweredBitmap;
    u16 mpPayloadBytes;
    u16 mpRetryLimit;
    u16 mpLastRemainBitmap;
    u16 unk_a2;
    u16 savedTxPointer;
    u16 unk_a6;
    u16 mpRetryOverCount;
    u16 mpEndCount;
    u16 mpEndPendingCount;
    u16 txTimeOutCount;
} WlTxCtrl;

typedef struct WlCounter {
    struct {
        u32 success;
        u32 failed;
        u32 retry;
        u32 ackErr;
        u32 unicast;
        u32 multicast;
        u32 wep;
        u32 beacon;
    } tx;
    struct {
        u32 rts;
        u32 fragment;
        u32 unicast;
        u32 multicast;
        u32 wep;
        u32 beacon;
        u32 fcsErr;
        u32 duplicateErr;
        u32 mpDuplicateErr;
        u32 icvErr;
        u32 fcErr;
        u32 lengthErr;
        u32 plcpErr;
        u32 bufOvfErr;
        u32 pathErr;
        u32 rateErr;
        u32 fcsOk;
    } rx;
    struct {
        u32 txMp;
        u32 txKey;
        u32 txNull;
        u32 rxMp;
        u32 rxMpAck;
        u32 keyResponseErr[15];
    } multiPoll;
} WlCounter;

typedef struct WlWork {
    u8 unk_000[0x3e4];
    WlTxCtrl txCtrl;
    u8 unk_494[0x60]; /* RX control and CAM state in the full work struct. */
    WlCounter counter;
} WlWork;

#define WL_WORK_ADDR 0x0380FFF4
#define wlWork (*(WlWork *volatile *)WL_WORK_ADDR)

typedef int (*HandlerFn)(void *, int);

typedef struct {
    char _000[0x6C];
    unsigned short f_16C;
} Dat100;
typedef struct {
    char _000[0xE6];
    unsigned short f_2E6;
} Dat200;
typedef struct {
    char _000[0x10];
    unsigned short f_310;
    char _012[0x2];
    unsigned short f_314;
    char _016[0xA6];
    unsigned short f_3BC;
    char _0BE[0x3A];
    unsigned short f_3F8;
} Dat300;
typedef struct {
    char _000[0xEA];
    unsigned short f_4EA;
} Dat400;

struct Bit0 {
    unsigned short b0:1;
    unsigned short rest:15;
};

typedef struct {
    unsigned char skip[0x300];
    unsigned char raw[0x5C];
    unsigned short lo;
    unsigned short hi;
} FlagBlk;

#define POST(tag)                                                          \
    do {                                                                   \
        unsigned short val;                                                \
        char *mmio;                                                        \
        val = (unsigned short)((((unsigned)(id & 0x3FFF) << 15) >> 16) |   \
                               (tag));                                     \
        mmio = (char *)(0x4800000 + (chan << 2));                          \
        mmio += 0x8000;                                                    \
        *(unsigned short *)(mmio + 0xA0) = val;                            \
    } while (0)

extern char *dat_0380FFF4;
static const u16 Pri2QBit[3] = { 1, 4, 8 };
extern int OS_DisableIrqMask(int);
extern int OS_EnableIrqMask(int);
extern void fn_02382CB4(int v, void *dst, int n);
extern void fn_02382CC8(char *src, char *dst, unsigned int count);
extern char *fn_02383C7C(char *list, int size);
extern void fn_02383DC4(int code);
extern int fn_02385334(unsigned char *p);
extern void fn_02385354(int dst, int value);
extern short *fn_023857A4(short *a1, char *a2, char *a3);
extern void fn_023857D8(char *a1, short *a2);
extern int fn_02394B80();
extern void fn_02394D84(char *tmp, char *txq, char *buf);
extern void fn_02394DF8(int a1, void *a2);
extern char *fn_02394E7C(char *list, unsigned int size);
extern void fn_02394FC4(unsigned int code);
extern unsigned int fn_02395334();
extern void fn_02395354(unsigned int addr, unsigned int val);
extern void fn_02395388(int dst, int src, int src2, int count);
extern void fn_023953C4(int dst, int src, int src2, int count);
extern void fn_02395400();
extern unsigned short fn_023963F0(void);
extern void fn_02396958(char *dst, char *src, char *a, char *b);
extern void fn_023969A4(void *a, void *b, void *c);
extern void fn_023969D8(char *dst, unsigned short *src);
extern void fn_023969F4(int a1);
extern void fn_02396A98(void);
extern void fn_02396EFC(unsigned int a1);
extern int fn_02399630(int a1);
extern void fn_02399B30(void);
extern int fn_0239A650(int a1);
extern int fn_0239A7A4(unsigned short a1);
extern int fn_0239A98C(unsigned short a1, int a2);
extern void fn_0239AAA8(void *arg);
extern void fn_0239AB20(unsigned short *arg);
extern unsigned int fn_0239AD50(unsigned short *arg);
extern void fn_0239B504(void *a1, int a2, void *a3);
extern void fn_0239B5F4(void *a1, int a2, void *a3);
extern void fn_0239B76C(void *a1, int a2);
extern void fn_0239B7E8(void);
extern int fn_0239D3F8(char *a1);
extern void fn_0239D638();

void fn_023A07BC(int chan);
int fn_023A06F0(void);
void fn_023A05A4(int a1, int a2);
void fn_023A0398(unsigned short *a1, int a2);
void fn_0239FED0(unsigned short *a1, int a2);
void TxqEndPsPoll(void *arg, u32 next);
void fn_0239FD44(int a1, int a2);
int fn_0239FCD4(int a1);
int fn_0239FC90(void);
int fn_0239FC40(void);
int fn_0239FB90(void);
int fn_0239FB20(int a1);
int fn_0239FA98(int a1);
void fn_0239F9AC(unsigned int index);
void fn_0239F948(unsigned short *arg);
void fn_0239F890(void);
void fn_0239F7F8(unsigned int which, unsigned int flag);
void fn_0239F778(unsigned short *arg);
void fn_0239F6D8(void);
void fn_0239F690(void);
void fn_0239F664(void);
void fn_0239F228(void);
void fn_0239F108(void);
unsigned short *fn_0239F064(unsigned short *arg, unsigned short value);
unsigned short *fn_0239EF88(unsigned short *arg);
int fn_0239EDE0(int a1, int a2, char *a3);
int fn_0239EC48(int a1, int a2, char *a3);
unsigned short *fn_0239EB98(short *a1);
unsigned short *fn_0239EA94(short *a1);
unsigned short *fn_0239E9C0(short *a1, int a2);
unsigned short *fn_0239E91C(short *a1, short a2);
short *fn_0239E8C8(short a1);
int fn_0239E83C(int a1);
u32 fn_0239E784(u8 *pBuf);
int fn_0239E73C(int a1);
int fn_0239E5F8(int a1);
void fn_0239E06C(void);

/* ---- member fn_023A07BC from arm7/src/023A07BC.c ---- */

void fn_023A07BC(int chan) {
    char *base;
    int token;
    int stride;
    int prev;
    int node;
    unsigned short *ent;
    unsigned short slot;
    int two;
    int arg;
    int id;
    char *blk;
    unsigned short *ctr;
    unsigned short *p;
    char *g;
    unsigned short *q;
    unsigned bits;

    base = (char *)dat_0380FFF4;
    if (*(unsigned short *)(base + chan * 12 + 0x160) == 0)
        return;
    token = OS_DisableIrqMask(0x1000000);
    stride = chan * 20;
    base = (char *)dat_0380FFF4;
    if (*(unsigned short *)(base + stride + 0x3E4) != 0) {
        OS_EnableIrqMask(token);
        return;
    }
    node = *(int *)(base + chan * 12 + 0x158);
    two = 2;
    arg = 0;
    for (;;) {
        if (node == -1) {
            OS_EnableIrqMask(token);
            return;
        }
        prev = node;
        node = fn_02394B80(prev);
        ent = (unsigned short *)(prev + 0x10);
        slot = ent[1];
        base = (char *)dat_0380FFF4;
        if ((unsigned short)(*(int *)(base + 0x3A4) - ent[2])
            > *(unsigned short *)(base + 0x388)) {
            blk = (base + 0x3E4) + stride;
            ctr = (unsigned short *)(base + 0x494);
            *ctr = (unsigned short)(*ctr + 1);
            ent[4] = (unsigned short)two;
            p = (unsigned short *)(blk + 4);
            *p = (unsigned short)(*p + 1);
            ((void (*)(unsigned short *, int))*(int *)(blk + 0x10))(ent, arg);
            continue;
        }
        if (chan == 0) {
            bits = (unsigned)*(unsigned short *)(base + 0x4EC);
            if (((int)bits >> slot) & 1)
                ;
            else
                continue;
            if (*(unsigned short *)(*(char **)(base + 0x2E0) + slot * 0x1C) != 0x40) {
                ent[4] = (unsigned short)two;
                fn_0239D638((int)((char *)dat_0380FFF4 + 0x158),
                            (unsigned short *)((char *)ent - 0x10));
                fn_0239AAA8(ent);
                continue;
            }
        }
        *(unsigned short *)(base + stride + 0x3E4) = 1;
        g = (char *)dat_0380FFF4;
        q = (unsigned short *)(g + stride + 0x3E6);
        *q = (unsigned short)(*q + 1);
        g = (char *)dat_0380FFF4;
        *(unsigned short **)(g + stride + 0x3F0) = ent;
        g = (char *)dat_0380FFF4;
        id = *(int *)(g + stride + 0x3EC);
        if ((((unsigned)*(unsigned short *)(g + 0x316) << 30) >> 31) == 1)
            fn_02396EFC(2);
        fn_023A05A4(id, prev);
        g = (char *)dat_0380FFF4;
        if (*(unsigned short *)(g + 0x314) == 1) {
            char *row = *(char **)(g + 0x2E0) + slot * 0x1C;
            if (*(unsigned short *)(row + 0x16) > 1)
                *(unsigned short *)(id + 0xC) |= 0x2000;
        }
        bits = ent[0xA];
        if ((bits & 0xC) == 4)
            POST(0xA000);
        else if ((bits & 0xFC) == 0x50)
            POST(0x9000);
        else
            POST(0x8000);
        OS_EnableIrqMask(token);
        return;
    }
}

/* ---- member fn_023A06F0 from arm7/src/023A06F0.c ---- */

int fn_023A06F0(void) {
    unsigned v6;
    unsigned v5;
    char *p = (char *)dat_0380FFF4 + 0x100;
    unsigned short v1 = *(unsigned short *)(p + 0x78);
    if (v1 != 0) {
        int v3;
        char **w;
        char *q;
        v3 = OS_DisableIrqMask(0x1000000);
        w = &dat_0380FFF4;
        q = (char *)(*w);
        q += 0x400;
        if (*(unsigned short *)(q + 0xC) != 0)
            return OS_EnableIrqMask(v3);
        *(unsigned short *)(q + 0xC) = 1;
        ++*(unsigned short *)((int)(*w) + 0x40E);
        v5 = *(unsigned *)((char *)dat_0380FFF4 + 0x170);
        v6 = *(unsigned *)((char *)dat_0380FFF4 + 0x414);
        *(unsigned *)((char *)dat_0380FFF4 + 0x418) = v5 + 16;
        fn_023A05A4((int)v6, (int)v5);
        if (v1 > 1)
            *(unsigned short *)(v6 + 12) |= 0x2000;
        *(unsigned short *)0x48080A8 = (unsigned short)(((v6 & 0x3FFF) >> 1) | 0x8000);
        return OS_EnableIrqMask(v3);
    }
    return (int)p;
}

/* ---- member fn_023A05A4 from arm7/src/023A05A4.c ---- */

void fn_023A05A4(int a1, int a2) {
    char *b = (char *)a2 + 0x10;
    volatile unsigned short *mmio;
    unsigned short s0;
    unsigned short s1;
    unsigned short s2;
    char **w;
    char *p;

    if (*(unsigned short *)(b + 0x14) & 0x4000) {
        if (*(unsigned short *)((char *)a2 + 0xC) == 0xFFFF)
            fn_02395388(a1, (int)(b + 8), (int)(b + 0x2C), *(unsigned short *)(b + 6));
        else
            fn_02395388(a1, (int)(b + 8), *(int *)(b + 0x2C), *(unsigned short *)(b + 6));
        mmio = (volatile unsigned short *)0x04808044;
        s0 = *mmio;
        s1 = *mmio;
        *(unsigned short *)((char *)a1 + 0x24) = (unsigned short)(s0 + (s1 << 8));
        s2 = *mmio;
        w = &dat_0380FFF4;
        *(unsigned short *)((char *)a1 + 0x26) =
            (unsigned short)((s2 & 0xFF) | (*(unsigned short *)((char *)*w + 0x2FA) << 14));
        if (*(unsigned short *)((char *)*w + 0x61C) & 8) {
            p = (char *)a1 + 0xC;
            p += *(unsigned short *)(b + 0x12);
            p -= 7;
            p = (char *)((unsigned)p & ~1u);
            *(unsigned short *)p = 0;
            *(unsigned short *)(p + 2) = 0;
        }
    } else if (*(unsigned short *)((char *)a2 + 0xC) == 0xFFFF) {
        fn_02395400(a1, (int)(b + 8), *(unsigned short *)(b + 6) + 0x24);
    } else {
        fn_023953C4(a1, (int)(b + 8), *(int *)(b + 0x2C), *(unsigned short *)(b + 6));
    }
    if (*(unsigned short *)((char *)dat_0380FFF4 + 0x61C) & 4) {
        p = (char *)a1 + 0xC;
        p += *(unsigned short *)(b + 0x12);
        p -= 1;
        p = (char *)((unsigned)p & ~3u);
        *(unsigned short *)p = 0xB6B8;
        *(unsigned short *)(p + 2) = 0x1D46;
    }
}

/* ---- member fn_023A0398 from arm7/src/023A0398.c ---- */

void fn_023A0398(unsigned short *a1, int a2) {
    int *stats = (int *)((char *)dat_0380FFF4 + 0x4F4);
    unsigned short *prev = a1 - 8;

    fn_0239AAA8(a1);
    if ((a1[4] & 2) == 0) {
        ++stats[0];
        if (((unsigned int)a1[10] << 23) >> 31) {
            if ((a1[18] & 1) != 0)
                ++stats[5];
            else
                ++stats[4];
        } else if ((a1[12] & 1) != 0) {
            ++stats[5];
        } else {
            ++stats[4];
        }
    } else {
        ++stats[1];
    }
    if (((unsigned int)a1[10] << 17) >> 31)
        ++stats[6];

    fn_0239D638((int)((char *)dat_0380FFF4 + 0x158), prev);
    *(unsigned short *)((char *)dat_0380FFF4 + 0x3E4) = 0;
    {
        int idx = a1[1];
        char *root = (idx, (char *)dat_0380FFF4);

        if (((((int)*(unsigned short *)(root + 0x4EA)) >> idx) & 1) != 0 &&
            (a1[10] & 0x2000) == 0 &&
            *(unsigned short *)(*(char **)(root + 0x2E0) + idx * 0x1C) == 0x40) {
            unsigned short *mask = (unsigned short *)(root + 0x4EC);
            *mask &= ~(1 << idx);
        }
    }
    if (a2 != 0) {
        char *root = (char *)dat_0380FFF4;

        if (*(unsigned short *)(root + 0x160) != 0) {
            fn_023A07BC(0);
        } else {
            if ((unsigned short)(*(unsigned short *)(root + 0x314) + 0xFFFE) <= 1 &&
                *(unsigned short *)(root + 0x310) == 0x40 &&
                ((struct Bit0 *)(root + 0x316))->b0) {
                unsigned short slot = *(unsigned short *)(root + 0x384);

                if (*(unsigned short *)(*(char **)(root + 0x2E0) + slot * 0x1C + 0x16) == 0 &&
                    *(unsigned short *)(root + 0x38A) == 0)
                    fn_02396EFC(1);
            }
        }
    }
}

/* ---- member fn_0239FED0 from arm7/src/0239FED0.c ---- */

void fn_0239FED0(unsigned short *a1, int a2) {
    int *stats = (int *)(dat_0380FFF4 + 0x4F4);
    int peer = a1[1];
    unsigned int code;
    unsigned int i;
    unsigned int j;
    char **gp;
    char *d;

    if (!(a1[4] & 2)) {
        ++stats[0];
        if (a1[0xC] & 1)
            ++stats[5];
        else
            ++stats[4];
        if (((*(unsigned short *)(dat_0380FFF4 + 0x4EA) >> peer) & 1) != 0 &&
            !(a1[0xA] & 0x2000) &&
            *(unsigned short *)(*(int *)(dat_0380FFF4 + 0x2E0) + peer * 0x1C) ==
                0x40)
            *(unsigned short *)(dat_0380FFF4 + 0x4EC) &= ~(1 << peer);
    } else {
        ++stats[1];
    }
    if ((unsigned)(a1[0xA] << 0x11) >> 0x1F)
        ++stats[6];
    stats[2] += (unsigned)(a1[6] << 8) >> 16;
    code = a1[0xA] & 0xFC;
    switch (code) {
    case 0xB0:
        if (!(a1[4] & 2)) {
            int v = a1[0x16];
            if (v == 0 && a1[0x17] == 2 && a1[0x18] == 0) {
                fn_0239A98C(peer, 0x30);
                fn_0239B76C(a1 + 0xC, a1[0x16]);
            } else if (v == 1 && a1[0x17] == 4 && a1[0x18] == 0) {
                fn_0239A98C(peer, 0x30);
                fn_0239B76C(a1 + 0xC, a1[0x16]);
            }
        }
        break;
    case 0x10:
    case 0x30:
        if (!(a1[4] & 2)) {
            if (a1[0x17] == 0) {
                fn_0239A98C(peer, 0x40);
                if (code == 0x10)
                    fn_0239B5F4(a1 + 0xC, a1[0x18],
                                (char *)(a1 + 0xA) + a1[9]);
                else
                    fn_0239B504(a1 + 0xC, a1[0x18],
                                (char *)(a1 + 0xA) + a1[9]);
            }
        } else {
            fn_0239A7A4(peer);
        }
        break;
    case 0xA0:
        gp = &dat_0380FFF4;
        d = *gp;
        if (((Dat300 *)(d + 0x300))->f_314 == 1) {
            if (peer != 0) {
                if (*(unsigned short *)(*(int *)(d + 0x2E0) +
                                        peer * 0x1C) > 0x30)
                    fn_0239A98C(peer, 0x30);
            } else if (a1[0xC] & 1) {
                for (i = 1; i < ((Dat200 *)(*gp + 0x200))->f_2E6; i++)
                    if (*(unsigned short *)(*(int *)(*gp + 0x2E0) +
                                            i * 0x1C) > 0x30)
                        fn_0239A98C(i, 0x30);
            }
        } else {
            if (((Dat300 *)(d + 0x300))->f_310 > 0x30) {
                fn_023969F4(0x30);
                fn_02396A98();
            }
        }
        gp = &dat_0380FFF4;
        d = *gp;
        if (((Dat300 *)(d + 0x300))->f_3BC == 0x71) {
            *(unsigned short *)(*(int *)(d + 0x3D8) + 4) = 0;
            ((Dat300 *)(*gp + 0x300))->f_3BC = 0;
            fn_0239B7E8();
        }
        break;
    case 0xC0:
        gp = &dat_0380FFF4;
        d = *gp;
        if (((Dat300 *)(d + 0x300))->f_314 == 1) {
            if (peer != 0) {
                if (*(unsigned short *)(*(int *)(d + 0x2E0) +
                                        peer * 0x1C) > 0x20)
                    fn_0239A98C(peer, 0x20);
            } else if (a1[0xC] & 1) {
                for (j = 1; j < ((Dat200 *)(*gp + 0x200))->f_2E6; j++)
                    if (*(unsigned short *)(*(int *)(*gp + 0x2E0) +
                                            j * 0x1C) > 0x20)
                        fn_0239A98C(j, 0x20);
            }
        } else {
            if (((Dat300 *)(d + 0x300))->f_310 > 0x20) {
                fn_023969F4(0x20);
                fn_02396A98();
            }
        }
        gp = &dat_0380FFF4;
        d = *gp;
        if (((Dat300 *)(d + 0x300))->f_3BC == 0x41) {
            *(unsigned short *)(*(int *)(d + 0x3D8) + 4) = 0;
            ((Dat300 *)(*gp + 0x300))->f_3BC = 0;
            fn_0239B7E8();
        }
        break;
    case 0:
    case 0x20:
    default:
        break;
    }
    fn_0239AAA8(a1);
    fn_02394DF8((int)(dat_0380FFF4 + 0x164), a1 - 8);
    ((Dat300 *)(dat_0380FFF4 + 0x300))->f_3F8 = 0;
    if (a2 != 0 && ((Dat100 *)(dat_0380FFF4 + 0x100))->f_16C != 0)
        fn_023A07BC(1);
}

/* ---- member TxqEndPsPoll from arm7/src/TxqEndPsPoll.c ---- */

void TxqEndPsPoll(void *arg, u32 next) {
    WlTxFrame *frame = arg;
    WlCounter *counter = &wlWork->counter;
    u16 retry = frame->retry & 0xff;

    counter->tx.retry += retry;
    if (frame->status & 2) {
        counter->tx.failed++;
    } else {
        counter->tx.success++;
        counter->tx.unicast++;
    }
    wlWork->txCtrl.txq[2].active = 0;
}

/* ---- member fn_0239FD44 from arm7/src/clean_wl_tx_ctrl.c ---- */

void fn_0239FD44(int a1, int a2) {
    ++*(int *)(*(char **)0x0380FFF4 + 0x508);
    fn_0239D638(*(char **)0x0380FFF4 + 0x170, a1 - 16);
    *(unsigned short *)(*(char **)0x0380FFF4 + 0x40C) = 0;
    if ((((unsigned)*(unsigned short *)((char *)*(void **)(*(char **)0x0380FFF4 + 0x414) + 0xC) << 18) >> 31) == 0) {
        *(volatile unsigned short *)0x48080AC = 8;
        *(volatile unsigned short *)0x48080AE = 5;
        if (a2 != 0) {
            if (*(unsigned short *)(*(char **)0x0380FFF4 + 0x16C) != 0)
                fn_023A07BC(1);
            if (*(unsigned short *)(*(char **)0x0380FFF4 + 0x160) != 0)
                fn_023A07BC(0);
        }
    }
    if (*(unsigned short *)(*(char **)0x0380FFF4 + 0x178) != 0) {
        if (a2 != 0)
            fn_023A07BC(2);
    } else {
        fn_0239A650(0);
    }
}

/* ---- member fn_0239FCD4 from arm7/src/clean_wl_tx_ctrl.c ---- */

int fn_0239FCD4(int a1)
{
    unsigned short v = *(unsigned short *)(*(int *)(a1 + 8) + 4) & 0xFF;
    if (v == 0)
        ++*(int *)((int)dat_0380FFF4 + 0x560);
    else
        *(int *)((int)dat_0380FFF4 + 0x55C) += v;
    ++*(unsigned short *)(a1 + 4);
    *(unsigned short *)a1 = 0;
    return a1;
}

/* ---- member fn_0239FC90 from arm7/src/clean_wl_tx_ctrl.c ---- */

int fn_0239FC90(void)
{
    int v0 = (int)dat_0380FFF4 + 0x3E4;
    int v1 = OS_DisableIrqMask(0x1000000);
    *(unsigned short *)0x48080B4 = 0xC0;
    *(unsigned short *)(v0 + 0x50) = 0;
    *(unsigned short *)(v0 + 0x64) = 0;
    return OS_EnableIrqMask(v1);
}

/* ---- member fn_0239FC40 from arm7/src/clean_wl_tx_ctrl.c ---- */

int fn_0239FC40(void)
{
    int v0 = OS_DisableIrqMask(0x1000000);
    *(unsigned short *)0x48080B4 = 2;
    if (((unsigned short *)((int)dat_0380FFF4 + 0x400))[0x10] != 0)
        fn_02399B30();
    return OS_EnableIrqMask(v0);
}

/* ---- member fn_0239FB90 from arm7/src/clean_wl_tx_ctrl.c ---- */

int fn_0239FB90(void)
{
    unsigned short *v0 = (unsigned short *)((int)dat_0380FFF4 + 0x3E4);
    int v1 = OS_DisableIrqMask(0x1000000);
    if (((unsigned short *)((int)dat_0380FFF4 + 0x300))[0xA] == 1) {
        *(unsigned short *)0x48080B4 = 9;
        if (v0[20] != 0)
            fn_0239FB20(2);
        fn_0239F7F8(2, 1);
    } else {
        *(unsigned short *)0x48080B4 = 1;
    }
    if (*v0 != 0)
        fn_0239FB20(0);
    fn_0239F7F8(0, 1);
    return OS_EnableIrqMask(v1);
}

/* ---- member fn_0239FB20 from arm7/src/clean_wl_tx_ctrl.c ---- */

int fn_0239FB20(int a1) {
    char *dev = (char *)dat_0380FFF4;
    char *base = dev + 0x3E4;
    int off = a1 * 20;
    char *e = base + off;
    unsigned short v = *(unsigned short *)(base + off);
    if (v == 0)
        return v;
    {
        void *p8 = *(void **)(e + 8);
        unsigned short w = *(unsigned short *)p8;
        if (w == 0) {
            *(unsigned short *)((char *)*(void **)(e + 0xC) + 8) = 2;
        } else {
            *(unsigned short *)((char *)*(void **)(e + 0xC) + 8) = w;
        }
        return ((HandlerFn)*(void **)(e + 0x10))(*(void **)(e + 0xC), 0);
    }
}

/* ---- member fn_0239FA98 from arm7/src/clean_wl_tx_ctrl.c ---- */

int fn_0239FA98(int a1)
{
    int v3;
    int v2 = 20 * a1;
    v3 = (int)dat_0380FFF4 + 0x3E4 + v2;
    int v4 = OS_DisableIrqMask(0x1000000);
    *(unsigned short *)0x48080B4 = Pri2QBit[a1];
    if (((unsigned short *)((int)dat_0380FFF4 + v2 + 0x300))[0x72] != 0) {
        int v5 = *(int *)(v3 + 0xC);
        if ((*(unsigned short *)(v5 + 0x14) & 0x4000) == 0)
            *(unsigned short *)(v5 + 0xC) = *(unsigned short *)(*(int *)(v3 + 8) + 4);
    }
    return OS_EnableIrqMask(v4);
}

/* ---- member fn_0239F9AC from arm7/src/clean_wl_tx_ctrl.c ---- */

void fn_0239F9AC(unsigned int index) {
    int *node;
    char **pp;
    unsigned int flag;
    unsigned int i;
    unsigned int wide;
    unsigned int scaled;
    int next;
    char *entry;
    int one;
    char *base;

    pp = (char **)0x0380FFF4;
    base = *pp;
    flag = 0;
    if (*(unsigned short *)(*(int *)(base + 0x2E0) + index * 0x1C + 0x16) == 0)
        return;
    i = flag;
    one = 1;
    for (; i < 3; i = i + 2) {
        scaled = i * 0xC;
        node = *(int **)(*pp + scaled + 0x158);
        if (node == (int *)-1)
            continue;
        wide = i * 0x14;
        do {
            next = fn_02394B80(node);
            entry = (char *)node + 0x10;
            if (*(unsigned short *)(entry + 2) == index
                && entry != *(char **)(wide + (unsigned int)*pp + 0x3F0)) {
                *(unsigned short *)(entry + 8) = 2;
                fn_0239AAA8((unsigned short *)entry);
                fn_0239D638(*pp + 0x158 + scaled, node);
                if (flag == 0)
                    flag = one;
            }
            node = (int *)next;
        } while (node != (int *)-1);
    }
}

/* ---- member fn_0239F948 from arm7/src/clean_wl_tx_ctrl.c ---- */

void fn_0239F948(unsigned short *arg) {
    char **pp;
    unsigned int i;
    unsigned int found;

    if ((arg[0] & 1) != 0) {
        i = 1;
        pp = (char **)0x0380FFF4;
        while (i < *(unsigned short *)(*pp + 0x200 + 0xE6)) {
            fn_0239F9AC(i);
            i = i + 1;
        }
    } else {
        found = fn_0239AD50(arg);
        if (found != 0xFF)
            fn_0239F9AC(found);
    }
}

/* ---- member fn_0239F890 from arm7/src/clean_wl_tx_ctrl.c ---- */

void fn_0239F890(void) {
    unsigned int mode;

    mode = *(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0x14);
    switch (mode) {
    case 1:
        fn_0239F7F8(0, 1);
        fn_0239F7F8(1, 0);
        fn_0239F7F8(2, 1);
        break;
    case 2:
    case 3:
        fn_0239F7F8(0, 1);
        fn_0239F7F8(1, 0);
        fn_0239F7F8(2, 0);
        break;
    default:
        fn_0239F7F8(0, 0);
        fn_0239F7F8(1, 0);
        fn_0239F7F8(2, 0);
        break;
    }
}

/* ---- member fn_0239F7F8 from arm7/src/clean_wl_tx_ctrl.c ---- */

void fn_0239F7F8(unsigned int which, unsigned int flag) {
    unsigned int scaled;
    int *node;
    int next;
    unsigned short *entry;

    scaled = which * 0xC;
    node = *(int **)(*(char * volatile *)0x0380FFF4 + scaled + 0x158);
    if (node != (int *)-1) {
        do {
            next = fn_02394B80(node);
            entry = (unsigned short *)((char *)node + 0x10);
            if (which != 2)
                fn_0239AAA8(entry);
            entry[4] = 2;
            if (flag != 0)
                fn_0239D638(*(char * volatile *)0x0380FFF4 + 0x158 + scaled, node);
            node = (int *)next;
        } while (node != (int *)-1);
    }
}

/* ---- member fn_0239F778 from arm7/src/clean_wl_tx_frame.c ---- */

void fn_0239F778(unsigned short *arg) {
    char *base;
    unsigned short *field;

    arg[1] = (unsigned short)fn_0239AD50(arg + 12);
    if (arg[1] == 0xFF)
        arg[1] = 0;
    arg[2] = (unsigned short)*(unsigned int *)(*(char **)0x0380FFF4 + 0x3A4);
    if ((arg[10] & 0x4000) != 0) {
        field = arg + 9;
        *field = (unsigned short)(*field + 8);
    }
    fn_0239AB20(arg);
    base = *(char **)0x0380FFF4;
    fn_02394D84(base + 0x14C, base + 0x164, (char *)arg - 0x10);
    fn_023A07BC(1);
}

/* ---- member fn_0239F6D8 from arm7/src/clean_wl_tx_frame.c ---- */

void fn_0239F6D8(void) {
    char *base;
    char *slot;
    unsigned short *counter;
    char *buf;
    unsigned int bits;

    base = *(char **)0x0380FFF4;
    slot = base + 0x40C;
    counter = (unsigned short *)(base + 0x40E);
    *counter = (unsigned short)(*counter + 1);
    if (*(unsigned short *)slot != 0) {
        *(unsigned short *)(*(char **)(slot + 8) + 4) = 0;
    } else {
        *(unsigned short *)slot = 1;
        buf = *(char **)(slot + 8);
        *(unsigned short *)buf = 0;
        *(unsigned short *)(*(char **)(slot + 8) + 4) = 0;
        *(unsigned short *)(*(char **)(slot + 8) + 8) = (unsigned short)fn_023963F0();
        bits = *(unsigned int *)(slot + 8) & 0x3FFF;
        bits = (unsigned int)(bits << 15);
        bits >>= 16;
        *(unsigned short *)0x048080A8 = (unsigned short)(bits | 0x8000);
    }
}

/* ---- member fn_0239F690 from arm7/src/clean_wl_tx_frame.c ---- */

void fn_0239F690(void) {
    char *slot;
    unsigned int word;

    slot = *(char **)0x0380FFF4 + 0x45C;
    *(unsigned short *)slot = 1;
    word = *(unsigned int *)(slot + 8) & 0x3FFF;
    *(unsigned short *)0x04808080 = (unsigned short)((word >> 1) | 0x8000);
}

/* ---- member fn_0239F664 from arm7/src/clean_wl_tx_frame.c ---- */

void fn_0239F664(void) {
    char *base;
    char *slot;

    base = *(char **)0x0380FFF4;
    slot = base + 0x45C;
    *(unsigned short *)0x04808080 = 0;
    *(unsigned short *)slot = 0;
}

/* ---- member fn_0239F228 from arm7/src/clean_wl_tx_frame.c ---- */

void fn_0239F228(void) {
    char **pp;
    char *base;
    char *hdr;
    char *body;
    char *cur;
    char *at;
    unsigned int zero;
    unsigned int bit;
    unsigned int i;
    char *src;
    unsigned int count;
    unsigned int j;
    char *end;
    unsigned short hw;
    unsigned short *pair;

    pp = (char **)0x0380FFF4;
    base = *pp;
    hdr = *(char **)(base + 0x464);
    *(unsigned short *)hdr = 0;
    *(unsigned short *)(hdr + 2) = 0;
    *(unsigned short *)(hdr + 4) = 0;
    *(unsigned short *)(hdr + 6) = 0;
    *(unsigned short *)(hdr + 8) = (unsigned short)fn_023963F0();
    *(unsigned short *)(hdr + 0xC) = 0x80;
    *(unsigned short *)(hdr + 0xE) = 0;
    base = *pp;
    fn_02396958(hdr + 0x10, (char *)BC_ADRS, base + 0x2E8, base + 0x2E8);
    zero = 0;
    *(unsigned short *)(hdr + 0x22) = (unsigned short)zero;
    body = hdr + 0x24;
    *(unsigned int *)body = zero;
    *(unsigned int *)(body + 4) = zero;
    *(unsigned short *)(body + 8) = *(unsigned short *)(*pp + 0x300 + 0x6A);
    *(unsigned short *)(body + 0xA) = *(unsigned short *)(*pp + 0x300 + 0x78);
    cur = body + 0xC;
    base = *pp;
    bit = (unsigned int)(*(unsigned short *)(base + 0x200 + 0xFE) << 31);
    bit >>= 31;
    if (bit == 0) {
        *(unsigned short *)(base + 0x300 + 0x8E) = (unsigned short)(cur - body);
        fn_02395354((unsigned int)(cur), zero);
        at = cur + 1;
        cur = cur + 2;
        fn_02395354((unsigned int)(at), *(unsigned short *)(*pp + 0x300 + 0x1A) & 0xFF);
        i = 0;
        while (i < *(unsigned short *)(*pp + 0x300 + 0x1A)) {
            base = *pp;
            fn_02395354((unsigned int)(cur), fn_02395334(base + 0x31C + i));
            cur = cur + 1;
            i = i + 1;
        }
        fn_02395354((unsigned int)(cur + (~0u - i)), i & 0xFF);
    } else {
        *(unsigned short *)(base + 0x300 + 0x8E) = (unsigned short)zero;
    }
    cur = cur + fn_0239E784((u8 *)cur);
    fn_02395354((unsigned int)(cur), 3);
    fn_02395354((unsigned int)(cur + 1), 1);
    fn_02395354((unsigned int)(cur + 2), *(unsigned short *)(*pp + 0x300 + 0x76) & 0xFF);
    at = cur + 3;
    *(unsigned short *)(*pp + 0x300 + 0x90) = (unsigned short)(at - body);
    *(unsigned short *)0x04808084 = (unsigned short)(*(unsigned short *)(*pp + 0x300 + 0x90) + 2);
    fn_02395354((unsigned int)(at), 5);
    fn_02395354((unsigned int)(cur + 4), 5);
    fn_02395354((unsigned int)(cur + 5), 0);
    fn_02395354((unsigned int)(cur + 6), *(unsigned short *)(*pp + 0x300 + 0x70) & 0xFF);
    fn_02395354((unsigned int)(cur + 7), 0);
    fn_02395354((unsigned int)(cur + 8), 0);
    fn_02395354((unsigned int)(cur + 9), 0);
    at = cur + 0xA;
    *(unsigned short *)(*pp + 0x300 + 0x92) = (unsigned short)(at - body);
    *(unsigned short *)(*pp + 0x300 + 0x9E) =
        (unsigned short)(*(unsigned short *)(*pp + 0x300 + 0x92) & 1);
    fn_02395354((unsigned int)(at), 0xDD);
    fn_02395354((unsigned int)(cur + 0xB), (*(unsigned short *)(*pp + 0x300 + 0x9C) + 8) & 0xFF);
    fn_02395354((unsigned int)(cur + 0xC), 0);
    fn_02395354((unsigned int)(cur + 0xD), 9);
    fn_02395354((unsigned int)(cur + 0xE), 0xBF);
    fn_02395354((unsigned int)(cur + 0xF), 0);
    base = *pp;
    bit = (unsigned int)(*(unsigned short *)(base + 0x300 + 0x16) << 31);
    bit >>= 31;
    if (bit == 1) {
        fn_02395354((unsigned int)(cur + 0x10), *(unsigned short *)(base + 0x300) & 0xFF);
        at = cur + 0x11;
        cur = cur + 0x12;
        fn_02395354((unsigned int)(at), ((int)*(unsigned short *)(*pp + 0x300) >> 8) & 0xFF);
    } else {
        fn_02395354((unsigned int)(cur + 0x10), 0xFF);
        at = cur + 0x11;
        cur = cur + 0x12;
        fn_02395354((unsigned int)(at), 0xFF);
    }
    hw = *(unsigned short *)0x0380FFF0;
    fn_02395354((unsigned int)(cur), hw & 0xFF);
    at = cur + 1;
    cur = cur + 2;
    fn_02395354((unsigned int)(at), ((unsigned int)hw >> 8) & 0xFF);
    src = *(char **)(*pp + 0x398);
    i = 0;
    while (i < *(unsigned short *)(*pp + 0x300 + 0x9C)) {
        fn_02395354((unsigned int)(cur), fn_02395334(src));
        cur = cur + 1;
        src = src + 1;
        i = i + 1;
    }
    base = *pp;
    count = *(unsigned short *)(base + 0x300 + 0x9C);
    if (*(unsigned short *)(base + 0x300 + 0x9E) != 0) {
        end = *(char **)(base + 0x398) + count;
        end = end - 1;
        j = 0;
        while (j < *(unsigned short *)(*pp + 0x300 + 0x9C)) {
            fn_02395354((unsigned int)(end + 1), fn_02395334(end));
            j = j + 1;
            end = end - 1;
        }
    }
    if ((*(unsigned short *)(*pp + 0x600 + 0x1C) & 4) != 0) {
        pair = (unsigned short *)((unsigned int)(cur + 3) & ~3u);
        pair[0] = 0xB6B8;
        pair[1] = 0x1D46;
    }
    *(unsigned short *)(*pp + 0x300 + 0xA0) = 0;
    *(unsigned short *)(hdr + 0xA) = (unsigned short)((cur + 0x1C) - body);
}

/* ---- member fn_0239F108 from arm7/src/clean_wl_tx_frame.c ---- */

void fn_0239F108(void) {
    char **pp;
    char *base;
    char *cursor;
    char *dst;
    unsigned int count;
    unsigned short *pair;
    unsigned int sum;

    pp = (char **)0x0380FFF4;
    base = *pp;
    cursor = *(char **)(base + 0x464) + 0x24 + *(unsigned short *)(base + 0x300 + 0x92);
    count = *(unsigned short *)(base + 0x300 + 0x9C);
    if (count != 0) {
        if ((*(unsigned short *)(base + 0x300 + 0x9E) & 1) != 0) {
            dst = cursor + 10;
            dst = dst - 1;
            fn_02395400(dst, *(char **)(base + 0x398), count + 2);
            fn_02395354((unsigned int)(cursor + 9),
                        ((int)*(unsigned short *)0x0380FFF0 >> 8) & 0xFF);
        } else {
            fn_02395400(cursor + 10, *(char **)(base + 0x398), count + 1);
        }
    }
    base = *pp;
    sum = *(unsigned short *)(base + 0x300 + 0x92) + 0x26;
    sum = sum + *(unsigned short *)(base + 0x300 + 0x9C);
    *(unsigned short *)(*(char **)(base + 0x464) + 0xA) = (unsigned short)sum;
    fn_02395354((unsigned int)(cursor + 1),
                (*(unsigned short *)(*pp + 0x300 + 0x9C) + 8) & 0xFF);
    base = *pp;
    if ((*(unsigned short *)(base + 0x600 + 0x1C) & 4) != 0) {
        pair = (unsigned short *)(((unsigned int)(cursor + 0xD)
                                   + *(unsigned short *)(base + 0x300 + 0x9C))
                                  & ~3u);
        pair[0] = 0xB6B8;
        pair[1] = 0x1D46;
    }
    *(unsigned short *)(*pp + 0x300 + 0xA0) = 0;
}

/* ---- member fn_0239F064 from arm7/src/clean_wl_tx_frame.c ---- */

unsigned short *fn_0239F064(unsigned short *arg, unsigned short value) {
    char *block;
    unsigned short *obj;

    block = fn_02394E7C(*(char **)0x0380FFF4 + 0x14C, 0x36);
    if (block == 0) {
        fn_02394FC4(2);
        return (unsigned short *)block;
    }
    *(unsigned short *)(block + 0xC) = 0xFFFF;
    obj = (unsigned short *)(block + 0x10);
    fn_02382CC8(*(char **)0x0380FFF4 + 0x64C, (char *)obj, 0x2C);
    obj[0x16] = value;
    obj[3] = 2;
    obj[9] = (unsigned short)(obj[3] + 0x1C);
    obj[10] = 0xA0;
    fn_023969D8((char *)obj + 0x18, arg);
    return obj;
}

/* ---- member fn_0239EF88 from arm7/src/clean_wl_tx_frame.c ---- */

unsigned short *fn_0239EF88(unsigned short *arg) {
    char **pp;
    char *block;
    unsigned short *obj;
    unsigned int head;
    unsigned int tail;

    block = fn_02394E7C(*(char **)0x0380FFF4 + 0x14C, 0x5E);
    if (block == 0) {
        fn_02394FC4(2);
        return (unsigned short *)block;
    }
    *(unsigned short *)(block + 0xC) = 0xFFFF;
    obj = (unsigned short *)(block + 0x10);
    fn_02382CC8(*(char **)0x0380FFF4 + 0x64C, (char *)obj, 0x2C);
    pp = (char **)0x0380FFF4;
    obj[0x16] = *(unsigned short *)(*pp + 0x300 + 0x78);
    obj[0x17] = *(unsigned short *)(*pp + 0x300 + 0x6C);
    head = fn_0239E83C((int)((char *)obj + 0x30));
    tail = fn_0239E784((u8 *)((char *)obj + 0x30 + head));
    obj[3] = (unsigned short)(head + tail + 4);
    obj[9] = (unsigned short)(obj[3] + 0x1C);
    obj[10] = 0;
    fn_023969D8((char *)obj + 0x18, arg);
    return obj;
}

/* ---- member fn_0239EDE0 from arm7/src/clean_wl_tx_frame.c ---- */

int fn_0239EDE0(int a1, int a2, char *a3) {
    int v6;
    char *v8;
    int v9;
    int v16;
    unsigned int i;

    v6 = (int)fn_02383C7C(*(char **)0x0380FFF4 + 332, 96);
    if (v6 == 0) {
        fn_02383DC4(2);
        return v6;
    }
    *(unsigned short *)(v6 + 12) = 0xFFFF;
    v8 = (char *)v6 + 16;
    if (a2 == 0) {
        v9 = fn_02399630(a1);
        if (v9 == 0)
            a2 = 19;
    } else {
        v9 = 0;
    }
    fn_02382CC8(*(char **)0x0380FFF4 + 0x64C, v8, 44);
    *(unsigned short *)(v8 + 44) = *(unsigned short *)(*(char **)0x0380FFF4 + 888);
    *(unsigned short *)(v8 + 46) = (unsigned short)a2;
    *(unsigned short *)(v8 + 48) = (unsigned short)v9;
    if (v9 != 0)
        *(unsigned short *)(v8 + 48) |= 0xC000;
    *(unsigned short *)(v8 + 6) = (unsigned short)(fn_0239E784((u8 *)(v8 + 50)) + 6);
    *(unsigned short *)(v8 + 18) = (unsigned short)(*(unsigned short *)(v8 + 6) + 28);
    *(unsigned short *)(v8 + 20) = 16;
    fn_023857D8(v8 + 24, (short *)(*(int *)(*(char **)0x0380FFF4 + 736) + 28 * a1 + 4));
    a1 = (int)v8 + 20 + *(unsigned short *)(v8 + 18);
    if (a3 != 0) {
        a2 = fn_02395334(a3 + 1);
        v16 = fn_02395334(a3);
        fn_02395354((unsigned int)(a1), v16);
        v16 = a1 + 1;
        a1 = a1 + 2;
        fn_02395354((unsigned int)(v16), a2 & 0xFF);
        i = 0;
        while (i < (unsigned int)a2) {
            v16 = fn_02395334((char *)(a3 + 2) + i);
            fn_02395354((unsigned int)(a1), v16);
            ++i;
            ++a1;
        }
    } else {
        fn_02395354((unsigned int)(a1), 0);
        fn_02395354((unsigned int)(a1 + 1), 0);
    }
    return (int)v8;
}

/* ---- member fn_0239EC48 from arm7/src/clean_wl_tx_frame.c ---- */

int fn_0239EC48(int a1, int a2, char *a3) {
    int v6;
    char *v8;
    int v16;
    unsigned int i;

    v6 = (int)fn_02383C7C(*(char **)0x0380FFF4 + 332, 96);
    if (v6 == 0) {
        fn_02383DC4(2);
        return v6;
    }
    *(unsigned short *)(v6 + 12) = 0xFFFF;
    v8 = (char *)v6 + 16;
    if (a2 == 0) {
        v6 = fn_02399630(a1);
        if (v6 == 0)
            a2 = 19;
    } else {
        v6 = 0;
    }
    fn_02382CC8(*(char **)0x0380FFF4 + 0x64C, v8, 44);
    *(unsigned short *)(v8 + 44) = *(unsigned short *)(*(char **)0x0380FFF4 + 888);
    *(unsigned short *)(v8 + 46) = (unsigned short)a2;
    *(unsigned short *)(v8 + 48) = (unsigned short)(v6 | 0xC000);
    *(unsigned short *)(v8 + 6) = (unsigned short)(fn_0239E784((u8 *)(v8 + 50)) + 6);
    *(unsigned short *)(v8 + 18) = (unsigned short)(*(unsigned short *)(v8 + 6) + 28);
    *(unsigned short *)(v8 + 20) = 48;
    fn_023857D8(v8 + 24, (short *)(*(int *)(*(char **)0x0380FFF4 + 736) + 28 * a1 + 4));
    a1 = (int)v8 + 20 + *(unsigned short *)(v8 + 18);
    if (a3 != 0) {
        a2 = fn_02395334(a3 + 1);
        v16 = fn_02395334(a3);
        fn_02395354((unsigned int)(a1), v16);
        fn_02395354((unsigned int)(a1 + 1), a2 & 0xFF);
        a1 = a1 + 2;
        i = 0;
        while (i < (unsigned int)a2) {
            v16 = fn_02395334((char *)(a3 + 2) + i);
            fn_02395354((unsigned int)(a1), v16);
            ++a1;
            ++i;
        }
    } else {
        fn_02395354((unsigned int)(a1), 0);
        fn_02395354((unsigned int)(a1 + 1), 0);
    }
    return (int)v8;
}

/* ---- member fn_0239EB98 from arm7/src/clean_wl_tx_frame.c ---- */

unsigned short *fn_0239EB98(short *a1) {
    char *base;
    char *mem;
    unsigned short *v4;
    int v5;
    int v6;

    base = *(char **)0x0380FFF4;
    mem = fn_02383C7C(base + 0x14C, 90);
    if (mem == 0) {
        fn_02383DC4(2);
        return (unsigned short *)mem;
    }
    *(unsigned short *)(mem + 12) = 0xFFFF;
    v4 = (unsigned short *)(mem + 16);
    fn_02382CC8(*(char **)0x0380FFF4 + 0x64C, (char *)v4, 44);
    v5 = fn_0239E83C((int)(v4 + 22));
    v6 = v5 + fn_0239E784((u8 *)((char *)(v4 + 22) + v5));
    v4[3] = (unsigned short)v6;
    v4[9] = (unsigned short)(v6 + 28);
    v4[10] = 64;
    fn_023857D8((char *)v4 + 24, a1);
    return v4;
}

/* ---- member fn_0239EA94 from arm7/src/clean_wl_probe_res.c ---- */

unsigned short *fn_0239EA94(short *a1) {
    char *base;
    char *mem;
    unsigned short *v4;
    int v6;
    int v7;
    int v8;

    base = *(char **)0x0380FFF4;
    mem = fn_02383C7C(base + 0x14C, *(unsigned short *)(base + 0x300 + 0x9C) + 120);
    if (mem == 0) {
        fn_02383DC4(2);
        return (unsigned short *)mem;
    }
    *(unsigned short *)(mem + 12) = 0xFFFF;
    v4 = (unsigned short *)(mem + 16);
    fn_02382CC8(*(char **)0x0380FFF4 + 0x64C, (char *)v4, 44);
    v4[26] = *(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0x6A);
    v4[27] = *(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0x78);
    v6 = fn_0239E83C((int)(v4 + 28));
    v7 = v6 + fn_0239E784((u8 *)((char *)(v4 + 28) + v6));
    v8 = v7 + fn_0239E73C((int)((char *)(v4 + 28) + v7));
    v4[3] = (unsigned short)(v8 + fn_0239D3F8((char *)(v4 + 28) + v8) + 12);
    v4[9] = (unsigned short)(v4[3] + 28);
    v4[10] = 80;
    fn_023857D8((char *)v4 + 24, a1);
    return v4;
}

/* ---- member fn_0239E9C0 from arm7/src/clean_wl_tx_man_frame.c ---- */

unsigned short *fn_0239E9C0(short *a1, int a2) {
    char *base;
    char *mem;
    unsigned short *v6;
    int v3 = a2;

    base = *(char **)0x0380FFF4;
    mem = fn_02383C7C(base + 0x14C, v3 + 0x13A);
    if (mem == 0) {
        fn_02383DC4(2);
        return (unsigned short *)mem;
    }
    *(unsigned short *)(mem + 12) = 0xFFFF;
    v6 = (unsigned short *)(mem + 16);
    base = *(char **)0x0380FFF4;
    fn_02382CC8(base + 0x64C, (char *)v6, 44);
    if (v3 != 0) {
        fn_02395354((unsigned int)((int)((char *)v6 + 50)), 16);
        fn_02395354((unsigned int)((int)((char *)v6 + 51)), v3 & 0xFF);
        v3 = (unsigned short)(v3 + 2);
    }
    v6[3] = (unsigned short)(v3 + 6);
    v6[9] = (unsigned short)(v6[3] + 28);
    v6[10] = 176;
    fn_023857D8((char *)v6 + 24, a1);
    return v6;
}

/* ---- member fn_0239E91C from arm7/src/clean_wl_tx_man_frame.c ---- */

unsigned short *fn_0239E91C(short *a1, short a2) {
    char *base;
    char *mem;
    unsigned short *v6;

    base = *(char **)0x0380FFF4;
    mem = fn_02383C7C(base + 0x14C, 54);
    if (mem == 0) {
        fn_02383DC4(2);
        return (unsigned short *)mem;
    }
    *(unsigned short *)(mem + 12) = 0xFFFF;
    v6 = (unsigned short *)(mem + 16);
    base = *(char **)0x0380FFF4;
    fn_02382CC8(base + 0x64C, (char *)v6, 44);
    v6[22] = (unsigned short)a2;
    v6[3] = 2;
    v6[9] = (unsigned short)(v6[3] + 28);
    v6[10] = 192;
    fn_023857D8((char *)v6 + 24, a1);
    return v6;
}

/* ---- member fn_0239E8C8 from arm7/src/clean_wl_tx_man_frame.c ---- */

short *fn_0239E8C8(short a1) {
    char **pp = (char **)0x0380FFF4;
    char *base = *pp;
    short *v2 = *(short **)(base + 1044);

    v2[0] = 0;
    v2[1] = 0;
    v2[2] = 0;
    v2[5] = 20;
    v2[6] = 164;
    v2[7] = (short)(a1 | 0xC000);
    base = *pp;
    return fn_023857A4(v2 + 8, base + 864, base + 744);
}

/* ---- member fn_0239E83C from arm7/src/clean_wl_tx_ssid.c ---- */

int fn_0239E83C(int a1) {
    int v2 = 0;
    unsigned int v3;
    char **pp;
    char *base;
    int v5;

    fn_02395354(a1, 0);
    base = *(char **)0x0380FFF4;
    fn_02395354(a1 + 1, *(unsigned short *)(base + 0x300 + 0x1A) & 0xFF);
    v2 += 2;
    v3 = 0;
    pp = (char **)0x0380FFF4;
    while (v3 < *(unsigned short *)(*pp + 794)) {
        v5 = fn_02395334(*pp + 796 + v3);
        fn_02395354(a1 + v2, v5);
        ++v2;
        ++v3;
    }
    return v2;
}

/* ---- member fn_0239E784 from arm7/src/clean_wl_tx_sup_rate.c ---- */

typedef struct {
    u16 Basic;
    u16 Support;
} RATE_SET;

typedef struct {
    u8 _000[0x5c];
    RATE_SET RateSet;
} WORK_PARAM;

typedef struct {
    u8 _000[0x300];
    WORK_PARAM Work;
} WL_MAN;

#define wlMan (*(WL_MAN **)0x0380FFF4)
extern const u16 RateBit2Element[16];

#define WL_WriteByte(p, data) fn_02395354((u32)(p), (u8)(data))

u32 fn_0239E784(u8 *pBuf) {
    u32 len = 0;
    u32 i;

    WL_WriteByte(pBuf, 1);
    len += 2;
    for (i = 0; i < 0x10; i++) {
        if (wlMan->Work.RateSet.Support & (1 << i)) {
            if (wlMan->Work.RateSet.Basic & (1 << i))
                WL_WriteByte(&pBuf[len], RateBit2Element[i] | 0x80);
            else
                WL_WriteByte(&pBuf[len], RateBit2Element[i]);
            len++;
        }
    }
    WL_WriteByte(&pBuf[1], len - 2);
    return len;
}

/* ---- member fn_0239E73C from arm7/src/clean_wl_tx_ds_param.c ---- */

int fn_0239E73C(int a1) {
    char *base;

    fn_02395354(a1, 3);
    fn_02395354(a1 + 1, 1);
    base = *(char **)0x0380FFF4;
    fn_02395354(a1 + 2, *(unsigned short *)(base + 0x300 + 0x76) & 0xFF);
    return 3;
}

/* ---- member fn_0239E5F8 from arm7/src/clean_wl_tx_game_info.c ---- */

int fn_0239E5F8(int a1) {
    unsigned char *base;
    unsigned short hw;
    int n;
    unsigned int i;
    unsigned char *p;
    n = 0;
    fn_02385354(a1, 0xDD);
    fn_02385354(a1 + 1, (*(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x39C) + 8) & 0xFF);
    fn_02385354(a1 + 2, n);
    fn_02385354(a1 + 3, 9);
    fn_02385354(a1 + 4, 0xBF);
    fn_02385354(a1 + 5, n);
    fn_02385354(a1 + 6, *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x300) & 0xFF);
    fn_02385354(a1 + 7, (*(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x300) >> 8) & 0xFF);
    hw = *(unsigned short *)0x0380FFF0;
    fn_02385354(a1 + 8, hw & 0xFF);
    fn_02385354(a1 + 9, ((unsigned)hw >> 8) & 0xFF);
    n = n + 10;
    base = *(unsigned char **)0x0380FFF4;
    if (*(unsigned short *)(base + 0x39C) != 0) {
        p = *(unsigned char **)(base + 0x398);
        if (*(unsigned short *)(base + 0x39E) & 1)
            p = p + 1;
        i = 0;
        while (i < *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x39C)) {
            fn_02385354(a1 + n, fn_02385334(p));
            n = n + 1;
            p = p + 1;
            i = i + 1;
        }
    }
    return n;
}

/* ---- member fn_0239E06C from arm7/src/clean_wl_tx_init.c ---- */

void fn_0239E06C(void) {
    volatile int z0 = 0;
    int p0;
    fn_02382CB4(z0, *(unsigned char **)0x0380FFF4 + 996, 180);
    p0 = (int)0x0380FFF4;
    *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 996) = 0;
    *(unsigned int *)(*(unsigned char **)0x0380FFF4 + 1008) = 0;
    *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 1016) = 0;
    *(unsigned int *)(*(unsigned char **)0x0380FFF4 + 1028) = 0;
    *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 1036) = 0;
    *(unsigned int *)(*(unsigned char **)0x0380FFF4 + 1048) = 0;
    *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 1160) = 0xFFFF;
    *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 1162) = 0xFFFF;
    switch (*(unsigned short *)(*(unsigned char **)p0 + 788)) {
    case 0: {
        unsigned short v1 = 0xB6B8;
        unsigned short v2 = 0x1D46;
        *(unsigned int *)(*(unsigned char **)0x0380FFF4 + 1004) = 0x04804170;
        *(unsigned int *)(*(unsigned char **)0x0380FFF4 + 1024) = 0x04804028;
        *(unsigned int *)(*(unsigned char **)0x0380FFF4 + 1044) = 0x04804000;
        *(void **)(*(unsigned char **)0x0380FFF4 + 1012) = (void *)fn_023A0398;
        *(void **)(*(unsigned char **)0x0380FFF4 + 1032) = (void *)fn_0239FED0;
        *(void **)(*(unsigned char **)0x0380FFF4 + 1052) = (void *)0x027D1DC4;
        *(unsigned short *)0x04804024 = v1;
        *(unsigned short *)0x04804026 = v2;
        *(unsigned short *)0x0480416C = v1;
        *(unsigned short *)0x0480416E = v2;
        *(unsigned short *)0x04804790 = v1;
        *(unsigned short *)0x04804792 = v2;
        *(unsigned short *)0x048080AE = 1;
        break;
    }
    case 1: {
        unsigned short v1 = 0xB6B8;
        unsigned short v2 = 0x1D46;
        unsigned short w;
        *(unsigned int *)(*(unsigned char **)0x0380FFF4 + 1004) = 0x04804AA0;
        *(unsigned int *)(*(unsigned char **)0x0380FFF4 + 1024) = 0x04804958;
        *(unsigned int *)(*(unsigned char **)0x0380FFF4 + 1044) = 0x04804334;
        *(void **)(*(unsigned char **)0x0380FFF4 + 1012) = (void *)fn_023A0398;
        *(void **)(*(unsigned char **)0x0380FFF4 + 1032) = (void *)fn_0239FED0;
        *(void **)(*(unsigned char **)0x0380FFF4 + 1052) = (void *)fn_0239FD44;
        *(unsigned int *)(*(unsigned char **)0x0380FFF4 + 1124) = 0x04804238;
        *(unsigned int *)(*(unsigned char **)0x0380FFF4 + 1064) = 0x04804000;
        *(unsigned short *)0x04804234 = v1;
        *(unsigned short *)0x04804236 = v2;
        *(unsigned short *)0x04804330 = v1;
        *(unsigned short *)0x04804332 = v2;
        *(unsigned short *)0x04804954 = v1;
        *(unsigned short *)0x04804956 = v2;
        *(unsigned short *)0x04804A9C = v1;
        *(unsigned short *)0x04804A9E = v2;
        *(unsigned short *)0x048050C0 = v1;
        *(unsigned short *)0x048050C2 = v2;
        if (*(unsigned short *)(*(unsigned char **)0x0380FFF4 + 760) == 0)
            *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 902) = 520;
        else
            *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 902) = 0x4208;
        {
            volatile int z1 = 0;
            fn_02382CB4(z1, *(unsigned char **)0x0380FFF4 + 1612, 44);
        }
        w = fn_023963F0();
        *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 1628) = w;
        fn_023969A4(*(unsigned char **)0x0380FFF4 + 1642, *(unsigned char **)0x0380FFF4 + 744, *(unsigned char **)0x0380FFF4 + 864);
        *(unsigned int *)(*(unsigned char **)0x0380FFF4 + 1124) = 0x04804238;
        fn_0239F228();
        break;
    }
    case 2: {
        unsigned short v1 = 0xB6B8;
        unsigned short v2 = 0x1D46;
        unsigned short w;
        *(unsigned int *)(*(unsigned char **)0x0380FFF4 + 1004) = 0x048045D8;
        *(unsigned int *)(*(unsigned char **)0x0380FFF4 + 1024) = 0x04804490;
        *(unsigned int *)(*(unsigned char **)0x0380FFF4 + 1044) = 0x04804468;
        *(void **)(*(unsigned char **)0x0380FFF4 + 1012) = (void *)fn_023A0398;
        *(void **)(*(unsigned char **)0x0380FFF4 + 1032) = (void *)fn_0239FED0;
        *(void **)(*(unsigned char **)0x0380FFF4 + 1052) = (void *)0x027D1DC4;
        *(unsigned int *)(*(unsigned char **)0x0380FFF4 + 1084) = 0x04804000;
        *(unsigned int *)(*(unsigned char **)0x0380FFF4 + 1104) = 0x04804234;
        *(unsigned short *)0x04804230 = v1;
        *(unsigned short *)0x04804232 = v2;
        *(unsigned short *)0x04804464 = v1;
        *(unsigned short *)0x04804466 = v2;
        *(unsigned short *)0x0480448C = v1;
        *(unsigned short *)0x0480448E = v2;
        *(unsigned short *)0x048045D4 = v1;
        *(unsigned short *)0x048045D6 = v2;
        *(unsigned short *)0x04804BF8 = v1;
        *(unsigned short *)0x04804BFA = v2;
        if (*(unsigned short *)(*(unsigned char **)0x0380FFF4 + 760) == 0)
            *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 902) = 264;
        else
            *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 902) = 0x4108;
        {
            volatile int z2 = 0;
            fn_02382CB4(z2, *(unsigned char **)0x0380FFF4 + 1612, 44);
        }
        w = fn_023963F0();
        *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 1628) = w;
        fn_023969A4(*(unsigned char **)0x0380FFF4 + 1642, *(unsigned char **)0x0380FFF4 + 744, *(unsigned char **)0x0380FFF4 + 864);
        *(unsigned short *)0x048080AE = 13;
        break;
    }
    case 3: {
        unsigned short v1 = 0xB6B8;
        unsigned short v2 = 0x1D46;
        unsigned short w;
        *(unsigned int *)(*(unsigned char **)0x0380FFF4 + 1004) = 0x04804170;
        *(unsigned int *)(*(unsigned char **)0x0380FFF4 + 1024) = 0x04804028;
        *(unsigned int *)(*(unsigned char **)0x0380FFF4 + 1044) = 0x04804000;
        *(void **)(*(unsigned char **)0x0380FFF4 + 1012) = (void *)fn_023A0398;
        *(void **)(*(unsigned char **)0x0380FFF4 + 1032) = (void *)fn_0239FED0;
        *(void **)(*(unsigned char **)0x0380FFF4 + 1052) = (void *)0x027D1DC4;
        *(unsigned short *)0x04804024 = v1;
        *(unsigned short *)0x04804026 = v2;
        *(unsigned short *)0x0480416C = v1;
        *(unsigned short *)0x0480416E = v2;
        *(unsigned short *)0x04804790 = v1;
        *(unsigned short *)0x04804792 = v2;
        if (*(unsigned short *)(*(unsigned char **)0x0380FFF4 + 760) == 0)
            *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 902) = 264;
        else
            *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 902) = 0x4108;
        {
            volatile int z3 = 0;
            fn_02382CB4(z3, *(unsigned char **)0x0380FFF4 + 1612, 44);
        }
        w = fn_023963F0();
        *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 1628) = w;
        fn_023969A4(*(unsigned char **)0x0380FFF4 + 1642, *(unsigned char **)0x0380FFF4 + 744, *(unsigned char **)0x0380FFF4 + 864);
        *(unsigned short *)0x048080AE = 13;
        break;
    }
    default:
        break;
    }
}
