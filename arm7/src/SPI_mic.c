/* ARM7 microphone driver C core: sampling timer handler, PXI command execution,
 * command analysis/init, and the 8/12-bit sampling primitives. The interrupt
 * dispatcher and multiple-interrupt helpers remain in SPI_mic_interrupt.c:
 * retail stores that asm row between these C rows and the interrupt-helper C
 * rows, a layout one mwccarm object cannot represent. */

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct MicWork {
    unsigned int unk00[8];
    unsigned int state;
    unsigned short control;
    unsigned short flags;
    unsigned short *buffer;
    unsigned int offset;
    unsigned int size;
    unsigned int unk34;
    unsigned short sample12;
    unsigned short sample8;
} MicWork;

static MicWork micWork;
#define word_380986C micWork
extern int fn_023882B0(int a1, int a2, int a3, ...);
extern int fn_023883FC(int a1, int a2);
extern int fn_02388CD8(int a1);
extern int fn_02388288(void);
extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int irq);
extern int fn_023883E0(int module);
extern void fn_023883C8(int module);
extern void fn_02388384(int module);
extern int OS_EnableIrqMask(int a1);
extern unsigned fn_0238BD5C(unsigned a1, int a2);
extern void *fn_0238BCF0(int a1);
extern void *fn_0238BCA4(int a1);

void fn_0238B1D4(void);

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
    ((int *)&word_380986C)[8] = i;
    zero = i;
    do {
        ((unsigned short *)&word_380986C)[i] = (short)zero;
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
            ((unsigned short *)&word_380986C)[v1] = z;
        while (++v1 < 16);
    }
    ((unsigned short *)&word_380986C)[(a1 & 0xF0000) >> 16] = (unsigned short)a1;
    if ((a1 & 0x1000000) == 0)
        return;
    v4 = ((unsigned short *)&word_380986C)[0];
    v5 = ((unsigned)(v4 & 0xFF00) << 8) >> 16;
    switch (v5) {
    case 64:
        if (fn_023882B0(2, v5, 1, v4 & 0xFF) != 0)
            return;
        fn_023883FC(v5, 4);
        return;
        break;
    case 65:
        if (((int *)&word_380986C)[8] != 0) {
            fn_023883FC(v5, 3);
            return;
        }
        ((unsigned short *)&word_380986C)[18] = v4 & 0xFF;
        {
            unsigned v7 = ((unsigned)((unsigned short *)&word_380986C)[1] << 16) | (unsigned)((unsigned short *)&word_380986C)[2];
            unsigned v8;
            unsigned v9;
            if (v7 < 0x2000000 || v7 >= 0x2400000) {
                fn_023883FC(v5, 2);
                return;
            }
            ((int *)&word_380986C)[10] = (int)v7;
            v8 = ((unsigned)((unsigned short *)&word_380986C)[3] << 16) | (unsigned)((unsigned short *)&word_380986C)[4];
            if (v7 + v8 > 0x2400000) {
                fn_023883FC(v5, 2);
                return;
            }
            ((int *)&word_380986C)[12] = (int)v8;
            v9 = ((unsigned)((unsigned short *)&word_380986C)[5] << 16) | (unsigned)((unsigned short *)&word_380986C)[6];
            if (v9 < 0x10000) {
                ((unsigned short *)&word_380986C)[27] = 0;
                ((unsigned short *)&word_380986C)[26] = (unsigned short)(0x10000 - v9);
            } else if (v9 < 0x400000) {
                ((unsigned short *)&word_380986C)[27] = 1;
                ((unsigned short *)&word_380986C)[26] = (unsigned short)(0x10000 - (v9 >> 6));
            } else if (v9 < 0x1000000) {
                ((unsigned short *)&word_380986C)[27] = 2;
                ((unsigned short *)&word_380986C)[26] = (unsigned short)(0x10000 - (v9 >> 8));
            } else if (v9 < 0x4000000) {
                ((unsigned short *)&word_380986C)[27] = 3;
                ((unsigned short *)&word_380986C)[26] = (unsigned short)(0x10000 - (v9 >> 10));
            } else {
                fn_023883FC(v5, 2);
                return;
            }
            ((int *)&word_380986C)[11] = 0;
            ((unsigned short *)&word_380986C)[19] = ((unsigned short *)&word_380986C)[18] & 3;
            if (fn_023882B0(2, v5, 0) != 0) {
                ((int *)&word_380986C)[8] = 1;
                return;
            }
            fn_023883FC(v5, 4);
            return;
        }
        break;
    case 66:
        if (((int *)&word_380986C)[8] != 2) {
            fn_023883FC(v5, 3);
            return;
        }
        if (fn_023882B0(2, v5, 0) == 0) {
            fn_023883FC(v5, 4);
            return;
        }
        ((int *)&word_380986C)[8] = 3;
        *(volatile unsigned short *)0x400010E &= ~0x80;
        return;
    default:
        fn_023883FC(v5, 1);
    }
}

