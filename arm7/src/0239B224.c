typedef volatile unsigned short vu16;

extern int fn_02382C80(int value, char *dst, int len);

static inline int MI_CpuClear16(char *dst, int len) {
    vu16 zero = 0;
    return fn_02382C80(zero, dst, len);
}

int fn_0239B224(void) {
    return MI_CpuClear16(*(char **)0x0380FFF4 + 0x3BC, 0x20);
}
