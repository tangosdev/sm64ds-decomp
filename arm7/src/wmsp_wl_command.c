/* WMSP WL command constructors, mode-switch entry points, and request thread. */

extern void *fn_0238E688(void);
extern void fn_0238E610(unsigned short *a1);
extern int fn_0238D594(int, int);
extern void fn_02382C98(void *src, void *dst, unsigned int n);
extern void fn_02393E94(void);
extern void PM_SetLEDPattern(int code);
extern int fn_02394054(unsigned short *a, unsigned short *b);
extern unsigned short *fn_0238DE4C(void);
extern int fn_0238DEF4(unsigned short *msg);
extern unsigned short *fn_0238FA3C(unsigned short *a1, unsigned short a2, unsigned short a3);

void fn_02390518(int *a1);
unsigned short *fn_023904C0(unsigned short *a1, unsigned short a2);
unsigned short *fn_0239045C(unsigned short *a1, unsigned short a2, unsigned short a3, unsigned short a4);
unsigned short *fn_023903A0(unsigned short *a1, unsigned a2, void *a3, unsigned short a4,
                            void *a5, unsigned short a6, void *a7, unsigned short a8);
unsigned short *fn_0239031C(unsigned short *a1, unsigned short a2, void *src);
unsigned short *fn_02390298(unsigned short *a1, void *src, unsigned short a3, unsigned short a4);
unsigned short *fn_02390214(unsigned short *a1, void *src, unsigned short a3);
unsigned short *fn_02390194(unsigned short *a1, void *a2, short a3, short a4);
unsigned short *fn_023900C0(unsigned short *a1, short a2, void *a3, short a4,
                            unsigned short a5, unsigned short a6, unsigned short a7,
                            unsigned short a8, unsigned short a9, void *a10);
unsigned short *fn_02390034(unsigned short *a1, short a2, short a3, short a4, void *a5);
unsigned short *fn_0238FF7C(unsigned short *a1, short *a2);
unsigned short *fn_0238FF10(unsigned short *a1, short a2, short a3, int a4);
unsigned short *fn_0238FE74(unsigned short *a1, short a2, short a3, short a4,
                            unsigned short a5, unsigned short a6, unsigned short a7,
                            unsigned short a8, unsigned short a9, int a10);
unsigned short *fn_0238FE18(unsigned short *a1);
unsigned short *fn_0238FDBC(unsigned short *a1, short a2);
unsigned short *fn_0238FD50(unsigned short *a1, short a2, short a3, short a4);
unsigned short *fn_0238FCF0(unsigned short *a1, short a2);
unsigned short *fn_0238FC90(unsigned short *a1, short a2);
unsigned short *fn_0238FBFC(unsigned short *a1, short a2, void *a3);
unsigned short *fn_0238FBE4(void *a1);
unsigned short *fn_0238FBCC(void *a1);
unsigned short *fn_0238FBB8(void *a1);
unsigned short *fn_0238FBA0(void *a1);
unsigned short *fn_0238FB88(void *a1);
unsigned short *fn_0238FB70(void *a1);
unsigned short *fn_0238FB5C(void *a1);
unsigned short *fn_0238FB44(void *a1);
unsigned short *fn_0238FB2C(void *a1);
unsigned short *fn_0238FB14(void *a1);
unsigned short *fn_0238FB00(void *a1);

#pragma opt_propagation off

void fn_02390518(int *a1) {
    unsigned short tmp[2];
    char *base = (char *)fn_0238E688();
    int saved = a1[1];
    char *hi = base + 0x1000;
    *(int *)(hi + 0x610) = saved;
    int *obj = *(int **)(hi + 0x610);
    obj[0] = a1[2];
    obj[2] = a1[3];
    fn_02393E94();
    PM_SetLEDPattern(0xF);
    *(unsigned short *)obj[0] = 1;
    if (fn_02394054(&tmp[0], &tmp[1]) == 0) {
        unsigned short *msg = fn_0238DE4C();
        msg[0] = 0;
        msg[1] = 1;
        msg[2] = tmp[0];
        msg[3] = tmp[1];
        fn_0238DEF4(msg);
    } else {
        *(unsigned short *)obj[0] = 2;
        unsigned short *msg = fn_0238DE4C();
        msg[0] = 0;
        msg[1] = 0;
        fn_0238DEF4(msg);
    }
}

unsigned short *fn_023904C0(unsigned short *a1, unsigned short a2) {
    unsigned short zero = 0;
    unsigned short one;
    a1[0] = zero;
    a1[1] = zero;
    a1[2] = zero;
    a1[3] = zero;
    a1[4] = zero;
    a1[5] = zero;
    a1[6] = zero;
    one = 1;
    a1[7] = one;
    a1[8] = a2;
    {
        unsigned short *slot = &a1[a1[7]] + 8;
        slot[0] = a1[6];
        slot[1] = one;
        fn_0238E610(a1);
        return slot;
    }
}

