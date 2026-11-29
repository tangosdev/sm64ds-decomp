/* ARM7 SPI power-management translation unit: command processing, register access,
 * utility switching and sleep. fn_02389D40 remains a separate asm-primitive row;
 * mwccarm emits mixed asm before C, so it cannot be grouped at its ROM position.
 * Definitions are in reverse storage order, matching mwccarm's .text emission. */

extern int fn_02382AC4(void);
extern int fn_02382AD8(int a1);
extern int fn_023883E0(int a1);
extern int fn_023883C8(int a1);
extern int fn_023883FC(int a1, int a2);
extern int fn_02388384(int a1);
extern int fn_02383024(int a1, int a2, int a3);
extern void fn_02388CD8(int a1);
extern int fn_02382B38(void);
extern int fn_02380884(int a1);
extern void fn_023808C0(int a1);
extern void fn_02383210(int a1);
extern void fn_0238322C(int a1, int a2);
extern void fn_02383374(void);
extern void fn_023808F8(int a1);
extern void fn_023833CC(void);

extern int unk_38094E4;
extern unsigned short unk_38094E8[];
extern unsigned short unk_38094E0;
extern unsigned short unk_38094DC;
extern int dword_3805E84;

extern int fn_02389D60(int a1);
extern void fn_02389D40(void);

int fn_02389BA0(void);
int *fn_02389A6C(int a1);
int *fn_02389A04(int a1);
volatile unsigned short *fn_023899E8(int a1);
volatile unsigned short *fn_02389958(int a1, int a2);
int fn_02389898(int a1);
int fn_02389874(int a1);
int fn_02389848(int a1);
int fn_02389818(int a1);
int fn_023897EC(int a1, int a2, int a3);
unsigned short *fn_023897B0(void);
void fn_023895DC(int a1);
int fn_02389454(int *a1);

int fn_02389BA0(void) {
    int v2;
    int v3;
    int v4;
    unsigned short v0;
    unsigned short v1;
    v1 = *(volatile unsigned short *)0x4000208;
    *(volatile unsigned short *)0x4000208 = 0;
    v2 = fn_02382AC4();
    v3 = fn_02380884(0x1FFFFFF);
    v4 = fn_02389898(0);
    fn_02389D60(2);
    fn_02389A04(2);
    fn_02389A04(2);
    fn_023833CC();
    fn_02389848(1);
    if ((unk_38094E0 & 1) != 0) {
        *(volatile unsigned short *)0x4000132 = unk_38094DC | 0x4000;
        fn_023808C0(0x1000);
    }
    if ((unk_38094E0 & 4) != 0)
        fn_023808C0(0x400000);
    if ((unk_38094E0 & 2) != 0) {
        v0 = *(volatile unsigned short *)0x4000134;
        fn_02383210(0x8000);
        fn_0238322C(64, 64);
        fn_0238322C(256, 256);
        fn_023808C0(0x80);
    }
    if ((unk_38094E0 & 8) != 0)
        fn_023808C0(0x100000);
    if ((unk_38094E0 & 0x10) != 0)
        fn_023808C0(0x2000);
    fn_02382AD8(v2);
    (void)*(volatile unsigned short *)0x4000208;
    *(volatile unsigned short *)0x4000208 = 1;
    fn_02389D40();
    fn_02389958(0, v4);
    *(volatile unsigned short *)0x4000134 = v0;
    fn_02389874(1);
    fn_02383374();
    ((int *)unk_38094E8)[8] = 0;
    fn_023897EC(98, 0, 0);
    fn_02382AC4();
    fn_023808F8(v3);
    fn_02382AD8(v2);
    {
        int result = *(volatile unsigned short *)0x4000208;
        *(volatile unsigned short *)0x4000208 = v1;
        return result;
    }
}

