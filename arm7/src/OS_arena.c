/* OS arena management (ARM7). */

extern unsigned SDK_WRAM_ARENA_LO;
extern int SDK_IRQ_STACKSIZE;
extern int SDK_SYS_STACKSIZE;
extern int dword_3806FA4;

int fn_023819D8(void);
int fn_023819C4(int a1);
int fn_023819B0(int a1);
int fn_02381940(int a1);
int fn_023818E8(int a1);
int fn_023818D4(int a1, int a2);
int fn_023818C0(int a1, int a2);

/* 0x023819D8 */
int fn_023819D8(void) {
    int result = dword_3806FA4;
    if (result != 0)
        return result;
    dword_3806FA4 = 1;
    fn_023818D4(1, fn_02381940(1));
    fn_023818C0(1, fn_023818E8(1));
    fn_023818D4(7, fn_02381940(7));
    fn_023818C0(7, fn_023818E8(7));
    fn_023818D4(8, fn_02381940(8));
    return fn_023818C0(8, fn_023818E8(8));
}

/* 0x023819C4 */
int fn_023819C4(int a1) {
    int *p = (int *)(a1 << 2);
    int *q = p + 0x9C0000;
    q += 0x3FC00;
    return q[0x371];
}

/* 0x023819B0 */
int fn_023819B0(int a1) {
    char *p = (char *)0x2700000 + (a1 << 2);
    p += 0xFF000;
    return *(int *)(p + 0xDA0);
}

/* 0x02381940 */
int fn_02381940(int a1) {
    int irqStackLo;
    int size;
    switch (a1) {
    case 1:
        return 0x027FF000;
    case 7:
        return 0x03800000;
    case 8:
        irqStackLo = 0x0380FF80 - (int)&SDK_IRQ_STACKSIZE;
        size = (int)&SDK_SYS_STACKSIZE;
        if (size == 0)
            return 0x03800000;
        if (size < 0)
            return 0x03800000 - size;
        return irqStackLo - size;
    default:
        return 0;
    }
}

/* 0x023818E8 */
int fn_023818E8(int a1) {
    unsigned value;
    switch (a1) {
    case 1:
        return 0x027D80E0;
    case 7:
        value = (unsigned)&SDK_WRAM_ARENA_LO;
        if (value > 0x03800000)
            return 0x03800000;
        return (int)value;
    case 8:
        value = 0x03800000;
        if ((unsigned)&SDK_WRAM_ARENA_LO > 0x03800000)
            value = (unsigned)&SDK_WRAM_ARENA_LO;
        return (int)value;
    default:
        return 0;
    }
}

/* 0x023818D4 */
int fn_023818D4(int a1, int a2) {
    int *p = (int *)(a1 << 2);
    int *q = p + 0x9C0000;
    q += 0x3FC00;
    q[0x371] = a2;
    return (int)q;
}

/* 0x023818C0 */
int fn_023818C0(int a1, int a2) {
    int *p = (int *)(a1 << 2);
    int *q = p + 0x9C0000;
    q += 0x3FC00;
    q[0x368] = a2;
    return (int)q;
}

