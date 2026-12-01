/* Wireless CAM translation unit: station table management. */
#pragma force_active on

typedef unsigned short u16;
typedef unsigned int u32;
typedef volatile unsigned short vu16;

#define WL_REG(offset) (*(vu16 *)(0x04808000 + (offset)))
#define wlWorkPlain (*(WlWork **)0x0380FFF4)

typedef struct WlCam {
    u16 numSta;
    u16 powerMgtMap;
    u16 activeMap;
    u16 notAssocMap;
    u16 aidCount;
    u16 aidMap;
} WlCam;

typedef struct WlWork {
    unsigned char padding[0x4E8];
    WlCam cam;
} WlWork;

extern char *dat_0380FFF4;
static const u16 cam_broadcast_adrs[3] = { 0xFFFF, 0xFFFF, 0xFFFF };

extern int OS_DisableIrqMask(int);
extern int OS_EnableIrqMask(int);
extern int fn_02382C80(int value, void *dst, int len);
extern int fn_02394D84(void *a, void *b, void *c);
extern unsigned int fn_02395334(unsigned int addr);
extern void fn_02395354(unsigned int addr, unsigned int val);
extern unsigned short *fn_023969D8(unsigned short *result, unsigned short *a2);
extern void fn_023969F4(int);
extern void fn_02396A98(void);
extern unsigned int fn_02396CC0(void);
extern void fn_02396CF0(void);
extern int fn_0239B6F0(void *src, unsigned short val);
extern void fn_0239F9AC(unsigned int);

void fn_0239A284(int a1, void *a2);
int fn_0239A37C(void);
int fn_0239A434(void);
void fn_0239A4FC(void);
int fn_0239A650(int a1);
int fn_0239A6FC(int a1);
void fn_0239A7A4(int a1);
int fn_0239A830(int a1);
void fn_0239A8F8(u16 index, u16 mode);
int fn_0239A96C(int a1, short a2);
int fn_0239A98C(unsigned short index, unsigned int value);
int fn_0239AAA8(unsigned short *arg);
int fn_0239AB20(unsigned short *arg);
int fn_0239ABA0(int arg1, int arg2);
int fn_0239AC04(unsigned short *a1);
int fn_0239AD50(unsigned short *a1);

/* 0x0239AD50 */
int fn_0239AD50(unsigned short *a1) {
    unsigned char *g;
    unsigned char *e;
    unsigned int i, used;
    unsigned short key;
    unsigned int cnt, lim;

    key = a1[0];
    if (key & 1)
        return 0;
    g = *(unsigned char **)0x0380FFF4;
    cnt = *(unsigned short *)(g + 0x4E8);
    if (cnt > 1) {
        e = *(unsigned char **)(g + 0x2E0) + 0x1C;
        used = 0;
        i = 1;
        lim = *(unsigned short *)(g + 0x2E6);
        for (; i < lim; i++, e += 0x1C) {
            if (*(unsigned short *)e == 0)
                continue;
            if (*(unsigned short *)(e + 8) == a1[2] &&
                *(unsigned short *)(e + 6) == a1[1] &&
                *(unsigned short *)(e + 4) == key)
                return i;
            if (++used >= cnt)
                break;
        }
    }
    return 0xFF;
}

/* 0x0239AC04 */
#define G (*(char **)0x0380FFF4)

int fn_0239AC04(unsigned short *a1) {
    char *e;
    unsigned short cnt;
    unsigned int i;
    unsigned int used;
    unsigned int flag;
    unsigned int lim;
    unsigned int key;
    unsigned int min;
    unsigned short h;

    key = a1[0];
    if (key & 1)
        return 0;
    cnt = *(unsigned short *)(G + 0x4E8);
    if (cnt > 1) {
        e = *(char **)(G + 0x2E0) + 0x1C;
        flag = 0;
        used = flag;
        i = 1;
        lim = *(unsigned short *)(G + 0x2E6);
        for (; i < lim; i++, e += 0x1C) {
            if (*(unsigned short *)e != 0) {
                if (*(unsigned short *)(e + 8) == a1[2] &&
                    *(unsigned short *)(e + 6) == a1[1] &&
                    *(unsigned short *)(e + 4) == key)
                    return i;
                if (++used >= cnt)
                    break;
            } else if (flag == 0) {
                flag = i;
            }
        }
        if (flag != 0)
            i = flag;
    } else {
        i = 1;
    }
    if (i >= *(unsigned short *)(G + 0x2E6)) {
        e = *(char **)(G + 0x2E0);
        min = 0x10000;
        used = 1;
        i = 0;
        for (; used < *(unsigned short *)(G + 0x2E6); used++) {
            char *t = e + used * 0x1C;
            if (*(unsigned short *)t < 0x30 && *(unsigned short *)(t + 0x16) == 0) {
                h = *(unsigned short *)(t + 0x18);
                if (min > h) {
                    min = h;
                    i = used;
                }
            }
        }
        if (i == 0)
            return 0xFF;
    }
    fn_0239A284(i, a1);
    return i;
}

