extern char *fn_0238E688(void);
extern unsigned short *fn_0238FA8C(unsigned short *buf, unsigned short a2,
                                   unsigned short a3, unsigned short a4,
                                   unsigned short a5);
extern int fn_023921F0(int command, int status);
extern unsigned short *fn_0238DE4C(void);
extern int fn_0238DEF4(unsigned short *msg);

void fn_0239222C(void) {
    unsigned short buf[256];
    char *base;
    unsigned short **obj;
    unsigned short *res;
    unsigned short st;
    unsigned short *msg;

    base = fn_0238E688();
    base += 0x1000;
    obj = *(unsigned short ***)(base + 0x610);

    res = fn_0238FA8C(buf, 0, 0, 0x14, 1);
    st = res[2];
    if (st != 0) {
        fn_023921F0(0x309, st);
        return;
    }

    **obj = 2;

    msg = fn_0238DE4C();
    msg[0] = 0x1B;
    msg[1] = 0;
    fn_0238DEF4(msg);
}
