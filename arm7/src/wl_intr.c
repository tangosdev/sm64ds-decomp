/* Wireless interrupt control (genuine WlIntr.c-shaped translation unit):
 * dispatcher, TBTT/TX/RX/MP/ACT handlers, and interrupt-control helpers.
 * Internal handlers are static per the genuine SDK module shape. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef volatile unsigned short vu16;

#define WL_REG(offset) (*(vu16 *)(0x04808000 + (offset)))
#define WLREG(off) (*(volatile unsigned short *)(0x04808000 + (off)))
#define WLWORK (*(char **)0x0380FFF4)
#define GET_TX_BUF_ADDR(p) ((((u32)(p) & 0x3FFF) >> 1) | 0x8000)

/* tx queue descriptor, 0x14 bytes (SM64DS layout) */
typedef struct {
    u16 active;
    u16 pendingCount;
    u16 count;
    u16 unk06;
    u16 *frame;
    void *heapFrame;
    void (*callback)(void *frame, u32 result);
} WlTxDesc;

/* tx control block inside the work area at 0x3e4 (SM64DS layout) */
typedef struct {
    WlTxDesc txq[3];
    WlTxDesc mp;
    WlTxDesc key[2];
    u8 pad78[0x2a];
    u16 aidMask;
    u8 pada4[2];
    u16 bkKeyOut;
} WlTxCtrl;

/* the driver's work area, partial recovery at SM64DS offsets */
typedef struct {
    u8 pad000[0x360];
    u16 bssid[3];
    u8 pad366[0x396 - 0x366];
    u16 rxBufSize;
    u8 pad398[0x3ba - 0x398];
    u16 notPollTxErrCount;
    u8 pad3bc[0x3e4 - 0x3bc];
    WlTxCtrl txCtrl;
    u8 pad48c[0x61c - (0x3e4 + 0xa8)];
    u16 wlOperation;
} WlWork;

#define wlMan (*(WlWork **)0x0380FFF4)

extern int dword_380FFF4[];
extern u32 OS_DisableIrqMask(u32);       /* OS_DisableIrqMask */
extern int OS_EnableIrqMask(int);       /* OS_EnableIrqMask */
extern void OS_SetIrqFunction(int, int); /* OS_SetIrqFunction */
extern void fn_0239477C(int, int); /* AddTask */
extern void fn_02394FC4(int);      /* SetFatalErr */
extern void fn_02395008(void);     /* WCheckTxBuf */
extern void fn_02395354(int, int); /* WL_WriteByte */
extern void fn_023954E8(int, int, int, int); /* timeout setup, SM64DS shape */
extern void fn_023965A8(void);     /* WUpdateCounter */
extern void fn_0239FA98(unsigned int); /* ResetTxqPri */
extern void fn_0239FCD4(int);      /* TxEndKeyData */
extern void fn_027CEE84(void);     /* IntrCarrierSuppresionSignal */

int WlIntr(void);
static int WlIntrPreTbtt(void);
static void WlIntrTbtt(void);
static int WlIntrActEnd(void);
static unsigned short *WlIntrRfWakeup(void);
static unsigned short *fn_02399448(void);
static unsigned short *fn_0239940C(void);
static int WlIntrTxErr(void);
static void WlIntrRxCntup(void);
static void WlIntrTxEnd(void);
static void WlIntrRxEnd(void);
static void WlIntrMpEnd(int);
static void WlIntrStartTx(void);
static void WlIntrStartRx(void);
static void SetParentTbttTxq(void);
void MacBugTxMp(void);
void *AdjustRingPointer(void *p);
static void MultiPollRevicedClearSeq(void);
static int CheckKeyTxEnd(void);
void InitializeIntr(void);

struct S300_951C {
    unsigned short f0;
};

struct S400_951C {
    unsigned char pad00[0xEA];
    unsigned short fEA;
    unsigned short fEC;
    unsigned short fEE;
};

struct S470_951C {
    unsigned int f0;
};

struct Ent_951C {
    unsigned char pad00[0x8];
    unsigned short f8;
    unsigned char pad0A[2];
    unsigned short fC;
    unsigned short fE_0:1, :1, fE_2:1, fE_3:1, :12;
    unsigned char pad10[0x54];
    unsigned short f64;
    unsigned short f66;
    unsigned short f68;
    unsigned short f6A;
    unsigned char pad6C[0x14];
    unsigned short f80;
    unsigned char pad82[0x8];
    unsigned short f8A;
    unsigned char pad8C[0x10];
    int f9C;
};

