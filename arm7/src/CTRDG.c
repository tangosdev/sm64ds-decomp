/* CTRDG cartridge detection and ROM access mode helpers.
 * mwccarm emits the functions in reverse source order. */

extern int fn_02388CD8(int);
extern int fn_02383024(int, int, int);
extern void fn_02380A40(int);
extern int fn_02382AD8(int);
extern int fn_02382AC4(void);
extern int fn_02380B24(int);
extern int fn_02380B34(int);
extern void fn_0238C088(int, int, int);
extern int fn_02380A4C(void);
extern unsigned short unk_38098B8[];

void fn_0238BD84(int);
int fn_0238BDCC(int, int *);
int fn_0238BDF4(int, int *);
int fn_0238BE64(volatile int *);
int fn_0238BE98(int *);
int fn_0238BEE0(void);
int fn_0238BFF0(void);
int fn_0238C048(void);

/* 0x0238C048 */
int fn_0238C048(void) {
    int slot;
    int result;

    slot = 0;
    fn_0238C088((int)&slot, (int)unk_38098B8, 0x05000001);
    result = fn_02380A4C();
    unk_38098B8[1] = (unsigned short)result;
    return result;
}

/* 0x0238BFF0 */
int fn_0238BFF0(void) {
    unsigned char *base;
    unsigned int bit;

    base = (unsigned char *)0x027FFC30;
    if (*(unsigned short *)base == 0xFFFF)
        return 0;
    bit = (unsigned int)base[5] << 30;
    bit >>= 31;
    if (bit == 0)
        fn_0238BEE0();
    base = (unsigned char *)0x027FFC30;
    bit = (unsigned int)base[5] << 30;
    bit >>= 31;
    return (int)bit;
}

/* 0x0238BEE0 */
int fn_0238BEE0(void) {
    int result;
    int state[2];
    int fields[2];
    unsigned char *base;
    unsigned char *rom;
    unsigned int bit;
    unsigned char kind;
    unsigned int header;

    result = 1;
    base = (unsigned char *)0x027FFC30;
    if (*(unsigned short *)base == 0xFFFF)
        return 0;
    bit = (unsigned int)base[5] << 30;
    bit >>= 31;
    if (bit == 1)
        return 0;
    fn_0238BDF4((int)unk_38098B8[1], state);
    fn_0238BE98(fields);
    rom = (unsigned char *)0x08000000;
    kind = rom[0xB2];
    if (kind == 0x96) {
        if (*(unsigned short *)base != *(unsigned short *)(rom + 0xBE))
            goto fail;
    }
    if (kind != 0x96) {
        if (*(unsigned short *)base != *(unsigned short *)0x0801FFFE)
            goto fail;
    }
    header = *(unsigned int *)(base + 8);
    if (header != *(unsigned int *)(rom + 0xAC)) {
        bit = (unsigned int)base[5] << 31;
        bit >>= 31;
        if (bit != 0)
            goto fail;
    }
    goto restore;
fail:
    {
        unsigned char *flag;

        flag = base + 5;
        *flag = (unsigned char)(*flag | 2);
    }
    result = 0;
restore:
    fn_0238BE64(fields);
    fn_0238BDCC((int)unk_38098B8[1], state);
    return result;
}

/* 0x0238BE98 */
int fn_0238BE98(int *fields) {
    volatile unsigned short *reg;
    int value;

    reg = (volatile unsigned short *)0x04000204;
    fields[0] = (*reg & 0xC) >> 2;
    fields[1] = (*reg & 0x10) >> 4;
    value = *reg;
    value = (value & ~0xC) | 0xC;
    *reg = (unsigned short)value;
    value = *reg;
    value = value & ~0x10;
    *reg = (unsigned short)value;
    return value;
}

/* 0x0238BE64 */
int fn_0238BE64(volatile int *fields) {
    volatile unsigned short *reg;
    int field0;
    int field1;
    int value;

    field0 = fields[0];
    reg = (volatile unsigned short *)0x04000204;
    value = *reg;
    value = (value & ~0xC) | (field0 << 2);
    *reg = (unsigned short)value;
    field1 = fields[1];
    value = *reg;
    value = (value & ~0x10) | (field1 << 4);
    *reg = (unsigned short)value;
    return value;
}

/* 0x0238BDF4 */
int fn_0238BDF4(int arg, int *state) {
    int one;
    int port;
    int status;

    one = 1;
    port = 0x027FFFE8;
    while (1) {
        state[1] = fn_02382AC4();
        state[0] = fn_02380B24(port) & 0x80;
        status = state[0];
        if (status != 0)
            break;
        status = fn_02380B34(arg);
        if (status == 0)
            break;
        fn_02382AD8(state[1]);
        fn_02388CD8(one);
    }
    return status;
}

/* 0x0238BDCC */
int fn_0238BDCC(int arg, int *state) {
    if (state[0] == 0)
        fn_02380A40(arg);
    return fn_02382AD8(state[1]);
}

/* 0x0238BD84 */
void fn_0238BD84(int a1) {
    int zero = 0;
    int thirteen = 13;
    int one = 1;
    while (fn_02383024(thirteen, a1, zero) != 0)
        fn_02388CD8(one);
}
