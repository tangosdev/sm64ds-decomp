/* wl_device prototype amalgamation: declarations normalized only where separate-file externs disagreed. */
extern int dat_0380FFF4;
int fn_02395744(int a1);
int *fn_023957B8(int *a1);
int fn_023957C4(void);
int fn_02395830(void);
int fn_023959E0(void);
int fn_02395A44(void);
int fn_02395A7C(void);
int fn_02395B2C(void);
int fn_02395B9C(int a1);
int fn_02395BE0(int a1, int a2);
int fn_02395C74(int a1);
void fn_02395CB8(void);

/* ---- member 0x02395CB8 ---- */
/* storage 0x02395CB8 runtime 0x027C7C30 size 0xF0 main.
 * Reset/io-quiesce routine: two init calls, clears the +0x3A0 state halfword,
 * clears bit 2 at +0x316, zeroes six 0x48080xx MMIO halfwords, runs the
 * case-1 hook when the +0x314 mode halfword is 1, sets two MMIO halfwords
 * to 0xFFFF, then runs two finalizers. Pool: 0x0380FFF4, 0x316, eight
 * MMIO addrs, 0xFFFF. */

extern void fn_02395640(void); /* =0x027C75B8 */
extern int fn_023969F4(int a1); /* =0x027C896C */
extern void fn_0239F664(void); /* =0x027D15DC */
extern void fn_0239F890(void); /* =0x027D1808 */
extern void fn_023949DC(void); /* =0x027C6954 */

void fn_02395CB8(void) {
    fn_02395640();
    fn_023969F4(32);
    *(unsigned short *)(*(unsigned int *)0x0380FFF4 + 0x300 + 0xA0) = 0;
    *(unsigned short *)(*(unsigned int *)0x0380FFF4 + 0x316) &= ~4;
    *(volatile unsigned short *)0x4808012 = 0;
    *(volatile unsigned short *)0x4808004 = 0;
    *(volatile unsigned short *)0x48080EA = 0;
    *(volatile unsigned short *)0x48080E8 = 0;
    *(volatile unsigned short *)0x4808008 = 0;
    *(volatile unsigned short *)0x480800A = 0;
    switch (*(unsigned short *)(*(unsigned int *)0x0380FFF4 + 0x300 + 0x14)) {
    case 1:
        fn_0239F664();
        break;
    case 0:
    case 2:
    case 3:
    case 4:
        break;
    }
    *(volatile unsigned short *)0x48080AC = 0xFFFF;
    *(volatile unsigned short *)0x48080B4 = 0xFFFF;
    fn_0239F890();
    fn_023949DC();
}

/* ---- member 0x02395C74 ---- */
int fn_02395C74(int a1)
{
    volatile unsigned short *p = (volatile unsigned short *)0x480815E;
    while (*p & 1) {
    }
    *(volatile unsigned short *)0x4808158 = a1 | 0x6000;
    while (*p & 1) {
    }
    return *(volatile unsigned short *)0x480815C;
}

/* ---- member 0x02395BE0 ---- */
int fn_02395BE0(int a1, int a2)
{
    unsigned int v2;
    volatile unsigned short *p = (volatile unsigned short *)0x480815E;
    v2 = 0;
    while (*p & 1) {
        if (v2++ > 0x2710)
            return -1;
    }
    *(volatile unsigned short *)0x480815A = a2;
    *(volatile unsigned short *)0x4808158 = a1 | 0x5000;
    v2 = 0;
    while (*p & 1) {
        if (v2++ > 0x2710)
            return -1;
    }
    return 0;
}

/* ---- member 0x02395B9C ---- */
int fn_02395B9C(int a1)
{
    volatile unsigned short *p = (volatile unsigned short *)0x4808180;
    int r;
    while (*p & 1) {
    }
    *(volatile unsigned short *)0x480817E = a1;
    *(volatile unsigned short *)0x480817C = (unsigned int)a1 >> 16;
    do {
        r = *p & 1;
    } while (r != 0);
    return r;
}

/* ---- member 0x02395B2C ---- */
extern int fn_023A4340(int, int, void *);
extern int fn_02395238(int, int);

int fn_02395B2C(void)
{
    int v4;
    int v0;
    unsigned int i;
    int v1;
    int result;
    v0 = 0x64;
    v1 = 0;
    v4 = 0;
    for (i = 0; i < 0x69; ++i) {
        fn_023A4340(v0, 1, &v4);
        if (i == 1)
            v4 &= 0x80;
        result = fn_02395238(v4 & 0xFF, v1);
        v1 = result;
        ++v0;
    }
    return result;
}

/* ---- member 0x02395A7C ---- */
extern void fn_02382C80(int, void *, int);
extern int fn_023A4340(int, int, void *);

int fn_02395A7C(void)
{
    volatile unsigned short v0;
    v0 = 0;
    fn_02382C80(v0, (char *)dat_0380FFF4 + 0x5B0, 0x10);
    fn_023A4340(0x40, 1, (char *)dat_0380FFF4 + 0x5B0);
    fn_023A4340(0x41, 1, (char *)dat_0380FFF4 + 0x5B2);
    fn_023A4340(0x42, 1, (char *)dat_0380FFF4 + 0x5B4);
    return fn_023A4340(0x43, 1, (char *)dat_0380FFF4 + 0x5B6);
}

/* ---- member 0x02395A44 ---- */
/* storage 0x02395A44 runtime 0x027C79BC linked 0x38 main ARM.
 * Sound-reg init table walk: 22 pairs, *(off + 0x4808000) = val.
 * Table loads are volatile: the two halfword reads must issue in order. */
