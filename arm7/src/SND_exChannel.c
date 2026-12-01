/* SND extended channel control (ARM7). */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed short s16;
typedef long long s64;

struct Chan;
typedef void (*FP)(struct Chan *, int, int);

struct Chan {
    unsigned char f00, f01, f02;
    unsigned char f0 : 1, f1 : 1, : 0;   /* 0x03 flags */
    unsigned char f04;
    unsigned char f05, f06, f07, f08, f09;
    signed char f0A, f0B;
    short f0C, f0E;
    unsigned char pad10[0x12];
    unsigned char f22, f23;
    unsigned short f24, f26;
    unsigned char f28;
    unsigned char pad29[0xB];
    int f34;
    unsigned char f38, f39, f3A, f3B;
    unsigned short f3C;
    unsigned short f3E;
    int f40;
    int f44;
    FP f48;
    int f4C;
    unsigned char pad50[4];
};

typedef struct {
    unsigned char unk_00[3];
    unsigned char flag0 : 1;
} P14_02384508;

struct Three { int x, y, z; };

static const u8 shift[4] = { 0, 1, 2, 4 };

static const u8 channel_order[16] = { 4, 5, 6, 7, 2, 0, 3, 1, 8, 9, 10, 11, 14, 12, 15, 13 };

static const u8 attack_table[19] = { 0, 1, 5, 14, 26, 38, 51, 63, 73, 84, 92, 100, 109, 116, 123, 127, 132, 137, 143 };


/* Channel-allocation bitmasks of the retail vintage (coined names; the newer
 * SDK folds this state into the work struct instead). */
int sExChannelMaskLo;
int sExChannelMaskHi;
extern struct Chan chans_38075C4[];
extern const s16 SNDi_DecibelTable[];

extern int fn_0238D3E4(long long, long long);
extern int fn_0238D594(int, int);
extern int fn_0238385C(int index);
extern int fn_02383520(int);
extern int fn_0238353C(int, int);
extern int fn_02383598(int, int);
extern int fn_023835B0(int, int, int);
extern int fn_02383634(int, int);
extern int fn_02383658(int, int, int, int, int);
extern int fn_023836E0(int, int, int, int, int, int);
extern int fn_02383770(int, int, int, int, int, int, int, int, int, int);
extern int fn_023838C8(int);
extern int fn_02383950(int, int);

unsigned int fn_02383D00(int *a1, int a2);
int fn_02383D9C(int *a1, int a2);
int fn_02383E00(int *a1, int a2);
int fn_02383EBC(unsigned short *a1, unsigned short *a2);
int fn_02383F1C(int a1);
int fn_02383F7C(int *a1, int a2);
int fn_02383FCC(unsigned char *a1, int a2, int a3, int a4);
int fn_02384054(int a1);
int fn_023840A4(void *a1);
int fn_02384114(short *a1);
int fn_02384124(unsigned char *a1);
unsigned fn_02384148(unsigned a1, unsigned a2);
int fn_023841C4(int a1, int a2);
int *fn_02384200(unsigned a1, int a2);
int fn_023842F8(int a1);
int fn_023843C0(int *a1);
char *fn_023843D4(int a1, int a2, int a3, int a4, int a5);
int fn_02384508(P14_02384508 *a1);
int fn_02384518(char *a1);
int fn_02384524(int *a1, int a2);
int fn_02384540(int result, char a2);
int fn_02384548(int a1, int a2);
int fn_02384564(int result, int a2);
int fn_02384588(unsigned char *a1, int a2);
int fn_023845D4(unsigned char *a1, int a2, int a3);
int fn_02384628(int a1, int *a2, int a3, int a4);
void fn_02384664(int a1);
void fn_02384960(void);
int *fn_02384B2C(void);

/* 0x02384B2C */
int *fn_02384B2C(void) {
    int v0 = 0;
    unsigned char *v1 = (unsigned char *)chans_38075C4;
    do {
        unsigned char *v2 = &v1[84 * v0];
        *v2 = v0;
        v2[4] = 0;
        v2[3] &= ~1u;
        ++v0;
    } while (v0 < 16);
    sExChannelMaskHi = 0;
    {
        int *result = &sExChannelMaskLo;
        *result = 0;
        return result;
    }
}