struct Base_951C {
    unsigned char pad00[0x300];
    struct S300_951C s300;
    unsigned char pad302[0x162];
    int f464;
    unsigned char pad468[8];
    struct S470_951C s470;
};

struct Cmd_9498 {
    unsigned char pad00[0x10];
    unsigned short f10;
    unsigned char pad12[2];
    unsigned short f14;
    unsigned short f16lo:6, flag:1, f16hi:9;
};

struct Sub600_92D8 {
    unsigned char pad00[0x1C];
    unsigned short f1C;
};

struct RxSub_92D8 {
    unsigned char pad00[0xE4];
    unsigned short fE4;
};

struct Ent_92D8 {
    unsigned char pad00[0x300];
    struct RxSub_92D8 rx;
    unsigned char padE6[6];
    int f3EC;
};

struct Base_92D8 {
    unsigned char pad00[0x2FE];
    unsigned short f2FElo:4, flag4:1, f2FEhi:11;
    unsigned char pad300[0x300];
    struct Sub600_92D8 s600;
};

/* ---- WlIntr ---- */
int WlIntr(void) {
    unsigned short *v0, *v1;
    unsigned int v2;
    int result;

    v0 = (unsigned short *)0x4808010;
    v1 = (unsigned short *)0x4808012;
    while (1) {
        v2 = *v0 & *v1;
        if (v2 == 0)
            break;
        if ((v2 & 0x80) != 0)
            WlIntrStartTx();
        if ((v2 & 0x40) != 0)
            WlIntrStartRx();
        if ((v2 & 0x8000) != 0)
            WlIntrPreTbtt();
        if ((v2 & 0x4000) != 0)
            WlIntrTbtt();
        if ((v2 & 0x2000) != 0)
            WlIntrActEnd();
        if ((v2 & 0x20) != 0)
            fn_02399448();
        if ((v2 & 0x800) != 0)
            WlIntrRfWakeup();
        if ((v2 & 8) != 0)
            WlIntrTxErr();
        if ((v2 & 4) != 0)
            WlIntrRxCntup();
        if ((v2 & 1) != 0)
            WlIntrRxEnd();
        if ((v2 & 0x10) != 0)
            fn_0239940C();
        if ((v2 & 2) != 0)
            WlIntrTxEnd();
        if ((v2 & 0x1000) != 0)
            WlIntrMpEnd(1);
    }
    result = *(int *)0x380FFF8 | 0x1000000;
    *(int *)0x380FFF8 = result;
    return result;
}

/* ---- WlIntrPreTbtt ---- */
static int WlIntrPreTbtt(void) {
    unsigned short *v0;
    int result;

    v0 = (unsigned short *)(*(int *)0x380FFF4 + 0x308);
    *(unsigned short *)0x4808010 = 0x8000;
    if (v0[4] == 0x40 &&
        v0[57] != 0 &&
        v0[51] == v0[50] &&
        (unsigned short)++v0[58] > (unsigned int)v0[57]) {
        v0[58] = 0;
        fn_0239477C(1, 13);
    }
    result = *(unsigned short *)(*(int *)0x380FFF4 + 0x316) | 2;
    *(unsigned short *)(*(int *)0x380FFF4 + 0x316) = result;
    return result;
}

