/* wl_tx_frame candidate (management-frame construction, beacon control and TX control frames).
 * Prototype production candidate: genuine C consolidated from the matched singleton rows.
 */

/* Cross-TU wireless-driver references.  The pointer-valued spellings are the
 * semantic ones (HG wl_internal.h / Marionea); the enrolled fn_ names are
 * retained because this prototype still links by storage symbol. */
extern unsigned int fn_02395334();                /* WL_ReadByte: const void *src */
extern void fn_02395354(unsigned int addr, unsigned int val); /* WL_WriteByte: void *dest, u32 value passed as the legacy u32 cursor */
extern int fn_02385334(unsigned char *p);                 /* WL_ReadByte (WRAM veneer user) */
extern void fn_02385354();                             /* WL_WriteByte: void *dest, u32 value */
extern char *fn_02394E7C(char *list, unsigned int size);  /* AllocateHeapBuf */
extern void fn_02394FC4(unsigned int code);               /* SetFatalErr */
extern int fn_02394B80(int *node);                        /* GetHeapBufNextAdrs */
extern void fn_02394D84(char *tmp, char *txq, char *buf); /* MoveHeapBuf */
extern char *fn_02383C7C(char *list, int size);
extern void fn_02383DC4(int code);
extern void fn_023833C8(char *dst, char *src, int len);
extern void fn_02382CC8(char *src, char *dst, unsigned int count);
extern short *fn_023857A4(short *a1, char *a2, char *a3);
extern void fn_023857D8(char *a1, short *a2);
extern unsigned short fn_023963F0(void);                  /* WCalcManRate */
extern void fn_02396958(char *dst, char *src, char *a, char *b); /* WSetMacAdrs3 */
extern void fn_023969D8(char *dst, unsigned short *src);  /* WSetMacAdrs1 */
extern int fn_02399630(int a1);
extern unsigned int fn_0239AD50(unsigned short *arg);     /* CAM_Search */
extern void fn_0239AB20(unsigned short *arg);             /* CAM_IncFrameCount */
extern void fn_023A07BC(unsigned int arg);                /* TxqPri */

int fn_0239E5F8(int a1);
int fn_0239E73C(int a1);
int fn_0239E784(int a1);
int fn_0239E83C(int a1);
short *fn_0239E8C8(short a1);
unsigned short *fn_0239E91C(short *a1, short a2);
unsigned short *fn_0239E9C0(short *a1, int a2);
unsigned short *fn_0239EA94(short *a1);
unsigned short *fn_0239EB98(short *a1);
int fn_0239EC48(int a1, int a2, char *a3);
int fn_0239EDE0(int a1, int a2, char *a3);
unsigned short *fn_0239EF88(unsigned short *arg);
unsigned short *fn_0239F064(unsigned short *arg, unsigned short value);
void fn_0239F108(void);
void fn_0239F228(void);
void fn_0239F664(void);
void fn_0239F690(void);
void fn_0239F6D8(void);
void fn_0239F778(unsigned short *arg);


/* ---- member 0x0239F778 ---- */

void fn_0239F778(unsigned short *arg) {
    char *base;
    unsigned short *field;

    arg[1] = (unsigned short)fn_0239AD50(arg + 12);
    if (arg[1] == 0xFF)
        arg[1] = 0;
    arg[2] = (unsigned short)*(unsigned int *)(*(char **)0x0380FFF4 + 0x3A4);
    if ((arg[10] & 0x4000) != 0) {
        field = arg + 9;
        *field = (unsigned short)(*field + 8);
    }
    fn_0239AB20(arg);
    base = *(char **)0x0380FFF4;
    fn_02394D84(base + 0x14C, base + 0x164, (char *)arg - 0x10);
    fn_023A07BC(1);
}

/* ---- member 0x0239F6D8 ---- */

void fn_0239F6D8(void) {
    char *base;
    char *slot;
    unsigned short *counter;
    char *buf;
    unsigned int bits;

    base = *(char **)0x0380FFF4;
    slot = base + 0x40C;
    counter = (unsigned short *)(base + 0x40E);
    *counter = (unsigned short)(*counter + 1);
    if (*(unsigned short *)slot != 0) {
        *(unsigned short *)(*(char **)(slot + 8) + 4) = 0;
    } else {
        *(unsigned short *)slot = 1;
        buf = *(char **)(slot + 8);
        *(unsigned short *)buf = 0;
        *(unsigned short *)(*(char **)(slot + 8) + 4) = 0;
        *(unsigned short *)(*(char **)(slot + 8) + 8) = (unsigned short)fn_023963F0();
        bits = *(unsigned int *)(slot + 8) & 0x3FFF;
        bits = (unsigned int)(bits << 15);
        bits >>= 16;
        *(unsigned short *)0x048080A8 = (unsigned short)(bits | 0x8000);
    }
}