/* 0x02384960 */
void fn_02384960(void) {
    struct Chan *v4;
    int i;

    for (i = 0; i < 16; ++i) {
        v4 = &chans_38075C4[i];
        if (v4->f04 != 0) {
            if (v4->f04 & 2)
                fn_02383634(i, 0);
            if (v4->f04 & 1) {
                switch (v4->f01) {
                case 0:
                    goto L0;
                case 1:
                    goto L1;
                case 2:
                    goto L2;
                }
                goto Ld;
L0:             fn_02383770(i, v4->f44, v4->f38, v4->f39 != 0 ? 1 : 2,
                            v4->f3E, v4->f40, v4->f24 & 0xFF, v4->f24 >> 8,
                            v4->f26, v4->f23);
                goto Ld;
L1:             fn_023836E0(i, v4->f44, v4->f24 & 0xFF, v4->f24 >> 8,
                            v4->f26, v4->f23);
                goto Ld;
L2:             fn_02383658(i, v4->f24 & 0xFF, v4->f24 >> 8, v4->f26, v4->f23);
Ld:;
            } else {
                if (v4->f04 & 4)
                    fn_02383598(i, v4->f26);
                if (v4->f04 & 8)
                    fn_023835B0(i, v4->f24 & 0xFF, v4->f24 >> 8);
                if (v4->f04 & 0x10)
                    fn_0238353C(i, v4->f23);
            }
        }
    }
    for (i = 0; i < 16; ++i) {
        v4 = &chans_38075C4[i];
        if (v4->f04 != 0) {
            if (v4->f04 & 1)
                ((unsigned char *)0x4000403)[i * 16] |= 0x80;
            v4->f04 = 0;
        }
    }
}

/* 0x02384664 */
void fn_02384664(int a1) {
    struct Chan *v4;
    int i;
    int v3, v9, v10, v11, v12, v18;
    for (i = 0; i < 16; ++i) {
        v10 = v3;
        v9 = 0;
        v10 = v9;
        v3 = v9;
        v4 = &chans_38075C4[i];
        if (v4->f0 == 0)
            continue;
        if (v4->f1 != 0) {
            v4->f04 |= 1;
            v4->f1 = 0;
        } else if (fn_02383520(i) == 0) {
            if (v4->f48 != 0)
                v4->f48(v4, 2, v4->f4C);
            else
                v4->f22 = 0;
            v4->f24 = 0;
            v4->f0 = 0;
            continue;
        }
        v9 += SNDi_DecibelTable[v4->f09];
        v10 += (v4->f08 - v4->f05) << 6;
        v9 += fn_02383E00((int *)v4, a1);
        v10 += fn_02383D9C((int *)v4, a1);
        v11 = fn_02383D00((int *)v4, a1);
        v12 = v4->f28;
        if (v12 == 0)
            goto L0;
        if (v12 == 1)
            goto L1;
        if (v12 == 2)
            v3 += v11;
        goto Ld;
L1:     v9 += v11;
        goto Ld;
L0:     v10 += v11;
Ld:;
        v9 += v4->f0C;
        v10 += v4->f0E;
        v18 = v3 + v4->f0B;
        v3 = v18 + v4->f0A;
        if (v4->f02 == 3 && v9 <= -723) {
            v4->f04 = 2;
            if (v4->f48 != 0)
                v4->f48(v4, 2, v4->f4C);
            else
                v4->f22 = 0;
            v4->f24 = 0;
            v4->f0 = 0;
            continue;
        }
        v9 = fn_023838C8(v9);
        v18 = fn_02383950(v4->f3C, v10);
        if (v4->f01 == 1)
            v18 = (unsigned short)(v18 & 0xFFFC);
        v3 += 64;
        if (v3 < 0)
            v3 = 0;
        else if (v3 > 127)
            v3 = 127;
        if (v9 != v4->f24) {
            v4->f24 = v9;
            v4->f04 |= 8;
        }
        if (v18 != v4->f26) {
            v4->f26 = v18;
            v4->f04 |= 4;
        }
        if (v3 != v4->f23) {
            v4->f23 = v3;
            v4->f04 |= 0x10;
        }
        if (a1 != 0) {
            if (v4->f34 > 0) {
                int result = --v4->f34;
                if (result == 0) {
                    if (v4->f48 != 0)
                        v4->f48(v4, 1, v4->f4C);
                    else
                        v4->f22 = 1;
                    fn_02384518((char *)v4);
                }
            }
        }
    }
}

/* 0x02384628 */
int fn_02384628(int a1, int *a2, int a3, int a4) {
    *(char *)(a1 + 1) = 0;
    *(struct Three *)(a1 + 0x38) = *(struct Three *)a2;
    *(int *)(a1 + 0x44) = a3;
    fn_02383F7C((int *)a1, a4);
    return 1;
}

