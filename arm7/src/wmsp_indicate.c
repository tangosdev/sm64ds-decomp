/* WMSP indication handlers, dispatcher, and receive-loop thread (ARM7). */

#pragma opt_propagation off

extern void *fn_0238E688(void);
extern void fn_0238E57C(void *, void *);
extern int fn_0238E184(int);
extern int fn_0238E158(void);
extern int fn_0238E0E4(void);
extern int fn_0238E500(void *);
extern void *fn_0238DE4C(void);
extern int fn_0238DEF4(void *);
extern void fn_0238DEA8(void);
extern int fn_0238E810(unsigned char *);

extern int OS_SendMessage(void *, void *, int);
extern void *OS_AllocFromHeap(int, int, int);
extern void OS_FreeToHeap(int, int, void *);
extern void OS_ReceiveMessage(void *, void *, int);
extern int OS_SendMessage(void *, void *, int);
extern void OS_CancelAlarm(void *);
extern int OS_DisableInterrupts(void);
extern int OS_RestoreInterrupts(int);
extern void OS_SetAlarm(void *, int, int, void *, int);
extern void fn_02382C98(void *, void *, int);
extern void fn_02382DC0(void *, void *, unsigned int);
extern int fn_0237CF84(int);
extern int fn_0238D594(int, int);
extern int fn_02392F18(int, int, void *, int, void *);
extern int fn_02393128(int, int);
extern void fn_023B2C80(unsigned short, void *, int);
extern void fn_023B2C98(void *, void *, int);
extern void fn_023B2DC0(void *, void *, int);

/* Static request messages re-posted to the wmspW request queue by the
 * indicate handlers; each is a two-word command/parameter pair except where noted. */
static int wmspIndReqMsg38[1];
static int wmspIndReqMsg36a[2];
static int wmspIndReqMsg37[2];
static int wmspIndReqMsg36b[2];
static int wmspIndReqMsg36c[2];
static int wmspIndReqMsg34[3];

#define dat_27D80D0 wmspIndReqMsg34[0]
#define dat_27D80D4 wmspIndReqMsg34[1]
#define unk_27D80AC wmspIndReqMsg38
#define unk_27D80B0 wmspIndReqMsg36a[0]
#define unk_27D80B8 wmspIndReqMsg37[0]
#define unk_27D80C0 wmspIndReqMsg36b[0]
#define unk_27D80C8 wmspIndReqMsg36c
extern volatile unsigned short half_48080F8;
extern volatile unsigned short half_48080FA;

int fn_0238E844(unsigned char *);
void fn_0238E9C8(unsigned char *);
int fn_0238EB0C(unsigned char *);
int fn_0238EB40(unsigned char *);
void fn_0238EB74(unsigned char *);
void fn_0238EC40(unsigned char *);
void fn_0238ED04(unsigned char *);
void fn_0238EFCC(void);
void fn_0238F050(unsigned char *);
int fn_0238F2F8(unsigned char *, int, int);
void fn_0238F388(unsigned char *);
int fn_0238F5F8(unsigned char *);
void fn_0238F62C(unsigned char *);
int fn_0238F740(unsigned char *);
void fn_0238F774(unsigned char *);
int fn_0238F778(unsigned char *);
void fn_0238F7B4(unsigned char *);
void fn_0238F93C(void);
void fn_0238F9B8(void);

void fn_0238F9B8(void) {
}

void fn_0238F93C(void) {
    int *base;
    char *r7;
    char *v1;
    unsigned short v0;
    unsigned short lo;
    unsigned short hi;

    base = fn_0238E688();
    r7 = (char *)base + 0xC8;
    while (1) {
        char *r6 = (char *)base + 0x34;
        OS_ReceiveMessage(r6, &v1, 1);
        v0 = *(unsigned short *)(v1 + 12);
        lo = (unsigned short)(v0 & 0xFF);
        hi = (unsigned short)(v0 & 0xFF00);
        if ((hi == 0 || hi == 0x100) && (lo & 0x80) != 0)
            fn_0238F7B4((unsigned char *)v1);
        else
            OS_SendMessage(r7, v1, 1);
    }
}

