/* Wireless interrupt dispatcher and its small interrupt handlers. */
#pragma exceptions off
#pragma dont_inline on

int WlIntr(void);
int WlIntrPreTbtt(void);
void WlIntrTbtt(void);
int WlIntrActEnd(void);
unsigned short *WlIntrRfWakeup(void);
unsigned short *fn_02399448(void);
unsigned short *fn_0239940C(void);
int WlIntrTxErr(void);
void WlIntrRxCntup(void);
void WlIntrTxEnd(void);

#define SetParentTbttTxq fn_023986F4
#define WlIntrStartRx fn_02398780

extern void WlIntrStartTx(void);
extern void WlIntrStartRx(void);
extern void WlIntrRxEnd(void);
extern void WlIntrMpEnd(int);
extern void SetParentTbttTxq(void);
extern void fn_0239477C(int, int);
extern void fn_0239FA98(unsigned int);
extern void fn_02395354(int, int);
extern void fn_023965A8(void);
extern void fn_02395008(void);
extern void fn_0239CF0C(void);
extern void fn_027CEE84(void);
extern long long fn_0238D594(int, int);


/* 0x023998E0 */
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

/* 0x02399834 */
int WlIntrPreTbtt(void) {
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

/* 0x0239951C */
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

void WlIntrTbtt(void) {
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

/* 0x02399498 */
struct Cmd_9498 {
    unsigned char pad00[0x10];
    unsigned short f10;
    unsigned char pad12[2];
    unsigned short f14;
    unsigned short f16lo:6, flag:1, f16hi:9;
};

int WlIntrActEnd(void) {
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

/* 0x02399484 */
unsigned short *WlIntrRfWakeup(void) {
    unsigned short *p = (unsigned short *)0x4808010;
    *p = 0x800;
    return p;
}

/* 0x02399448 */
unsigned short *fn_02399448(void) {
    unsigned short *p;
    fn_023965A8();
    *(unsigned short *)0x48081AC = 0xFFFF;
    p = (unsigned short *)0x4808010;
    *p = 0x20;
    return p;
}

/* 0x0239940C */
unsigned short *fn_0239940C(void) {
    unsigned short *p;
    fn_023965A8();
    *(unsigned short *)0x48081AC = 0xFFFF;
    p = (unsigned short *)0x4808010;
    *p = 0x10;
    return p;
}

/* 0x023992D8 */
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

int WlIntrTxErr(void) {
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

/* 0x023990E4 */
#define WLREG(off) (*(volatile unsigned short *)(0x04808000 + (off)))
#define WLWORK (*(char **)0x0380FFF4)

void WlIntrRxCntup(void) {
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

/* 0x02398E88 */
void WlIntrTxEnd(void) {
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


#pragma dont_inline reset
