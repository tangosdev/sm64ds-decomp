/* ARM7 SPI power-management LED-pattern tail. Split from SPI_pm.c because the
 * intervening fn_02389D40 veneer is a separate asm-primitive row. Definitions are
 * in reverse storage order, matching mwccarm's .text emission. */

extern int fn_023882B0(int a1, int a2, int a3, int a4, ...);
extern int fn_0238D7A0(unsigned int a1, int a2);

extern unsigned int unk_3809518;
extern unsigned int unk_3809514;
extern int dword_3805E84;
extern int unk_3805E88[];

void PMi_SwitchUtilityProc(void);
int PM_SetLEDPattern(int a1);
int PM_GetLEDPattern(void);

void PMi_SwitchUtilityProc(void) {
    int v0;
    char *base;
    char *rec;
    int n;
    unsigned long long flags;
    int res;

    v0 = unk_3809518;
    if (v0 == 0) {
        if (fn_023882B0(3, 0x66, 1, 1) != 0)
            PM_SetLEDPattern(1);
        return;
    }
    if (v0 < 4) {
        if (v0 == dword_3805E84)
            return;
        fn_023882B0(3, 0x66, 1, v0);
        return;
    }
    base = (char *)&unk_3805E88;
    rec = base + (v0 - 4) * 12;
    n = fn_0238D7A0(unk_3809514, *(unsigned short *)(rec + 0xA));
    flags = *(unsigned long long *)(base + (v0 - 4) * 12);
    if (flags & (0x8000000000000000ULL >> n))
        res = 1;
    else
        res = 2;
    if (++unk_3809514 >= (unsigned)*(unsigned short *)(rec + 8) * *(unsigned short *)(rec + 0xA))
        unk_3809514 = 0;
    if (res != dword_3805E84)
        fn_023882B0(3, 0x66, 1, res);
}

int PM_SetLEDPattern(int a1) {
    if (a1 <= 15) {
        unk_3809518 = a1;
        unk_3809514 = 0;
        a1 = (int)&unk_3809514;
    }
    return a1;
}

int PM_GetLEDPattern(void) {
    return unk_3809518;
}

