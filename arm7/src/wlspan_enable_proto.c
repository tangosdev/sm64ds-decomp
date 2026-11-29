#pragma scheduling off
#pragma opt_propagation off





void fn_02393F40(int *a1) {
    extern void *fn_0238E688(void);
    extern void fn_02393E94(void);
    extern void fn_02389D60(int code);
    extern unsigned short *fn_0238DE4C(void);
    extern int fn_0238DEF4(unsigned short *msg);
    char *base = (char *)fn_0238E688();
    int saved = a1[1];
    char *hi = base + 0x1000;
    *(int *)(hi + 0x610) = saved;
    int *obj = *(int **)(hi + 0x610);
    obj[0] = a1[2];
    obj[2] = a1[3];
    fn_02393E94();
    fn_02389D60(0xF);
    *(unsigned short *)obj[0] = 1;
    unsigned short *msg = fn_0238DE4C();
    msg[0] = 3;
    msg[1] = 0;
    fn_0238DEF4(msg);
}

#pragma opt_propagation off





void fn_02393E94(void) {
    extern void *fn_0238E688(void);
    extern void fn_02382C80(unsigned short count, void *dst, int n);
    extern void fn_0238244C(void *p);
    extern void fn_02381874(void *p);
    extern void fn_02392C58(void);
    volatile unsigned short one;
    char *base = (char *)fn_0238E688();
    char *hi = base + 0x1000;
    char **pp = *(char ***)(hi + 0x610);
    *(int *)(*pp + 0x10) = 0;
    *(int *)(*pp + 0x18) = 0;
    *(int *)(*pp + 0x14) = 0;
    *(unsigned short *)(*pp + 0x92) = 0;
    *(unsigned short *)(*pp + 0x94) = 0;
    *(unsigned short *)(*pp + 0x96) = 0;
    *(unsigned short *)(*pp + 0x18E) = 0;
    *(unsigned short *)(*pp + 0x190) = 0;
    one = 1;
    fn_02382C80(one, *pp + 0x1F4, 0x200);
    fn_0238244C(*pp + 0x58);
    fn_02381874(*pp + 0x918);
    fn_02392C58();
}