void fn_0238F7B4(unsigned char *a1) {
    int *base;
    int *pb;
    int v2;

    base = fn_0238E688();
    if (*(int *)((char *)base + 0x1610) == 0)
        return;
    pb = *(int **)((char *)fn_0238E688() + 0x1610);
    if (*(unsigned short *)*pb == 1)
        return;
    v2 = *(unsigned short *)(a1 + 12);
    switch (v2) {
    case 0x84:
        fn_0238E810(a1);
        break;
    case 0x85:
        fn_0238E844(a1);
        break;
    case 0x86:
        fn_0238E9C8(a1);
        break;
    case 0x87:
        fn_0238EB0C(a1);
        break;
    case 0x88:
        fn_0238EB40(a1);
        break;
    case 0x8B:
        fn_0238F5F8(a1);
        break;
    case 0x8C:
        fn_0238F740(a1);
        break;
    case 0x8D:
        fn_0238F62C(a1);
        break;
    case 0x180:
        fn_0238EC40(a1);
        break;
    case 0x182:
        fn_0238F050(a1);
        break;
    case 0x184:
        fn_0238F388(a1);
        break;
    case 0x185:
        fn_0238ED04(a1);
        break;
    case 0x186:
        fn_0238EB74(a1);
        break;
    default:
        fn_0238F774(a1);
        break;
    }
    fn_0238F778(a1);
}

int fn_0238F778(unsigned char *a1) {
    int *base = fn_0238E688();
    int saved = OS_DisableInterrupts();
    OS_FreeToHeap(*(int *)((char *)base + 0x1608), *(int *)((char *)base + 0x160C), a1);
    return OS_RestoreInterrupts(saved);
}

void fn_0238F774(unsigned char *a1) {
}

int fn_0238F740(unsigned char *a1) {
    short *msg = fn_0238DE4C();
    msg[0] = 8;
    msg[1] = 0;
    msg[4] = 2;
    return fn_0238DEF4(msg);
}

void fn_0238F62C(unsigned char *a1) {
    int *v2;
    char *a60;
    int v3;
    unsigned short *v7;
    unsigned int v8;
    int r;

    v2 = *(int **)((char *)fn_0238E688() + 0x1610);
    a60 = (char *)a1 + 60;
    v3 = *(unsigned short *)*v2;
    if (v3 == 8 || v3 == 10) {
        if (((unsigned short *)*v2)[91] != *(unsigned short *)(a60 + 8)) {
            unk_27D80B0 = 36;
            wmspIndReqMsg36a[1] = 1;
            r = OS_SendMessage((char *)fn_0238E688() + 0x15C, wmspIndReqMsg36a, 0);
            if (r == 0) {
                v7 = (unsigned short *)fn_0238DE4C();
                v7[0] = 128;
                v7[1] = 8;
                v7[2] = 22;
                v7[3] = 36;
                fn_0238DEF4((short *)v7);
            }
        } else {
            v7 = (unsigned short *)fn_0238DE4C();
            v7[0] = 128;
            v7[1] = 0;
            v7[2] = 16;
            v7[3] = *(unsigned short *)(a60 + 8);
            v7[4] = *(unsigned short *)*v2;
            v7[5] = *(unsigned short *)(a1 + 22);
            v8 = v7[5];
            if (v8 <= 0x80)
                fn_02382C98(a60, v7 + 6, (v8 + 1) & ~1);
            fn_0238DEF4((short *)v7);
        }
    }
}

int fn_0238F5F8(unsigned char *a1) {
    short *msg = fn_0238DE4C();
    msg[0] = 12;
    msg[1] = 0;
    msg[4] = 8;
    return fn_0238DEF4(msg);
}