/* 0x0239ABA0 */
int fn_0239ABA0(int arg1, int arg2) {
    int token;

    token = OS_DisableIrqMask(0x1000000);
    if (*(unsigned short *)(*(char **)0x0380FFF4 + 0x100 + 0x78) == 0)
        fn_0239A6FC(0);
    fn_02394D84((void *)arg1, *(char **)0x0380FFF4 + 0x170, (void *)arg2);
    return OS_EnableIrqMask(token);
}

/* 0x0239AB20 */
int fn_0239AB20(unsigned short *arg) {
    char *entry;
    int token;
    unsigned int index;
    unsigned short *count;
    unsigned short result;

    index = arg[1];
    entry = (char *)(*(int *)(*(char **)0x0380FFF4 + 0x2E0) + index * 0x1C);
    token = OS_DisableIrqMask(0x1000000);
    if (*(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0x14) == 1
        && *(unsigned short *)(entry + 0x16) == 0)
        fn_0239A6FC(index);
    count = (unsigned short *)(entry + 0x16);
    *count = (unsigned short)(*count + 1);
    OS_EnableIrqMask(token);
    result = *(unsigned short *)(entry + 0x1A);
    *(unsigned short *)(entry + 0x18) = result;
    return result;
}

/* 0x0239AAA8 */
int fn_0239AAA8(unsigned short *arg) {
    char *entry;
    int token;
    unsigned int index;
    unsigned short *count;

    index = arg[1];
    entry = (char *)(*(int *)(*(char **)0x0380FFF4 + 0x2E0) + index * 0x1C);
    token = OS_DisableIrqMask(0x1000000);
    if (*(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0x14) == 1
        && *(unsigned short *)(entry + 0x16) == 1)
        fn_0239A650(index);
    count = (unsigned short *)(entry + 0x16);
    *count = (unsigned short)(*count - 1);
    return OS_EnableIrqMask(token);
}

/* 0x0239A98C */
int fn_0239A98C(unsigned short index, unsigned int value) {
    char **pp;
    char *base;
    unsigned short *slot;
    int token;
    unsigned int mask;
    unsigned int bit;

    token = OS_DisableIrqMask(0x1000000);
    if (value < 0x40) {
        bit = 1u << index;
        pp = (char **)0x0380FFF4;
        base = *pp;
        slot = (unsigned short *)(base + 0x4EC);
        *slot = (unsigned short)(*slot | bit);
        base = *pp;
        slot = (unsigned short *)(base + 0x4EE);
        *slot = (unsigned short)(*slot | bit);
        base = *pp;
        if (*(unsigned short *)(base + 0x300 + 0x14) == 1
            && *(unsigned short *)(*(int *)(base + 0x2E0) + index * 0x1C) == 0x40)
            fn_0239A7A4(index);
    } else {
        mask = ~(1u << index);
        pp = (char **)0x0380FFF4;
        base = *pp;
        slot = (unsigned short *)(base + 0x4EE);
        *slot = (unsigned short)(*slot & mask);
        base = *pp;
        if ((((int)*(unsigned short *)(base + 0x400 + 0xEA) >> index) & 1) != 0
            && *(unsigned short *)(*(int *)(base + 0x2E0) + index * 0x1C) == 0x40) {
            slot = (unsigned short *)(base + 0x4EC);
            *slot = (unsigned short)(*slot & mask);
        }
    }
    base = *(char **)0x0380FFF4;
    *(unsigned short *)(*(int *)(base + 0x2E0) + index * 0x1C) = (unsigned short)value;
    return OS_EnableIrqMask(token);
}

/* 0x0239A96C */
int fn_0239A96C(int a1, short a2)
{
    *(short *)(*(int *)((int)dat_0380FFF4 + 0x2E0) + 0x1C * a1 + 0xA) = a2;
    return a1;
}

