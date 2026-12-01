/* OS tick counter (ARM7). */

/* Genuine names per nitrosdk os_tick.c. */
static unsigned short OSi_UseTick;
static int OSi_NeedResetTimer;
static unsigned long long OSi_TickCounter;
#define word_3806FD0 OSi_UseTick
#define dword_3806FD4 OSi_NeedResetTimer
#define dword_3806FD8 ((int *)&OSi_TickCounter)
#define qword_3806FD8 OSi_TickCounter

extern void OSi_SetTimerReserved(int);
extern int OSi_EnterDmaCallback(int a1, int a2, int a3);
extern void OS_SetIrqFunction(int, void *);
extern void OS_EnableIrqMask(int);
extern int OS_DisableInterrupts(void);
extern int OS_RestoreInterrupts(int);

short *OS_InitTick(void);
int OS_IsTickAvailable(void);
int OSi_CountUpTick(void);
long long OS_GetTick(void);

/* 0x02381FF8 */
short *OS_InitTick(void) {
    short *result = (short *)&word_3806FD0;
    if (word_3806FD0 == 0) {
        word_3806FD0 = 1;
        OSi_SetTimerReserved(0);
        dword_3806FD8[0] = 0;
        dword_3806FD8[1] = 0;
        *(volatile unsigned short *)0x04000102 = 0;
        *(volatile unsigned short *)0x04000100 = 0;
        *(volatile unsigned short *)0x04000102 = 0xC1;
        OS_SetIrqFunction(8, (void *)OSi_CountUpTick);
        OS_EnableIrqMask(8);
        dword_3806FD4 = 0;
        result = (short *)&dword_3806FD4;
    }
    return result;
}

/* 0x02381FE8 */
int OS_IsTickAvailable(void) {
    return word_3806FD0;
}

/* 0x02381F60 */
int OSi_CountUpTick(void) {
    ++qword_3806FD8;
    if (dword_3806FD4 != 0) {
        *(volatile unsigned short *)0x4000102 = 0;
        *(volatile unsigned short *)0x4000100 = 0;
        *(volatile unsigned short *)0x4000102 = 0xC1;
        dword_3806FD4 = 0;
    }
    return OSi_EnterDmaCallback(0, (int)OSi_CountUpTick, 0);
}

/* 0x02381EB0 */
long long OS_GetTick(void) {
    int v0 = OS_DisableInterrupts();
    volatile unsigned short v2 = *(volatile unsigned short *)0x4000100;
    volatile unsigned long long v3 = qword_3806FD8 & 0xFFFFFFFFFFFFULL;
    if ((*(volatile int *)0x4000214 & 8) != 0 && (v2 & 0x8000) == 0)
        ++v3;
    OS_RestoreInterrupts(v0);
    return (v3 << 16) | v2;
}