void fn_0238F388(unsigned char *a1) {
    unsigned int v6;
    int v2;
    unsigned short *v4;
    unsigned short *v5;
    int v3;
    unsigned int v7;
    int *slot;
    int idx;

    v2 = *(int *)*(int **)((char *)fn_0238E688() + 0x1610);
    v3 = 0;
    if (*(int *)(v2 + 16) != 0) {
        idx = ((unsigned short *)v2)[33];
        slot = &((int *)v2)[idx];
        v4 = *(unsigned short **)((char *)slot + 72);
        fn_02382DC0((char *)a1 + 16, v4, ((unsigned short *)v2)[35]);
        fn_0238F2F8(a1, *v4, ((unsigned short *)v2)[73]);
        v5 = v4 + 5;
        v6 = v3;
        while (v6 < v4[2]) {
            v7 = *v5;
            if (v7 >= 2 && v7 != 0xFFFF) {
                *v5 = (unsigned short)(v7 - 2);
                *(unsigned short *)(v2 + 134) |= 1 << v5[2];
                if (*v5 != 0)
                    fn_02392F18(v5[2], v5[4], v5 + 5, *v5, v4);
            }
            v6 = (unsigned short)(v6 + 1);
            v5 = (unsigned short *)((char *)v5 + v4[3]);
        }
        fn_02393128(0, *v4);
        if (*v4 != 0 && ((unsigned short *)v2)[75] == 0 && ((unsigned short *)v2)[30] != 0)
            v3 = 1;
        {
            short *m = fn_0238DE4C();
            m[0] = 14;
            m[1] = 0;
            m[2] = 11;
            ((int *)m)[2] = (int)v4;
            fn_0238DEF4(m);
        }
        fn_0238DEA8();
        if (((unsigned short *)a1)[9] != 0 && ((unsigned short *)v2)[109] == 0) {
            unk_27D80C0 = 36;
            wmspIndReqMsg36b[1] = ((unsigned short *)a1)[9];
            if (OS_SendMessage((char *)fn_0238E688() + 0x15C, wmspIndReqMsg36b, 0) == 0) {
                short *m2 = fn_0238DE4C();
                m2[0] = 128;
                m2[1] = 8;
                m2[2] = 22;
                m2[3] = 36;
                fn_0238DEF4(m2);
            }
        }
        *(unsigned short *)(v2 + 66) ^= 1;
        {
            int v12 = OS_DisableInterrupts();
            int v13;
            if (v3 == 0)
                --*(unsigned short *)(v2 + 62);
            v13 = *(unsigned short *)(v2 + 62) != 0;
            OS_RestoreInterrupts(v12);
            if (v13) {
                int *v15;
                if (v3 == 1)
                    v3 = ((unsigned short *)a1)[8];
                else
                    v3 = 0xFFFF;
                v15 = fn_0238E688();
                unk_27D80B8 = 37;
                wmspIndReqMsg37[1] = v3;
                if (OS_SendMessage((char *)v15 + 0x15C, wmspIndReqMsg37, 0) == 0 && v15[1412] != 0) {
                    short *m3 = fn_0238DE4C();
                    m3[0] = 128;
                    m3[1] = 8;
                    m3[2] = 22;
                    m3[3] = 37;
                    fn_0238DEF4(m3);
                }
            }
        }
    }
}

int fn_0238F2F8(unsigned char *a1, int a2, int a3) {
    int i;
    unsigned int v5;
    unsigned int result;
    int **v4;
    int v8;
    char *p;

    v4 = (int **)fn_0238E688();
    v5 = *(unsigned short *)((char *)*(v4[1412]) + 186);
    if (a2 != 0) {
        if (v5 > 4)
            v5 = 4;
    } else {
        result = *(unsigned short *)((char *)a1 + 20);
        if (result < 1)
            return (int)result;
        i = 0;
        p = (char *)a1 + 26;
        for (; i < *(unsigned short *)((char *)a1 + 20); ++i) {
            v8 = fn_0237CF84(*(unsigned char *)(p + *(unsigned short *)((char *)a1 + 22) * i + 3));
            if (v8 < v5)
                v5 = v8;
        }
    }
    result = (unsigned int)*(v4[1412]);
    *(unsigned short *)(result + 186) = (unsigned short)v5;
    return (int)result;
}

