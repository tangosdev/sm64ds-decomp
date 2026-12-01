/* CTRDG save/flash polling and verification helpers.
 * mwccarm emits the functions in reverse source order. */

extern int fn_0238BFF0(void);
extern int fn_0238BEE0(void);
extern void OS_Sleep(int);
extern int PXI_SendWordByFifo(int, int, int);
static int ctrdg_backup_end = -1;
static int ctrdg_backup_count = 1;
/* CTRDG serial-port state (coined names, retail vintage). */
static int CTRDGi_SpState;
static int CTRDGi_SpError;
#define dword_38098BC CTRDGi_SpState
#define dword_38098C0 CTRDGi_SpError
extern int OS_GetLockID(void);
extern void OS_LockCartridge(int);
extern void OS_UnLockCartridge(int);
extern void OS_ReleaseLockID(int);
extern void fn_0238C098(void);
extern void OS_Terminate(void);
static int CTRDGi_SpBuffer[6];
#define dword_38098CC CTRDGi_SpBuffer
static int CTRDGi_SpMode;
#define dword_38098C4 CTRDGi_SpMode
extern int OS_SetIrqMask(int);
extern int fn_02388CD8(int);
extern void CTRDGi_SendtoPxi(int);
static int CTRDGi_SpFlags;
#define dword_38098C8 CTRDGi_SpFlags
extern int CTRDGi_InitModuleInfo(void);
extern void fn_02382EF8(void);
extern int PXI_SetFifoRecvCallback(int, int);

void CTRDG_CheckPullOut_Polling(void);
int fn_0238C1C8(int);
void fn_0238C274(int, int);
void fn_0238C2A0(int, int);
int fn_0238C2D8(void);
int CTRDG_Init(void);

/* 0x0238C3C4 */
int CTRDG_Init(void) {
    int *flag = &dword_38098C8;
    if (*flag != 0)
        return (int)flag;
    *flag = 1;
    CTRDGi_InitModuleInfo();
    fn_02382EF8();
    PXI_SetFifoRecvCallback(0xD, (int)fn_0238C2A0);
    fn_0238C2D8();
    return PXI_SetFifoRecvCallback(0xD, (int)fn_0238C274);
}

/* 0x0238C2D8 */
int fn_0238C2D8(void) {
    if (dword_38098C4 != 0)
        return (int)&dword_38098C4;
    dword_38098C4 = 1;
    int bit = *(volatile unsigned short *)0x04000300 & 1;
    if (bit == 0)
        return bit;
    int saved = OS_SetIrqMask(0x40000);
    volatile unsigned short *reg = (volatile unsigned short *)0x04000208;
    unsigned short old = *reg;
    *reg = 1;
    while (dword_38098CC[4] != 1)
        fn_02388CD8(0x100);
    unsigned int bits = dword_38098CC[0];
    unsigned int addr = (bits & 0x01FFFFC0) >> 6;
    addr <<= 5;
    addr = (unsigned int)((long long)(addr + 0x2000000) & 0xFFFFFFFFFFFFFFFFLL);
    addr = (unsigned int)((long long)(addr + 4) & 0xFFFFFFFFFFFFFFFFLL);
    int got = fn_0238C1C8(addr);
    unsigned char *byte = (unsigned char *)0x027FFC30;
    byte = (unsigned char *)(unsigned)((long long)(byte + 5) & 0xFFFFFFFFFFFFFFFFLL);
    *byte = (*byte & ~1) | ((unsigned char)got & 1);
    CTRDGi_SendtoPxi(1);
    (void)*reg;
    *reg = old;
    return OS_SetIrqMask(saved);
}

/* 0x0238C2A0 */
void fn_0238C2A0(int a1, int a2) {
    if ((a2 & 0x3F) == 1) {
        dword_38098CC[0] = a2;
        dword_38098CC[4] = 1;
    } else {
        OS_Terminate();
    }
}

/* 0x0238C274 */
void fn_0238C274(int unused, int flags) {
    if ((flags & 0x3F) == 2)
        fn_0238C098();
    else
        OS_Terminate();
}

/* 0x0238C1C8 */
#pragma opt_propagation off
int fn_0238C1C8(int a1) {
    unsigned char *rom = (unsigned char *)0x8000000;
    unsigned short *b = (unsigned short *)(rom + 4);
    int v;
    int ok;
    ok = 1;
    v = (unsigned short)OS_GetLockID();
    OS_LockCartridge(v);
    int i;
    for (i = 0; i < 0x4E; ++i) {
        unsigned short m = 0xFFFF;
        if (i == 0x4C)
            m ^= 0x84;
        else if (i == 0x4D)
            m ^= 3;
        if ((m & *(unsigned short *)(a1 + 2 * i)) != b[i]) {
            ok = 0;
            break;
        }
    }
    OS_UnLockCartridge(v);
    OS_ReleaseLockID(v);
    return ok;
}
#pragma opt_propagation reset

/* 0x0238C0B4 */
void CTRDG_CheckPullOut_Polling(void) {
    int saved;
    unsigned int counter;

    saved = ctrdg_backup_end;
    if (saved == -1) {
        ctrdg_backup_end = *(int *)0x027FFC3C + 10;
        return;
    }
    if (dword_38098BC != 0)
        return;
    if (dword_38098C0 != 0)
        return;
    counter = *(unsigned int *)0x027FFC3C;
    if (counter < (unsigned int)saved)
        return;
    ctrdg_backup_end = *(int *)0x027FFC3C + 10;
    dword_38098C0 = fn_0238BFF0();
    if (fn_0238BEE0() == 0) {
        if (ctrdg_backup_count != 0) {
            dword_38098BC = 1;
            return;
        }
        dword_38098C0 = 1;
    }
    ctrdg_backup_count = 0;
    if (dword_38098C0 != 0) {
        while (PXI_SendWordByFifo(13, 17, 0) != 0)
            OS_Sleep(100);
    }
}

/* CTRDGi_TerminateARM7: sound shutdown hook then OS terminate; retail is one
 * plain C function whose frame epilogue the linker-visible fall-through in
 * the old split transcription mimicked. */
void CTRDGi_TerminateARM7(void) {
    fn_023833CC();
    OS_Terminate();
}
