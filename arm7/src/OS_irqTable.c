/* ARM7 IRQ table callbacks. */

typedef unsigned short u16;
typedef unsigned int u32;
typedef void (*OSIrqFunction)(void);

typedef struct {
    void (*func)(void *);
    u32 enable;
    void *arg;
} OSIrqCallbackInfo;

extern OSIrqCallbackInfo tab_3806DE4[];
extern int cnt_27FFC3C;
extern int flg_380FFF8;
extern int OS_DisableIrqMask(int a1);

static u16 OSi_IrqCallbackInfoIndex[9] = {
    8, 9, 10, 11, 3, 4, 5, 6, 0
};

#define OSi_IrqCallbackInfo tab_3806DE4

void OS_IrqDummy(void) {
}

int OSi_IrqCallback(int index) {
    int imask = 1 << OSi_IrqCallbackInfoIndex[index];
    void (*callback)(void *) = OSi_IrqCallbackInfo[index].func;
    int result;
    OSi_IrqCallbackInfo[index].func = 0;
    if (callback != 0)
        callback(OSi_IrqCallbackInfo[index].arg);
    *(volatile int *)0x380FFF8 |= imask;
    result = OSi_IrqCallbackInfo[index].enable;
    if (result == 0)
        result = OS_DisableIrqMask(imask);
    return result;
}

void OSi_IrqDma0(void) { OSi_IrqCallback(0); }
void OSi_IrqDma1(void) { OSi_IrqCallback(1); }
void OSi_IrqDma2(void) { OSi_IrqCallback(2); }
void OSi_IrqDma3(void) { OSi_IrqCallback(3); }
void OSi_IrqTimer0(void) { OSi_IrqCallback(4); }
void OSi_IrqTimer1(void) { OSi_IrqCallback(5); }
void OSi_IrqTimer2(void) { OSi_IrqCallback(6); }
void OSi_IrqTimer3(void) { OSi_IrqCallback(7); }

void OSi_IrqVBlank(void) {
    void (*callback)(void) = (void (*)(void))OSi_IrqCallbackInfo[8].func;
    ++*(volatile int *)&cnt_27FFC3C;
    if (callback != 0)
        callback();
    *(volatile int *)&flg_380FFF8 |= 1;
}

OSIrqFunction OS_IRQTable[25] = {
    OSi_IrqVBlank,
    OS_IrqDummy,
    OS_IrqDummy,
    OSi_IrqTimer0,
    OSi_IrqTimer1,
    OSi_IrqTimer2,
    OSi_IrqTimer3,
    OS_IrqDummy,
    OSi_IrqDma0,
    OSi_IrqDma1,
    OSi_IrqDma2,
    OSi_IrqDma3,
    OS_IrqDummy,
    OS_IrqDummy,
    OS_IrqDummy,
    OS_IrqDummy,
    OS_IrqDummy,
    OS_IrqDummy,
    OS_IrqDummy,
    OS_IrqDummy,
    OS_IrqDummy,
    OS_IrqDummy,
    OS_IrqDummy,
    OS_IrqDummy,
    OS_IrqDummy
};