void fn_0238F050(unsigned char *a1) {
    int sb;
    unsigned char *s;
    unsigned char *p;
    int r6;
    int r5;
    int r4;
    int *o;
    volatile short *msg;
    int v;
    int b1, b2;
    int c6;
    unsigned short f;

    o = fn_0238E688();
    s = **(unsigned char ***)((char *)o + 0x1610);

    v = fn_0238E184(a1[0x1F]);
    if (*(unsigned short *)(s + 0xBA) > (unsigned int)v)
        *(unsigned short *)(s + 0xBA) = v;
    if (*(int *)(s + 0x10) == 0)
        return;
    if (*(unsigned short *)(s + 0x3A) == 1)
        *(unsigned short *)(s + 0x3A) = 0;
    r4 = *(unsigned short *)(s + 0x8E);
    *(unsigned short *)(s + 0x42) ^= 1;
    p = *(unsigned char **)(s + *(unsigned short *)(s + 0x42) * 4 + 0x48);
    fn_02382DC0(a1 + 0x10, p, *(unsigned short *)(s + 0x46));
    r6 = OS_DisableInterrupts();
    r5 = 0;
    if (*(unsigned short *)(s + 0x84) == 1) {
        r5 = 1;
        OS_CancelAlarm(s + 0x58);
    }
    sb = 1;
    *(unsigned short *)(s + 0x84) = sb;
    *(unsigned short *)(s + 0x56) = *(unsigned short *)(p + 0xA);
    if (!(*(unsigned short *)(p + 0x2E) & (1 << *(unsigned short *)(s + 0x184))))
        sb = 0;
    *(unsigned short *)(s + 0x90) = sb;
    v = (unsigned short)(*(unsigned short *)(p + 0xA) - *(unsigned short *)(p + 0xC));
    v = (v + 0x60) << 4;
    v = v * 0x82EA;
    v = fn_0238D594(v, 0x40);
    v = fn_0238D594(v, 0x3E8);
    OS_SetAlarm(s + 0x58, v, v >> 31, fn_0238EFCC, 0);
    f = *(unsigned short *)(a1 + 0x18);
    b1 = (f & 0x2800) == 0x2800;
    b2 = (f & 0x6000) == 0x6000;
    if (b1)
        *(unsigned short *)(s + 0x8A) = 0;
    *(unsigned short *)(s + 0x8E) = b1 != 0;
    *(unsigned short *)(s + 0x8C) = b2 != 0;
    OS_RestoreInterrupts(r6);
    if (r5 != 0) {
        if (r4 == 1)
            fn_02393128(r5, 0);
        msg = (short *)fn_0238DE4C();
        msg[0] = 0xE;
        msg[1] = 9;
        msg[2] = 0xD;
        *(int *)(msg + 4) = 0;
        fn_0238DEF4((short *)msg);
    }
    fn_0238E57C(p + 0x18, a1 + 0x28);
    fn_0238E57C(p + 0x18, a1 + 0x2E);
    if (*(unsigned short *)(p + 6) >= 2) {
        *(unsigned short *)(p + 6) -= 2;
        *(unsigned short *)(s + 0x38) = (*(unsigned short *)(p + 0x30) & 0x8000) != 0;
        msg = (short *)fn_0238DE4C();
        msg[0] = 0xE;
        if (sb) msg[1] = 0;
        else msg[1] = 0xD;
        msg[2] = 0xC;
        *(unsigned char **)(msg + 4) = p;
        fn_0238DEF4((short *)msg);
        if (*(unsigned short *)(p + 6) != 0) {
            fn_02392F18(0, *(unsigned short *)(p + 0x30), p + 0x32, *(unsigned short *)(p + 6), p);
            fn_0238DEA8();
        }
    } else {
        *(unsigned short *)(p + 6) = 0;
        *(unsigned short *)(s + 0x38) = 0;
        msg = (short *)fn_0238DE4C();
        msg[0] = 0xE;
        if (sb) msg[1] = 0xE;
        else msg[1] = 0xD;
        msg[2] = 0xC;
        *(unsigned char **)(msg + 4) = p;
        fn_0238DEF4((short *)msg);
        fn_0238DEA8();
    }
}

