





typedef struct {
    int pad00;
    unsigned short s04;
    unsigned short s06;
    unsigned short s08;
} arg_02392134_t;
void fn_02392134(arg_02392134_t *a) {
    extern void *fn_0238E688(void);
    extern unsigned short *fn_0238FA8C(unsigned short *a1, unsigned short a2, unsigned short a3, int a4, int a5);
    extern unsigned short *fn_0238FDBC(unsigned short *a1, short a2);
    extern int fn_023920F8(unsigned short a1, unsigned short a2);
    extern unsigned short *fn_0238DE4C(void);
    extern int fn_0238DEF4(unsigned short *msg);
    unsigned short buf[256];
    char *base = (char *)fn_0238E688();
    char *hi = base + 0x1000;
    int *outer = *(int **)(hi + 0x610);
    unsigned short *r = fn_0238FA8C(buf, 1, a->s04, (a->s06 == 1) ? 10 : 20, a->s08);
    if (r[2] != 0) {
        fn_023920F8(0x309, r[2]);
    } else {
        unsigned short *q = (unsigned short *)*outer;
        if (*q == 4)
            goto plain;
        *q = 4;
        r = fn_0238FDBC(buf, 0);
        if (r[2] != 0)
            fn_023920F8(0x204, r[2]);
        else {
plain:
            unsigned short *msg = fn_0238DE4C();
            msg[0] = 0x1A;
            msg[1] = 0;
            fn_0238DEF4(msg);
        }
    }
}



int fn_023920F8(unsigned short a1, unsigned short a2) {
    extern unsigned short *fn_0238DE4C(void);
    extern int fn_0238DEF4(unsigned short *msg);
    unsigned short *msg = fn_0238DE4C();
    msg[0] = 0x1A;
    msg[1] = 1;
    msg[2] = a1;
    msg[3] = a2;
    return fn_0238DEF4(msg);
}
