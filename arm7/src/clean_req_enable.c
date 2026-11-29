/* req_Enable.c candidate: recovered names, retail link symbols preserved by macros. */

#define WMSP_GetWork fn_0238E688
#define WMSPi_CommonInit fn_02393E94
#define PM_SetLEDPattern fn_02389D60
#define WMSP_GetBuffer4Callback2Wm9 fn_0238DE4C
#define WMSP_ReturnResult2Wm9 fn_0238DEF4
#define MIi_CpuClear16 fn_02382C80
#define OS_CreateAlarm fn_0238244C
#define OS_InitMutex fn_02381874
#define WMSP_InitVAlarm fn_02392C58
#define WMSP_Enable fn_02393F40

extern void *fn_0238E688(void);
extern void fn_02393E94(void);
extern void fn_02389D60(int code);
extern unsigned short *fn_0238DE4C(void);
extern int fn_0238DEF4(unsigned short *msg);
extern void fn_02382C80(unsigned short count, void *dst, int n);
extern void fn_0238244C(void *p);
extern void fn_02381874(void *p);
extern void fn_02392C58(void);
#pragma scheduling off
#pragma opt_propagation off





void WMSP_Enable(int *a1) {
    char *base = (char *)WMSP_GetWork();
    int saved = a1[1];
    char *hi = base + 0x1000;
    *(int *)(hi + 0x610) = saved;
    int *obj = *(int **)(hi + 0x610);
    obj[0] = a1[2];
    obj[2] = a1[3];
    WMSPi_CommonInit();
    PM_SetLEDPattern(0xF);
    *(unsigned short *)obj[0] = 1;
    unsigned short *msg = WMSP_GetBuffer4Callback2Wm9();
    msg[0] = 3;
    msg[1] = 0;
    WMSP_ReturnResult2Wm9(msg);
}

#pragma opt_propagation off





void WMSPi_CommonInit(void) {
    volatile unsigned short one;
    char *base = (char *)WMSP_GetWork();
    char *hi = base + 0x1000;
    char **pp = *(char ***)(hi + 0x610);
    *(int *)(*pp + 0x10) = 0;
    *(int *)(*pp + 0x18) = 0;
    *(int *)(*pp + 0x14) = 0;
    *(unsigned short *)(*pp + 0x92) = 0;
    *(unsigned short *)(*pp + 0x94) = 0;
    *(unsigned short *)(*pp + 0x96) = 0;
    *(unsigned short *)(*pp + 0x18E) = 0;
    *(unsigned short *)(*pp + 0x190) = 0;
    one = 1;
    MIi_CpuClear16(one, *pp + 0x1F4, 0x200);
    OS_CreateAlarm(*pp + 0x58);
    OS_InitMutex(*pp + 0x918);
    WMSP_InitVAlarm();
}