unsigned short *fn_0239045C(unsigned short *a1, unsigned short a2, unsigned short a3, unsigned short a4) {
    unsigned short zero = 0;
    unsigned short one;
    a1[0] = zero;
    a1[1] = zero;
    a1[2] = zero;
    a1[3] = zero;
    a1[4] = zero;
    a1[5] = zero;
    one = 1;
    a1[6] = one;
    a1[7] = 3;
    a1[8] = a2;
    a1[9] = a3;
    a1[10] = a4;
    {
        unsigned short *slot = &a1[a1[7]] + 8;
        slot[0] = a1[6];
        slot[1] = one;
        fn_0238E610(a1);
        return slot;
    }
}

unsigned short *fn_023903A0(unsigned short *a1, unsigned a2, void *a3, unsigned short a4,
                            void *a5, unsigned short a6, void *a7, unsigned short a8) {
    a1[0] = 0;
    a1[1] = 0;
    a1[2] = 0;
    a1[3] = 0;
    a1[4] = 0;
    a1[5] = 0;
    a1[6] = 2;
    a1[7] = 0x1F;
    fn_02382C98(a3, a1 + 8, 6);
    a1[11] = a4;
    fn_02382C98(a5, a1 + 12, 0x20);
    a1[28] = a6;
    fn_02382C98(a7, a1 + 29, 0x10);
    a1[37] = a8;
    a1[38] = 0;
    {
        unsigned short *slot = &a1[a1[7]] + 8;
        slot[0] = a1[6];
        slot[1] = (a2 >> 1) - 0x2C;
        fn_0238E610(a1);
        return slot;
    }
}

unsigned short *fn_0239031C(unsigned short *a1, unsigned short a2, void *src) {
    unsigned short zero = 0;
    a1[0] = zero;
    a1[1] = zero;
    a1[2] = zero;
    a1[3] = zero;
    a1[4] = zero;
    a1[5] = zero;
    a1[6] = 3;
    a1[7] = 0x22;
    a1[8] = a2;
    a1[9] = zero;
    fn_02382C98(src, a1 + 10, 0x44);
    {
        unsigned short *slot = &a1[a1[7]] + 8;
        slot[0] = a1[6];
        slot[1] = 5;
        fn_0238E610(a1);
        return slot;
    }
}

unsigned short *fn_02390298(unsigned short *a1, void *src, unsigned short a3, unsigned short a4) {
    a1[0] = 0;
    a1[1] = 0;
    a1[2] = 0;
    a1[3] = 0;
    a1[4] = 0;
    a1[5] = 0;
    a1[6] = 4;
    a1[7] = 5;
    fn_02382C98(src, a1 + 8, 6);
    a1[11] = a3;
    a1[12] = a4;
    {
        unsigned short *slot = &a1[a1[7]] + 8;
        slot[0] = a1[6];
        slot[1] = 6;
        fn_0238E610(a1);
        return slot;
    }
}

unsigned short *fn_02390214(unsigned short *a1, void *src, unsigned short a3) {
    a1[0] = 0;
    a1[1] = 0;
    a1[2] = 0;
    a1[3] = 0;
    a1[4] = 0;
    a1[5] = 0;
    a1[6] = 5;
    a1[7] = 4;
    fn_02382C98(src, a1 + 8, 6);
    a1[11] = a3;
    {
        unsigned short *slot = &a1[a1[7]] + 8;
        slot[0] = a1[6];
        slot[1] = 4;
        fn_0238E610(a1);
        return slot;
    }
}

unsigned short *fn_02390194(unsigned short *a1, void *a2, short a3, short a4)
{
    unsigned short *v7;
    a1[0] = 0;
    a1[1] = 0;
    a1[2] = 0;
    a1[3] = 0;
    a1[4] = 0;
    a1[5] = 0;
    a1[6] = 6;
    a1[7] = 5;
    fn_02382C98(a2, a1 + 8, 6);
    a1[11] = a3;
    a1[12] = a4;
    v7 = a1 + a1[7] + 8;
    *v7 = a1[6];
    v7[1] = 3;
    fn_0238E610(a1);
    return v7;
}

unsigned short *fn_023900C0(unsigned short *a1, short a2, void *a3, short a4,
                   unsigned short a5, unsigned short a6, unsigned short a7,
                   unsigned short a8, unsigned short a9, void *a10)
{
    unsigned short *v14;
    a1[0] = 0;
    a1[1] = 0;
    a1[2] = 0;
    a1[3] = 0;
    a1[4] = 0;
    a1[5] = 0;
    a1[6] = 9;
    a1[7] = fn_0238D594(a9 + 1, 2) + 0x17;
    a1[8] = a2;
    fn_02382C98(a3, a1 + 9, 0x20);
    a1[25] = a4;
    a1[26] = a5;
    a1[27] = a6;
    a1[28] = a7;
    a1[29] = a8;
    a1[30] = a9;
    fn_02382C98(a10, a1 + 31, a9);
    v14 = a1 + a1[7] + 8;
    *v14 = a1[6];
    v14[1] = 1;
    fn_0238E610(a1);
    return v14;
}