/* ---- member 0x0239F690 ---- */

void fn_0239F690(void) {
    char *slot;
    unsigned int word;

    slot = *(char **)0x0380FFF4 + 0x45C;
    *(unsigned short *)slot = 1;
    word = *(unsigned int *)(slot + 8) & 0x3FFF;
    *(unsigned short *)0x04808080 = (unsigned short)((word >> 1) | 0x8000);
}

/* ---- member 0x0239F664 ---- */

void fn_0239F664(void) {
    char *base;
    char *slot;

    base = *(char **)0x0380FFF4;
    slot = base + 0x45C;
    *(unsigned short *)0x04808080 = 0;
    *(unsigned short *)slot = 0;
}

/* ---- member 0x0239F228 ---- */

void fn_0239F228(void) {
    char **pp;
    char *base;
    char *hdr;
    char *body;
    char *cur;
    char *at;
    unsigned int zero;
    unsigned int bit;
    unsigned int i;
    char *src;
    unsigned int count;
    unsigned int j;
    char *end;
    unsigned short hw;
    unsigned short *pair;

    pp = (char **)0x0380FFF4;
    base = *pp;
    hdr = *(char **)(base + 0x464);
    *(unsigned short *)hdr = 0;
    *(unsigned short *)(hdr + 2) = 0;
    *(unsigned short *)(hdr + 4) = 0;
    *(unsigned short *)(hdr + 6) = 0;
    *(unsigned short *)(hdr + 8) = (unsigned short)fn_023963F0();
    *(unsigned short *)(hdr + 0xC) = 0x80;
    *(unsigned short *)(hdr + 0xE) = 0;
    base = *pp;
    fn_02396958(hdr + 0x10, (char *)0x027D64F4, base + 0x2E8, base + 0x2E8);
    zero = 0;
    *(unsigned short *)(hdr + 0x22) = (unsigned short)zero;
    body = hdr + 0x24;
    *(unsigned int *)body = zero;
    *(unsigned int *)(body + 4) = zero;
    *(unsigned short *)(body + 8) = *(unsigned short *)(*pp + 0x300 + 0x6A);
    *(unsigned short *)(body + 0xA) = *(unsigned short *)(*pp + 0x300 + 0x78);
    cur = body + 0xC;
    base = *pp;
    bit = (unsigned int)(*(unsigned short *)(base + 0x200 + 0xFE) << 31);
    bit >>= 31;
    if (bit == 0) {
        *(unsigned short *)(base + 0x300 + 0x8E) = (unsigned short)(cur - body);
        fn_02395354((unsigned int)(cur), zero);
        at = cur + 1;
        cur = cur + 2;
        fn_02395354((unsigned int)(at), *(unsigned short *)(*pp + 0x300 + 0x1A) & 0xFF);
        i = 0;
        while (i < *(unsigned short *)(*pp + 0x300 + 0x1A)) {
            base = *pp;
            fn_02395354((unsigned int)(cur), fn_02395334(base + 0x31C + i));
            cur = cur + 1;
            i = i + 1;
        }
        fn_02395354((unsigned int)(cur + (~0u - i)), i & 0xFF);
    } else {
        *(unsigned short *)(base + 0x300 + 0x8E) = (unsigned short)zero;
    }
    cur = cur + fn_0239E784((int)cur);
    fn_02395354((unsigned int)(cur), 3);
    fn_02395354((unsigned int)(cur + 1), 1);
    fn_02395354((unsigned int)(cur + 2), *(unsigned short *)(*pp + 0x300 + 0x76) & 0xFF);
    at = cur + 3;
    *(unsigned short *)(*pp + 0x300 + 0x90) = (unsigned short)(at - body);
    *(unsigned short *)0x04808084 = (unsigned short)(*(unsigned short *)(*pp + 0x300 + 0x90) + 2);
    fn_02395354((unsigned int)(at), 5);
    fn_02395354((unsigned int)(cur + 4), 5);
    fn_02395354((unsigned int)(cur + 5), 0);
    fn_02395354((unsigned int)(cur + 6), *(unsigned short *)(*pp + 0x300 + 0x70) & 0xFF);
    fn_02395354((unsigned int)(cur + 7), 0);
    fn_02395354((unsigned int)(cur + 8), 0);
    fn_02395354((unsigned int)(cur + 9), 0);
    at = cur + 0xA;
    *(unsigned short *)(*pp + 0x300 + 0x92) = (unsigned short)(at - body);
    *(unsigned short *)(*pp + 0x300 + 0x9E) =
        (unsigned short)(*(unsigned short *)(*pp + 0x300 + 0x92) & 1);
    fn_02395354((unsigned int)(at), 0xDD);
    fn_02395354((unsigned int)(cur + 0xB), (*(unsigned short *)(*pp + 0x300 + 0x9C) + 8) & 0xFF);
    fn_02395354((unsigned int)(cur + 0xC), 0);
    fn_02395354((unsigned int)(cur + 0xD), 9);
    fn_02395354((unsigned int)(cur + 0xE), 0xBF);
    fn_02395354((unsigned int)(cur + 0xF), 0);
    base = *pp;
    bit = (unsigned int)(*(unsigned short *)(base + 0x300 + 0x16) << 31);
    bit >>= 31;
    if (bit == 1) {
        fn_02395354((unsigned int)(cur + 0x10), *(unsigned short *)(base + 0x300) & 0xFF);
        at = cur + 0x11;
        cur = cur + 0x12;
        fn_02395354((unsigned int)(at), ((int)*(unsigned short *)(*pp + 0x300) >> 8) & 0xFF);
    } else {
        fn_02395354((unsigned int)(cur + 0x10), 0xFF);
        at = cur + 0x11;
        cur = cur + 0x12;
        fn_02395354((unsigned int)(at), 0xFF);
    }
    hw = *(unsigned short *)0x0380FFF0;
    fn_02395354((unsigned int)(cur), hw & 0xFF);
    at = cur + 1;
    cur = cur + 2;
    fn_02395354((unsigned int)(at), ((unsigned int)hw >> 8) & 0xFF);
    src = *(char **)(*pp + 0x398);
    i = 0;
    while (i < *(unsigned short *)(*pp + 0x300 + 0x9C)) {
        fn_02395354((unsigned int)(cur), fn_02395334(src));
        cur = cur + 1;
        src = src + 1;
        i = i + 1;
    }
    base = *pp;
    count = *(unsigned short *)(base + 0x300 + 0x9C);
    if (*(unsigned short *)(base + 0x300 + 0x9E) != 0) {
        end = *(char **)(base + 0x398) + count;
        end = end - 1;
        j = 0;
        while (j < *(unsigned short *)(*pp + 0x300 + 0x9C)) {
            fn_02395354((unsigned int)(end + 1), fn_02395334(end));
            j = j + 1;
            end = end - 1;
        }
    }
    if ((*(unsigned short *)(*pp + 0x600 + 0x1C) & 4) != 0) {
        pair = (unsigned short *)((unsigned int)(cur + 3) & ~3u);
        pair[0] = 0xB6B8;
        pair[1] = 0x1D46;
    }
    *(unsigned short *)(*pp + 0x300 + 0xA0) = 0;
    *(unsigned short *)(hdr + 0xA) = (unsigned short)((cur + 0x1C) - body);
}

