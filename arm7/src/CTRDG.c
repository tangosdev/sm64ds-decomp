/* CTRDG cartridge detection and ROM access mode helpers.
 * mwccarm emits the functions in reverse source order. */

extern int fn_02388CD8(int);
extern int PXI_SendWordByFifo(int, int, int);
extern void fn_02380A40(int);
extern int OS_RestoreInterrupts(int);
extern int OS_DisableInterrupts(void);
extern int fn_02380B24(int);
extern int fn_02380B34(int);
extern void fn_0238C088(int, int, int);
extern int fn_02380A4C(void);
/* CTRDG module status halfwords (coined name). */
static unsigned short CTRDGi_ModuleStatus[2];
#define unk_38098B8 CTRDGi_ModuleStatus

void CTRDGi_SendtoPxi(int);
int CTRDGi_UnlockByProcessor(int, int *);
int CTRDGi_LockByProcessor(int, int *);
int CTRDGi_RestoreAccessCycle(volatile int *);
int CTRDGi_ChangeLatestAccessCycle(int *);
int fn_0238BEE0(void);
int fn_0238BFF0(void);
int CTRDGi_InitModuleInfo(void);

/* 0x0238C048 */
int CTRDGi_InitModuleInfo(void) {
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
    CTRDGi_LockByProcessor((int)unk_38098B8[1], state);
    CTRDGi_ChangeLatestAccessCycle(fields);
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
    CTRDGi_RestoreAccessCycle(fields);
    CTRDGi_UnlockByProcessor((int)unk_38098B8[1], state);
    return result;
}

/* 0x0238BE98 */
int CTRDGi_ChangeLatestAccessCycle(int *fields) {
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
int CTRDGi_RestoreAccessCycle(volatile int *fields) {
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
int CTRDGi_LockByProcessor(int arg, int *state) {
    int one;
    int port;
    int status;

    one = 1;
    port = 0x027FFFE8;
    while (1) {
        state[1] = OS_DisableInterrupts();
        state[0] = fn_02380B24(port) & 0x80;
        status = state[0];
        if (status != 0)
            break;
        status = fn_02380B34(arg);
        if (status == 0)
            break;
        OS_RestoreInterrupts(state[1]);
        fn_02388CD8(one);
    }
    return status;
}

/* 0x0238BDCC */
int CTRDGi_UnlockByProcessor(int arg, int *state) {
    if (state[0] == 0)
        fn_02380A40(arg);
    return OS_RestoreInterrupts(state[1]);
}

/* 0x0238BD84 */
void CTRDGi_SendtoPxi(int a1) {
    int zero = 0;
    int thirteen = 13;
    int one = 1;
    while (PXI_SendWordByFifo(thirteen, a1, zero) != 0)
        fn_02388CD8(one);
}
