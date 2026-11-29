typedef volatile unsigned short vu16;

extern int *dat_0380FFF4;
extern int fn_02382C80(int value, void *dst, int len);
extern int fn_0239A284(int, void *);
extern int fn_0239A98C(int, int);
extern unsigned short unk_27D680C[];

static inline int MI_CpuClear16(void *dst, int len) {
    vu16 zero = 0;
    return fn_02382C80(zero, dst, len);
}

int fn_0239A434(void) {
    char *table = *(char **)((char *)dat_0380FFF4 + 0x2E0);
    unsigned short count = *(unsigned short *)((char *)dat_0380FFF4 + 0x2E6);
    unsigned int i;

    MI_CpuClear16(table, count * 28);
    MI_CpuClear16((char *)dat_0380FFF4 + 0x4E8, 12);

    *(unsigned short *)(table + 0x1A) = 0xFFFF;
    i = 1;
    while (i < *(unsigned short *)((char *)dat_0380FFF4 + 0x2E6)) {
        *(unsigned short *)(table + i * 28 + 0x1A) = 0xFFFF;
        i++;
    }
    fn_0239A284(0, unk_27D680C);
    return fn_0239A98C(0, 0x40);
}