/* ---- member 0x0239F108 ---- */

void fn_0239F108(void) {
    char **pp;
    char *base;
    char *cursor;
    char *dst;
    unsigned int count;
    unsigned short *pair;
    unsigned int sum;

    pp = (char **)0x0380FFF4;
    base = *pp;
    cursor = *(char **)(base + 0x464) + 0x24 + *(unsigned short *)(base + 0x300 + 0x92);
    count = *(unsigned short *)(base + 0x300 + 0x9C);
    if (count != 0) {
        if ((*(unsigned short *)(base + 0x300 + 0x9E) & 1) != 0) {
            dst = cursor + 10;
            dst = dst - 1;
            fn_02395400(dst, *(char **)(base + 0x398), count + 2);
            fn_02395354((unsigned int)(cursor + 9),
                        ((int)*(unsigned short *)0x0380FFF0 >> 8) & 0xFF);
        } else {
            fn_02395400(cursor + 10, *(char **)(base + 0x398), count + 1);
        }
    }
    base = *pp;
    sum = *(unsigned short *)(base + 0x300 + 0x92) + 0x26;
    sum = sum + *(unsigned short *)(base + 0x300 + 0x9C);
    *(unsigned short *)(*(char **)(base + 0x464) + 0xA) = (unsigned short)sum;
    fn_02395354((unsigned int)(cursor + 1),
                (*(unsigned short *)(*pp + 0x300 + 0x9C) + 8) & 0xFF);
    base = *pp;
    if ((*(unsigned short *)(base + 0x600 + 0x1C) & 4) != 0) {
        pair = (unsigned short *)(((unsigned int)(cursor + 0xD)
                                   + *(unsigned short *)(base + 0x300 + 0x9C))
                                  & ~3u);
        pair[0] = 0xB6B8;
        pair[1] = 0x1D46;
    }
    *(unsigned short *)(*pp + 0x300 + 0xA0) = 0;
}