/* 0x0238B3E8 */
void fn_0238B3E8(int *a1) {
    switch (a1[1]) {
    case 0x40: {
        int v3 = OS_DisableInterrupts();
        if (fn_023883E0(2) == 0) {
            OS_RestoreInterrupts(v3);
            fn_023883FC((unsigned short)a1[1], 4);
            return;
        } else {
            int v4;
            fn_023883C8(2);
            OS_RestoreInterrupts(v3);
            if ((a1[2] & 1) == 1) {
                v4 = fn_0238B900();
                if ((a1[2] & 2) != 0)
                    v4 = (unsigned short)(v4 ^ 0x8000);
                *(unsigned short *)0x27FFF94 = (unsigned short)v4;
                *(unsigned *)0x27FFF90 = 0x27FFF94;
            } else {
                int v6;
                v6 = (int)fn_0238BA10();
                if ((a1[2] & 2) != 0)
                    v6 = (unsigned short)(v6 ^ 0x80);
                *(unsigned short *)0x27FFF94 = (unsigned short)v6;
                *(unsigned *)0x27FFF90 = 0x27FFF94;
            }
            fn_023883FC((unsigned short)a1[1], 0);
            fn_02388384(2);
            return;
        }
    }
    case 0x41:
        if (((int *)&word_380986C)[8] == 1) {
            int v9;
            ((unsigned short *)&word_380986C)[29] = 0;
            ((unsigned short *)&word_380986C)[28] = 0;
            v9 = OS_DisableInterrupts();
            OS_EnableIrqMask(64);
            fn_0238BCF0((int)fn_0238BD5C(64, (int)fn_0238B1D4));
            OS_RestoreInterrupts(v9);
            *(volatile unsigned short *)0x400010C = ((unsigned short *)&word_380986C)[26];
            *(volatile unsigned short *)0x400010E = ((unsigned short *)&word_380986C)[27] | 0xC0;
            fn_023883FC((unsigned short)a1[1], 0);
            ((int *)&word_380986C)[8] = 2;
            break;
        } else {
            fn_023883FC((unsigned short)a1[1], 3);
            return;
        }
    case 0x42: {
        int w8 = ((int *)&word_380986C)[8];
        if ((unsigned)(w8 - 3) <= 1) {
            int v12;
            *(volatile unsigned short *)0x400010E &= ~0x80;
            v12 = OS_DisableInterrupts();
            fn_0238BCA4((int)fn_0238BD5C(64, 0));
            OS_RestoreInterrupts(v12);
            if (((int *)&word_380986C)[8] == 3)
                fn_023883FC(0x42, 0);
            else
                fn_023883FC(0x51, 0);
            ((int *)&word_380986C)[8] = 0;
            break;
        } else {
            if (w8 == 3)
                fn_023883FC(0x42, 3);
            else
                fn_023883FC(0x51, 3);
            return;
        }
    }
    default:
        break;
    }
}

/* 0x0238B1D4 */
void fn_0238B1D4(void) {
    if (!fn_02388288()) {
        int irq = OS_DisableInterrupts();
        if (!fn_023883E0(2)) {
            OS_RestoreInterrupts(irq);
        } else {
            fn_023883C8(2);
            OS_RestoreInterrupts(irq);
            if ((word_380986C.flags & 1) == 1) {
                word_380986C.sample12 = fn_0238B900();
                if (word_380986C.flags & 2) {
                    word_380986C.sample12 ^= 0x8000;
                }
            } else {
                word_380986C.sample8 = fn_0238BA10();
                if (word_380986C.flags & 2) {
                    word_380986C.sample8 ^= 0x80;
                }
            }
            fn_02388384(2);
        }
    }

    if ((word_380986C.flags & 1) == 1) {
        *(u16 *)((char *)word_380986C.buffer + (word_380986C.offset & ~1)) = word_380986C.sample12;
        word_380986C.offset += 2;
        *(volatile u16 *)0x027fff94 = word_380986C.sample12;
        *(volatile u32 *)0x027fff90 = (u32)word_380986C.buffer + word_380986C.offset;
    } else {
        if ((word_380986C.offset & 1) == 0) {
            word_380986C.sample12 = word_380986C.sample8 & 0xff;
        } else {
            word_380986C.sample12 |= (word_380986C.sample8 << 8) & 0xff00;
            *(u16 *)((char *)word_380986C.buffer + (word_380986C.offset & ~1)) = word_380986C.sample12;
            *(volatile u16 *)0x027fff94 = word_380986C.sample12;
            *(volatile u32 *)0x027fff90 = (u32)word_380986C.buffer + word_380986C.offset;
        }
        word_380986C.offset++;
    }

    if (word_380986C.offset >= word_380986C.size) {
        word_380986C.offset = 0;
        if ((word_380986C.control & 0x10) == 0x10) {
            fn_023883FC(0x51, 0);
        } else if (!fn_023882B0(2, 0x42, 0)) {
            fn_023883FC(0x51, 4);
        } else {
            word_380986C.state = 4;
            *(volatile u16 *)0x0400010e &= ~0x80;
        }
    }

    *(volatile u32 *)0x0380fff8 |= 0x40;
}