/* ---- WlIntrTbtt ---- */
static void WlIntrTbtt(void) {
    int *v0;
    struct Ent_951C *v1;
    int v2;
    int v3;
    int v4;
    int v9;
    unsigned short v5;
    int *v6;
    int v7;
    unsigned int i;
    unsigned int v11;
    int v12;

    v0 = (int *)0x380FFF4;
    v1 = (struct Ent_951C *)(*v0 + 0x308);
    v2 = *v0 + 0x3E4;
    *(unsigned short *)0x4808010 = 0x4000;
    v3 = v1->fC;
    switch (v3) {
    case 1:
        v9 = ((struct Base_951C *)*v0)->f464 + 0x24 + v1->f8A;
        v4 = v9 + 8;
        v5 = *(unsigned short *)0x380FFF0;
        fn_02395354(v4, v5 & 0xFF);
        fn_02395354(v4 + 1, ((unsigned int)v5 >> 8) & 0xFF);
        if (v1->fE_0 == 1)
            *(unsigned short *)0x4808134 = ((struct Base_951C *)*(int *)0x380FFF4)->s300.f0 + *(unsigned short *)0x4808134 + 1;
        char *tp;
        v6 = (int *)0x380FFF4;
        tp = (char *)*v6;
        tp += 0x400;
        ((struct S400_951C *)tp)->fEC = ~((struct S400_951C *)tp)->fEA | ((struct S400_951C *)tp)->fEE;
        if ((*(unsigned short *)0x48080B6 & 0x18) != 0 || (*(unsigned short *)0x48080B6 & 6) == 2) {
            ((struct Base_951C *)*(int *)0x380FFF4)->s470.f0 &= ~2;
            SetParentTbttTxq();
        } else {
            ((struct Base_951C *)*v6)->s470.f0 |= 2;
        }
        break;
    case 2:
        if (v1->fE_2 != 0)
            *(unsigned short *)0x4808134 = ((struct Base_951C *)*v0)->s300.f0 + *(unsigned short *)0x4808134 + 1;
        else
            *(unsigned short *)0x4808134 = 0xFFFF;
    case 3:
        if (v1->f8 != 0x40) {
            v7 = 1;
        } else {
            v7 = 0;
            if (v1->f66 == 1)
                v7 = 1;
            if (v1->fE_3 != 0 && (v1->f6A == 1 || (v1->f6A == 0 && v1->f68 == 1)))
                v7 = 1;
        }
        if (v7 != 0)
            *(unsigned short *)0x4808038 |= 1;
        else
            *(unsigned short *)0x4808038 &= ~1;
        if (*(unsigned short *)0x4808118 > 0xA)
            *(unsigned short *)0x4808048 = 0;
        if (--v1->f66 == 0)
            v1->f66 = v1->f64;
        v9 = v1->f6A--;
        if (v9 == 0)
            v1->f6A = v1->f68 - 1;
        for (i = 0; i < 2; ++i) {
            v11 = v2 + 20 * i;
            if (*(unsigned short *)(v2 + 20 * i) != 0) {
                v12 = *(int *)(v11 + 0xC);
                if (*(unsigned short *)(v12 + 8) == 0 &&
                    (unsigned short)(v1->f9C - *(unsigned short *)(v12 + 4)) > (unsigned int)v1->f80) {
                    fn_0239FA98(i);
                    **(unsigned short **)(v11 + 8) = 2;
                    fn_0239477C(0, 14);
                    ++*(unsigned short *)(*(int *)0x380FFF4 + 0x494);
                }
            }
        }
        *(unsigned short *)0x48080AE = 13;
        break;
    }
}

/* ---- WlIntrActEnd ---- */
static int WlIntrActEnd(void) {
    int result;
    int v0;
    struct Cmd_9498 *p;
    *(unsigned short *)0x4808010 = 0x2000;
    *(unsigned short *)0x48080AC = 13;
    v0 = *(int *)0x380FFF4;
    p = (struct Cmd_9498 *)(v0 + 0x300);
    if (p->flag) {
        result = *(unsigned short *)(v0 + 0x316) & ~0x40;
        *(unsigned short *)(v0 + 0x316) = result;
        return result;
    }
    if (p->f14 != 2)
        return (int)p;
    result = p->f10;
    if (result != 0x40) {
        *(unsigned short *)0x4808048 = 0;
        result = (int)(unsigned short *)0x4808048;
    }
    return result;
}

/* ---- WlIntrRfWakeup ---- */
static unsigned short *WlIntrRfWakeup(void) {
    unsigned short *p = (unsigned short *)0x4808010;
    *p = 0x800;
    return p;
}

/* ---- fn_02399448 ---- */
static unsigned short *fn_02399448(void) {
    unsigned short *p;
    fn_023965A8();
    *(unsigned short *)0x48081AC = 0xFFFF;
    p = (unsigned short *)0x4808010;
    *p = 0x20;
    return p;
}

/* ---- fn_0239940C ---- */
static unsigned short *fn_0239940C(void) {
    unsigned short *p;
    fn_023965A8();
    *(unsigned short *)0x48081AC = 0xFFFF;
    p = (unsigned short *)0x4808010;
    *p = 0x10;
    return p;
}

