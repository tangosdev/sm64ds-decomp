/* Wireless RX consolidation.  The fn_* spellings are temporary
 * link names for sibling ARM7 rows whose wireless names have not been enrolled yet. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef volatile unsigned short vu16;

#pragma force_active on

#pragma opt_propagation off

extern int fn_0238D594(int a, int b);
extern int fn_0239AC04(void *p);
extern int fn_0239A96C(int a1, unsigned short a2);
extern void fn_0239A8F8(int a1, int a2);
extern void RxAssReqFrame(unsigned short *p);
extern int RxReAssReqFrame(unsigned short *p);
extern int RxProbeReqFrame(unsigned short *p);
extern void fn_023A2F48(unsigned short *p);
extern int RxDisAssFrame(unsigned short *p);
extern void RxAssResFrame(unsigned short *p);
extern void RxReAssResFrame(unsigned short *p);
extern void fn_02394DF8(void *list, int node);
extern void fn_0239477C(int a, int b);
extern unsigned int fn_02395334();
extern void fn_02396440(unsigned char *a1, unsigned short *a2); /* =0x027C83B8 */
extern unsigned int fn_023964FC(unsigned int a1, unsigned char *a2); /* =0x027C8474 */
extern void fn_023A07BC(int which);
extern void fn_0239A98C(unsigned int a1, unsigned int a2);
extern int fn_0239B6F0(unsigned short *a1, unsigned int a2);
extern int fn_0239F9AC(int a1);
extern void fn_023969F4(int a1);
extern void fn_02396A98(void);
extern void fn_023954C4();
extern unsigned short *fn_0239E9C0(short *a1, int a2);
extern void fn_0239F778(unsigned short *arg);
extern int CheckChallengeText(unsigned short *packet);
extern void SetChallengeText(int index, char *packet);
extern void fn_02382C98(void *a1, void *a2, int a3);
extern void fn_02382C80(int val, void *dst, int n);
extern void fn_02382CB4(int val, void *dst, int n);
extern void fn_023A17C8(void *a1);
extern void fn_02395354(void *a1, unsigned int a2);
extern void fn_023969D8(unsigned short *dst, const unsigned short *src);

extern unsigned short unk_023A458C[];

