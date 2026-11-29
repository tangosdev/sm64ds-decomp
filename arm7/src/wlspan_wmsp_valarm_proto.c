

int fn_02392C58(void) {
    extern int *fn_0238E688(void);
    extern int fn_0238299C(int);
    int *base;
    base = fn_0238E688();
    return fn_0238299C(base[1412] + 0xD0);
}





void fn_02392BBC(void) {
    extern int *fn_0238E688(void);
    extern void fn_02382724(int);
    extern void fn_02382810(int, int, int, int);
    extern void fn_02392B34(unsigned int);
    int *base;
    int *obj;
    unsigned short kind;
    base = fn_0238E688();
    obj = (int *)base[1412];
    kind = *(unsigned short *)(*obj + 0xE2);
    if (kind == 1) {
        if (obj[52] != 0)
            fn_02382724((int)(obj + 52));
        fn_02382810((int)(obj + 52), 0xD1, (int)fn_02392B34, 0xD1);
    } else if (kind == 2) {
        *(int *)(*obj + 0x24) = 0;
        if (obj[52] != 0)
            fn_02382724((int)(obj + 52));
        fn_02382810((int)(obj + 52), 0xC8, (int)fn_02392B34, 0xC8);
        *(int *)(*obj + 0xD4) = 0;
    }
}






void fn_02392B34(unsigned int kind) {
    extern void fn_02392834(void);
    extern void fn_023927EC(void);
    extern void fn_023927A0(void);
    extern void fn_02392724(void);
    extern void fn_023926D8(void);
    switch (kind) {
    case 200:
        fn_02392834();
        break;
    case 208:
        fn_023927EC();
        break;
    case 240:
        fn_023927A0();
        break;
    case 209:
        fn_02392724();
        break;
    case 260:
        fn_023926D8();
        break;
    }
}

int fn_02392ADC(void) {
    volatile unsigned short *factor_reg;
    volatile unsigned short *low;
    volatile unsigned short *high_reg;
    volatile unsigned short *out;
    unsigned short factor;
    unsigned short first;
    unsigned short high;
    unsigned short second;
    unsigned int combined;
    unsigned int value;
    factor_reg = (volatile unsigned short *)0x04000006;
    low = (volatile unsigned short *)0x048080F8;
    high_reg = (volatile unsigned short *)0x048080FA;
    out = (volatile unsigned short *)0x0380FFF0;
    factor = *factor_reg;
    first = *low;
    high = *high_reg;
    second = *low;
    if (first > second)
        high = *high_reg;
    combined = second | ((unsigned int)high << 16);
    value = (combined << 1) - 127 * (unsigned int)factor;
    *out = (unsigned short)(value >> 7);
    return (int)out;
}


unsigned fn_023929DC(void) {
    extern int *fn_0238E688(void);
    int *result;
    unsigned t;
    unsigned first;
    unsigned second;
    unsigned factor;
    int v3;
    int v4;
    result = (int *)fn_0238E688()[1412];
    *(int *)((int)(*(int *)result) + 0xCC) <<= 6;
    first = *(volatile unsigned short *)0x048080F8;
    t = *(volatile unsigned short *)0x048080FA;
    second = *(volatile unsigned short *)0x048080F8;
    if (first > second)
        t = *(volatile unsigned short *)0x048080FA;
    t = second | (t << 16);
    t &= 0x3FFFC0;
    factor = *(volatile unsigned short *)0x04000006;
    t = 0x3FFFC0 & ((127 * (0x107 - factor) + (t << 1)) >> 1);
    if (*(unsigned *)((int)(*(int *)result) + 0xCC) > t) {
        *(int *)((int)(*(int *)result) + 0xD4) = 0;
        return 0;
    }
    v3 = 1;
    v4 = 0x414B;
    while (v3 < 30) {
        int v5 = *(int *)result;
        unsigned v6 = ((unsigned *)v5)[51];
        if (v6 > t) {
            ((int *)v5)[53] = v6 - t;
            {
                int v7 = *(int *)result;
                unsigned r = ((unsigned *)v7)[53];
                if (r > 0x4000) {
                    r = 0;
                    ((unsigned *)v7)[53] = 0;
                }
                return r;
            }
        }
        ((int *)v5)[51] += v4;
        v3++;
    }
    return (unsigned)result;
}


void fn_023928C4(void) {
    extern int *fn_0238E688(void);
    int *base;
    int *holder;
    unsigned short *reg;
    int level;
    unsigned int cur;
    int *slot;
    base = fn_0238E688();
    holder = *(int **)((char *)base + 0x1610);
    reg = (unsigned short *)0x04000006;
    level = *reg;
    if (level < 0xD0 || level > 0xD4)
        return;
    cur = (unsigned int)((int *)holder[0])[53];
    if (cur > 0x8C && cur <= 0x12C) {
        *reg = (unsigned short)level;
        slot = (int *)holder[0] + 53;
        *slot = *slot - 0x41;
    } else if (cur > 0x12C && cur <= 0x1F4) {
        *reg = (unsigned short)(level - 1);
        slot = (int *)holder[0] + 53;
        *slot = *slot - 0x82;
    } else if (cur > 0x1F4 && cur <= 0x3E8) {
        *reg = (unsigned short)(level - 2);
        slot = (int *)holder[0] + 53;
        *slot = *slot - 0xC3;
    } else if (cur > 0x3E8 && cur <= 0x41A0) {
        *reg = (unsigned short)(level - 6);
        slot = (int *)holder[0] + 53;
        {
            int delta;
            delta = 0x1C7;
            *slot = *slot - delta;
        }
    }
}