/* ---- WlIntrTxErr ---- */
static int WlIntrTxErr(void) {
    int *v0;
    unsigned int result;
    unsigned int v2;
    unsigned short *v3;
    int v4;
    int v5;
    unsigned short *v7;
    unsigned short v8;

    *(unsigned short *)0x4808010 = 8;
    if (((struct Base_92D8 *)*(int *)0x380FFF4)->flag4 && (*(unsigned short *)0x480819C & 1) == 0)
        *(unsigned short *)0x4808290 ^= 1;
    v0 = (int *)0x380FFF4;
    result = ((struct Base_92D8 *)*v0)->s600.f1C & 8;
    if (result != 0) {
        v2 = 0;
        v3 = (unsigned short *)0x4808032;
        v4 = 0x3B6;
        do {
            v5 = *v0 + 20 * v2;
            result = ((struct Ent_92D8 *)v5)->rx.fE4;
            if (((struct Ent_92D8 *)v5)->rx.fE4 != 0) {
                result = ((struct Ent_92D8 *)v5)->f3EC;
                if ((*(unsigned short *)(result + 0xC) & 0x4000) != 0) {
                    v8 = ((unsigned short *)result)[2] & 0xFF;
                    if (v8 != 0) {
                        v5 = result + 0xC + ((unsigned short *)result)[5];
                        v5 -= 7;
                        v5 &= ~1;
                        if (*(unsigned short *)v5 == 0 && *(unsigned short *)(v5 + 2) == 0) {
                            *(unsigned short *)(result + 4) = 0;
                            *v3 = 0;
                            *v3 = 0x8000;
                            v7 = (unsigned short *)(*v0 + v4);
                            result = (unsigned short)*v7 + 1;
                            *v7 = result;
                        }
                    }
                }
            }
            ++v2;
        } while (v2 < 3);
    }
    return result;
}

/* ---- WlIntrRxCntup ---- */
static void WlIntrRxCntup(void) {
    unsigned int status;
    unsigned int previous;
    unsigned short *txq;
    unsigned int busy;

    WLREG(0x010) = 4;
    status = WLREG(0x1A8);
    if ((*(unsigned short *)(WLWORK + 0x61C) & 8) && (status & 0x400)) {
        txq = (unsigned short *)(WLWORK + 0x3E4);
        busy = WLREG(0x0B0);
        if (!((busy & 1) && txq[0])
            && !((busy & 4) && txq[10])
            && !((busy & 8) && txq[20])
            && !(WLREG(0x19C) & 1)) {
            WLREG(0x032) = 0;
            WLREG(0x032) = 0x8000;
            *(unsigned short *)(WLWORK + 0x49A) = 0;
        } else {
            previous = *(unsigned short *)(WLWORK + 0x49A);
            *(unsigned short *)(WLWORK + 0x49A) += 1;
            if (previous > 12) {
                *(unsigned short *)(WLWORK + 0x49A) = 0;
                WLREG(0x032) = 0;
                WLREG(0x032) = 0x8000;
                *(unsigned short *)(WLWORK + 0x3B6) += 1;
            }
        }
    }
    if ((*(unsigned short *)(WLWORK + 0x61C) & 1) && (status & 0x60)) {
        int position = WLREG(0x054);
        if (position >= (int)(WLREG(0x052) - 0x4000) / 2
            || position < (int)(WLREG(0x050) - 0x4000) / 2) {
            WLREG(0x056) = WLREG(0x05A);
            WLREG(0x030) = 0x8001;
            *(unsigned short *)(WLWORK + 0x496) += 1;
        }
        fn_02395008();
    }
}

