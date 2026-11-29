/* ARM7 wireless driver startup and restart (wl_start/wl_task boundary). */


#include "src/clean_wl_internal.h"

/* Cross-TU destinations still enrolled under storage names.  The semantic
 * spellings below are the Nitro wireless/OS names used by the original TU. */
#define MIi_CpuClearFast fn_02382CE0
#define OS_GetLockID fn_02380A4C
#define FLASH_MakeImage fn_023A424C
#define FLASH_Read fn_023A4340
#define FLASH_VerifyCheckSum fn_023A43D8
#define InitializeParam fn_02397E3C
#define InitializeTask fn_023948FC
#define InitializeCmdIf fn_0239AE00
#define InitializeMLME fn_0239B224
#define InitializeCAM fn_0239A434
#define InitializeAlarm fn_023957C4
#define WConfigDevice fn_02395A7C
#define DiagMacRegister fn_02398358
#define WWakeUp fn_02396DD8
#define InitMac fn_02395A44
#define InitRF fn_02395830
#define DiagMacMemory fn_023981D0
#define DiagBaseBand fn_02397ED4
#define InitBaseBand fn_023959E0
#define WSetDefaultParameters fn_0239730C
#define WShutdown fn_02396E6C
#define MainTaskRoutine fn_0239483C
#define OS_CreateThread fn_02381110
#define OS_WakeupThreadDirect fn_02380FAC
#define InitializeIntr fn_02398500
#define ClearTimeOut fn_023954C4

extern void MIi_CpuClearFast(u32 data, void *dest, u32 size);
extern u32 OS_GetLockID(void);
extern int FLASH_MakeImage(void);
extern void FLASH_Read(u32 offset, u32 size, void *destination);
extern u32 FLASH_VerifyCheckSum(u32 *out);
extern void InitializeParam(void *camTable, u32 camTableSize);
extern void InitializeTask(void);
extern void InitializeCmdIf(void);
extern void InitializeMLME(void);
extern void InitializeCAM(void);
extern void InitializeAlarm(void);
extern void WConfigDevice(void);
extern void DiagMacRegister(void);
extern void WWakeUp(void);
extern void InitMac(void);
extern void InitRF(void);
extern void DiagMacMemory(void);
extern void DiagBaseBand(void);
extern void InitBaseBand(void);
extern void WSetDefaultParameters(void);
extern void WShutdown(void);
extern void MainTaskRoutine(void *arg);
extern void OS_CreateThread(OSThread *thread, void (*func)(void *), void *arg,
                            void *stack, u32 stackSize, u32 priority);
extern void OS_WakeupThreadDirect(OSThread *thread);
extern void InitializeIntr(void);
extern void ClearTimeOut(void);

void InitializeHeapBuf(WlHeapParam *param);
void ReleaseAllWlHeapBuf(void);
void WlessLibReboot(void);
u16 WL_InitDriver(WlInitParam *param);

#define REG_POWERCNT (*(vu16 *)0x04000304)
#define REG_WIFIWAITCNT (*(vu16 *)0x04000206)

void WlessLibReboot(void) {
    ClearTimeOut();
    WShutdown();
    InitMac();
    ReleaseAllWlHeapBuf();
    InitializeTask();
    InitializeParam(wlWorkPlain->param.camTable, wlWorkPlain->param.camTableSize);
    InitializeCmdIf();
    InitializeMLME();
    InitializeCAM();
    WSetDefaultParameters();
}

u16 WL_InitDriver(WlInitParam *param) {
    WlWork *work;
    u32 checksum;
    volatile int clear;

    work = (WlWork *)param->work;
    wlWork = work;
    clear = 0;
    MIi_CpuClearFast(clear, work, sizeof(*work));

    wlWorkPlain->lockId = OS_GetLockID();
    wlWorkPlain->dmaNo = param->dmaNo;
    wlWorkPlain->dmaMaxCount = param->dmaMaxSize / 2;
    if (!wlWorkPlain->dmaMaxCount)
        wlWorkPlain->dmaMaxCount = -1;

    InitializeHeapBuf(&param->heap);
    FLASH_MakeImage();

    REG_POWERCNT |= 2;
    REG_WIFIWAITCNT = 0x30;

    wlWorkPlain->debugLevel = 3;
    FLASH_Read(0x3C, 2, &wlWorkPlain->enableChannel);
    FLASH_Read(0x3E, 2, &wlWorkPlain->hwWorkarounds);

    wlWorkPlain->requestQueue = param->requestQueue;
    wlWorkPlain->indicateQueue = param->indicateQueue;

    InitializeParam(param->camTable, param->camTableSize / 0x1C);
    InitializeTask();
    InitializeCmdIf();
    InitializeMLME();
    InitializeCAM();
    InitializeAlarm();

    if (FLASH_VerifyCheckSum(&checksum)) {
        wlWorkPlain->param.errors |= 0x80;
    } else {
        WConfigDevice();
        DiagMacRegister();
        WWakeUp();
        InitMac();
        InitRF();
        DiagMacMemory();
        DiagBaseBand();
        InitBaseBand();
        WSetDefaultParameters();
        WShutdown();
    }

    OS_CreateThread(&wlWorkPlain->thread, MainTaskRoutine, 0,
                    param->stack, param->stackSize, param->priority);
    OS_WakeupThreadDirect(&wlWorkPlain->thread);
    InitializeIntr();
    return wlWorkPlain->param.errors;
}