/* 0x0239A8F8 */
void fn_0239A8F8(u16 index, u16 mode) {
    u32 awake;
    wlWorkPlain->cam.powerMgtMap = (wlWorkPlain->cam.powerMgtMap & ~(1U << index)) | (mode << index);
    awake = wlWorkPlain->cam.notAssocMap;
    if (wlWorkPlain->cam.powerMgtMap & ~awake) {
        WL_REG(0x0AC) = 8;
    } else {
        WL_REG(0x0AE) = 8;
    }
}

/* 0x0239A830 */
int fn_0239A830(int a1)
{
    unsigned int i;
    int h;
    unsigned int m;
    int **w;
    unsigned short *p;
    unsigned short *q;
    unsigned short *e;

    h = OS_DisableIrqMask(0x1000000);
    i = 1;
    m = 2;
    w = (int **)&dat_0380FFF4;
    while (i < 0x10) {
        p = (unsigned short *)((int)*w + 0x400);
        if ((p[0x79] & m) == 0) {
            q = (unsigned short *)((int)*w + 0x4F2);
            *q |= m;
            ++*(unsigned short *)((int)*w + 0x4F0);
            if (((unsigned short *)((int)*w + 0x400))[0x78] == 1)
                fn_02396CC0();
            e = (unsigned short *)((char *)*(int *)((int)dat_0380FFF4 + 0x2E0)
                                   + 0x1C * a1);
            e[1] = i;
            OS_EnableIrqMask(h);
            return i;
        }
        ++i;
        m <<= 1;
    }
    OS_EnableIrqMask(h);
    return 0;
}

/* 0x0239A7A4 */
struct Rec {
    char pad[0x2E0];
    int list;
};

void fn_0239A7A4(int a1) {
    struct Rec **w;
    char *slot;
    int off;
    int bit;
    unsigned short *bits;

    w = (struct Rec **)&dat_0380FFF4;
    slot = (char *)((*w)->list + 2);
    off = a1 * 0x1C;
    bit = *(unsigned short *)(slot + off);
    {
        int shifted = 1 << bit;
        *(unsigned short *)(slot + off) = 0;
        bits = (unsigned short *)((int)*w + 0x4F2);
        *bits = (unsigned short)(*bits & ~shifted);
    }
    --*(unsigned short *)((int)*w + 0x4F0);
    if (((unsigned short *)((int)*w + 0x400))[0x78] == 0)
        fn_02396CF0();
}

/* 0x0239A6FC */
int fn_0239A6FC(int a1) {
    unsigned int base;
    int saved;
    unsigned short off;

    off = *(unsigned short *)((char *)dat_0380FFF4 + 0x390);
    base = off + 0x480425C;
    saved = OS_DisableIrqMask(0x1000000);
    if (a1 == 0) {
        unsigned int b = fn_02395334(base + 4) | 1;
        fn_02395354(base + 4, b & 0xFF);
    } else {
        unsigned int half;
        unsigned int addr;
        char *ent = *(char **)((char *)dat_0380FFF4 + 0x2E0);
        unsigned int b;

        half = *(unsigned short *)(ent + a1 * 0x1C + 2);
        addr = base + 5 + (half >> 3);
        b = fn_02395334(addr) | (1 << (half & 7));
        fn_02395354(addr, b & 0xFF);
    }
    return OS_EnableIrqMask(saved);
}

/* 0x0239A650 */
int fn_0239A650(int a1) {
    unsigned short *q = (unsigned short *)((char *)dat_0380FFF4 + 0x300);
    unsigned base = q[0x48] + 0x0480425Cu;
    int saved = OS_DisableIrqMask(0x1000000);

    if (a1 == 0) {
        unsigned v = fn_02395334(base + 4) & 0xFEu;
        fn_02395354(base + 4, (unsigned char)v);
    } else {
        unsigned short *rec = (unsigned short *)(*(int *)((char *)dat_0380FFF4 + 0x2E0) + a1 * 0x1C);
        unsigned idx = rec[1];
        unsigned addr = base + 5 + (idx >> 3);
        unsigned v = fn_02395334(addr) & ~(1u << (idx & 7));
        fn_02395354(addr, (unsigned char)v);
    }
    return OS_EnableIrqMask(saved);
}

