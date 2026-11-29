




typedef struct {
    int pad00;
    int v04;
} arg_02392094_t;
void fn_02392094(arg_02392094_t *a) {
    extern void *fn_0238E688(void);
    extern unsigned short *fn_0238FC90(unsigned short *a1, unsigned short a2);
    extern int fn_02392058(int a1, int a2);
    extern unsigned short *fn_0238DE4C(void);
    extern int fn_0238DEF4(unsigned short *msg);
    unsigned short buf[256];
    unsigned short *res;
    fn_0238E688();
    res = fn_0238FC90(buf, a->v04);
    if (res[2] != 0) {
        fn_02392058(0x215, res[2]);
    } else {
        unsigned short *msg = fn_0238DE4C();
        msg[0] = 0x19;
        msg[1] = 0;
        fn_0238DEF4(msg);
    }
}



int fn_02392058(int a1, int a2) {
    extern short *fn_0238DE4C(void);
    extern int fn_0238DEF4(short *);
    short *msg = fn_0238DE4C();
    msg[0] = 25;
    msg[1] = 1;
    msg[2] = a1;
    msg[3] = a2;
    return fn_0238DEF4(msg);
}