void fn_0238EFCC(void) {
    int *o = fn_0238E688();
    char *p = OS_AllocFromHeap(*(int *)((char *)o + 0x1608), *(int *)((char *)o + 0x160C), 0x40);
    *(short *)(p + 0xC) = 0x185;
    *(short *)(p + 0xE) = 0;
    if (OS_SendMessage((char *)o + 0x34, p, 0) != 0)
        return;
    if (*(int *)((char *)o + 0x1610) == 0)
        return;
    short *msg = fn_0238DE4C();
    msg[0] = 0x80;
    msg[1] = 8;
    msg[2] = 0x16;
    msg[3] = 0x80;
    fn_0238DEF4(msg);
}

void fn_0238ED04(unsigned char *a1) {
    unsigned char *sb;
    unsigned char *s;
    int flag;
    int t;
    int r5;
    int av2;
    int ok;
    short *msg;

    sb = a1 + 0x10;
    s = **(unsigned char ***)((char *)fn_0238E688() + 0x1610);
    t = 0;
    if (*(int *)(s + 0x10) == 0)
        return;
    if (*(unsigned short *)(a1 + 0xE) == 0) {
        flag = 1;
        volatile unsigned short *p1 = &half_48080F8;
        unsigned short h1 = *p1;
        unsigned short h3 = half_48080FA;
        unsigned short h2 = *p1;
        unsigned int w;
        int d;
        if (h1 > h2)
            h3 = half_48080FA;
        w = (unsigned short)((h3 << 12) | (h2 >> 4));
        d = (short)(w - *(unsigned short *)(s + 0x56));
        if (d <= 0)
            return;
    } else {
        flag = t;
    }
    av2 = OS_DisableInterrupts();
    if (*(unsigned short *)(s + 0x84) == 0) {
        OS_RestoreInterrupts(av2);
        return;
    }
    *(unsigned short *)(s + 0x84) = 0;
    r5 = *(unsigned short *)(s + 0x90);
    OS_CancelAlarm(s + 0x58);
    OS_RestoreInterrupts(av2);
    ok = 1;
    if (*(unsigned short *)(s + 0x8C) != 0 &&
        (flag != 0 ||
         !(*(unsigned short *)(sb + 0x2E) & (1 << *(unsigned short *)(s + 0x184)))))
        ok = 0;
    if (r5 != 0 && (flag != 0 || ok != 0))
        *(unsigned short *)(s + 0xBA) = 4;
    if (*(unsigned short *)(s + 0x8C) != 0)
        *(unsigned short *)(s + 0x8C) = 0;
    if (*(unsigned short *)(s + 0x8E) != 0) {
        *(unsigned short *)(s + 0x8E) = 0;
        t = fn_02393128(flag, (unsigned short)(ok != 0));
    }
    a1 = (unsigned char *)fn_0238DE4C();
    ((short *)a1)[0] = 0xE;
    if (r5 == 0)
        ((short *)a1)[1] = 0xD;
    else if (flag != 0)
        ((short *)a1)[1] = 9;
    else if (*(unsigned short *)(sb + 0x2E) & (1 << *(unsigned short *)(s + 0x184)))
        ((short *)a1)[1] = 0xF;
    else
        ((short *)a1)[1] = 0;
    ((short *)a1)[2] = 0xD;
    *(int *)(a1 + 8) = 0;
    if (flag == 0) {
        ((short *)a1)[6] = *(unsigned short *)(sb + 0xC);
        ((short *)a1)[7] = *(unsigned short *)(sb + 0xE);
        fn_0238E57C(a1 + 0x10, sb + 0x18);
        fn_0238E57C(a1 + 0x16, sb + 0x1E);
        ((short *)a1)[0xE] = *(unsigned short *)(sb + 0x2A);
        ((short *)a1)[0xF] = *(unsigned short *)(sb + 0x2C);
        ((short *)a1)[0x10] = *(unsigned short *)(sb + 0x2E);
    }
    fn_0238DEF4((short *)a1);
    if (r5 == 0)
        return;
    if (t == 1 || *(unsigned short *)(s + 0x38) == 0) {
        a1 = (unsigned char *)fn_0238E688();
        unk_27D80AC[0] = 0x26;
        *(unsigned short *)(s + 0x38) = 0;
        *(unsigned short *)(s + 0x3A) = 0;
        *(unsigned short *)(s + 0x88) = 0;
        if (OS_SendMessage(a1 + 0x15C, unk_27D80AC, 0) != 0)
            return;
        if (*(int *)(a1 + 0x1610) == 0)
            return;
        a1 = (unsigned char *)fn_0238DE4C();
        ((short *)a1)[0] = 0x80;
        ((short *)a1)[1] = 8;
        ((short *)a1)[2] = 0x16;
        ((short *)a1)[3] = 0x26;
        fn_0238DEF4((short *)a1);
    } else {
        *(unsigned short *)(s + 0x38) = 0;
        *(unsigned short *)(s + 0x3A) = 1;
        *(unsigned short *)(s + 0x88) = 0;
    }
}