/* 0x023845D4 */
int fn_023845D4(unsigned char *a1, int a2, int a3) {
    unsigned int v3 = *a1;
    if (v3 < 8)
        return 0;
    if (v3 > 0xD)
        return 0;
    a1[1] = 1;
    *(int *)(a1 + 0x44) = a2;
    *(short *)(a1 + 0x3C) = 0x1F46;
    fn_02383F7C((int *)a1, a3);
    return 1;
}

/* 0x02384588 */
int fn_02384588(unsigned char *a1, int a2) {
    unsigned int v2 = *a1;
    if (v2 < 0xE)
        return 0;
    if (v2 > 0xF)
        return 0;
    a1[1] = 2;
    *(short *)(a1 + 0x3C) = 0x1F46;
    fn_02383F7C((int *)a1, a2);
    return 1;
}

/* 0x02384564 */
int fn_02384564(int result, int a2) {
    if (a2 < 109)
        *(char *)(result + 28) = 0xFF - a2;
    else
        *(char *)(result + 28) = attack_table[127 - a2];
    return result;
}

/* 0x02384548 */
int fn_02384548(int a1, int a2) {
    int result = fn_02383F1C(a2);
    *(short *)(a1 + 30) = result;
    return result;
}

/* 0x02384540 */
int fn_02384540(int result, char a2) {
    *(char *)(result + 29) = a2;
    return result;
}

/* 0x02384524 */
int fn_02384524(int *a1, int a2) {
    int r = fn_02383F1C(a2);
    ((short *)a1)[16] = (short)r;
    return r;
}

/* 0x02384518 */
int fn_02384518(char *a1) {
    a1[2] = 3;
    return (int)a1;
}

/* 0x02384508 */
int fn_02384508(P14_02384508 *a1) {
    return a1->flag0;
}

/* 0x023843D4 */
char *fn_023843D4(int a1, int a2, int a3, int a4, int a5) {
    unsigned char *v8;
    int i;
    int v10;
    unsigned char *v11;
    unsigned v12;
    unsigned v13;
    int v15;
    int one;
    int stride;
    a1 &= ~sExChannelMaskHi;
    if (a3 == 0)
        a1 &= ~sExChannelMaskLo;
    v8 = 0;
    i = (int)v8;
    one = 1;
    stride = 0x54;
    do {
        v10 = channel_order[i];
        if ((a1 & (one << v10)) != 0) {
            v11 = (unsigned char *)chans_38075C4 + stride * v10;
            if (v8 == 0) {
                v8 = v11;
            } else {
                v12 = v8[34];
                v13 = v11[34];
                if (v13 <= v12) {
                    if (v13 != v12 || fn_02383EBC((unsigned short *)v8, (unsigned short *)v11) < 0)
                        v8 = v11;
                }
            }
        }
        ++i;
    } while (i < 16);
    if (v8 == 0)
        return 0;
    if (a2 < (int)v8[34])
        return 0;
    v15 = ((int *)v8)[18];
    if (v15 != 0)
        ((void (*)(unsigned char *, int, int))v15)(v8, 0, ((int *)v8)[19]);
    v8[4] = 2;
    v8[3] &= ~1;
    fn_02383FCC((unsigned char *)v8, a4, a5, a2);
    return (char *)v8;
}

/* 0x023843C0 */
int fn_023843C0(int *a1) {
    if (a1 != 0) {
        a1[0x12] = 0;
        a1[0x13] = 0;
    }
    return (int)a1;
}

/* 0x023842F8 */
int fn_023842F8(int a1) {
    unsigned v1 = (unsigned)a1;
    unsigned char *v3;
    int i = 0;
    int cb_z = i;
    int sub_z = i;
    int s34_z = i;
    int s4_z = i;
    int v4;
    int result;
    for (i = 0; i < 16 && v1 != 0; ++i, v1 >>= 1) {
        result = (int)(v1 & 1);
        if (result != 0) {
            v3 = (unsigned char *)chans_38075C4 + 84 * i;
            result = sExChannelMaskHi & (1 << i);
            if (result == 0) {
                v4 = ((int *)v3)[18];
                if (v4 != 0)
                    ((void (*)(unsigned char *, int, int))v4)(v3, cb_z, ((int *)v3)[19]);
                fn_02383634(i, sub_z);
                v3[34] = (char)s34_z;
                fn_023843C0((int *)v3);
                v3[4] = (char)s4_z;
                {
                    unsigned char *b3 = v3 + 3;
                    result = (int)(*b3 & ~1);
                    *b3 = (unsigned char)result;
                }
            }
        }
    }
    return result;
}