int *fn_02389A6C(int a1) {
    int *result;
    switch ((unsigned int)a1) {
    case 1:
        fn_02389D60(1);
        result = fn_02389A04(1);
        break;
    case 2:
        fn_02389D60(3);
        result = fn_02389A04(3);
        break;
    case 3:
        fn_02389D60(2);
        result = fn_02389A04(2);
        break;
    case 4:
        result = (int *)fn_02389874(4);
        break;
    case 5:
        result = (int *)fn_02389848(4);
        break;
    case 6:
        result = (int *)fn_02389874(8);
        break;
    case 7:
        result = (int *)fn_02389848(8);
        break;
    case 8:
        result = (int *)fn_02389874(12);
        break;
    case 9:
        result = (int *)fn_02389848(12);
        break;
    case 10:
        result = (int *)fn_02389874(1);
        break;
    case 11:
        result = (int *)fn_02389848(1);
        break;
    case 12:
        result = (int *)fn_02389874(2);
        break;
    case 13:
        result = (int *)fn_02389848(2);
        break;
    case 15:
        result = (int *)fn_02389848(64);
        break;
    case 14:
        fn_023833CC();
        fn_02389848(1);
        result = (int *)fn_02389874(64);
        break;
    default:
        result = (int *)a1;
        break;
    }
    return result;
}

int *fn_02389A04(int a1) {
    int save = a1;
    switch (save) {
    case 1:
        fn_02389848(16);
        break;
    case 3:
        fn_02389874(48);
        break;
    case 2:
        fn_02389848(32);
        fn_02389874(16);
        break;
    default:
        fn_02382B38();
        break;
    }
    {
        int *r = &dword_3805E84;
        *r = save;
        return r;
    }
}

volatile unsigned short *fn_023899E8(int a1) {
    volatile unsigned short *r0 = (volatile unsigned short *)0x40001C0;
    *r0 = 0x8002 | (a1 << 11);
    return r0;
}

volatile unsigned short *fn_02389958(int a1, int a2) {
    int s1 = a1;
    int s2 = a2;
    volatile unsigned short *dp = (volatile unsigned short *)0x40001C2;
    {
        volatile unsigned short *p = (volatile unsigned short *)0x40001C0;
        int one = 1;
        while ((*p & 0x80) != 0)
            fn_02388CD8(one);
    }
    fn_023899E8(1);
    {
        unsigned char t = s1;
        *dp = t & 0xFF;
    }
    {
        volatile unsigned short *p = (volatile unsigned short *)0x40001C0;
        int one = 1;
        while ((*p & 0x80) != 0)
            fn_02388CD8(one);
    }
    fn_023899E8(0);
    *dp = s2 & 0xFF;
    return dp;
}

int fn_02389898(int a1) {
    int save = a1;
    {
        volatile unsigned short *p = (volatile unsigned short *)0x40001C0;
        int one = 1;
        while ((*p & 0x80) != 0)
            fn_02388CD8(one);
    }
    fn_023899E8(1);
    {
        unsigned char t = save | 0x80;
        *(volatile unsigned short *)0x40001C2 = t & 0xFF;
    }
    {
        volatile unsigned short *p = (volatile unsigned short *)0x40001C0;
        int one = 1;
        while ((*p & 0x80) != 0)
            fn_02388CD8(one);
    }
    fn_023899E8(0);
    *(volatile unsigned short *)0x40001C2 = 0;
    {
        volatile unsigned short *p = (volatile unsigned short *)0x40001C0;
        int one = 1;
        while ((*p & 0x80) != 0)
            fn_02388CD8(one);
    }
    return (unsigned char)(unsigned short)(*(volatile unsigned short *)0x40001C2 & 0xFF);
}

int fn_02389874(int a1) {
    int save = a1;
    int idx = fn_02389898(0);
    idx |= save;
    return (int)fn_02389958(0, idx);
}

int fn_02389848(int a1) {
    int save = a1;
    int idx = fn_02389898(0);
    idx &= ~save;
    idx = (unsigned char)idx;
    return (int)fn_02389958(0, idx);
}

int fn_02389818(int a1) {
    int save = a1;
    int eight = 8;
    int zero = 0;
    int r;
    do {
        r = fn_02383024(eight, save, zero);
    } while (r != 0);
    return r;
}