void fn_0238EC40(unsigned char *a1) {
    int *o = fn_0238E688();
    unsigned char *s = **(unsigned char ***)((char *)o + 0x1610);
    fn_0238E688();
    fn_0238E184(a1[0x1F]);
    fn_0238E158();
    *(short *)(s + 0xB8) = fn_0238E0E4();
    a1 += 0x10;
    if (fn_0238E500(a1 + 0x1E) == 1)
        return;
    *(unsigned short *)(s + 0xAA) ^= 1;
    s = *(unsigned char **)(s + *(unsigned short *)(s + 0xAA) * 4 + 0xAC);
    fn_02382DC0(a1, s, (*(unsigned short *)(a1 + 6) + 0x2D) & ~1);
    fn_0238E57C(s + 0x18, a1 + 0x18);
    fn_0238E57C(s + 0x1E, a1 + 0x1E);
    {
        short *msg = fn_0238DE4C();
        msg[0] = 0x11;
        msg[1] = 0;
        msg[2] = 0xF;
        *(void **)(msg + 4) = s;
        fn_0238DEF4(msg);
    }
}

void fn_0238EB74(unsigned char *a1) {
    int *o = fn_0238E688();
    unsigned short **pp = *(unsigned short ***)((char *)o + 0x1610);
    int v;
    if ((*pp)[0x6D] == 1)
        return;
    unk_27D80C8[0] = 0x24;
    v = **pp;
    if (v == 9 || v == 7)
        unk_27D80C8[1] = 0x7FFE;
    else if (v == 0xA || v == 8)
        unk_27D80C8[1] = 1;
    o = fn_0238E688();
    if (OS_SendMessage((char *)o + 0x15C, unk_27D80C8, 0) != 0)
        return;
    {
        short *msg = fn_0238DE4C();
        msg[0] = 0x80;
        msg[1] = 8;
        msg[2] = 0x16;
        msg[3] = 0x24;
        fn_0238DEF4(msg);
    }
}

int fn_0238EB40(unsigned char *a1) {
    short *msg = fn_0238DE4C();
    msg[0] = 128;
    msg[1] = 0;
    msg[2] = 17;
    return fn_0238DEF4(msg);
}

int fn_0238EB0C(unsigned char *a1) {
    short *msg = fn_0238DE4C();
    msg[0] = 128;
    msg[1] = 0;
    msg[2] = 18;
    return fn_0238DEF4(msg);
}