int fn_02392834(void) {
    extern char *fn_0238E688(void);
    extern void fn_023929DC(void);
    extern int fn_02382810(int a1, int a2, int a3, int a4);
    extern void fn_02392B34(void);
    char *p;
    int *obj;
    int *inner;
    int sample;
    int cc;
    int held;
    p = fn_0238E688();
    p += 0x1000;
    obj = *(int **)(p + 0x610);
    sample = *(volatile unsigned short *)0x380FFF0;
    inner = (int *)*obj;
    *(int *)((char *)inner + 0xCC) = sample;
    inner = (int *)*obj;
    cc = *(int *)((char *)inner + 0xCC);
    held = *(int *)((char *)inner + 0xD0);
    if (held != cc) {
        *(int *)((char *)inner + 0xD0) = cc;
        fn_023929DC();
    }
    inner = (int *)*obj;
    if (*(unsigned int *)((char *)inner + 0xD4) > 0x8C)
        return fn_02382810((int)obj + 0xD0, 0xD0, (int)fn_02392B34, 0xD0);
    *(int *)((char *)inner + 0x24) = 1;
    return fn_02382810((int)obj + 0xD0, 0xF0, (int)fn_02392B34, 0xF0);
}





int fn_023927EC(void) {
    extern char *fn_0238E688(void);
    extern void fn_023928C4(void);
    extern int fn_02382810(int a1, int a2, int a3, int a4);
    extern void fn_02392B34(void);
    char *p;
    int *obj;
    int inner;
    p = fn_0238E688();
    p += 0x1000;
    obj = *(int **)(p + 0x610);
    inner = *obj;
    if (*(unsigned int *)(inner + 0xD4) > 0x190)
        *(int *)(inner + 0x24) = 0;
    fn_023928C4();
    return fn_02382810((int)obj + 0xD0, 0xF0, (int)fn_02392B34, 0xF0);
}





void fn_023927A0(void) {
    extern char *fn_0238E688(void);
    extern int fn_02382810(int a1, int a2, int a3, int a4);
    extern void fn_02392B34(void);
    extern void fn_02392668(void);
    char *p;
    int *obj;
    p = fn_0238E688();
    p += 0x1000;
    obj = *(int **)(p + 0x610);
    if (*(int *)(*obj + 0x10) == 1) {
        fn_02382810((int)obj + 0xD0, 0xC8, (int)fn_02392B34, 0xC8);
        fn_02392668();
    }
}





int fn_02392724(void) {
    extern void *fn_0238E688(void);
    extern void fn_02392ADC(void);
    extern int fn_02382810(int a1, int a2, int a3, int a4);
    extern void fn_02392B34(void);
    char *p;
    int *obj;
    int inner;
    volatile unsigned short *hp;
    unsigned int t;
    int w;
    p = (char *)fn_0238E688();
    p += 0x1000;
    obj = *(int **)(p + 0x610);
    inner = *obj;
    hp = (volatile unsigned short *)inner;
    t = hp[0x6C];
    if (t >= 0x3C) {
        w = *(unsigned short *)0x4000006;
        if (w >= 0xD1 && w <= 0xD4)
            *(unsigned short *)0x4000006 = (unsigned short)w;
        *(unsigned short *)(*obj + 0xD8) = 0;
    } else {
        ++hp[0x6C];
    }
    fn_02392ADC();
    return fn_02382810((int)obj + 0xD0, 0x104, (int)fn_02392B34, 0x104);
}





void fn_023926D8(void) {
    extern char *fn_0238E688(void);
    extern int fn_02382810(int a1, int a2, int a3, int a4);
    extern void fn_02392B34(void);
    extern void fn_02392668(void);
    char *p;
    int *obj;
    p = fn_0238E688();
    p += 0x1000;
    obj = *(int **)(p + 0x610);
    if (*(int *)(*obj + 0x10) == 1) {
        fn_02382810((int)obj + 0xD0, 0xD1, (int)fn_02392B34, 0xD1);
        fn_02392668();
    }
}






void fn_02392668(void) {
    extern char *fn_0238E688(void);
    extern int dat_27D80DC;
    extern int fn_02381600(int a1, int a2, int a3);
    extern unsigned short *fn_0238DE4C(void);
    extern int fn_0238DEF4(int a1);
    char *base;
    unsigned short *v;
    base = fn_0238E688();
    dat_27D80DC = 28;
    if (fn_02381600((int)(base + 0x15C), (int)&dat_27D80DC, 0) == 0
        && *(int *)(base + 0x1000 + 0x610) != 0) {
        v = fn_0238DE4C();
        v[0] = 128;
        v[1] = 8;
        v[2] = 22;
        v[3] = 28;
        fn_0238DEF4((int)v);
    }
}
