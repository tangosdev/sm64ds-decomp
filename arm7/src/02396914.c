typedef volatile unsigned int vu32;

extern int fn_023965A8(void);
extern int fn_023830B4(int value, void *dst, int len);
extern int *unk_380FFF4;

static inline int MI_CpuClear32(void *dst, int len) {
    vu32 zero = 0;
    return fn_023830B4(zero, dst, len);
}

int fn_02396914(void) {
    fn_023965A8();
    return MI_CpuClear32((char *)unk_380FFF4 + 0x4F4, 0xB4);
}