/* ---- WlIntrTxEnd ---- */
static void WlIntrTxEnd(void) {
    int *v0 = (int *)0x380FFF4;
    int v1 = *v0 + 996;
    int v2;
    int v3;
    unsigned v4;
    unsigned v5;
    int v6;
    int *v7;
    *(unsigned short *)0x4808010 = 2;
    v2 = *(volatile int *)v0;
    if (((unsigned short *)v2)[392] == 18) {
        fn_027CEE84();
    } else {
        v3 = *(volatile unsigned short *)0x48080B8 & 0xF00;
        switch (v3) {
        case 0x300:
            if ((*(int *)(v1 + 140) & 2) != 0)
                SetParentTbttTxq();
            ++((int *)*(int *)0x380FFF4)[324];
            fn_0239477C(0, 8);
            break;
        case 0x800: {
            int w = *(int *)(v1 + 68);
            if (((unsigned short *)v1)[79] <= (unsigned short)(*(unsigned short *)(w + 4) & 0xFF)) {
                *(unsigned short *)0x48080AC = 2;
                ++*(unsigned short *)(v1 + 170);
            }
            ++*(unsigned short *)(*(int *)(v1 + 144) + 24);
            break;
        }
        case 0xB00: {
            v4 = *(unsigned short *)(v1 + 152);
            v5 = *(unsigned short *)(*(int *)(v1 + 68) + 2);
            v6 = *(int *)(v1 + 144) + 26;
            if (v5 > 1
                && ((((unsigned)((unsigned short *)v2)[383] << 27) >> 31) != 0)
                && ((*(volatile unsigned short *)0x480819C & 1) == 0))
                *(unsigned short *)0x4808290 ^= 1;
            if ((((unsigned short *)*(int *)0x380FFF4)[782] & 0x40) != 0) {
                while (v5 > 1) {
                    v5 = (v5 << 15) >> 16;
                    if ((v5 & 1) != 0)
                        ++*(unsigned short *)(v6 + 6);
                    v4 = (v4 << 15) >> 16;
                    if ((v4 & 1) != 0)
                        v6 += *(unsigned short *)(((volatile int *)v1)[36] + 22);
                }
            }
            break;
        }
        default:
            break;
        }
        if (v3 != 0x800 && (*(volatile unsigned short *)0x48080B0 & 2) == 0) {
            v7 = (int *)0x380FFF4;
            if (((unsigned short *)*v7)[528] != 0) {
                *(unsigned short *)0x48080B4 = 2;
                *(unsigned short *)0x4808048 = 0;
                if ((*(volatile unsigned short *)0x4808010 & 0x1000) == 0)
                    WlIntrMpEnd(2);
                else
                    ++*(unsigned short *)((char *)*v7 + 1170);
                ++((unsigned short *)*(int *)0x380FFF4)[584];
            }
            *(unsigned short *)0x48080AE = 2;
        }
        fn_0239477C(0, 14);
    }
}

/* ---- WlIntrRxEnd ---- */
static void WlIntrRxEnd(void) {
    unsigned short *packet;
    unsigned short *nextp;
    unsigned short *timestampp;
    unsigned short *lengthp;
    unsigned int current, end;
    unsigned int tick1, tick2, hi1, hi2, ticks;
    unsigned int len;
    unsigned int type;

    WLREG(0x010) = 1;
    for (;;) {
        current = *(unsigned short *)(WLWORK + 0x49C);
        end = WLREG(0x054);
        if (current == end) {
            break;
        }
        tick1 = WLREG(0x0F8);
        hi1 = WLREG(0x0FA);
        tick2 = WLREG(0x0F8);
        hi2 = WLREG(0x0FA);
        if (tick1 > tick2) {
            ticks = (tick2 >> 4) | (hi2 << 12);
        } else {
            ticks = (tick1 >> 4) | (hi1 << 12);
        }
        packet = (unsigned short *)(0x04804000 + current * 2);
        nextp = packet + 1;
        if ((unsigned int)nextp >= 0x04805F60)
            nextp = (unsigned short *)((unsigned int)nextp - *(unsigned short *)(WLWORK + 0x396));
        timestampp = nextp + 1;
        if ((unsigned int)timestampp >= 0x04805F60)
            timestampp = (unsigned short *)((unsigned int)timestampp - *(unsigned short *)(WLWORK + 0x396));
        lengthp = timestampp + 2;
        if ((unsigned int)lengthp >= 0x04805F60)
            lengthp = (unsigned short *)((unsigned int)lengthp - *(unsigned short *)(WLWORK + 0x396));
        {
            unsigned int part = *nextp;
            packet[0] |= (part << 1) & 0x400;
        }
        *timestampp = (unsigned short)ticks;
        len = *lengthp;
        current = ((len + (current << 1) + 15) >> 2) * 2;
        if (current >= 0xFB0) {
            current -= (unsigned int)*(unsigned short *)(WLWORK + 0x396) >> 1;
        }
        if (len > 0x92C) {
            packet[0] = 0xFFFF;
            current = end;
            *(unsigned short *)(WLWORK + 0x3B0) += 1;
        } else if ((*(unsigned short *)(WLWORK + 0x61C) & 1) && current != end) {
            unsigned int next = 0x04804000 + current * 2;
            unsigned int rate;
            unsigned int status = *(unsigned short *)next;
            if (next < 0x04805F5A) {
                rate = (unsigned short)(*(unsigned short *)(next + 6) & 255);
            } else {
                rate = *(unsigned short *)(next - *(unsigned short *)(WLWORK + 0x396) + 6);
            }
            if ((status & 0x7C00) || (rate != 10 && rate != 20) || len > 0xFFF) {
                *(unsigned short *)(WLWORK + 0x3B0) += 1;
                packet[0] = 0xFFFF;
                *(unsigned short *)(WLWORK + 0x49C) = (unsigned short)end;
                *nextp = (unsigned short)end;
                break;
            }
        }
        type = packet[0] & 15;
        if (type == 12) {
            if (CheckKeyTxEnd() == 0) {
                *(unsigned int *)(WLWORK + 0x560) += 1;
            }
        }
        *(unsigned short *)(WLWORK + 0x49C) = (unsigned short)current;
        *nextp = (unsigned short)current;
    }
    if (*(unsigned short *)(WLWORK + 0x61C) & 1) {
        unsigned int prior = WLREG(0x054);
        unsigned int key = CheckKeyTxEnd();
        if (key && prior == WLREG(0x054)) {
            fn_02394FC4(0x20);
        }
    }
    if (WLREG(0x05A) != WLREG(0x054)) {
        fn_0239477C(0, 15);
    }
}