/* ---- member 0x0239F064 ---- */

unsigned short *fn_0239F064(unsigned short *arg, unsigned short value) {
    char *block;
    unsigned short *obj;

    block = fn_02394E7C(*(char **)0x0380FFF4 + 0x14C, 0x36);
    if (block == 0) {
        fn_02394FC4(2);
        return (unsigned short *)block;
    }
    *(unsigned short *)(block + 0xC) = 0xFFFF;
    obj = (unsigned short *)(block + 0x10);
    fn_02382CC8(*(char **)0x0380FFF4 + 0x64C, (char *)obj, 0x2C);
    obj[0x16] = value;
    obj[3] = 2;
    obj[9] = (unsigned short)(obj[3] + 0x1C);
    obj[10] = 0xA0;
    fn_023969D8((char *)obj + 0x18, arg);
    return obj;
}

/* ---- member 0x0239EF88 ---- */

unsigned short *fn_0239EF88(unsigned short *arg) {
    char **pp;
    char *block;
    unsigned short *obj;
    unsigned int head;
    unsigned int tail;

    block = fn_02394E7C(*(char **)0x0380FFF4 + 0x14C, 0x5E);
    if (block == 0) {
        fn_02394FC4(2);
        return (unsigned short *)block;
    }
    *(unsigned short *)(block + 0xC) = 0xFFFF;
    obj = (unsigned short *)(block + 0x10);
    fn_02382CC8(*(char **)0x0380FFF4 + 0x64C, (char *)obj, 0x2C);
    pp = (char **)0x0380FFF4;
    obj[0x16] = *(unsigned short *)(*pp + 0x300 + 0x78);
    obj[0x17] = *(unsigned short *)(*pp + 0x300 + 0x6C);
    head = fn_0239E83C((int)((char *)obj + 0x30));
    tail = fn_0239E784((int)((char *)obj + 0x30 + head));
    obj[3] = (unsigned short)(head + tail + 4);
    obj[9] = (unsigned short)(obj[3] + 0x1C);
    obj[10] = 0;
    fn_023969D8((char *)obj + 0x18, arg);
    return obj;
}

/* ---- member 0x0239EDE0 ---- */

int fn_0239EDE0(int a1, int a2, char *a3) {
    int v6;
    char *v8;
    int v9;
    int v16;
    unsigned int i;

    v6 = (int)fn_02383C7C(*(char **)0x0380FFF4 + 332, 96);
    if (v6 == 0) {
        fn_02383DC4(2);
        return v6;
    }
    *(unsigned short *)(v6 + 12) = 0xFFFF;
    v8 = (char *)v6 + 16;
    if (a2 == 0) {
        v9 = fn_02399630(a1);
        if (v9 == 0)
            a2 = 19;
    } else {
        v9 = 0;
    }
    fn_023833C8(*(char **)0x0380FFF4 + 0x64C, v8, 44);
    *(unsigned short *)(v8 + 44) = *(unsigned short *)(*(char **)0x0380FFF4 + 888);
    *(unsigned short *)(v8 + 46) = (unsigned short)a2;
    *(unsigned short *)(v8 + 48) = (unsigned short)v9;
    if (v9 != 0)
        *(unsigned short *)(v8 + 48) |= 0xC000;
    *(unsigned short *)(v8 + 6) = (unsigned short)(fn_0239E784((int)(v8 + 50)) + 6);
    *(unsigned short *)(v8 + 18) = (unsigned short)(*(unsigned short *)(v8 + 6) + 28);
    *(unsigned short *)(v8 + 20) = 16;
    fn_023857D8(v8 + 24, (short *)(*(int *)(*(char **)0x0380FFF4 + 736) + 28 * a1 + 4));
    a1 = (int)v8 + 20 + *(unsigned short *)(v8 + 18);
    if (a3 != 0) {
        a2 = fn_02395334(a3 + 1);
        v16 = fn_02395334(a3);
        fn_02395354((unsigned int)(a1), v16);
        v16 = a1 + 1;
        a1 = a1 + 2;
        fn_02395354((unsigned int)(v16), a2 & 0xFF);
        i = 0;
        while (i < (unsigned int)a2) {
            v16 = fn_02395334((char *)(a3 + 2) + i);
            fn_02395354((unsigned int)(a1), v16);
            ++i;
            ++a1;
        }
    } else {
        fn_02395354((unsigned int)(a1), 0);
        fn_02395354((unsigned int)(a1 + 1), 0);
    }
    return (int)v8;
}

