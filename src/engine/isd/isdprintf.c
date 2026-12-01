/* IS-NITRO debug printf: the formatter core, its soft-double helpers, and
 * the small integer/string output helpers. func_0206ccd8 in cstd3.cpp is the
 * variadic entry point; isdconsole.c provides the byte sink callback. The
 * defer_codegen pragma is load-bearing: it makes the opt_common_subs brackets
 * positional and emits the functions in this source order. */
#include "types.h"

/* Load-bearing: deleting this changes the formatter and six helper bodies. */
#pragma optimize_for_size on
#pragma defer_codegen off

#define READ8(a) ((((int)(a)) & 1) ? (((*(u16 *)((a) - 1)) & 0xff00) >> 8) : ((*(u16 *)(a)) & 0xff))
#define READ8u(a) ((((int)(a)) & ((unsigned int)1)) ? (((*(u16 *)((a) - 1)) & 0xff00) >> 8) : ((*(u16 *)(a)) & 0xff))
#define WRITE8(a, v) \
    if (((int)(a)) & 1) \
        *(u16 *)((a) - 1) = (*(u16 *)((a) - 1) & 0xff) | (((v) & 0xff) << 8); \
    else \
        *(u16 *)(a) = (*(u16 *)(a) & 0xff00) | ((v) & 0xff)

typedef void (*WriteFn)(void *self, const char *buf, int len);
struct Stream {
    char pad[0x10];
    WriteFn fn;
};
struct Ieee754DoubleBytes {
    u8 fractionLow[6];
    u8 exponentLowAndFractionHigh;
    u8 signAndExponent;
};

static inline int ReadByteExp(const void *a) {
    int p = (int)a;
    if (p & 1)
        return (*(unsigned short *)(p - 1) & 0xff00) >> 8;
    else
        return *(unsigned short *)p & 0xff;
}
static inline int ReadByteStr(const void *a) {
    unsigned p = (unsigned)a;
    if (p & 1)
        return (*(unsigned short *)(p - 1) & 0xff00) >> 8;
    return *(unsigned short *)p & 0xff;
}
static inline char *pad(char *a, int b) {
    return a + b;
}
static inline int imin(int a, int b) {
    if (a <= b)
        return a;
    return b;
}
static inline u64 shr_n_mult10(u64 x, int n, int *pj) {
    for (*pj = 0; *pj < n; (*pj)++)
        x >>= 1;
    return x;
}
static inline u64 shr_n_add(u64 x, int n, int *pj) {
    int lim;
    int k;
    lim = n;
    for (k = 0; k < lim; k++)
        x >>= 1;
    *pj = k;
    return x;
}