/* ---- WlIntrMpEnd ---- */
static void WlIntrMpEnd(int a1) {
    int *pool = (int *)dword_380FFF4;
    int v1 = *(int *)pool + 996;
    unsigned short tB6, t8214;
    unsigned short *tab;
    unsigned int bits;
    int cnt;
    *(unsigned short *)0x4808010 = 4096;
    if (*(unsigned short *)(v1 + 60) != 0) {
        if ((*(unsigned short *)((char *)*(int *)pool + 1564) & 0x10) != 0
            && a1 != 0
            && ((tB6 = *(unsigned short *)0x48080B6, t8214 = *(unsigned short *)0x4808214), (t8214 == 3 || t8214 == 5))
            && tB6 == 0) {
            tab = *(unsigned short **)(v1 + 68);
            bits = tab[1];
            cnt = 0;
            while (bits != 0) {
                cnt += bits & 1;
                bits = (bits << 15) >> 16;
            }
            fn_023954E8((unsigned short)(cnt * (tab[18] + 10) + 192 + 4 * tab[5]), (int)(void (*)(void))MacBugTxMp, (int)tab, cnt);
            ++*(unsigned short *)((char *)*(int **)dword_380FFF4 + 952);
        } else {
            fn_0239477C(0, 16);
        }
    }
}

/* ---- WlIntrStartTx ---- */
static void WlIntrStartTx(void) {
    int *p;
    unsigned short t;
    unsigned v2;
    unsigned v3;
    *(unsigned short *)0x4808010 = 0x80;
    p = *(int **)dword_380FFF4;
    if ((*(unsigned short *)((char *)p + 0x61C) & 0x20) == 0)
        return;
    t = *(unsigned short *)0x4808214 & 0xFF;
    v2 = t;
    v3 = *(unsigned short *)0x4808268;
    if (v2 < 3 || v2 > 5)
        return;
    if (v3 < (0xFFF & ((unsigned)p[271] >> 1)))
        return;
    if (v3 > (0xFFF & ((unsigned)p[261] >> 1)))
        return;
    *(volatile unsigned short *)0x4808244 |= 0x80;
    *(volatile unsigned short *)0x4808244 &= ~0x80;
}