void RxProbeResFrame(unsigned short *a1, int *a2) {
    unsigned short *v4;
    unsigned short *v5;
    unsigned short *state;
    unsigned int v7;
    unsigned short *v6;
    unsigned int v8;
    unsigned short *v9;
    char *v9b, *v9c;
    unsigned short *v4a, *v4b;
    unsigned short *ctr;
    unsigned int i, j, k, v18;
    unsigned int v11;
    unsigned int v23, v24;
    int v12;
    int v15, v19, v20;
    volatile unsigned short v25;
    volatile int v26;
    int req[10];

    state = (unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x3BC);
    if (*(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x300 + 0xBC) == 0x13) {
        v4 = *(unsigned short **)(*(char **)0x0380FFF4 + 0x3D8);
        v5 = a1 + 22;
        v6 = (unsigned short *)((char *)*(unsigned char **)((char *)state + 0x18) + 0x4E);
        v7 = 0;
        v8 = *(unsigned short *)((char *)*(unsigned char **)((char *)state + 0x18) + 0x4C);
        while (v7 < v8) {
            if (v6[2] == a1[20] && v6[1] == a1[19] && *v6 == a1[18]) {
                *(unsigned short *)((char *)*(unsigned char **)((char *)state + 0x1C) + 6) |= 1 << v7;
                return;
            }
            v6 += 3;
            v7++;
        }
        v9 = v4 + 5;
        for (v8 = 0; v8 < v4[4]; v8++) {
            if (a1[20] == v9[4] && a1[19] == v9[3] && a1[18] == v9[2])
                return;
            v9 += *v9;
        }
        v25 = 0;
        fn_02382C80(v25, v9, 68);
        v11 = a1[3];
        if (v11 > 0xC) {
            if (a2 == 0) {
                v26 = 0;
                fn_02382CB4(v26, req, 40);
                req[0] = (int)(v5 + 6);
                ((unsigned short *)req)[4] = (unsigned short)(v11 - 12);
                ((unsigned short *)req)[5] = 3;
                ((unsigned short *)req)[6] = 56;
                ((unsigned short *)req)[2] = a1[4];
                ((unsigned short *)req)[3] = v5[5];
                fn_023A17C8(req);
                a2 = req;
            }
            v12 = a2[9];
            if (v12 != 0)
                v9[30] = fn_02395334((char *)v12 + 1) - 8;
            if ((((unsigned short *)a2)[5] & 1) == 1
                && *(unsigned short *)(*(char **)0x0380FFF4 + 0x3C0) >= (((unsigned int)v9[30] + 0x41) >> 1)) {
                v9[22] = v5[5];
                fn_023969D8(v9 + 2, a1 + 18);
                v9[25] = v5[4];
                v9[1] = (unsigned char)a1[9];
                if (a2[9] != 0) {
                    for (j = 0, v9b = (char *)v9 + 64; j < v9[30]; j++)
                        fn_02395354(v9b + j,
                                    fn_02395334((char *)a2[9] + 10 + j));
                }
                v15 = a2[6];
                if (v15 != 0) {
                    v9[5] = fn_02395334((char *)v15 + 1);
                    for (k = 0, v9c = (char *)v9 + 12; k < v9[5]; k++)
                        fn_02395354(v9c + k,
                                    fn_02395334((char *)a2[6] + 2 + k));
                } else {
                    v18 = 0;
                    v9[5] = 0;
                    v9c = (char *)v9 + 12;
                    do {
                        fn_02395354(v9c + v18, 0);
                    } while (++v18 < 0x20);
                }
                v9[23] = ((unsigned short *)a2)[10];
                v9[24] = ((unsigned short *)a2)[11];
                v9[27] = ((unsigned short *)a2)[9];
                v19 = a2[7];
                if (v19 != 0)
                    v9[28] = fn_02395334((char *)v19 + 3);
                v20 = a2[8];
                if (v20 != 0)
                    v9[26] = fn_02395334((char *)v20 + 3);
                *v9 = (unsigned short)(((unsigned int)v9[30] + 0x41) >> 1);
                v4a = v4 + 1;
                *v4a = (unsigned short)(*v4a + *v9);
                v4b = v4 + 4;
                ++*v4b;
                ctr = (unsigned short *)(*(char **)0x0380FFF4 + 0x3C0);
                v23 = *ctr;
                *ctr = (unsigned short)(v23 - *v9);
                v24 = *(unsigned short *)(*(char **)0x0380FFF4 + 0x3C0);
                if (v24 < 0x20) {
                    fn_023954C4(v24, v23, 0x380FFF4, (int)ctr);
                    *(unsigned short *)(*(char **)0x0380FFF4 + 0x3BC) = 21;
                    fn_0239477C(2, 0);
                }
            } else {
                fn_023969D8(v9 + 2, unk_023A458C);
            }
        }
    }
}

