
/* member prototypes restored after dropping conflicting single-file externs */
int fn_0239707C(unsigned short *arg);
void fn_02396FE8(void);
int fn_02396F44(unsigned int arg);
int fn_02396EFC(unsigned int arg);
int fn_02396EE8(unsigned short value);
void fn_02396E6C(void);
void fn_02396DD8(void);
int fn_02396D44(unsigned int arg);
void fn_02396CF0(void);
unsigned int fn_02396CC0(void);
int fn_02396C74(unsigned int count, unsigned char *src);
int fn_02396BAC(unsigned int count, unsigned char *src);
unsigned short fn_02396B68(unsigned short a1);
void fn_02396A98(void);
void fn_023969F4(int a1);
unsigned short * fn_023969D8(unsigned short *result, unsigned short *a2);
unsigned short * fn_023969A4(unsigned short *result, unsigned short *a2, unsigned short *a3);
unsigned short * fn_02396958(unsigned short *result, unsigned short *a2, unsigned short *a3, unsigned short *a4);
/* wl_state prototype amalgamation: internal prototypes use the definitions' exact spellings. */
unsigned short *fn_02396958(unsigned short *result, unsigned short *a2, unsigned short *a3, unsigned short *a4);
unsigned short *fn_023969A4(unsigned short *result, unsigned short *a2, unsigned short *a3);
unsigned short *fn_023969D8(unsigned short *result, unsigned short *a2);
void fn_023969F4(int a1);
void fn_02396A98(void);
unsigned short fn_02396B68(unsigned short a1);
int fn_02396BAC(unsigned int count, unsigned char *src);
int fn_02396C74(unsigned int count, unsigned char *src);
unsigned int fn_02396CC0(void);
void fn_02396CF0(void);
int fn_02396D44(unsigned int arg);
void fn_02396DD8(void);
void fn_02396E6C(void);
int fn_02396EE8(unsigned short value);
int fn_02396EFC(unsigned int arg);
int fn_02396F44(unsigned int arg);
void fn_02396FE8(void);
int fn_0239707C(unsigned short *arg);

/* ---- member 0x0239707C ---- */
/* storage 0x0239707C runtime 0x027C8FF4 size 0x4C main. */


int fn_0239707C(unsigned short *arg) {
    char **pp;
    volatile unsigned short *src;

    src = arg;
    pp = (char **)0x0380FFF4;
    *(unsigned short *)(*pp + 0x300 + 0x5C) = src[0];
    *(unsigned short *)(*pp + 0x300 + 0x5E) = (unsigned short)(src[1] | src[0]);
    fn_02396FE8();
    return 0;
}

/* ---- member 0x02396FE8 ---- */
/* storage 0x02396FE8 runtime 0x027C8F60 size 0x94 main. */

extern void fn_023A4340(unsigned int a, unsigned int b, unsigned int *out);
extern unsigned int fn_023963F0(void);

void fn_02396FE8(void) {
    unsigned int value;

    value = 0xE2E2;
    fn_023A4340(0x58, 2, &value);
    value = value + 0x202;
    if (fn_023963F0() == 0x14) {
        unsigned int delta = 0x6161;
        value = value - delta;
        if ((*(unsigned short *)0x048080BC & 2) != 0) {
            unsigned int delta2 = 0x6060;
            value = value - delta2;
        }
    }
    *(unsigned short *)0x04808140 = (unsigned short)value;
}

/* ---- member 0x02396F44 ---- */
/* storage 0x02396F44 runtime 0x027C8EBC size 0xA4 main. */

extern void fn_023979B0(unsigned int a, unsigned int b);

int fn_02396F44(unsigned int arg) {
    char **pp;
    char *base;
    unsigned short *slot;
    unsigned short *reg;
    unsigned int bit;

    pp = (char **)0x0380FFF4;
    base = *pp;
    slot = (unsigned short *)(base + 0x316);
    bit = (unsigned int)(arg << 16);
    bit >>= 16;
    *slot = (unsigned short)((*slot & ~1u) | (bit & 1));
    if (arg != 0 && *(unsigned short *)(*pp + 0x200 + 0xF2) != 1) {
        reg = (unsigned short *)0x04808006;
        *reg = (unsigned short)(*reg | 0x40);
    } else {
        reg = (unsigned short *)0x04808006;
        *reg = (unsigned short)(*reg & ~0x40);
        fn_023979B0(*(unsigned short *)(*(char **)0x0380FFF4 + 0x300), 0);
    }
    return 0;
}