/* ---- WlIntrStartRx ---- */
static void WlIntrStartRx(void) {
    u32 i, tm;
    u16 *p;
    u16 curr, delt;

    WL_REG(0x010) = 0x40;
    if (!(wlMan->wlOperation & 0x20))
        return;
    if (wlMan->txCtrl.bkKeyOut != 0xFFFF)
        return;
    if ((WL_REG(0x19C) & 3) != 3)
        return;
    if ((int)WL_REG(0x268) < (int)(((u32)WL_REG(0x050) >> 1) & 0xFFF))
        return;
    curr = (u16)WL_REG(0x054);
    p = (u16 *)0x04804000 + curr;
    p = (u16 *)AdjustRingPointer(p + 4);
    p = (u16 *)AdjustRingPointer(p + 2);
    if ((*p & 0xE7FF) != 0x228)
        return;
    p = (u16 *)AdjustRingPointer(p + 1);
    tm = WL_REG(0x0F8) - 0x10000;
    for (;;) {
        delt = (u16)(WL_REG(0x268) - curr);
        if (delt & 0x8000)
            delt = (u16)(delt + ((u32)wlMan->rxBufSize >> 1));
        if (delt > 0xE)
            break;
        if ((u16)(WL_REG(0x0F8) - tm) > 0x40)
            return;
    }
    p += 4;
    for (i = 0; i < 3; i++) {
        p = (u16 *)AdjustRingPointer(p);
        if (*p++ != wlMan->bssid[i])
            return;
    }
    p = (u16 *)AdjustRingPointer(p + 5);
    for (;;) {
        delt = (u16)(WL_REG(0x268) - curr);
        if (delt & 0x8000)
            delt = (u16)(delt + ((u32)wlMan->rxBufSize >> 1));
        if (delt > 0x14)
            break;
        if ((u16)(WL_REG(0x0F8) - tm) > 0x70)
            return;
    }
    if (*p & wlMan->txCtrl.aidMask)
        return;
    wlMan->txCtrl.bkKeyOut = WL_REG(0x098);
    WL_REG(0x0B4) = 0x40;
    ++wlMan->notPollTxErrCount;
    while ((WL_REG(0x19C) & 3) == 3) {
    }
    WL_REG(0x244) |= 0x40;
    WL_REG(0x244) &= ~0x40;
    WL_REG(0x228) = 8;
    WL_REG(0x228) = 0;
    MultiPollRevicedClearSeq();
}

/* ---- SetParentTbttTxq ---- */
static void SetParentTbttTxq(void) {
    u32 bTask = 0;

    fn_0239FA98(1);
    fn_0239FA98(0);
    if (*(u16 *)wlMan->txCtrl.txq[1].frame)
        bTask = 1;
    else
        wlMan->txCtrl.txq[1].active = 0;
    if (*(u16 *)wlMan->txCtrl.txq[0].frame)
        bTask = 1;
    else
        wlMan->txCtrl.txq[0].active = 0;
    if (bTask)
        fn_0239477C(0, 14);
    fn_0239477C(0, 20);
}

/* ---- MacBugTxMp ---- */
void MacBugTxMp(void) {
    u32 x, i;
    u16 seqCtrl, seqCtrl2;

    x = OS_DisableIrqMask(0x1000000);
    seqCtrl = WL_REG(0x210);
    WL_REG(0x244) = 0x1000;
    for (i = 100; i; --i) {
        seqCtrl2 = WL_REG(0x210);
        if (seqCtrl != seqCtrl2)
            break;
    }
    WL_REG(0x244) = 0;
    WlIntrMpEnd(0);
    OS_EnableIrqMask(x);
}

/* ---- AdjustRingPointer ---- */
void *AdjustRingPointer(void *p) {
    if (p >= (void *)0x04805F60)
        p = (u8 *)p - wlMan->rxBufSize;
    return p;
}

/* ---- MultiPollRevicedClearSeq ---- */
static void MultiPollRevicedClearSeq(void) {
    u16 bkKeyIn;

    if (wlMan->txCtrl.bkKeyOut != 0xFFFF) {
        bkKeyIn = WL_REG(0x094);
        WL_REG(0x094) = wlMan->txCtrl.bkKeyOut;
        WL_REG(0x030) |= 0x80;
        WL_REG(0x094) = bkKeyIn;
        wlMan->txCtrl.bkKeyOut = 0xFFFF;
    }
}

/* ---- CheckKeyTxEnd ---- */
static int CheckKeyTxEnd(void) {
    WlTxCtrl *pTxCtrl = &wlMan->txCtrl;

    if (pTxCtrl->key[0].active != 0
        && (*pTxCtrl->key[0].frame & 1) != 0
        && GET_TX_BUF_ADDR(pTxCtrl->key[0].frame) != WL_REG(0x098)) {
        fn_0239FCD4((int)&pTxCtrl->key[0]);
        return 1;
    }
    if (pTxCtrl->key[1].active != 0
        && (*pTxCtrl->key[1].frame & 1) != 0
        && GET_TX_BUF_ADDR(pTxCtrl->key[1].frame) != WL_REG(0x098)) {
        fn_0239FCD4((int)&pTxCtrl->key[1]);
        return 1;
    }
    return 0;
}

/* ---- InitializeIntr ---- */
void InitializeIntr(void) {
    OS_SetIrqFunction(0x1000000, (int)WlIntr);
    OS_EnableIrqMask(0x1000000);
}