void RxAuthFrame(unsigned short *a1) {
    unsigned short *v3 = a1 + 22;
    int v8;
    int v6;
    unsigned short v7;
    int v1;
    {
        unsigned short v4;
        if (*(unsigned short *)(*(unsigned char **)(void *)0x0380FFF4 + 1564) & 8) {
            unsigned char *q = *(unsigned char **)(void *)0x0380FFF4 + 996;
            v4 = *(unsigned short *)0x048080B0;
            if (((v4 & 1) == 0 || *(unsigned short *)q == 0)
                && ((v4 & 4) == 0 || *(unsigned short *)(q + 20) == 0)
                && ((v4 & 8) == 0 || *(unsigned short *)(q + 40) == 0)
                && ((*(unsigned short *)0x0480819C & 1) == 0)) {
                *(unsigned short *)0x04808032 = 0;
                *(unsigned short *)0x04808032 = 0x8000;
                *(unsigned short *)(*(unsigned char **)(void *)0x0380FFF4 + 1178) = 0;
            }
        }
    }
    v6 = 0;
    v7 = v3[1] + 1;
    v8 = a1[1];
    if (v8 == 0) {
        v1 = 19;
        v6 = 1;
        goto tail;
    }
    {
        unsigned char *base = *(unsigned char **)(void *)0x0380FFF4;
        int v9;
        if (*(unsigned short *)(base + 788) == 1) {
            v9 = 28 * v8;
            if (*(unsigned short *)(*(unsigned char **)(base + 736) + v9) > 0x20) {
                fn_0239A98C((unsigned short)v8, 0x20);
                fn_0239B6F0(a1 + 15, 1);
            }
            if (a1[4] & 0x400) {
                unsigned char *v23 = *(unsigned char **)((*(unsigned char **)(void *)0x0380FFF4) + 736);
                if (*(unsigned short *)(v23 + v9 + 14) != 0) {
                    v6 = 1;
                    *v3 = v6;
                    v1 = 15;
                    v7 = 4;
                    *(unsigned short *)(*(unsigned char **)((*(unsigned char **)(void *)0x0380FFF4) + 736) + v9 + 14) = 0;
                    goto tail;
                }
            }
        }
    }
    switch (*v3) {
    case 0:
        goto zero;
    case 1:
        goto one;
    default:
        goto not1;
    }
zero:
        if (*(unsigned short *)((*(unsigned char **)(void *)0x0380FFF4) + 788) != 1)
            goto recheck;
        if (*(unsigned short *)((*(unsigned char **)(void *)0x0380FFF4) + 758) == 1) {
            v1 = 13;
            v6 = 1;
            goto tail;
        }
recheck:
        if (*(unsigned short *)((*(unsigned char **)(void *)0x0380FFF4) + 788) != 1)
            goto gate13;
        if (v3[1] == 1) {
            v1 = 0;
            v6 = 1;
        } else {
            v1 = 14;
            v7 = 2;
            v6 = 1;
        }
        goto tail;
gate13:
        if (*(unsigned short *)((*(unsigned char **)(void *)0x0380FFF4) + 788) == 1)
            goto tail;
        if (v3[1] != 2)
            goto tail;
        {
            unsigned short *v13 = *(unsigned short **)((*(unsigned char **)(void *)0x0380FFF4) + 980);
            if (v13[11] != 0)
                goto tail;
            if (v13[10] != a1[17])
                goto tail;
            if (v13[9] != a1[16])
                goto tail;
            if (v13[8] != a1[15])
                goto tail;
            if (*(unsigned short *)((*(unsigned char **)(void *)0x0380FFF4) + 956) != 49)
                goto tail;
            fn_023954C4();
            if (v3[2] == 0) {
                fn_023969F4(48);
                *(unsigned short *)(*(unsigned int *)((*(unsigned char **)(void *)0x0380FFF4) + 984) + 4) = 0;
                *(unsigned short *)(*(unsigned int *)((*(unsigned char **)(void *)0x0380FFF4) + 984) + 6) = 0;
            } else {
                *(unsigned short *)(*(unsigned int *)((*(unsigned char **)(void *)0x0380FFF4) + 984) + 4) = 12;
                *(unsigned short *)(*(unsigned int *)((*(unsigned char **)(void *)0x0380FFF4) + 984) + 6) = v3[2];
            }
            *(unsigned short *)((*(unsigned char **)(void *)0x0380FFF4) + 956) = 53;
            fn_0239477C(2, 2);
            goto tail;
        }
one:
        {
        int v19;
        if (*(unsigned short *)((*(unsigned char **)(void *)0x0380FFF4) + 788) == 1) {
            fn_0239A98C((unsigned short)v8, 0x20);
            v19 = v3[1];
            if (v19 == 1) {
                unsigned short *v20 = fn_0239E9C0((short *)(a1 + 15), 128);
                unsigned short *v21 = v20;
                if (v21 != 0) {
                    v20[22] = *v3;
                    v20[23] = v7;
                    v20[24] = 0;
                    SetChallengeText(v8, (char *)v20);
                    fn_0239F778(v21);
                }
            } else if (v19 == 3) {
                int t28 = 28 * v8;
                unsigned char *v23 = *(unsigned char **)((*(unsigned char **)(void *)0x0380FFF4) + 736);
                if (*(unsigned short *)(v23 + t28) != 32)
                    goto else3;
                {
                    unsigned v22 = t28;
                    if (*(unsigned short *)(v23 + v22 + 14) == 0)
                        goto else3;
                goto true3;
else3:
                v1 = 1;
                v6 = v1;
                goto tail;
true3:
                if (CheckChallengeText(a1) != 0)
                    goto true3in;
                v1 = 15;
                v6 = 1;
                *(unsigned short *)(*(unsigned char **)((*(unsigned char **)(void *)0x0380FFF4) + 736) + v22 + 14) = 0;
                goto tail;
true3in:
                v1 = 0;
                *(unsigned short *)(*(unsigned char **)((*(unsigned char **)(void *)0x0380FFF4) + 736) + v22 + 14) = 0;
                v6 = 1;
                goto tail;
                }
            } else {
                *(unsigned short *)(*(unsigned char **)((*(unsigned char **)(void *)0x0380FFF4) + 736) + 28 * v8 + 14) = 0;
                v1 = 14;
                v7 = 2;
                v6 = 1;
            }
            goto tail;
        }
        {
            unsigned short *v24 = *(unsigned short **)((*(unsigned char **)(void *)0x0380FFF4) + 980);
            int v26;
            int v27;
            unsigned int v30;
            unsigned short *v32;
            if (v24[11] != 1)
                goto tail;
            v26 = (v24[10] == a1[17] && v24[9] == a1[16] && v24[8] == a1[15]);
            if (v26 == 0)
                goto tail;
            v27 = v3[1];
                if (v27 == 2) {
                if (*(unsigned short *)((*(unsigned char **)(void *)0x0380FFF4) + 956) != 49)
                    goto tail;
                if (v3[2] != 0) {
                    fn_023954C4();
                    *(unsigned short *)((*(unsigned char **)(void *)0x0380FFF4) + 956) = 53;
                    *(unsigned short *)(*(unsigned int *)((*(unsigned char **)(void *)0x0380FFF4) + 984) + 4) = 12;
                    *(unsigned short *)(*(unsigned int *)((*(unsigned char **)(void *)0x0380FFF4) + 984) + 6) = v3[2];
                    fn_0239477C(2, 2);
                    fn_023969F4(32);
                } else {
                    *(unsigned short *)((*(unsigned char **)(void *)0x0380FFF4) + 956) = 51;
                    v30 = fn_02395334((unsigned int)((char *)a1 + 51));
                    v32 = fn_0239E9C0((short *)(a1 + 15), v30);
                    if (v32 == 0)
                        goto tail;
                    v32[10] |= 0x4000;
                    fn_02382C98(a1 + 22, v32 + 22, a1[3] + 1);
                    v32[22] = *v3;
                    v32[23] = 3;
                    v32[24] = 0;
                    fn_0239F778(v32);
                }
            } else if (v27 == 4) {
                if (*(unsigned short *)((*(unsigned char **)(void *)0x0380FFF4) + 956) != 51)
                    goto tail;
                fn_023954C4();
                if (v3[2] == 0) {
                    fn_023969F4(48);
                    *(unsigned short *)(*(unsigned int *)((*(unsigned char **)(void *)0x0380FFF4) + 984) + 4) = 0;
                    *(unsigned short *)(*(unsigned int *)((*(unsigned char **)(void *)0x0380FFF4) + 984) + 6) = 0;
                } else {
                    *(unsigned short *)(*(unsigned int *)((*(unsigned char **)(void *)0x0380FFF4) + 984) + 4) = 12;
                    *(unsigned short *)(*(unsigned int *)((*(unsigned char **)(void *)0x0380FFF4) + 984) + 6) = v3[2];
                }
                *(unsigned short *)((*(unsigned char **)(void *)0x0380FFF4) + 956) = 53;
                fn_0239477C(2, 2);
            }
            goto tail;
        }
    }
not1:
    {
        if (*(unsigned short *)((*(unsigned char **)(void *)0x0380FFF4) + 788) == 1) {
            v1 = 13;
            v6 = 1;
        }
    }
tail:
    if (v6 != 0) {
        unsigned short *v34 = fn_0239E9C0((short *)(a1 + 15), 0);
        if (v34 != 0) {
            v34[22] = *v3;
            v34[23] = v7;
            v34[24] = v1;
            fn_0239F778(v34);
        }
    }
}

