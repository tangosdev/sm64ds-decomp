/* ARM7 IRQ table callbacks. */

typedef unsigned int u32;
typedef void (*OSIrqFunction)(void);

typedef struct {
    void (*func)(void *);
    u32 enable;
    void *arg;
} OSIrqCallbackInfo;

extern unsigned short tab_3805DE0[];
extern OSIrqCallbackInfo tab_3806DE4[];
extern int cnt_27FFC3C;
extern int flg_380FFF8;
extern int fn_02380884(int a1);

#define OSi_IrqVBlank fn_02380714
#define OSi_IrqTimer3 fn_0238076C
#define OSi_IrqTimer2 fn_0238077C
#define OSi_IrqTimer1 fn_0238078C
#define OSi_IrqTimer0 fn_0238079C
#define OSi_IrqDma3 fn_023807AC
#define OSi_IrqDma2 fn_023807BC
#define OSi_IrqDma1 fn_023807CC
#define OSi_IrqDma0 fn_023807DC
#define OSi_IrqCallback fn_023807EC
#define OS_IrqDummy fn_02380880

#define OSi_IrqCallbackInfoIndex tab_3805DE0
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
        result = fn_02380884(imask);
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