void fn_0238E9C8(unsigned char *a1) {
    unsigned char *v2;
    unsigned short *v5;
    int t;
    t = (int)fn_0238E688() + 0x1000;
    v2 = *(unsigned char **)*(int **)(t + 0x610);
    if (*(unsigned short *)(v2 + 0xF0) == 0) {
        unsigned short *v4;
        dat_27D80D0 = 0x22;
        fn_023B2C98(a1 + 0x10, &wmspIndReqMsg34[1], 6);
        if (OS_SendMessage((char *)fn_0238E688() + 0x15C, wmspIndReqMsg34, 0) == 0) {
            v4 = fn_0238DE4C();
            v4[0] = 128;
            v4[1] = 8;
            v4[2] = 22;
            v4[3] = 34;
            fn_0238DEF4(v4);
        }
    } else {
        fn_0238E57C((unsigned short *)(v2 + 0x124 + 6 * (*(unsigned short *)(a1 + 0x16) - 1)), (unsigned short *)(a1 + 0x10));
        *(unsigned short *)(v2 + 0x17E) |= 1u << *(unsigned short *)(a1 + 0x16);
        {
            volatile unsigned short one = 1;
            fn_023B2C80(one, v2 + 0x1F4 + (*(unsigned short *)(a1 + 0x16) << 4), 0x20);
        }
        v5 = fn_0238DE4C();
        v5[0] = 8;
        v5[1] = 0;
        v5[4] = 7;
        fn_0238E57C(v5 + 5, (unsigned short *)(a1 + 0x10));
        v5[8] = *(unsigned short *)(a1 + 0x16);
        fn_023B2DC0(a1 + 0x22, v5 + 10, 0x18);
        fn_0238DEF4(v5);
    }
}

int fn_0238E844(unsigned char *a1) {
    unsigned short *v2;
    unsigned short buf[6];
    int v4;
    int v5;
    unsigned short s0;
    unsigned short s1;
    unsigned short s2;
    unsigned int t;
    int mask;
    int result;
    int tmp;
    unsigned short *q;
    unsigned short *msg;

    tmp = (int)fn_0238E688() + 0x1000;
    v2 = *(unsigned short **)*(int *)(tmp + 0x610);
    if (*v2 == 7 || *v2 == 9) {
        fn_0238E57C(buf, (unsigned short *)(a1 + 16));
        v4 = 0;
        v5 = 0;
        s0 = buf[0];
        s1 = buf[1];
        s2 = buf[2];
        result = 6;
        while (v5 < 15) {
            q = (unsigned short *)(6 * v5 + (int)v2 + 0x100);
            if (s0 == *(q + 18) && s1 == *(q + 19) && s2 == *(q + 20)) {
                t = (v5 + 1) << 16;
                v4 = t >> 16;
                mask = ~((unsigned)1 << v4);
                *(unsigned short *)((char *)v2 + 0x17E) &= mask;
                v2[67] &= mask;
                result = 0;
                *(q + 18) = 0;
                *(q + 19) = 0;
                *(q + 20) = 0;
                break;
            }
            v5++;
        }
        if (v4 != 0) {
            msg = fn_0238DE4C();
            msg[0] = 8;
            msg[1] = 0;
            msg[4] = 9;
            msg[9] = *(unsigned short *)(a1 + 22);
            msg[8] = v4;
            fn_0238E57C(msg + 5, (unsigned short *)(a1 + 16));
            return fn_0238DEF4(msg);
        }
        return result;
    } else {
        ((int *)v2)[4] = 0;
        ((int *)v2)[6] = 0;
        ((int *)v2)[5] = 0;
        msg = fn_0238DE4C();
        msg[0] = 12;
        msg[1] = 0;
        msg[4] = 9;
        msg[6] = *(unsigned short *)(a1 + 22);
        msg[5] = v2[194];
        v2[199] = 0;
        v2[200] = 0;
        return fn_0238DEF4(msg);
    }
}


int fn_0238E810(unsigned char *a1) {
    unsigned short *v0 = fn_0238DE4C();
    v0[0] = 128;
    v0[1] = 0;
    v0[2] = 19;
    return fn_0238DEF4(v0);
}
