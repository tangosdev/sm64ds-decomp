typedef volatile unsigned short vu16;

extern int fn_02382C80(int value, void *dst, int len);

static inline int MI_CpuClear16(void *dst, int len) {
    vu16 zero = 0;
    return fn_02382C80(zero, dst, len);
}

int fn_023A40A4(void) {
    return MI_CpuClear16(*(unsigned char **)0x0380FFF4 + 0x200, 0xC8);
}