/* ---- member 0x02396EFC ---- */
/* storage 0x02396EFC runtime 0x027C8E74 size 0x48 main. */

int fn_02396EFC(unsigned int arg) {
    unsigned short *slot;
    unsigned int bit;

    slot = (unsigned short *)(*(char **)0x0380FFF4 + 0x316);
    bit = (unsigned int)(arg << 15);
    bit >>= 16;
    *slot = (unsigned short)((*slot & ~2u) | ((bit & 1) << 1));
    *(unsigned short *)0x0480803C = (unsigned short)arg;
    return 0;
}

/* ---- member 0x02396EE8 ---- */
/* storage 0x02396EE8 runtime 0x027C8E60 size 0x14 main. */

int fn_02396EE8(unsigned short value) {
    *(unsigned short *)0x04808040 = value;
    return 0;
}

/* ---- member 0x02396E6C ---- */
/* storage 0x02396E6C runtime 0x027C8DE4 size 0x7C main. */

extern void fn_02395B9C(unsigned int arg);
extern unsigned int fn_02395C74(unsigned int arg);
extern void fn_02395BE0(unsigned int a, unsigned int b);

void fn_02396E6C(void) {
    unsigned int mode;
    unsigned int value;

    mode = *(unsigned short *)(*(char **)0x0380FFF4 + 0x500 + 0xB0);
    switch (mode) {
    case 2:
        fn_02395B9C(0xC008);
        break;
    case 3:
        break;
    }
    value = fn_02395C74(0x1E) | 0x3F;
    fn_02395BE0(0x1E, value);
    *(unsigned short *)0x04808168 = 0x800D;
    *(unsigned short *)0x04808036 = 1;
}

/* ---- member 0x02396DD8 ---- */
/* storage 0x02396DD8 runtime 0x027C8D50 size 0x94 main. */

extern void fn_02395744(unsigned int arg);
extern unsigned int fn_02395C74(unsigned int arg);
extern void fn_02395BE0(unsigned int a, unsigned int b);
extern void fn_02395830(void);

void fn_02396DD8(void) {
    unsigned int mode;
    unsigned int value;

    *(unsigned short *)0x04808036 = 0;
    fn_02395744(8);
    *(unsigned short *)0x04808168 = 0;
    mode = *(unsigned short *)(*(char **)0x0380FFF4 + 0x500 + 0xB0);
    switch (mode) {
    case 2:
        value = fn_02395C74(1);
        fn_02395BE0(1, value & 0x7F);
        fn_02395BE0(1, value);
        fn_02395744(0x28);
        fn_02395830();
        break;
    case 3:
        fn_02395830();
        break;
    }
}

/* ---- member 0x02396D44 ---- */
/* storage 0x02396D44 runtime 0x027C8CBC size 0x94 main. */

int fn_02396D44(unsigned int arg) {
    char *base;
    unsigned int quot;

    if (arg == 0xFFFF) {
        char **pp = (char **)0x0380FFF4;
        *(unsigned short *)(*pp + 0x200 + 0xFC) = 0xFF;
        *(unsigned short *)(*pp + 0x300 + 0x88) = 0xFFFF;
    } else {
        base = *(char **)0x0380FFF4;
        quot = (arg * *(unsigned short *)(base + 0x300 + 0x6A)) / 100;
        if (quot > 0x10000)
            return 5;
        *(unsigned short *)(base + 0x200 + 0xFC) = (unsigned short)arg;
        *(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0x88) = (unsigned short)quot;
    }
    return 0;
}

/* ---- member 0x02396CF0 ---- */
/* storage 0x02396CF0 runtime 0x027C8C68 size 0x54 main. */

