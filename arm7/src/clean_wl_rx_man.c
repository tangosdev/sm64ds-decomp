/* Wireless RX management-frame handlers (wl_rx_man): probe request,
 * association/reassociation request and response, disassociation.  Genuine-C
 * consolidation candidate for storage 0x023A26E4..0x023A2F48.  The fn_* spellings
 * are temporary link names for sibling ARM7 rows whose wireless names have not
 * been enrolled yet. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef volatile unsigned short vu16;

#pragma force_active on


extern void fn_02382CB4(int val, void *dst, int n);
extern void fn_023A17C8(void *a1);
extern int fn_0239EA94(unsigned short *a1);
extern int fn_0239F778(int a1);
extern void fn_023954C4(unsigned short a1, unsigned short a2, char *a3, int a4);
extern void fn_02396B68(unsigned short a1);
extern void fn_0239E8C8(unsigned short a1);
extern void fn_023969D8(char *a1, short *a2);
extern short fn_0239AD50(short *a1);
extern void fn_0239A98C(int a1, int a2);
extern void fn_023969F4(int a1);
extern void fn_0239477C(int a1, int a2);
extern int fn_0239E91C(short *a1, int a2);
extern int fn_0239B488(short *a1, unsigned short a2);
extern int fn_0239EC48(int a1, int a2, int a3);
extern int fn_0239EDE0(int a1, int a2, unsigned short *a3);
extern int fn_0239F9AC(int a1);
extern int fn_0239F064(short *a1, int a2);
extern void fn_02396A98(void);

int RxDisAssFrame(unsigned short *a1) {
    int v2;
    char *v3;
    int result;
    int v5;

    v2 = a1[1];
    v3 = *(char **)0x0380FFF4;
    result = *(unsigned short *)(v3 + 0x300 + 0x14);
    switch (result) {
    case 1: {
        v5 = *(unsigned short *)(*(char **)(v3 + 736) + 28 * v2);
        if (v5 == 64) {
            fn_0239A98C((unsigned short)v2, 0x30);
            fn_0239B488((short *)((char *)a1 + 30), a1[22]);
            return fn_0239F9AC(v2);
        } else {
            if (v5 == 48)
                result = fn_0239F064((short *)((char *)a1 + 30), 7);
            else
                result = fn_0239E91C((short *)((char *)a1 + 30), 7);
            if (result != 0)
                return fn_0239F778(result);
        }
        break;
    }
    case 2:
    case 3: {
        result = (int)(v3 + 768);
        if (*(unsigned short *)(result + 16) == 64
            && a1[17] == *(unsigned short *)(result + 130)
            && a1[16] == *(unsigned short *)(result + 128)) {
            v5 = *(volatile unsigned short *)&a1[15];
            result = *(unsigned short *)(result + 126);
            if (v5 == result) {
                fn_023969F4(48);
                fn_02396A98();
                return fn_0239B488((short *)((char *)a1 + 30), a1[22]);
            }
        }
        break;
    }
    }
    return result;
}

int RxAssReqFrame(unsigned short *a1) {
    volatile int zero;
    int buf[10];
    unsigned short *v3;
    unsigned int v2;
    int v4;
    int v5;
    unsigned int v6;
    int v8;
    int result;

    v2 = a1[3];
    v3 = a1 + 22;
    if (v2 > 4) {
        result = *(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0x14);
        if (result == 1) {
            v4 = a1[1];
            if (v4 != 0) {
                v5 = 28 * v4;
                v6 = *(unsigned short *)(*(char **)(*(char **)0x0380FFF4 + 736) + v5);
                if (v6 >= 0x30)
                    goto big;
            }
            result = fn_0239E91C((short *)(a1 + 15), 6);
            if (result != 0)
                result = fn_0239F778(result);
            return result;
        big:
            if (v6 == 64) {
                fn_0239A98C(v4, 0x30);
                fn_0239B488((short *)(a1 + 15), 1);
            }
            zero = 0;
            fn_02382CB4(zero, buf, 40);
            buf[0] = (int)(v3 + 2);
            ((unsigned short *)buf)[4] = (unsigned short)(v2 - 4);
            fn_023A17C8(buf);
            result = *v3;
            if ((result & 0xFFC2) != 0
                || (((unsigned int)(result << 31) >> 31) == 0)
                || (*(unsigned short *)(*(char **)0x0380FFF4 + 0x200 + 0xF8) == 0
                    && (((unsigned int)result << 27) >> 31) == 1)
                || (*(unsigned short *)(*(char **)0x0380FFF4 + 0x200 + 0xF8) != 0
                    && (((unsigned int)*(volatile unsigned short *)v3 << 27) >> 31) == 0)
                || ((((unsigned int)*(unsigned short *)(*(char **)0x0380FFF4 + 0x200 + 0xFE) << 29) >> 31) == 1
                    && (((unsigned int)*(volatile unsigned short *)v3 << 26) >> 31) == 0)) {
                v8 = 10;
            } else {
                *(unsigned short *)(*(char **)(*(char **)0x0380FFF4 + 736) + v5 + 12) = (unsigned short)result;
                if ((((unsigned short *)buf)[5] & 1) == 0) {
                    v8 = 1;
                } else if ((((unsigned short *)buf)[5] & 4) == 0) {
                    v8 = 18;
                } else {
                    *(unsigned short *)(*(char **)(*(char **)0x0380FFF4 + 736) + v5 + 16) = ((unsigned short *)buf)[11];
                    v8 = 0;
                }
            }
            result = fn_0239EDE0(v4, v8, (unsigned short *)buf[6]);
            if (result != 0)
                result = fn_0239F778(result);
        }
    }
    return result;
}

void RxAssResFrame(unsigned short *a1, int a2, int a3, int a4) {
    unsigned short *v5;
    char *v6;
    int v7;
    unsigned short *v8;
    short v11;

    v5 = a1 + 22;
    v6 = *(char **)0x0380FFF4;
    v7 = *(unsigned short *)(v6 + 0x300 + 0x14);
    switch (v7) {
    case 2:
    case 3:
        if (*(unsigned short *)(v6 + 0x300 + 0xBC) == 81) {
        v8 = *(unsigned short **)(v6 + 980);
        if (v8[10] == a1[17] && v8[9] == a1[16]) {
            unsigned short t1;
            unsigned short t0;
            if ((t1 = v8[8], t0 = a1[15], t1 == t0)) {
            fn_023954C4(t0, t1, (char *)v8, a4);
            if (v5[1] == 0) {
                fn_02396B68(v5[2] & 0xFFF);
                fn_0239E8C8(*(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0x66));
                fn_023969D8(*(char **)0x0380FFF4 + 894, (short *)(a1 + 15));
                v11 = fn_0239AD50((short *)(a1 + 15));
                *(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0x84) = v11;
                fn_0239A98C(*(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0x84), 0x40);
            }
            if (v5[1] == 0) {
                *(unsigned short *)(*(char **)(*(char **)0x0380FFF4 + 984) + 4) = 0;
                *(unsigned short *)(*(char **)(*(char **)0x0380FFF4 + 984) + 6) = 0;
                fn_023969F4(64);
            } else {
                *(unsigned short *)(*(char **)(*(char **)0x0380FFF4 + 984) + 4) = 12;
                *(unsigned short *)(*(char **)(*(char **)0x0380FFF4 + 984) + 6) = v5[1];
            }
            *(unsigned short *)(*(char **)(*(char **)0x0380FFF4 + 984) + 8) = *(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0x66);
            *(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0xBC) = 83;
            fn_0239477C(2, 3);
            }
        }
        }
        break;
    }
}

int RxReAssReqFrame(unsigned short *a1) {
    volatile int zero;
    int buf[10];
    unsigned short *v3;
    unsigned int v2;
    int v4;
    int v5;
    unsigned int v6;
    int v7;
    int v8;
    int result;

    v2 = a1[3];
    v3 = a1 + 22;
    if (v2 > 10) {
        result = *(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0x14);
        if (result == 1) {
            v4 = a1[1];
            v5 = 28 * v4;
            v6 = *(unsigned short *)(*(char **)(*(char **)0x0380FFF4 + 736) + 28 * v4);
            if (v6 < 0x30) {
                result = fn_0239E91C((short *)(a1 + 15), 6);
                if (result != 0)
                    result = fn_0239F778(result);
            } else {
                if (v6 == 64) {
                    fn_0239A98C(v4, 0x30);
                    fn_0239B488((short *)(a1 + 15), 1);
                }
                zero = 0;
                fn_02382CB4(zero, buf, 40);
                buf[0] = (int)(v3 + 5);
                ((unsigned short *)buf)[4] = (unsigned short)(v2 - 10);
                ((unsigned short *)buf)[6] = 2048;
                fn_023A17C8(buf);
                v7 = *v3;
                if ((v7 & 0xFFC2) != 0
                    || (*(unsigned short *)(*(char **)0x0380FFF4 + 0x200 + 0xF8) == 0
                        && (((unsigned int)v7 << 27) >> 31) == 1)
                    || (*(unsigned short *)(*(char **)0x0380FFF4 + 0x200 + 0xF8) != 0
                        && ((((unsigned int)*(volatile unsigned short *)v3 << 27) >> 31) == 0))) {
                    v8 = 10;
                } else {
                    *(unsigned short *)(*(char **)(*(char **)0x0380FFF4 + 736) + v5 + 12) = (unsigned short)v7;
                    if ((((unsigned short *)buf)[5] & 1) == 0) {
                        v8 = 1;
                    } else if ((((unsigned short *)buf)[5] & 4) == 0) {
                        v8 = 18;
                    } else {
                        *(unsigned short *)(*(char **)(*(char **)0x0380FFF4 + 736) + v5 + 16) = ((unsigned short *)buf)[11];
                        v8 = 0;
                    }
                }
                result = fn_0239EC48(v4, v8, buf[6]);
                if (result != 0)
                    result = fn_0239F778(result);
            }
        }
    }
    return result;
}

void RxReAssResFrame(unsigned short *a1, int a2, int a3, int a4) {
    unsigned short *v5;
    char *v6;
    int v7;
    unsigned short *v8;
    short v11;

    v5 = a1 + 22;
    v6 = *(char **)0x0380FFF4;
    v7 = *(unsigned short *)(v6 + 0x300 + 0x14);
    switch (v7) {
    case 2:
    case 3:
        if (*(unsigned short *)(v6 + 0x300 + 0xBC) == 97) {
        v8 = *(unsigned short **)(v6 + 980);
        if (v8[10] == a1[17] && v8[9] == a1[16]) {
            unsigned short t1;
            unsigned short t0;
            if ((t1 = v8[8], t0 = a1[15], t1 == t0)) {
            fn_023954C4(t0, t1, (char *)v8, a4);
            if (v5[1] == 0) {
                fn_02396B68(v5[2] & 0xFFF);
                fn_0239E8C8(*(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0x66));
                fn_023969D8(*(char **)0x0380FFF4 + 894, (short *)(a1 + 15));
                v11 = fn_0239AD50((short *)(a1 + 15));
                *(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0x84) = v11;
                fn_0239A98C(*(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0x84), 0x40);
                fn_0239A98C(*(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0x84), 0x40);
                fn_023969F4(64);
            }
            if (v5[1] == 0) {
                *(unsigned short *)(*(char **)(*(char **)0x0380FFF4 + 984) + 4) = 0;
                *(unsigned short *)(*(char **)(*(char **)0x0380FFF4 + 984) + 6) = 0;
                fn_023969F4(64);
            } else {
                *(unsigned short *)(*(char **)(*(char **)0x0380FFF4 + 984) + 4) = 12;
                *(unsigned short *)(*(char **)(*(char **)0x0380FFF4 + 984) + 6) = v5[1];
            }
            *(unsigned short *)(*(char **)(*(char **)0x0380FFF4 + 984) + 8) = *(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0x66);
            *(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0xBC) = 99;
            fn_0239477C(2, 4);
            }
        }
        }
        break;
    }
}

int RxProbeReqFrame(unsigned short *a1) {
    volatile int zero;
    int buf[10];
    int result;

    if ((a1[18] & 1) != 0 || (result = (a1[4] & 0x8000)) != 0) {
        zero = 0;
        fn_02382CB4(zero, buf, 40);
        buf[0] = (int)(a1 + 22);
        ((unsigned short *)buf)[4] = a1[3];
        if ((((unsigned int)*(unsigned short *)(*(char **)0x0380FFF4 + 0x200 + 0xFE) << 30) >> 31) == 0)
            ((unsigned short *)buf)[6] = 2048;
        fn_023A17C8(buf);
        result = ((unsigned short *)buf)[5] & 1;
        if (result == 1) {
            result = fn_0239EA94(a1 + 15);
            if (result != 0)
                result = fn_0239F778(result);
        }
    }
    return result;
}