extern int off_380FFF4;

unsigned int RxDeAuthFrame(unsigned short *a1) {
    int idx = a1[1];
    int base = off_380FFF4;
    unsigned short *p300 = (unsigned short *)((char *)base + 0x300);
    unsigned int result = p300[10];
    switch (result) {
    case 1: {
        unsigned short *prow = *(unsigned short **)(base + 736);
        result = *(unsigned short *)((char *)prow + idx * 28);
        if (result > 0x20) {
            fn_0239A98C((unsigned short)(idx & 0xFFFF), 0x20);
            fn_0239B6F0(a1 + 15, a1[22]);
            result = (unsigned int)fn_0239F9AC(idx);
        }
        break;
    }
    case 2:
    case 3: {
        unsigned int gate, p15, memD;
        result = (unsigned int)base + 768;
        gate = *(unsigned short *)(result + 16);
        if (gate > 0x20
            && a1[17] == *(unsigned short *)(result + 0x82)
            && a1[16] == *(unsigned short *)(result + 0x80)) {
            p15 = *(volatile unsigned short *)(a1 + 15);
            memD = *(unsigned short *)(result + 0x7E);
            if (p15 != memD)
                return memD;
            fn_023969F4(0x20);
            fn_02396A98();
            result = (unsigned int)fn_0239B6F0(a1 + 15, a1[22]);
        }
        break;
    }
    }
    return result;
}

