/* OS reset (ARM7). */

/* OSi_IsInitReset is genuine per nitrosdk os_reset.c; the second cell is the
 * retail reset-state word (coined name - newer SDK keeps it differently). */
static unsigned short OSi_IsInitReset;
static unsigned short OSi_ResetState;
#define word_3806FF8 OSi_IsInitReset
#define word_3806FFC OSi_ResetState

extern int PXI_SendWordByFifo(int a1, int a2, int a3);
extern int PXI_SetFifoRecvCallback(int a1, int a2);
extern void OS_Terminate(void);

int OS_InitReset(void);
int OS_IsResetOccurred(void);
void OSi_CommonCallback(int a1, int a2);
int OSi_SendToPxi(int a1);

/* 0x02382BC8 */
int OS_InitReset(void) {
    int result = (int)&word_3806FF8;
    if (word_3806FF8 == 0) {
        word_3806FF8 = 1;
        return PXI_SetFifoRecvCallback(12, (int)&OSi_CommonCallback);
    }
    return result;
}

/* 0x02382BB8 */
int OS_IsResetOccurred(void) {
    return word_3806FFC;
}

/* 0x02382B7C */
void OSi_CommonCallback(int a1, int a2) {
    if ((((unsigned int)a2 & 0x7F00) << 8 >> 16) == 16) {
        word_3806FFC = 1;
        return;
    }
    OS_Terminate();
}

/* 0x02382B4C */
int OSi_SendToPxi(int a1) {
    int v = a1 << 8;
    int r;
    do {
        r = PXI_SendWordByFifo(12, v, 0);
    } while (r != 0);
    return r;
}