unsigned short *fn_02390034(unsigned short *a1, short a2, short a3, short a4, void *a5)
{
    unsigned short *v6;
    a1[0] = 0;
    a1[1] = 0;
    a1[2] = 0;
    a1[3] = 0;
    a1[4] = 0;
    a1[5] = 0;
    a1[6] = 0xA;
    a1[7] = 0xC;
    a1[8] = 0;
    a1[9] = a2;
    a1[10] = a3;
    a1[11] = a4;
    fn_02382C98(a5, a1 + 12, 0x10);
    v6 = a1 + a1[7] + 8;
    *v6 = a1[6];
    v6[1] = 0x12;
    fn_0238E610(a1);
    return v6;
}

unsigned short *fn_0238FF7C(unsigned short *a1, short *a2)
{
    unsigned short *v4;
    a1[0] = 0;
    a1[1] = 0;
    a1[2] = 0;
    a1[3] = 0;
    a1[4] = 0;
    a1[5] = 0;
    a1[6] = 0x100;
    a1[7] = 0x18;
    fn_02382C98(a2, a1 + 8, 0x30);
    a2[1] = 0;
    a2[2] = 0;
    a2[4] = 0;
    a2[5] = 0;
    a2[6] = 0;
    a2[8] = 0;
    a2[9] = 0;
    a2[10] = 0;
    a2[11] = 0;
    a2[18] = 0;
    a2[19] = 0;
    a2[20] = 0;
    a2[21] = 0;
    v4 = a1 + a1[7] + 8;
    *v4 = a1[6];
    v4[1] = 2;
    fn_0238E610(a1);
    return v4;
}

unsigned short *fn_0238FF10(unsigned short *a1, short a2, short a3, int a4)
{
    unsigned short *v4;
    a1[0] = 0;
    a1[1] = 0;
    a1[2] = 0;
    a1[3] = 0;
    a1[4] = 0;
    a1[5] = 0;
    a1[6] = 0x101;
    a1[7] = 4;
    a1[8] = a2;
    a1[9] = a3;
    *(int *)(a1 + 10) = a4;
    v4 = a1 + a1[7] + 8;
    *v4 = a1[6];
    v4[1] = 1;
    fn_0238E610(a1);
    return v4;
}

unsigned short *fn_0238FE74(unsigned short *a1, short a2, short a3, short a4,
                   unsigned short a5, unsigned short a6, unsigned short a7,
                   unsigned short a8, unsigned short a9, int a10)
{
    unsigned short *v10;
    a1[0] = 0;
    a1[1] = 0;
    a1[2] = 0;
    a1[3] = 0;
    a1[4] = 0;
    a1[5] = 0;
    a1[6] = 0x102;
    a1[7] = 0xA;
    a1[8] = a2;
    a1[9] = a3;
    a1[10] = a4;
    a1[11] = a5;
    a1[12] = a6;
    a1[13] = a7;
    a1[14] = a8;
    a1[15] = a9;
    *(int *)(a1 + 16) = a10;
    v10 = a1 + a1[7] + 8;
    *v10 = a1[6];
    v10[1] = 1;
    fn_0238E610(a1);
    return v10;
}

unsigned short *fn_0238FE18(unsigned short *a1)
{
    unsigned short *v1;
    a1[0] = 0;
    a1[1] = 0;
    a1[2] = 0;
    a1[3] = 0;
    a1[4] = 0;
    a1[5] = 0;
    a1[6] = 0x200;
    a1[7] = 0x48;
    v1 = a1 + a1[7] + 8;
    *v1 = a1[6];
    v1[1] = 1;
    fn_0238E610(a1);
    return v1;
}

unsigned short *fn_0238FDBC(unsigned short *a1, short a2)
{
    unsigned short *v2;
    a1[0] = 0;
    a1[1] = 0;
    a1[2] = 0;
    a1[3] = 0;
    a1[4] = 0;
    a1[5] = 0;
    a1[6] = 0x204;
    a1[7] = 1;
    a1[8] = a2;
    v2 = a1 + a1[7] + 8;
    *v2 = a1[6];
    v2[1] = 1;
    fn_0238E610(a1);
    return v2;
}