/* 0x0239A4FC */
void fn_0239A4FC(void)
{
    unsigned short *v1;
    unsigned int i;
    unsigned int v4;
    unsigned int v3;
    int *w;
    int c32;
    int one;
    int zero;
    int si;
    w = (int *)&dat_0380FFF4;
    v1 = *(unsigned short **)(*w + 0x2E0) + 14;
    {
        unsigned int t = (unsigned int)*w + 0x400;
        v3 = *(unsigned short *)(t + 0xE8);
        if (v3 <= 1)
            return;
    }
    v4 = 0;
    i = 1;
    c32 = 32;
    one = (int)i;
    zero = (int)v4;
    si = (int)i;
    while (i < *(unsigned short *)(*(unsigned char **)w + 0x2E6)) {
        if (*v1 != 0) {
            if (v1[12] != 0 && v1[12] != 0xFFFF) {
                v1[12]--;
                if (v1[12] == 0) {
                    if (*v1 >= 0x20) {
                        fn_0239F9AC((int)i);
                        {
                            if (*(unsigned short *)(*(unsigned char **)w + 0x314) == 1) {
                                if (*v1 > 0x20)
                                    fn_0239B6F0((void *)(v1 + 2), one);
                            } else if (i == *(unsigned short *)(*(unsigned char **)w + 0x384)) {
                                fn_023969F4(c32);
                                fn_02396A98();
                                fn_0239B6F0((void *)(v1 + 2), si);
                            }
                        }
                        fn_0239A98C((unsigned short)i, c32);
                    }
                    *v1 = (unsigned short)zero;
                    {
                        int b = *w;
                        int nv = *(unsigned short *)(b + 0x4E8) - 1;
                        *(unsigned short *)(b + 0x4E8) = (unsigned short)nv;
                    }
                }
            }
            v4++;
            if (v4 >= v3)
                break;
        }
        i++;
        v1 += 14;
    }
}

/* 0x0239A434 */
typedef struct {
    int w[7];
} Rec;

static inline int MI_CpuClear16(void *dst, int len) {
    vu16 zero = 0;
    return fn_02382C80(zero, dst, len);
}

int fn_0239A434(void) {
    char *table = *(char **)((char *)dat_0380FFF4 + 0x2E0);
    unsigned short count = *(unsigned short *)((char *)dat_0380FFF4 + 0x2E6);
    unsigned int i;

    MI_CpuClear16(table, count * 28);
    MI_CpuClear16((char *)dat_0380FFF4 + 0x4E8, 12);

    *(unsigned short *)(table + 0x1A) = 0xFFFF;
    i = 1;
    while (i < *(unsigned short *)((char *)dat_0380FFF4 + 0x2E6)) {
        *(unsigned short *)(table + i * 28 + 0x1A) = 0xFFFF;
        i++;
    }
    fn_0239A284(0, (void *)cam_broadcast_adrs);
    return fn_0239A98C(0, 0x40);
}

/* 0x0239A37C */
int fn_0239A37C(void)
{
    char **pp = (char **)0x0380FFF4;
    Rec *v1 = *(Rec **)(*pp + 0x2E0);
    unsigned int i;

    for (i = 1; i < *(unsigned short *)(*pp + 0x2E6); i++) {
        volatile unsigned short z = 0;
        fn_02382C80(z, (void *)(v1 + i), 0x1A);
    }
    *(unsigned short *)(*pp + 0x4E8) = 1;
    *(unsigned short *)(*pp + 0x4EA) = 0;
    *(unsigned short *)(*pp + 0x4EC) = 1;
    *(unsigned short *)(*pp + 0x4EE) = 0xFFFE;
    *(unsigned short *)(*pp + 0x4F0) = 0;
    *(unsigned short *)(*pp + 0x4F2) = 1;
    return 1;
}

/* 0x0239A284 */
typedef struct {
    char _000[0x5E];
    unsigned short f_35E;
    char _060[0x14];
    unsigned short f_374;
} Dat300;

void fn_0239A284(int a1, void *a2) {
    volatile unsigned short zero;
    unsigned short *v4 =
        (unsigned short *)(*(char **)(dat_0380FFF4 + 0x2E0) + a1 * 0x1C);
    if (*v4 == 0)
        ++*(unsigned short *)(dat_0380FFF4 + 0x4E8);
    zero = 0;
    fn_02382C80(zero, v4, 0x1A);
    fn_0239A8F8(a1, 0);
    *(unsigned short *)(dat_0380FFF4 + 0x4EC) |= 1 << a1;
    fn_023969D8(v4 + 2, a2);
    v4[10] = 0xFFFF;
    v4[8] = ((Dat300 *)(dat_0380FFF4 + 0x300))->f_35E;
    v4[9] = ((Dat300 *)(dat_0380FFF4 + 0x300))->f_374;
    v4[12] = v4[13];
    fn_0239A98C(a1, 0x20);
}