extern char *unk_380FFF4;

void RxPsPollFrame(unsigned short *packet) {
    unsigned idx;
    char *base;
    char **pp;

    idx = packet[1];
    pp = &unk_380FFF4;
    base = *pp;
    if (*(unsigned short *)(*(int *)(base + 0x2E0) + idx * 0x1C) != 0x40)
        return;
    base = base + 0x4EC;
    *(unsigned short *)base = (unsigned short)(*(unsigned short *)base | (1u << idx));
    if (*(unsigned short *)(*pp + 0x16C) != 0)
        fn_023A07BC(1);
    if (*(unsigned short *)(unk_380FFF4 + 0x160) != 0)
        fn_023A07BC(0);
}

void RxCfEndFrame(unsigned short *a1) {
}

extern int dword_380FFF4[]; /* =0x0380FFF4, read as base pointer per use */

typedef struct {
    unsigned char *cur;
    unsigned short f4;
    unsigned short f6;
    unsigned short f8;
    unsigned short fA;
    unsigned short fC;
    unsigned short fE;
    unsigned short f10;
    unsigned short f12;
    unsigned short f14;
    unsigned short f16;
    unsigned char *f18;
    unsigned char *f1C;
    unsigned char *f20;
    unsigned char *f24;
} T;

void ElementChecker(T *a1) {
    unsigned char *v2 = *(unsigned char **)a1;
    int v3;
    unsigned char *v7;
    unsigned int len;
    unsigned int tag;
    char *q;

    q = *(char **)dword_380FFF4 + 0x300;
    a1->f12 = *(unsigned short *)(q + 0x76);
    if ((a1->fC & 0x800) != 0)
        a1->fA |= 1;
    v3 = a1->f8;
    while (v3 > 0) {
        tag = fn_02395334(v2);
        v7 = v2 + 1;
        v2 += 2;
        len = fn_02395334(v7);
        switch (tag) {
        case 0:
            if (len <= 0x20) {
                a1->fC |= 1;
                a1->f18 = v2 - 2;
                if (len == 0 && (a1->fC & 0x800)) {
                    a1->fA |= 1;
                } else {
                    a1->fA &= ~1;
                    if (fn_023964FC((unsigned short)len, v2) != 0)
                        a1->fA |= 1;
                }
            } else {
                a1->fC &= ~1;
                a1->f18 = 0;
            }
            break;
        case 2:
            break;
        case 3:
            if (len >= 1) {
                a1->fC |= 2;
                a1->f12 = fn_02395334(v2);
                if (a1->f12 == *(unsigned short *)((char *)(*(int **)(*(char **)dword_380FFF4 + 0x3D4)) + 0x4A))
                    a1->fA |= 2;
                else
                    a1->fA &= ~2;
            }
            break;
        case 1:
            if (len >= 1) {
                unsigned int t14;
                unsigned int x;
                unsigned int y;
                a1->fC |= 4;
                fn_02396440(v2 - 2, &a1->f14);
                q = *(char **)dword_380FFF4;
                t14 = a1->f14;
                q += 0x300;
                x = *(unsigned short *)(q + 0x5C);
                y = *(unsigned short *)(q + 0x5E);
                if ((t14 & ~(x | y)) == 0 &&
                    x == (x & (t14 | a1->f16)))
                    a1->fA |= 4;
                else
                    a1->fA &= ~4;
            }
            break;
        case 5:
            if (len >= 3) {
                a1->fC |= 0x100;
                a1->f20 = v2 - 2;
            }
            break;
        case 4:
            if (len >= 6) {
                a1->fC |= 0x200;
                a1->f1C = v2 - 2;
            }
            break;
        case 0xDD:
            if (len < 8)
                break;
            if (fn_02395334(v2) != 0)
                break;
            if (fn_02395334(v2 + 1) != 9)
                break;
            if (fn_02395334(v2 + 2) != 0xBF)
                break;
            if (fn_02395334(v2 + 3) != 0)
                break;
            a1->fC |= 0x400;
            a1->f24 = v2 - 2;
        }
        v2 += len;
        v3 -= len + 2;
    }
    if ((a1->fC & 8) != 0) {
        q = *(char **)dword_380FFF4 + 0x300;
        if (((*(unsigned short *)(q + 0x60) & 1) != 0) ||
            ((a1->f4 & 0x8000) != 0))
            a1->fA |= 8;
    }
    if ((a1->fC & 0x30) != 0) {
        if ((a1->f6 & 3) == (*(unsigned short *)(*(char **)dword_380FFF4 + 0x300 + 0x78) & 3))
            a1->fA |= 0x10;
        if ((a1->f6 & 0x10) == (*(unsigned short *)(*(char **)dword_380FFF4 + 0x300 + 0x78) & 0x10))
            a1->fA |= 0x20;
    }
}