/* ---- member 0x0239EC48 ---- */

int fn_0239EC48(int a1, int a2, char *a3) {
    int v6;
    char *v8;
    int v16;
    unsigned int i;

    v6 = (int)fn_02383C7C(*(char **)0x0380FFF4 + 332, 96);
    if (v6 == 0) {
        fn_02383DC4(2);
        return v6;
    }
    *(unsigned short *)(v6 + 12) = 0xFFFF;
    v8 = (char *)v6 + 16;
    if (a2 == 0) {
        v6 = fn_02399630(a1);
        if (v6 == 0)
            a2 = 19;
    } else {
        v6 = 0;
    }
    fn_023833C8(*(char **)0x0380FFF4 + 0x64C, v8, 44);
    *(unsigned short *)(v8 + 44) = *(unsigned short *)(*(char **)0x0380FFF4 + 888);
    *(unsigned short *)(v8 + 46) = (unsigned short)a2;
    *(unsigned short *)(v8 + 48) = (unsigned short)(v6 | 0xC000);
    *(unsigned short *)(v8 + 6) = (unsigned short)(fn_0239E784((int)(v8 + 50)) + 6);
    *(unsigned short *)(v8 + 18) = (unsigned short)(*(unsigned short *)(v8 + 6) + 28);
    *(unsigned short *)(v8 + 20) = 48;
    fn_023857D8(v8 + 24, (short *)(*(int *)(*(char **)0x0380FFF4 + 736) + 28 * a1 + 4));
    a1 = (int)v8 + 20 + *(unsigned short *)(v8 + 18);
    if (a3 != 0) {
        a2 = fn_02395334(a3 + 1);
        v16 = fn_02395334(a3);
        fn_02395354((unsigned int)(a1), v16);
        fn_02395354((unsigned int)(a1 + 1), a2 & 0xFF);
        a1 = a1 + 2;
        i = 0;
        while (i < (unsigned int)a2) {
            v16 = fn_02395334((char *)(a3 + 2) + i);
            fn_02395354((unsigned int)(a1), v16);
            ++a1;
            ++i;
        }
    } else {
        fn_02395354((unsigned int)(a1), 0);
        fn_02395354((unsigned int)(a1 + 1), 0);
    }
    return (int)v8;
}

/* ---- member 0x0239EB98 ---- */

unsigned short *fn_0239EB98(short *a1) {
    char *base;
    char *mem;
    unsigned short *v4;
    int v5;
    int v6;

    base = *(char **)0x0380FFF4;
    mem = fn_02383C7C(base + 0x14C, 90);
    if (mem == 0) {
        fn_02383DC4(2);
        return (unsigned short *)mem;
    }
    *(unsigned short *)(mem + 12) = 0xFFFF;
    v4 = (unsigned short *)(mem + 16);
    fn_023833C8(*(char **)0x0380FFF4 + 0x64C, (char *)v4, 44);
    v5 = fn_0239E83C((int)(v4 + 22));
    v6 = v5 + fn_0239E784((int)((char *)(v4 + 22) + v5));
    v4[3] = (unsigned short)v6;
    v4[9] = (unsigned short)(v6 + 28);
    v4[10] = 64;
    fn_023857D8((char *)v4 + 24, a1);
    return v4;
}