void fn_02396CF0(void) {
    char **pp;
    unsigned short *reg;

    pp = (char **)0x0380FFF4;
    *(unsigned short *)(*pp + 0x300 + 0xA2) = 1;
    if (*(unsigned short *)(*pp + 0x400 + 0x20) != 0)
        return;
    reg = (unsigned short *)0x04808038;
    *reg = (unsigned short)(*reg & ~2);
    *(unsigned short *)0x04808048 = 0;
}

/* ---- member 0x02396CC0 ---- */
/* storage 0x02396CC0 runtime 0x027C8C38 size 0x30 main. */

unsigned int fn_02396CC0(void) {
    unsigned short *reg;
    unsigned int value;

    *(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0xA2) = 0;
    reg = (unsigned short *)0x04808038;
    value = *reg | 2;
    *reg = (unsigned short)value;
    return value;
}

/* ---- member 0x02396C74 ---- */
/* storage 0x02396C74 runtime 0x027C8BEC size 0x4C main. */

extern void fn_02382C98(unsigned char *src, unsigned int dst, unsigned int count);

int fn_02396C74(unsigned int count, unsigned char *src) {
    if (count > 0x80)
        return 4;
    fn_02382C98(src, *(unsigned int *)(*(char **)0x0380FFF4 + 0x398), count + 1);
    *(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0x9C) = (unsigned short)count;
    return 0;
}

/* ---- member 0x02396BAC ---- */
/* storage 0x02396BAC runtime 0x027C8B24 size 0xC8 main. */

extern void fn_02395354(unsigned int addr, unsigned int val);
extern unsigned int fn_02395334(unsigned int addr);
extern void fn_02382C98(unsigned char *src, unsigned int dst, unsigned int count);

int fn_02396BAC(unsigned int count, unsigned char *src) {
    char *base;
    unsigned int cursor;
    unsigned int i;

    if (count > 0x80)
        return 4;
    if (count != 0) {
        base = *(char **)0x0380FFF4;
        if ((*(unsigned short *)(base + 0x300 + 0x9E) & 1) != 0) {
            cursor = *(unsigned int *)(base + 0x398);
            fn_02395354(cursor, 0xFF);
            cursor = cursor + 1;
            i = 0;
            while (i < count) {
                fn_02395354(cursor, fn_02395334((unsigned int)src));
                cursor = cursor + 1;
                src = src + 1;
                i = i + 1;
            }
        } else {
            fn_02382C98(src, *(unsigned int *)(base + 0x398), count + 1);
        }
    }
    {
        char **pp = (char **)0x0380FFF4;
        *(unsigned short *)(*pp + 0x300 + 0x9C) = (unsigned short)count;
        *(unsigned short *)(*pp + 0x300 + 0xA0) = 1;
    }
    return 0;
}

/* ---- member 0x02396B68 ---- */
/* storage 0x02396B68 runtime 0x027C8AE0 size 0x44 main.
 * Publishes a1 into the WRAM state block plus both MMIO halfwords.
 * Three pool refs (off_380FFF4, two MMIO), no calls. The WRAM pointer
 * slot is volatile: each *pp deref is its own load. */

extern unsigned char *off_380FFF4; /* =0x0380FFF4 */

unsigned short fn_02396B68(unsigned short a1) {
    unsigned char * volatile *pp = &off_380FFF4;
    unsigned int bit;
    *(unsigned short *)(*pp + 0x300 + 0x66) = a1;
    bit = 1 << a1;
    *(unsigned short *)(*pp + 0x400 + 0x86) = bit;
    *(volatile unsigned short *)0x480802A = a1;
    *(volatile unsigned short *)0x4808028 = a1;
    return a1;
}

/* ---- member 0x02396A98 ---- */
/* storage 0x02396A98 runtime 0x027C8A10 size 0xD0 main.
 * Spin on MMIO status bits, clear two MMIO halfwords, then run the
 * pending-length handler. Five pool refs, two calls. */