unsigned short *fn_0238FD50(unsigned short *a1, short a2, short a3, short a4)
{
    unsigned short *v4;
    a1[0] = 0;
    a1[1] = 0;
    a1[2] = 0;
    a1[3] = 0;
    a1[4] = 0;
    a1[5] = 0;
    a1[6] = 0x211;
    a1[7] = 3;
    a1[8] = a2;
    a1[9] = a3;
    a1[10] = a4;
    v4 = a1 + a1[7] + 8;
    *v4 = a1[6];
    v4[1] = 1;
    fn_0238E610(a1);
    return v4;
}

unsigned short *fn_0238FCF0(unsigned short *a1, short a2)
{
    unsigned short *v2;
    a1[0] = 0;
    a1[1] = 0;
    a1[2] = 0;
    a1[3] = 0;
    a1[4] = 0;
    a1[5] = 0;
    a1[6] = 0x212;
    a1[7] = 1;
    a1[8] = a2;
    v2 = a1 + a1[7] + 8;
    *v2 = a1[6];
    v2[1] = 1;
    fn_0238E610(a1);
    return v2;
}

unsigned short *fn_0238FC90(unsigned short *a1, short a2)
{
    unsigned short *v2;
    a1[0] = 0;
    a1[1] = 0;
    a1[2] = 0;
    a1[3] = 0;
    a1[4] = 0;
    a1[5] = 0;
    a1[6] = 0x215;
    a1[7] = 1;
    a1[8] = a2;
    v2 = a1 + a1[7] + 8;
    *v2 = a1[6];
    v2[1] = 1;
    fn_0238E610(a1);
    return v2;
}

unsigned short *fn_0238FBFC(unsigned short *a1, short a2, void *a3)
{
    unsigned short *v6;
    fn_0238E688();
    a1[0] = 0;
    a1[1] = 0;
    a1[2] = 0;
    a1[3] = 0;
    a1[4] = 0;
    a1[5] = 0;
    a1[6] = 0x245;
    a1[7] = fn_0238D594(a2 + 1, 2) + 1;
    a1[8] = a2;
    fn_02382C98(a3, a1 + 9, a2);
    v6 = a1 + a1[7] + 8;
    *v6 = a1[6];
    v6[1] = 1;
    fn_0238E610(a1);
    return v6;
}

unsigned short *fn_0238FBE4(void *a1) {
    return fn_0238FA3C(a1, 0x281, 4);
}

unsigned short *fn_0238FBCC(void *a1) {
    return fn_0238FA3C(a1, 0x283, 3);
}

unsigned short *fn_0238FBB8(void *a1) {
    return fn_0238FA3C(a1, 0x284, 2);
}

unsigned short *fn_0238FBA0(void *a1) {
    return fn_0238FA3C(a1, 0x301, 1);
}

unsigned short *fn_0238FB88(void *a1) {
    return fn_0238FA3C(a1, 0x302, 1);
}

unsigned short *fn_0238FB70(void *a1) {
    return fn_0238FA3C(a1, 0x303, 1);
}

unsigned short *fn_0238FB5C(void *a1) {
    return fn_0238FA3C(a1, 0x304, 1);
}

unsigned short *fn_0238FB44(void *a1) {
    return fn_0238FA3C(a1, 0x305, 1);
}

unsigned short *fn_0238FB2C(void *a1) {
    return fn_0238FA3C(a1, 0x306, 9);
}

unsigned short *fn_0238FB14(void *a1) {
    return fn_0238FA3C(a1, 0x307, 0x5C);
}

unsigned short *fn_0238FB00(void *a1) {
    return fn_0238FA3C(a1, 0x308, 2);
}

unsigned short *fn_0238FA8C(unsigned short *a1, unsigned short a2, unsigned short a3,
                            unsigned short a4, unsigned short a5) {
    unsigned short zero;

    zero = 0;
    a1[0] = zero;
    a1[1] = zero;
    a1[2] = zero;
    a1[3] = zero;
    a1[4] = zero;
    a1[5] = zero;
    a1[6] = 0x309;
    a1[7] = 4;
    a1[8] = a2;
    a1[9] = a3;
    a1[10] = a4;
    a1[11] = a5;
    {
        unsigned short *slot = &a1[a1[7]] + 8;
        slot[0] = a1[6];
        slot[1] = 1;
        fn_0238E610(a1);
        return slot;
    }
}

unsigned short *fn_0238FA3C(unsigned short *a1, unsigned short a2, unsigned short a3) {
    unsigned short zero;

    zero = 0;
    a1[0] = zero;
    a1[1] = zero;
    a1[2] = zero;
    a1[3] = zero;
    a1[4] = zero;
    a1[5] = zero;
    a1[6] = a2;
    a1[7] = zero;
    {
        unsigned short *slot = &a1[a1[7]] + 8;
        slot[0] = a1[6];
        slot[1] = a3;
        fn_0238E610(a1);
        return slot;
    }
}
