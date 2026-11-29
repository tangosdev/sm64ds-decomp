/* ARM7 microphone control and PXI command handling. */

extern int fn_023882B0(int a1, int a2, int a3, ...);
extern int fn_023883FC(int a1, int a2);
extern int fn_02388CD8(int a1);
extern unsigned short word_380986C[];

unsigned fn_0238BA10(void) {
    volatile unsigned short *rC0 = (volatile unsigned short *)0x40001C0;
    volatile unsigned short *rC2 = (volatile unsigned short *)0x40001C2;
    int one = 1;
    int one2;
    int v4;
    while ((*rC0 & 0x80) != 0)
        fn_02388CD8(one);
    *rC0 = 0x8A01;
    *rC2 = 0xEC;
    one = 1;
    while ((*rC0 & 0x80) != 0)
        fn_02388CD8(one);
    *rC2 = 0;
    one = 1;
    while ((*rC0 & 0x80) != 0)
        fn_02388CD8(one);
    v4 = (int)(((unsigned)((unsigned short)(*rC2 & 0xFF)) << 24) >> 16);
    *rC0 = 0x8201;
    *rC2 = 0;
    one2 = 1;
    while ((*rC0 & 0x80) != 0)
        fn_02388CD8(one2);
    return (unsigned)((unsigned)((v4 | (unsigned short)(*rC2 & 0xFF)) & 0x7F80) << 9 >> 16);
}

int fn_0238B900(void) {
    volatile unsigned short *rC0 = (volatile unsigned short *)0x40001C0;
    volatile unsigned short *rC2 = (volatile unsigned short *)0x40001C2;
    int one = 1;
    int one2;
    int v4;
    while ((*rC0 & 0x80) != 0)
        fn_02388CD8(one);
    *rC0 = 0x8A01;
    *rC2 = 0xE4;
    one = 1;
    while ((*rC0 & 0x80) != 0)
        fn_02388CD8(one);
    *rC2 = 0;
    one = 1;
    while ((*rC0 & 0x80) != 0)
        fn_02388CD8(one);
    v4 = (int)(((unsigned)((unsigned short)(*rC2 & 0xFF)) << 24) >> 16);
    *rC0 = 0x8201;
    *rC2 = 0;
    one2 = 1;
    while ((*rC0 & 0x80) != 0)
        fn_02388CD8(one2);
    return (unsigned short)(2 * ((v4 | (unsigned short)(*rC2 & 0xFF)) & 0x7FF8));
}

int fn_0238B8C0(void) {
    int i;
    int zero;
    volatile unsigned short *reg;
    int result;

    i = 0;
    ((int *)word_380986C)[8] = i;
    zero = i;
    do {
        word_380986C[i] = (short)zero;
        i = i + 1;
    } while (i < 16);
    reg = (volatile unsigned short *)0x400010E;
    result = *reg & ~0x80;
    *reg = (unsigned short)result;
    return result;
}

void fn_0238B644(unsigned a1) {
    int v1;
    unsigned short v4;
    unsigned v5;
    if ((a1 & 0x2000000) != 0) {
        int z;
        v1 = 0;
        z = v1;
        do
            word_380986C[v1] = z;
        while (++v1 < 16);
    }
    word_380986C[(a1 & 0xF0000) >> 16] = (unsigned short)a1;
    if ((a1 & 0x1000000) == 0)
        return;
    v4 = word_380986C[0];
    v5 = ((unsigned)(v4 & 0xFF00) << 8) >> 16;
    switch (v5) {
    case 64:
        if (fn_023882B0(2, v5, 1, v4 & 0xFF) != 0)
            return;
        fn_023883FC(v5, 4);
        return;
        break;
    case 65:
        if (((int *)word_380986C)[8] != 0) {
            fn_023883FC(v5, 3);
            return;
        }
        word_380986C[18] = v4 & 0xFF;
        {
            unsigned v7 = ((unsigned)word_380986C[1] << 16) | (unsigned)word_380986C[2];
            unsigned v8;
            unsigned v9;
            if (v7 < 0x2000000 || v7 >= 0x2400000) {
                fn_023883FC(v5, 2);
                return;
            }
            ((int *)word_380986C)[10] = (int)v7;
            v8 = ((unsigned)word_380986C[3] << 16) | (unsigned)word_380986C[4];
            if (v7 + v8 > 0x2400000) {
                fn_023883FC(v5, 2);
                return;
            }
            ((int *)word_380986C)[12] = (int)v8;
            v9 = ((unsigned)word_380986C[5] << 16) | (unsigned)word_380986C[6];
            if (v9 < 0x10000) {
                word_380986C[27] = 0;
                word_380986C[26] = (unsigned short)(0x10000 - v9);
            } else if (v9 < 0x400000) {
                word_380986C[27] = 1;
                word_380986C[26] = (unsigned short)(0x10000 - (v9 >> 6));
            } else if (v9 < 0x1000000) {
                word_380986C[27] = 2;
                word_380986C[26] = (unsigned short)(0x10000 - (v9 >> 8));
            } else if (v9 < 0x4000000) {
                word_380986C[27] = 3;
                word_380986C[26] = (unsigned short)(0x10000 - (v9 >> 10));
            } else {
                fn_023883FC(v5, 2);
                return;
            }
            ((int *)word_380986C)[11] = 0;
            word_380986C[19] = word_380986C[18] & 3;
            if (fn_023882B0(2, v5, 0) != 0) {
                ((int *)word_380986C)[8] = 1;
                return;
            }
            fn_023883FC(v5, 4);
            return;
        }
        break;
    case 66:
        if (((int *)word_380986C)[8] != 2) {
            fn_023883FC(v5, 3);
            return;
        }
        if (fn_023882B0(2, v5, 0) == 0) {
            fn_023883FC(v5, 4);
            return;
        }
        ((int *)word_380986C)[8] = 3;
        *(volatile unsigned short *)0x400010E &= ~0x80;
        return;
    default:
        fn_023883FC(v5, 1);
    }
}