extern volatile unsigned int unk_27D65E4[];
int fn_02395A44(void) {
    unsigned int i = 0;
    int addr;
    do {
        unsigned int *t = (unsigned int *)&unk_27D65E4[i];
        unsigned short val = *(volatile unsigned short *)((volatile char *)t + 2);
        int k = (int)(i * 4);
        unsigned short off = *(volatile unsigned short *)((volatile char *)unk_27D65E4 + k);
        addr = off + 0x4800000;
        addr += 0x8000;
        *(unsigned short *)addr = val;
        i++;
    } while (i < 0x16);
    return addr;
}

/* ---- member 0x023959E0 ---- */
extern int fn_023A4340(int, int, void *);

int fn_023959E0(void)
{
    int v3;
    unsigned int v1;
    int v0;
    int r;
    *(volatile unsigned short *)0x4808160 = 0x100;
    v0 = 0x64;
    v1 = 0;
    v3 = 0;
    do {
        fn_023A4340(v0, 1, &v3);
        r = fn_02395BE0(v1, v3);
        ++v0;
        ++v1;
    } while (v1 < 0x69);
    return r;
}

/* ---- member 0x02395830 ---- */
/* storage 0x02395830 runtime 0x027C77A8 linked 0x1B0 main ARM.
 * RF init: copy 16 calibration halfwords from FLASH via fn_023A4340 into
 * the 0x4808000 block, fold the radio id word, then either burst-load the
 * channel table (mode 3) or poll bytes until the count runs out.
 * Pool +0x1A0: unk_27D6574, dat_0380FFF4, 0x4808184, 0x5B8. */
extern unsigned short unk_27D6574[];
extern int fn_023A4340(int, int, void *);
extern int fn_0238D594(int, int);

int fn_02395830(void)
{
    unsigned int v10;
    int tmp;
    unsigned short *tbl;
    unsigned int i;
    int two;
    int v3;
    unsigned char *base;
    int v5;
    unsigned int v6;
    int mode;
    int result;
    i = 0;
    tmp = 0;
    two = 2;
    do {
        tbl = unk_27D6574;
        fn_023A4340((int)(i * 2 + 68), two, &tmp);
        {
            unsigned int addr = (unsigned int)tbl[i] + 0x4800000;
            *(unsigned short *)(addr + 0x8000) = (unsigned short)tmp;
        }
        i++;
    } while (i < 0x10);
    {
        unsigned char **pp = (unsigned char **)&dat_0380FFF4;
        unsigned int f = *(unsigned short *)((*pp) + 0x5B2);
        unsigned int hi = f >> 7;
        v10 = hi << 8;
        {
            unsigned int f2 = *(unsigned short *)((*pp) + 0x5B2);
            unsigned int lo = f2 & 0x7F;
            v10 = lo | (hi << 8);
        }
        *(unsigned short *)0x4808184 = (unsigned short)v10;
        v3 = 206;
        base = *pp;
        {
            unsigned int f3 = *(unsigned short *)(base + 0x5B2);
            v5 = fn_0238D594((int)((f3 & 0x7F) + 7), 8);
        }
        {
            unsigned char *p = base + 0x500;
            v6 = *(unsigned short *)(p + 0xB4);
            mode = *(unsigned short *)(p + 0xB0);
        }
    }
    if (mode == 3) {
        result = fn_023A4340((int)(v6 + 206), 1, (void *)(base + 0x5B8));
        {
            unsigned int j = 0;
            int zero = 0;
            int one = 1;
            for (; j < v6;) {
                v10 = (unsigned int)zero;
                fn_023A4340(v3, one, &v10);
                v10 |= (j << 8) + 0x50000;
                result = fn_02395B9C((int)v10);
                j++;
                v3++;
            }
        }
    } else {
        unsigned int *p10;
        unsigned char **pp2;
        result = 0;
        v10 = 0;
        p10 = &v10;
        pp2 = (unsigned char **)&dat_0380FFF4;
        while (v6 != 0) {
            fn_023A4340(v3, v5, p10);
            fn_02395B9C((int)v10);
            {
                unsigned char *b = *pp2;
                result = *(unsigned short *)(b + 0x5B0);
                if (result == 2) {
                    result = (int)(v10 >> 18);
                    if (result == 9) {
                        result = (int)(v10 & ~0x7C00);
                        *(int *)(b + 0x5BC) = result;
                    }
                }
            }
            v6--;
            v3 += v5;
        }
    }
    return result;
}

/* ---- member 0x023957C4 ---- */
extern int fn_0238245C(void);
extern int fn_0238244C(void *);

int fn_023957C4(void)
{
    int result;
    if (fn_0238245C() != 0) {
        fn_0238244C((char *)dat_0380FFF4 + 0x5C0);
        result = fn_0238244C((char *)dat_0380FFF4 + 0x5EC);
    } else {
        unsigned short *p = (unsigned short *)dat_0380FFF4 + 0x181;
        result = *p | 0x40;
        *p = result;
    }
    return result;
}

/* ---- member 0x023957B8 ---- */
int *fn_023957B8(int *a1)
{
    *a1 = 0;
    return a1;
}

/* ---- member 0x02395744 ---- */
extern int fn_0238D594(int, int);
extern void fn_023822A8(void *, int, int, void *, volatile int *);

int fn_02395744(int a1)
{
    volatile int v3;
    int v1;
    int r;
    v3 = 1;
    v1 = fn_0238D594(a1 * 0x82EA, 0x40);
    fn_023822A8((char *)dat_0380FFF4 + 0x5EC, v1, v1 >> 31, fn_023957B8, &v3);
    do {
        r = v3;
    } while (r != 0);
    return r;
}