/* 0x02384200 */
int *fn_02384200(unsigned a1, int a2) {
    unsigned char *v6;
    unsigned v4 = a1;
    int i = 0;
    int cb_z = i;
    int sub_z = i;
    int s34_z = i;
    int s4_z = i;
    int v7;
    int result;
    int *ret;
    for (i = 0; i < 16 && v4 != 0; ++i, v4 >>= 1) {
        result = (int)(v4 & 1);
        if (result != 0) {
            v6 = (unsigned char *)chans_38075C4 + 84 * i;
            result = sExChannelMaskHi & (1 << i);
            if (result == 0) {
                v7 = ((int *)v6)[18];
                if (v7 != 0)
                    ((void (*)(unsigned char *, int, int))v7)(v6, cb_z, ((int *)v6)[19]);
                fn_02383634(i, sub_z);
                v6[34] = (unsigned char)s34_z;
                fn_023843C0((int *)v6);
                v6[4] = (unsigned char)s4_z;
                {
                    unsigned char *b3 = v6 + 3;
                    result = (int)(*b3 & ~1);
                    *b3 = (unsigned char)result;
                }
            }
        }
    }
    if ((a2 & 1) != 0) {
        ret = &sExChannelMaskLo;
        *ret |= (int)a1;
    } else {
        ret = &sExChannelMaskHi;
        *ret |= (int)a1;
    }
    return ret;
}

/* 0x023841C4 */
int fn_023841C4(int a1, int a2) {
    if ((a2 & 1) != 0)
        return (sExChannelMaskLo &= ~a1);
    return (sExChannelMaskHi &= ~a1);
}

/* 0x02384148 */
unsigned fn_02384148(unsigned a1, unsigned a2) {
    unsigned v4 = 0;
    unsigned aux = 0;
    unsigned char *v6;
    unsigned v7;
    unsigned result;
    do {
        v6 = &((unsigned char *)chans_38075C4)[84 * v4];
        if (v6[1] == 0) {
            v7 = ((unsigned *)v6)[17];
            if (a1 <= v7 && v7 <= a2) {
                v6[3] &= ~2;
                fn_02383634((int)v4, (int)aux);
            }
        }
        result = v4 + 1;
        v4 = (unsigned char)(v4 + 1);
    } while (v4 < 0x10);
    return result;
}

/* 0x02384124 */
int fn_02384124(unsigned char *a1) {
    a1[0] = 0;
    a1[2] = 0;
    a1[3] = 1;
    a1[1] = 0x10;
    *(short *)(a1 + 4) = 0;
    return (int)a1;
}

/* 0x02384114 */
int fn_02384114(short *a1) {
    a1[4] = 0;
    a1[3] = 0;
    return (int)a1;
}

/* 0x023840A4 */
int fn_023840A4(void *a1) {
    unsigned short *h = (unsigned short *)a1;
    unsigned char *b = (unsigned char *)a1;
    if (h[3] < h[2]) {
        unsigned short *v1 = &h[3];
        int r = (int)*v1 + 1;
        *v1 = (unsigned short)r;
        return r;
    }
    {
        unsigned h8 = *(volatile unsigned short *)&h[4];
        unsigned b1 = b[1];
        unsigned r3 = b1 << 6;
        unsigned r1 = h8 + (b1 << 6);
        unsigned r2 = r1 >> 8;
        unsigned short *hp;
        while (r2 >= 0x80)
            r2 -= 0x80;
        hp = &h[4];
        *hp = (unsigned short)(*hp + r3);
        *hp = (unsigned short)(*hp & 0xFF);
        r1 = (unsigned)*hp | (r2 << 8);
        *hp = (unsigned short)r1;
        return (int)r1;
    }
}

/* 0x02384054 */
int fn_02384054(int a1) {
    unsigned t;
    unsigned char b2;
    unsigned char b3;
    if (*(unsigned char *)(a1 + 2) == 0)
        return 0;
    if (*(unsigned short *)(a1 + 6) < *(unsigned short *)(a1 + 4))
        return 0;
    t = *(unsigned short *)(a1 + 8);
    t = fn_0238385C(t >> 8);
    b2 = *(unsigned char *)(a1 + 2);
    b3 = *(unsigned char *)(a1 + 3);
    return b2 * t * b3;
}