extern unsigned char *off_380FFF4; /* =0x0380FFF4 */
extern void fn_0239F9AC(void); /* =0x027D1924 */
extern void fn_0239A98C(unsigned int a1, unsigned int a2); /* =0x027CC904 */

void fn_02396A98(void) {
    unsigned int zero = 0;
    unsigned char *b = off_380FFF4 + 0x300;
    volatile unsigned short *p8214 = (volatile unsigned short *)0x4808214;
    volatile unsigned short *p819C = (volatile unsigned short *)0x480819C;
    *(unsigned short *)(b + 0x66) = zero;
    *(unsigned short *)(off_380FFF4 + 0x400 + 0x86) = zero;
    do {
        while (*p819C & 1)
            ;
    } while (*p8214 == 6 || *p8214 == 5);
    *(volatile unsigned short *)0x4808028 = zero;
    *(volatile unsigned short *)0x480802A = zero;
    if (*(unsigned short *)(off_380FFF4 + 0x300 + 0x84) != 0) {
        unsigned short v;
        fn_0239F9AC();
        v = *(unsigned short *)(off_380FFF4 + 0x300 + 0x84);
        fn_0239A98C(v, 32);
        *(unsigned short *)(off_380FFF4 + 0x300 + 0x84) = 0;
    }
}

/* ---- member 0x023969F4 ---- */
/* storage 0x023969F4 runtime 0x027C896C size 0xA4 main.
 * Mode setter for the WRAM state block: dispatches 0/16/64 transitions,
 * stores the new mode. Two pool refs (off_380FFF4, fn_023955A4), six calls. */

extern unsigned char *off_380FFF4; /* =0x0380FFF4 */
extern void fn_023954C4(void); /* =0x027C743C */
extern void fn_02395CB8(void); /* =0x027C7C30 */
extern void fn_023955A4(void); /* =0x027C751C */
extern void fn_0239565C(int a1, int a2); /* =0x027C75D4 */

void fn_023969F4(int a1) {
    unsigned short cur = *(unsigned short *)(off_380FFF4 + 0x300 + 0x10);
    if (cur == a1)
        return;
    if (cur == 64)
        fn_023954C4();
    switch (a1) {
    case 0:
        fn_02396E6C();
        break;
    case 16:
        fn_02395CB8();
        fn_02396DD8();
        break;
    case 64:
        if (*(unsigned short *)(off_380FFF4 + 0x300 + 0x14) == 2)
            fn_02396CC0();
        fn_0239565C(100, (int)fn_023955A4);
    }
    *(unsigned short *)(off_380FFF4 + 0x300 + 0x10) = a1;
}

/* ---- member 0x023969D8 ---- */
/* storage 0x023969D8 runtime 0x027C8950 size 0x1C main.
 * Copies one halfword triplet from a2 into result. No calls. */

unsigned short *fn_023969D8(unsigned short *result, unsigned short *a2) {
    result[0] = a2[0];
    result[1] = a2[1];
    result[2] = a2[2];
    return result;
}

/* ---- member 0x023969A4 ---- */
/* storage 0x023969A4 runtime 0x027C891C size 0x34 main.
 * Copies two halfword triplets from a2/a3 into result. No calls. */

unsigned short *fn_023969A4(unsigned short *result, unsigned short *a2, unsigned short *a3) {
    result[0] = a2[0];
    result[1] = a2[1];
    result[2] = a2[2];
    result[3] = a3[0];
    result[4] = a3[1];
    result[5] = a3[2];
    return result;
}

/* ---- member 0x02396958 ---- */
/* storage 0x02396958 runtime 0x027C88D0 size 0x4C main.
 * Copies three halfword triplets from a2/a3/a4 into result. No calls. */

unsigned short *fn_02396958(unsigned short *result, unsigned short *a2, unsigned short *a3, unsigned short *a4) {
    result[0] = a2[0];
    result[1] = a2[1];
    result[2] = a2[2];
    result[3] = a3[0];
    result[4] = a3[1];
    result[5] = a3[2];
    result[6] = a4[0];
    result[7] = a4[1];
    result[8] = a4[2];
    return result;
}