/* local extern: caller passes the packet; the swapped body is void(void) */

struct PktBits {
    unsigned short low:2;
    unsigned short kind:2;
    unsigned short nib:4;
    unsigned short mid:4;
    unsigned short b12:1;
    unsigned short rest:3;
};

void RxManCtrlTask(void) {
    int *base;
    int *ctx;
    unsigned short *p7;
    unsigned short *entry;
    unsigned short *p5;
    unsigned int bits;
    unsigned int nib;
    unsigned short mode;

    base = *(int **)0x0380FFF4;
    ctx = (int *)((char *)base + 0x4F4);
    entry = *(unsigned short **)((char *)base + 0x1A0);
    if (entry == (unsigned short *)0xFFFFFFFF)
        return;
    p7 = (unsigned short *)((char *)entry + 0x10);
    p5 = (unsigned short *)((char *)p7 + 0x14);
    if (p7[12] & 1)
        ++*(int *)((char *)ctx + 0x2C);
    else
        ++*(int *)((char *)ctx + 0x28);
    {
        int *ctr = (int *)((char *)ctx + 0x24);
        *ctr += fn_0238D594(p7[4] & 0xF0, 16) - 1;
    }
    int idx = fn_0239AC04((char *)p5 + 0xA);
    p7[1] = (unsigned short)idx;
    if (idx == 0xFF) {
        p7[1] = 0;
        if (*(unsigned short *)((char *)*(int **)0x0380FFF4 + 0x314) == 1) {
            {
                struct PktBits *pk = (struct PktBits *)p5;
            if (pk->kind == 0) {
                nib = pk->nib;
                if (nib == 0)
                    goto nib0;
                if (nib == 4)
                    goto nib4;
                if (nib != 11)
                    goto nibend;
                RxAuthFrame(p7);
                goto nibend;
            nib4:
                RxProbeReqFrame(p7);
                goto nibend;
            nib0:
                RxAssReqFrame(p7);
            nibend:;
            }
            }
        }
    } else {
        fn_0239A96C((unsigned short)idx, (unsigned short)(p7[9] & 0xFF));
        if (((struct PktBits *)p5)->kind == 0 &&
            p7[21] == *(unsigned short *)(*(int *)((char *)*(int **)0x0380FFF4 + 0x2E0) +
                                          idx * 0x1C + 0x14)) {
            ++*(int *)((char *)ctx + 0x3C);
        } else {
            base = *(int **)0x0380FFF4;
            mode = *(unsigned short *)((char *)base + 0x314);
            if (mode == 1)
                goto mode1;
            if (mode == 2)
                goto mode23;
            if (mode != 3)
                goto modeend;
            goto mode23;
        mode1:
                fn_0239A8F8((int)((unsigned int)(idx << 16) >> 16),
                            ((struct PktBits *)p5)->b12);
                {
                    struct PktBits *pk = (struct PktBits *)p5;
                if (pk->kind == 0) {
                    *(unsigned short *)(*(int *)((char *)*(int **)0x0380FFF4 + 0x2E0) +
                                        idx * 0x1C + 0x14) = p5[11];
                    switch (pk->nib) {
                    case 8:
                        fn_023A2F48(p7);
                        break;
                    case 0:
                        RxAssReqFrame(p7);
                        break;
                    case 2:
                        RxReAssReqFrame(p7);
                        break;
                    case 4:
                        RxProbeReqFrame(p7);
                        break;
                    case 5:
                        RxProbeResFrame(p7, 0);
                        break;
                    case 10:
                        RxDisAssFrame(p7);
                        break;
                    case 11:
                        RxAuthFrame(p7);
                        break;
                    case 12:
                        RxDeAuthFrame(p7);
                        break;
                    default:
                        break;
                    }
                } else if (pk->kind == 1 && pk->nib == 0xA) {
                    RxPsPollFrame(p7);
                }
                }
                goto modeend;
        mode23:
                *(unsigned short *)(*(int *)((char *)base + 0x2E0) + idx * 0x1C + 0x14) = p5[11];
                {
                    struct PktBits *pk = (struct PktBits *)p5;
                if (pk->kind == 0) {
                    switch (pk->nib) {
                    case 8:
                        fn_023A2F48(p7);
                        break;
                    case 1:
                        RxAssResFrame(p7);
                        break;
                    case 3:
                        RxReAssResFrame(p7);
                        break;
                    case 5:
                        RxProbeResFrame(p7, 0);
                        break;
                    case 10:
                        RxDisAssFrame(p7);
                        break;
                    case 11:
                        RxAuthFrame(p7);
                        break;
                    case 12:
                        RxDeAuthFrame(p7);
                        break;
                    default:
                        break;
                    }
                } else if (pk->kind == 1) {
                    nib = pk->nib;
                    if (nib == 0xE)
                        goto call_ba8;
                    if (nib != 0xF)
                        goto skip_ba8;
                call_ba8:
                    RxCfEndFrame(p7);
                skip_ba8:;
                }
                }
        modeend:;
            }
        }
    fn_02394DF8((char *)*(int **)0x0380FFF4 + 0x1A0, (int)entry);
    if (*(unsigned short *)((char *)*(int **)0x0380FFF4 + 0x1A8) != 0)
        fn_0239477C(1, 7);
}