/* 0x02383FCC */
int fn_02383FCC(unsigned char *a1, int a2, int a3, int a4) {
    ((int *)a1)[20] = 0;
    ((int *)a1)[18] = a2;
    ((int *)a1)[19] = a3;
    ((int *)a1)[13] = 0;
    a1[34] = (char)a4;
    *(short *)(a1 + 36) = 127;
    a1[3] &= ~2;
    a1[8] = 0x3C;
    a1[5] = 0x3C;
    a1[9] = 127;
    a1[10] = 0;
    *(short *)(a1 + 12) = 0;
    *(short *)(a1 + 14) = 0;
    a1[11] = 0;
    *(short *)(a1 + 50) = 0;
    ((int *)a1)[6] = 0;
    ((int *)a1)[5] = 0;
    a1[28] = 127;
    *(short *)(a1 + 30) = 127;
    a1[29] = 127;
    *(short *)(a1 + 32) = 127;
    return fn_02384124(a1 + 40);
}

/* 0x02383F7C */
int fn_02383F7C(int *a1, int a2)
{
    unsigned char *p;
    int result;
    a1[4] = 0xFFFE9680;
    *(unsigned char *)((char *)a1 + 2) = 0;
    a1[13] = a2;
    fn_02384114((short *)(a1 + 10));
    p = (unsigned char *)((char *)a1 + 3);
    *p |= 2;
    result = (*p & ~1) | 1;
    *p = result;
    return result;
}

/* 0x02383F1C */
int fn_02383F1C(int a1)
{
    if (a1 == 0x7F)
        return 0xFFFF;
    if (a1 == 0x7E)
        return 0x3C00;
    if (a1 >= 0x32)
        return (unsigned short)fn_0238D594(0x1E00, 0x7E - a1);
    return (unsigned short)(2 * a1 + 1);
}

/* 0x02383EBC */
int fn_02383EBC(unsigned short *a1, unsigned short *a2) {
    int vol_a = a1[0x12] & 0xFF;
    int vol_b = a2[0x12] & 0xFF;
    int result;

    vol_a <<= 4;
    vol_b <<= 4;
    vol_a >>= shift[a1[0x12] >> 8];
    vol_b >>= shift[a2[0x12] >> 8];
    if (vol_a != vol_b) {
        if (vol_a < vol_b)
            result = 1;
        else
            result = -1;
    } else
        result = 0;
    return result;
}

/* 0x02383E00 */
int fn_02383E00(int *a1, int a2)
{
    if (a2 != 0) {
        switch (*(unsigned char *)((char *)a1 + 2)) {
        case 0:
            a1[4] = -((-a1[4] * *(unsigned char *)((char *)a1 + 0x1C)) >> 8);
            if (a1[4] == 0)
                *(unsigned char *)((char *)a1 + 2) = 1;
            break;
        case 1: {
            int v2 = SNDi_DecibelTable[*(unsigned char *)((char *)a1 + 0x1D)] << 7;
            a1[4] -= *(unsigned short *)((char *)a1 + 0x1E);
            if (a1[4] <= v2) {
                a1[4] = v2;
                *(unsigned char *)((char *)a1 + 2) = 2;
            }
            break;
        }
        case 2:
            break;
        case 3:
            a1[4] -= *(unsigned short *)((char *)a1 + 0x20);
            break;
        }
    }
    return a1[4] >> 7;
}

/* 0x02383D9C */
int fn_02383D9C(int *a1, int a2)
{
    int v4 = *(short *)((char *)a1 + 0x32);
    int v6, v7, result;
    if (v4 == 0)
        return 0;
    v6 = a1[5];
    v7 = a1[6];
    if (v6 >= v7)
        return 0;
    result = fn_0238D3E4((long long)v4 * (v7 - v6), (long long)v7);
    if (a2 != 0)
        a1[5]++;
    return result;
}

/* 0x02383D00 */
unsigned int fn_02383D00(int *a1, int a2)
{
    long long w = fn_02384054((int)(a1 + 10));
    unsigned int v5 = (unsigned int)w;
    if (w != 0) {
        int v8 = *(unsigned char *)(a1 + 10);
        if (v8 != 0) {
            if (v8 != 1) {
                if (v8 == 2)
                    w = w << 6;
            } else
                w = w * 60;
        } else
            w = w << 6;
        v5 = (unsigned int)(w >> 14);
    }
    if (a2 != 0)
        fn_023840A4((void *)(a1 + 10));
    return v5;
}