int fn_023897EC(int a1, int a2, int a3) {
    int v1 = a3 & 0xFFFF;
    int v2 = (a1 & 0x3C00000) << 22;
    int v3 = (a2 & 0x3F0000) << 16;
    return fn_02389818(v1 | (v2 | v3));
}

unsigned short *fn_023897B0(void) {
    unk_38094E4 = 1;
    ((int *)unk_38094E8)[8] = 0;
    {
        int i = 0;
        do {
            unk_38094E8[i] = 0;
            i++;
        } while (i < 16);
    }
    return unk_38094E8;
}

void fn_023895DC(int a1) {
    if ((a1 & 0x2000000) != 0) {
        int i = 0;
        do {
            unk_38094E8[i] = 0;
            i++;
        } while (i < 16);
    }
    unk_38094E8[((unsigned)(a1 & 0xF0000)) >> 16] = (unsigned short)a1;
    if ((a1 & 0x1000000) == 0)
        return;
    {
        int v4 = unk_38094E8[0];
        unsigned int v5 = ((unsigned)(v4 & 0xFF00) << 8) >> 16;
        switch (v5) {
        case 0x60:
            fn_023883FC(0x60, 0);
            break;
        case 0x61:
            if (fn_023882B0(3, v5, 2, (unsigned char)v4, unk_38094E8[1] & 0xFFFF) == 0)
                fn_023883FC(v5, 4);
            break;
        case 0x64:
            if (fn_023882B0(3, v5, 2, (unsigned char)v4, unk_38094E8[1] & 0xFFFF) == 0)
                fn_023883FC(v5, 4);
            break;
        case 0x65:
            if (fn_023882B0(3, v5, 1, v4 & 0xFFFF) == 0)
                fn_023883FC(v5, 4);
            break;
        case 0x63: {
            int b = v4 & 0xFF;
            int h = unk_38094E8[1] & 0xFFFF;
            if (fn_023882B0(3, v5, 1, (b << 16) | h) == 0)
                fn_023883FC(v5, 4);
            break;
        }
        case 0x66:
            fn_02389D60((unsigned char)v4);
            fn_023883FC(0x66, 0);
            break;
        case 0x67:
            fn_023883FC(0x67, (unsigned short)fn_02389D50());
            break;
        default:
            fn_023883FC(v5, 1);
            break;
        }
    }
}

int fn_02389454(int *a1) {
    int v2 = fn_02382AC4();
    if (fn_023883E0(3) == 0) {
        fn_02382AD8(v2);
        return fn_023883FC((unsigned short)a1[1], 4);
    }
    fn_023883C8(3);
    fn_02382AD8(v2);
    {
        int v4 = a1[1];
        switch (v4) {
        case 'a':
            ((int *)unk_38094E8)[8] = 1;
            unk_38094E0 = a1[2];
            unk_38094DC = a1[3];
            fn_02389BA0();
            break;
        case 'd': {
            int v6, v7;
            ((int *)unk_38094E8)[8] = 4;
            v6 = a1[2];
            ((int *)unk_38094E8)[10] = v6;
            v7 = a1[3];
            ((int *)unk_38094E8)[9] = v7;
            fn_02389958((unsigned short)v6, v7 & 0xFF);
            fn_023883FC(0x64, 0);
            break;
        }
        case 'e': {
            int v9, v10, v11;
            ((int *)unk_38094E8)[8] = 3;
            v9 = a1[2];
            ((int *)unk_38094E8)[10] = v9;
            v10 = (unsigned short)v9;
            v11 = fn_02389898(v10);
            fn_023883FC((unsigned short)(v10 + 112), v11);
            break;
        }
        case 'c': {
            int t;
            ((int *)unk_38094E8)[8] = 2;
            t = a1[2];
            ((int *)unk_38094E8)[9] = t;
            fn_02389A6C(t);
            fn_023883FC(0x63, 0);
            break;
        }
        case 'f':
            fn_02389A04(a1[2]);
            break;
        default:
            fn_023883FC((unsigned short)v4, 1);
        }
    }
    return fn_02388384(3);
}