/* Action for each parser state and class, then the class of each byte. */
u16 data_0209a0a0[8][9] = {
    0, 2, 3, 1, 4, 0, 2, 6, 7, 0, 2, 3, 0, 4, 0, 2, 6, 7, 0, 3, 3, 0, 4, 0,
    0, 6, 7, 0, 5, 5, 0, 0, 0, 0, 6, 7, 0, 5, 5, 0, 0, 0, 0, 6, 7, 0, 0, 0,
    0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
u16 data_0209a130[0x100] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    6, 0, 0, 6, 0, 3, 0, 0, 0, 0, 5, 6, 0, 6, 4, 0, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 8, 8, 8, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 8, 8, 8, 8, 8, 8, 7, 8, 0, 0, 7, 0, 0, 8, 0, 0, 0, 8, 0, 8, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
extern const char data_02086880[20];
extern const char data_02086894[12];

void func_0206a928(struct Stream *ctx, const char *fmt, int **ap);
/* Extract the leading decimal digit from a positive soft-double. */
int func_0206bc8c(u64 d);
/* Divide a soft-double by ten; mode 0 is the comparison form. */
u64 func_0206bdb4(u64 d, int mode);
u64 func_0206c244(u64 d);
/* Add two non-negative soft-doubles. */
u64 func_0206c51c(u64 a, u64 b);
/* Read the biased exponent from a soft-double bit pattern. */
int func_0206c8b4(u64 x);
/* Read the sign bit from a soft-double bit pattern. */
int func_0206c90c(u64 x);
/* Divide by the small radixes used by the formatter. */
unsigned int func_0206c93c(unsigned int x, unsigned int base);
/* Write field-padding spaces through the output callback. */
void func_0206c9f4(struct Stream *s, unsigned int n);
/* strlen for the formatter's byte-oriented string accesses. */
int func_0206ca44(const char *s);

/* Format one variadic debug message in 64-byte chunks. */
/* Load-bearing: this body's retail instruction selection leaves common subexpressions in place. */
#pragma opt_common_subs off
void func_0206a928(struct Stream *ctx, const char *fmt, int **ap) {
    int conv;
    int isg;
    int npfx;
    int radix;
    int letteroff;
    int nbuf;
    int width;
    u64 v;
    int epos;
    int fwidth;
    int nfrac;
    int sch;
    int fi;
    int i;
    int ch;
    int ech;
    u64 v2;
    int k;
    int nz;
    int strip;
    int pfx0;
    int pfx1;
    int lim;
    u32 e8;
    int j;
    int state;
    int flags;
    int prec;
    int c;
    char *fp;
    char *p;
    char *b;
    int ndig;
    int exp;
    int len;
    int act;
    u32 cls;
    int *ip;
    u64 r;
    int cc;
    u64 d;
    char buf[64];
    char frac[64];

    conv = 2;
    flags = 0;
    letteroff = 0;
    width = -1;
    prec = -1;
    state = 0;
    nbuf = 0;

    for (;;) {
        c = READ8(fmt);
        if (c == 0)
            break;
        fmt++;
        if (state == 0) {
            if (c == '%') {
                if (nbuf != 0) {
                    ctx->fn(ctx, buf, nbuf);
                    nbuf = 0;
                }
                flags = 0;
                state = 1;
                width = 0;
                prec = -1;
            } else {
                p = buf + nbuf;
                WRITE8(p, c);
                nbuf++;
                if (nbuf == 64) {
                    ctx->fn(ctx, buf, nbuf);
                    nbuf = 0;
                }
            }
            continue;
        }

        cls = data_0209a130[c] & 0xff;
        act = data_0209a0a0[state - 1][cls] & 0xff;
        switch (act) {
        case 0:
            break;
        case 1:
            p = buf + nbuf;
            WRITE8(p, c);
            nbuf++;
            if (nbuf == 64) {
                ctx->fn(ctx, buf, nbuf);
                nbuf = 0;
            }
            state = 0;
            break;
        case 2:
            state = 2;
            switch (c) {
            case '+':
                flags |= 2;
                break;
            case '-':
                flags |= 1;
                break;
            case ' ':
                flags |= 8;
                break;
            case '#':
                flags |= 0x10;
                break;
            case '0':
                flags |= 4;
                break;
            }
            break;
        case 3:
            state = 3;
            if (width == -1)
                width = c - '0';
            else
                width = width * 10 + (c - '0');
            break;
        case 4:
            state = 4;
            break;
        case 5:
            state = 5;
            if (prec == -1)
                prec = c - '0';
            else
                prec = prec * 10 + (c - '0');
            break;
        case 6:
            state = 6;
            break;
        case 7:
            state = 7;
            switch (c) {
            case 'b':
                conv = 4;
                break;
            case 'c':
                conv = 1;
                break;
            case 's':
                conv = 0;
                break;
            case 'd':
            case 'i':
                conv = 2;
                break;
            case 'u':
                conv = 3;
                break;
            case 'o':
                conv = 5;
                break;
            case 'x':
                conv = 6;
                break;
            case 'X':
                conv = 7;
                break;
            case 'f':
                conv = 10;
                break;
            case 'e':
                conv = 8;
                break;
            case 'E':
                conv = 9;
                break;
            case 'g':
                conv = 11;
                break;
            case 'G':
                conv = 12;
                break;
            }
            break;
        }

        if (state != 7)
            continue;

        switch (conv) {
        case 1:
            *ap += 1;
            cc = (*ap)[-1];
            ctx->fn(ctx, (char *)&cc, 1);
            break;
        case 0: {
            const char *s;
            int len;
            int left;
            *ap += 1;
            s = (char *)(*ap)[-1];
            if (s == 0)
                s = data_02086894;
            len = func_0206ca44(s);
            left = flags & 1;
            if (!left) {
                if (len < width)
                    func_0206c9f4(ctx, width - len);
            }
            ctx->fn(ctx, s, len);
            if (left) {
                if (len < width)
                    func_0206c9f4(ctx, width - len);
            }
            break;
        }
            {
                int w;
                char *p;
                unsigned int q;
                unsigned int dig;
                int n;
                int len;
            case 2:
                *ap += 1;
                n = (*ap)[-1];
                if (n < 0) {
                    flags |= 0x4000;
                    n = -n;
                }
                flags |= 0x1000;
                radix = 10;
                goto number;
            case 3:
                *ap += 1;
                n = (*ap)[-1];
                flags |= 0x2000;
                radix = 10;
                goto number;
            case 4:
                *ap += 1;
                n = (*ap)[-1];
                flags |= 0x2000;
                radix = 2;
                goto number;
            case 5:
                *ap += 1;
                n = (*ap)[-1];
                flags |= 0x2000;
                radix = 8;
                goto number;
            case 6:
                *ap += 1;
                n = (*ap)[-1];
                flags |= 0x2000;
                letteroff = 39;
                radix = 16;
                goto number;
            case 7:
                *ap += 1;
                n = (*ap)[-1];
                flags |= 0x2000;
                radix = 16;
                letteroff = 7;
            number:
                w = width;
                if (width > 60)
                    w = 60;
                p = buf + 63;
                if (prec == -1)
                    prec = 1;
                else if (prec > 58)
                    prec = 58;
                while (prec-- > 0 || n != 0) {
                    q = func_0206c93c(n, radix);
                    dig = n - q * radix + '0';
                    if (dig > '9')
                        dig += letteroff;
                    n = q;
                    WRITE8(p, dig);
                    p--;
                }
                npfx = 0;
                if (radix != 10) {
                    if (flags & 0x10) {
                        if (conv == 6) {
                            pfx0 = '0';
                            pfx1 = 'x';
                            npfx = 2;
                        } else if (conv == 7) {
                            pfx0 = '0';
                            pfx1 = 'X';
                            npfx = 2;
                        } else if (conv == 5) {
                            pfx0 = '0';
                            npfx = 1;
                        } else if (conv == 4) {
                            pfx0 = '0';
                            pfx1 = 'b';
                            npfx = 2;
                        }
                    }
                } else {
                    if (flags & 0x4000) {
                        pfx0 = '-';
                        npfx = 1;
                    } else if (flags & 2) {
                        pfx0 = '+';
                        npfx = 1;
                    } else if (flags & 8) {
                        pfx0 = ' ';
                        npfx = 1;
                    }
                }
                w -= (buf + 63 - p) - npfx;
                if (w > 0 && (flags & 4)) {
                    i = 0;
                    if (w > 0) {
                        for (; i < w; i++) {
                            WRITE8(p, '0');
                            p--;
                        }
                    }
                }
                if (npfx != 0) {
                    if (npfx == 2) {
                        WRITE8(p, pfx1);
                        p--;
                    }
                    WRITE8(p, pfx0);
                    p--;
                }
                len = buf + 63 - p;
                if (w > 0 && !(flags & 5))
                    func_0206c9f4(ctx, w);
                ctx->fn(ctx, p + 1, len);
                if (w > 0 && (flags & 1))
                    func_0206c9f4(ctx, w);
                break;
            }
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
            *ap += 2;
            fp = buf + 63;
            ip = *ap;
            c = ip[-2];
            fwidth = width;
            ((u32 *)&d)[1] = ip[-1];
            ndig = 0;
            ((u32 *)&d)[0] = c;
            sch = 0;
            nz = 0;
            strip = 1;
            flags |= 0x2000;
            /* Record a negative sign, then clear it in the magnitude. */
            b = (char *)&((struct Ieee754DoubleBytes *)&d)->signAndExponent;
            if (READ8(b) & 0x80) {
                flags |= 0x4000;
                b = (char *)&((struct Ieee754DoubleBytes *)&d)->signAndExponent;
                ch = READ8(b) & 0x7f;
                b = (char *)&((struct Ieee754DoubleBytes *)&d)->signAndExponent;
                if (((int)b) & 1)
                    *(u16 *)(b - 1) = (*(u16 *)(b - 1) & 0xff) | (ch << 8);
                else
                    *(u16 *)b = (*(u16 *)b & 0xff00) | ch;
            }
            v = d;
            if (width > 60)
                fwidth = 60;
            if (func_0206c8b4(v) < 0x3ff) {
                exp = 0;
                while (func_0206c8b4(v) < 0x3ff) {
                    v = func_0206c244(v);
                    exp--;
                }
            } else if (func_0206c8b4(func_0206bdb4(v, 0)) >= 0x3ff) {
                exp = 0;
                while (func_0206c8b4(func_0206bdb4(v, 0)) >= 0x3ff) {
                    v = func_0206bdb4(v, 1);
                    exp++;
                }
            } else {
                exp = 0;
            }
            if (conv == 10) {
                if (exp > 58 - prec)
                    conv = 8;
            }
            cls = conv - 11;
            if (cls <= 1)
                isg = 1;
            else
                isg = 0;
            if (prec == -1)
                prec = 6;
            if (prec > 58)
                prec = 58;
            if (cls <= 1) {
                if (exp < -4 || exp >= prec) {
                    conv = (conv == 11) ? 8 : 9;
                } else {
                    conv = 10;
                }
            }
            nfrac = prec;
            if (isg == 1) {
                if (prec == 0)
                    nfrac = 1;
                nfrac -= (conv == 10) ? exp + 1 : 1;
            }
            e8 = conv - 8;
            if (e8 <= 1)
                d = v;
            r = 0x4014000000000000ULL;
            for (fi = 0; fi <= nfrac; fi++)
                r = func_0206bdb4(r, 1);
            d = func_0206c51c(d, r);
            if (e8 <= 1) {
                if (isg == 0 || exp != 0) {
                    if (exp >= 0) {
                        epos = 1;
                    } else {
                        exp *= -1;
                        epos = 0;
                    }
                    for (j = 0; j < 3; j++) {
                        ech = exp - func_0206c93c(exp, 10) * 10 + '0';
                        exp = func_0206c93c(exp, 10);
                        WRITE8(fp, ech);
                        fp--;
                        ndig++;
                    }
                    ch = epos ? '+' : '-';
                    WRITE8(fp, ch);
                    b = fp - 1;
                    ch = (conv == 8) ? 'e' : 'E';
                    WRITE8(b, ch);
                    fp -= 2;
                    ndig += 2;
                }
            }
            v2 = d;
            k = 0;
            while (nfrac > 0) {
                v2 = func_0206c244(v2);
                ch = (u8)(func_0206bc8c(v2) + '0');
                b = frac + k;
                WRITE8(b, ch);
                if (READ8(b) < '0') {
                    WRITE8(b, '0');
                }
                k++;
                nfrac--;
            }
            while (k > 0) {
                k--;
                if (isg == 1 && strip != 0) {
                    b = frac + k;
                    if (READ8(b) == '0')
                        continue;
                }
                strip = 0;
                b = frac + k;
                ch = READ8(b);
                WRITE8(fp, ch);
                fp--;
                ndig++;
            }
            if (strip == 0 || (flags & 0x10)) {
                WRITE8(fp, '.');
                fp--;
                ndig++;
            }
            lim = 58 - prec;
            while (exp > lim) {
                nz++;
                d = func_0206bdb4(d, 1);
                exp--;
            }
            ch = (u8)(func_0206bc8c(d) + '0');
            if (ch < '0')
                ch = '0';
            d = func_0206bdb4(d, 0);
            c = (u8)ch;
            WRITE8(fp, c);
            fp--;
            ndig++;
            while (func_0206c8b4(d) >= 0x3ff) {
                ch = (u8)(func_0206bc8c(d) + '0');
                if (ch < '0')
                    ch = '0';
                d = func_0206bdb4(d, 0);
                c = (u8)ch;
                WRITE8(fp, c);
                fp--;
                ndig++;
            }
            npfx = 0;
            if (flags & 0x4000) {
                sch = '-';
                npfx = 1;
                ndig++;
            } else if (flags & 2) {
                sch = '+';
                npfx = 1;
                ndig++;
            } else if (flags & 8) {
                sch = ' ';
                npfx = 1;
                ndig++;
            }
            fwidth -= ndig;
            if (fwidth > 0 && (flags & 4)) {
                i = 0;
                if (fwidth > 0) {
                    for (; i < fwidth; i++) {
                        WRITE8(fp, '0');
                        fp--;
                    }
                }
            }
            if (npfx != 0) {
                WRITE8(fp, sch);
                fp--;
            }
            len = buf + 63 - fp;
            if (fwidth > 0 && !(flags & 5))
                func_0206c9f4(ctx, fwidth);
            while (len > 0) {
                fp++;
                if (READ8(fp) == '.') {
                    while (nz > 0) {
                        ctx->fn(ctx, data_02086894 + 8, 1);
                        nz--;
                    }
                }
                ctx->fn(ctx, fp, 1);
                len--;
            }
            if (fwidth > 0 && (flags & 1))
                func_0206c9f4(ctx, fwidth);
            break;
        }
        state = 0;
    }
    if (nbuf != 0)
        ctx->fn(ctx, buf, nbuf);
}
/* Load-bearing: restoring the default here keeps func_0206bdb4's retail body. */
#pragma opt_common_subs on

int func_0206bc8c(u64 d) {
    unsigned digit;
    int max;
    int j;
    u64 mant;
    int idx;
    int i;
    u64 t;
    int exp;
    char *p;
    int count;
    char *q;

    exp = func_0206c8b4(d);
    mant = 0;
    q = (char *)(&d);
    q = pad(q, 6);
    mant |= 0x10;
    mant |= READ8(q) & ((i = 5), 15);
    for (; i >= 0; i--) {
        p = pad((char *)(&d), i);
        mant <<= 8;
        mant |= READ8(p);
    }

    idx = exp - 0x3fe;
    max = 53;
    digit = 0;
    for (i = 0; i < imin(idx, max); i++) {
        digit <<= 1;
        t = mant;
        count = 52 - i;
        for (j = 0; j < count; j++)
            t >>= 1;
        if ((t & 1) != 0)
            digit++;
        if (digit >= 10u)
            digit -= 10u;
    }
    return digit;
}

u64 func_0206bdb4(u64 d, int mode) {
    int sign;
    int exp;
    u64 m;
    int i;
    char *q;
    char *p;
    u64 acc;
    int c35;
    int lim;
    u64 out;
    unsigned exp2;
    int cnt;
    int fpflag;
    u64 mm;
    int k;
    u64 t;
    int n;
    int j;
    u64 s;
    int b;

    sign = func_0206c90c(d);
    exp = func_0206c8b4(d);
    m = 0;
    q = (char *)(&d);
    q = pad(q, 6);
    m |= 0x10;
    m |= READ8(q) & ((i = 5), 15);
    for (; i >= 0; i--) {
        p = pad((char *)(&d), i);
        m <<= 8;
        m |= READ8(p);
    }

    exp2 = exp - 0x3fd;
    if (exp >= 3)
        exp -= 3;
    else
        exp = 0;
    c35 = 53;
    m |= 0x0010000000000000ULL;
    acc = 0;
    cnt = 0;
    i = 0;
    if (mode == 0)
        fpflag = 1;
    else
        fpflag = 0;

    while (i < (((int)exp2 <= 53 && fpflag) ? (int)exp2 : c35)) {
        acc <<= 1;
        n++;
        n--;
        cnt <<= 1;
        t = m;
        for (k = 0, lim = 52 - i; k < lim; k++)
            t >>= 1;
        if ((t & 1) != 0)
            cnt += 1;
        if ((unsigned)cnt >= 5u) {
            acc += 1;
            cnt -= 5;
        }
        i++;
    }
    if (cnt != 0)
        acc += 1;

    n = 53 - i;
    for (k = 0; k < n; k++)
        acc <<= 1;

    if ((int)exp2 >= 3)
        exp2 -= 3;
    else
        exp2 = 0;

    m -= acc;

    if (mode == 0) {
        n = 53 - (int)exp2;
        for (k = 0; k < n; k++)
            m >>= 1;
        for (k = 0; k < n; k++)
            m <<= 1;
    }

    while (((m >> 52) & 1) == 0 && m != 0) {
        exp -= 1;
        m <<= 1;
    }

    mm = m & 0x000fffffffffffffULL;
    if (mm == 0) {
        if (exp < 0x3ff) {
            if (mode == 0) {
                sign = 0;
                exp = 0;
            }
        }
    }

    out = 0;

    q = pad((char *)(&out), 7);
    b = READ8(q) | (sign << 7);
    q = pad((char *)(&out), 7);
    WRITE8(q, b);

    q = pad((char *)(&out), 7);
    b = READ8(q) | (exp >> 4);
    q = pad((char *)(&out), 7);
    WRITE8(q, b);

    q = pad((char *)(&out), 6);
    b = READ8(q) | ((exp & 15) << 4);
    q = pad((char *)(&out), 6);
    WRITE8(q, b);

    for (i = 6; i >= 0; i--) {
        m = mm;
        c35 = i << 3;
        for (k = 0; k < c35; k++)
            m >>= 1;
        p = pad((char *)(&out), i);
        b = READ8u(p) | ((int)m & 0xff);
        p = pad((char *)(&out), i);
        WRITE8(p, b);
    }
    return out;
}

/* Multiply a soft-double by ten. */
/* Load-bearing: this body's retail instruction selection leaves common subexpressions in place; later bodies are unaffected. */
#pragma opt_common_subs off
u64 func_0206c244(u64 d) {
    int sign;
    int exp;
    int i;
    int j;
    int b;
    u64 t;
    u64 mant;
    u64 out;
    char *q;
    char *p;

    sign = func_0206c90c(d);
    exp = func_0206c8b4(d);
    {
        u64 *pm = &mant;
        *pm = 0;
    }
    q = (char *)&d;
    q = pad(q, 6);
    mant |= 0x10;
    mant |= READ8(q) & ((i = 5), 15);
    for (; i >= 0; i--) {
        p = pad((char *)&d, i);
        mant <<= 8;
        mant |= READ8(p);
    }
    mant |= 0x0010000000000000ULL;
    t = mant >> 2;
    exp += 3;
    mant += t;
    while (((mant >> 53) & 1) != 0) {
        mant >>= 1;
        exp++;
    }
    out = 0;
    q = pad((char *)&out, 7);
    t = READ8(q) | (sign << 7);
    q = pad((char *)&out, 7);
    WRITE8(q, t);
    q = pad((char *)&out, 7);
    t = READ8(q) | (exp >> 4);
    q = pad((char *)&out, 7);
    WRITE8(q, t);
    q = pad((char *)&out, 6);
    b = READ8(q);
    b |= (exp & 15) << 4;
    q = pad((char *)&out, 6);
    WRITE8(q, b);
    mant &= 0x000fffffffffffffULL;

    for (i = 6; i >= 0; i--) {
        t = shr_n_mult10(mant, i << 3, &j);
        q = pad((char *)&out, i);
        b = READ8(q) | (t & 0xff);
        WRITE8(q, b);
    }

    return out;
}

u64 func_0206c51c(u64 a, u64 b) {
    int tmp;
    int expb;
    int i;
    int j;
    u64 manta;
    u64 mantb;
    u64 out;
    u64 t;
    char *q;
    int bb;
    char *p;
    int exp;

    {
        tmp = func_0206c8b4(a);
        manta = 0;
        exp = tmp;
    }
    expb = func_0206c8b4(b);
    mantb = 0;
    q = (char *)(&a);
    q = pad(q, 6);
    manta |= 0x10;
    manta |= READ8(q) & ((i = 5), 15);
    do {
        p = pad((char *)(&a), i);
        manta <<= 8;
        manta |= READ8(p);
    } while (--i >= 0);
    q = (char *)(&b);
    q = pad(q, 6);
    mantb |= 0x10;
    mantb |= READ8(q) & ((i = 5), 15);
    do {
        p = pad((char *)(&b), i);
        mantb <<= 8;
        mantb |= READ8(p);
    } while (--i >= 0);
    if (exp == 0 && manta == 0)
        return b;
    if (expb == 0 && mantb == 0)
        return a;
    manta |= 0x0010000000000000ULL;
    mantb |= 0x0010000000000000ULL;
    i = 0;
    if (exp >= expb) {
        for (; i < exp - expb; i++)
            mantb >>= 1;
        /* Kept (#821 r63): the ROM reads mantb back through memory for the
           sum. `mantb = manta + mantb` and `mantb += manta` differ by 44
           words; only a pointer alias of mantb matches, and a const one is
           the same launder without the volatile. */
        {
            /* Kept (#821 r79): an inline get64(&mantb) read, an inline add64(manta, mantb), and
               get64 as the left operand are 90, 44 and 90 words off. */
            volatile u64 *pb = &mantb;
            mantb = manta + *pb;
        }
    } else {
        exp = expb - exp;
        for (; i < exp; i++)
            manta >>= 1;
        exp = expb;
        {
            volatile u64 *pb = &mantb;
            mantb = manta + *pb;
        }
    }
    while (((mantb >> 53) & 1) != 0) {
        mantb >>= 1;
        exp++;
    }
    out = 0;
    q = pad((char *)&out, 7);
    t = READ8(q) | (exp >> 4);
    q = pad((char *)&out, 7);
    WRITE8(q, t);
    q = pad((char *)&out, 6);
    bb = READ8(q);
    bb |= (exp & 15) << 4;
    q = pad((char *)&out, 6);
    WRITE8(q, bb);
    mantb &= 0x000fffffffffffffULL;
    for (i = 6; i >= 0; i--) {
        t = shr_n_add(mantb, i << 3, &j);
        q = pad((char *)&out, i);
        bb = READ8u(q) | ((int)t & 0xff);
        WRITE8(q, bb);
    }
    return out;
}

int func_0206c8b4(u64 x) {
    int hi, lo;

    hi = ReadByteExp((u8 *)&x + 7);
    lo = ReadByteExp((u8 *)&x + 6);

    return ((hi & 0x7f) << 4) + (lo >> 4);
}

int func_0206c90c(u64 x) {
    char *q = (char *)&x + 7;
    int hi;
    if ((int)q & 1)
        hi = (*(u16 *)(q - 1) & 0xff00) >> 8;
    else
        hi = *(u16 *)q & 0xff;
    return hi & 0x80;
}

unsigned int func_0206c93c(unsigned int x, unsigned int base) {
    unsigned int q, lo, hi;
    switch (base) {
    case 2:
        return x >> 1;
    case 8:
        return x >> 3;
    case 16:
        return x >> 4;
    case 10:
        lo = x & 0xffff;
        hi = x >> 16;
        q = hi * 0x1999 + ((hi * 0x9999 + lo * 0x1999) >> 16);
        if (x >= 10) {
            base = x - 9;
            x = 10;
            while (q * x < base) {
                q++;
            }
        }
        return q;
    }
    return 0;
}

void func_0206c9f4(struct Stream *self, unsigned int n) {
    while (n != 0) {
        int chunk = 16;
        if (n < 16)
            chunk = n;
        self->fn(self, data_02086880, chunk);
        n -= chunk;
    }
}

int func_0206ca44(const char *s) {
    unsigned p = (unsigned)s;
    int count = 0;
    while (ReadByteStr((const void *)p) != 0) {
        count++;
        p++;
    }
    return count;
}

/* Sixteen spaces: func_0206c9f4 writes them through the stream callback up
   to 16 bytes at a time to pad fields to width. */
const char data_02086880[20] = "                ";

/* The printf %s fallback for a null argument, then the single-character
   zero string the float conversions pad with, at +8. */
const char data_02086894[12] = {
    '(', 'n', 'u', 'l', 'l', ')', 0, 0, '0', 0, 0, 0,
};
