/* ARM7 SPI server main translation unit.
 * Source order is the reverse of storage order, matching mwccarm's .text emission. */

typedef char *va_list;
#define va_start(ap, last) ((ap) = (va_list)((int)&(last) & ~3) + 4)
#define va_arg(ap, type) (*(type *)(((ap) += sizeof(type)) - sizeof(type)))

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int BOOL;
typedef void *OSMessage;

typedef u16 OSThreadQueue;
typedef struct OSThread { u32 storage[30]; } OSThread;   /* 0x78 */
typedef struct OSMessageQueue {
    u16 queueSend;
    u16 queueReceive;
    OSMessage *msgArray;
    int msgCount;
    int firstIndex;
    int usedCount;
} OSMessageQueue;

#define SPI_THREAD_STACK_SIZE 512
#define SPI_MESSAGE_ARRAY_MAX 16
#define SPI_ENTRY_ARGS_MAX 4

typedef struct SPIEntry {
    int type;
    u32 process;
    u32 arg[SPI_ENTRY_ARGS_MAX];
} SPIEntry;

/* Genuine SPIWork member layout (nitrosdk_ref spi/ARM7/spi.h), with the
 * retail vintage's compact thread and message-queue object sizes. */
typedef struct SPIWork {
    BOOL exception;
    int type;
    OSThread thread;
    u64 stack[SPI_THREAD_STACK_SIZE / sizeof(u64)];
    OSMessageQueue message;
    OSMessage msg_buf[SPI_MESSAGE_ARRAY_MAX];
    SPIEntry entry[SPI_MESSAGE_ARRAY_MAX];
    u32 entryIndex;
    OSThreadQueue lock;
    u8 reserved[2];
    u32 lockId;
} SPIWork;

static u16 spiInitialized;
static SPIWork spiWork;

extern int word_3809424[];

static inline void OS_InitThreadQueue(OSThreadQueue *queue) {
    *queue = 0;
}

extern int OS_WakeupThread(int *);
extern int OS_WakeupThreadDirect(int *);
extern void OS_SleepThread(short *);
extern int OS_CreateThread(int *, void *, int, int *, int, int);
extern int OS_ReadMessage(int *, int **, int);
extern void OS_ReceiveMessage(int *, int **, int);
extern int OS_SendMessage(int *, int *, int);
extern int OS_InitMessageQueue(int *, int *, int);
extern int OS_DisableInterrupts(void);
extern int OS_RestoreInterrupts(int);
extern int fn_02382D2C(void *, int, unsigned int);
extern void fn_02382EF8(int);
extern int PXI_SendWordByFifo(int, int, int);
extern void PXI_SetFifoRecvCallback(int, void *);
extern int fn_023889BC(int);
extern int PM_ExecuteProcess(int *);
extern int PMi_SetRegister(int);
extern int PM_Init(int);
extern int fn_0238B3E8(int *);
extern int fn_0238B644(int);
extern int fn_0238B8C0(int);
extern int NVRAM_ExecuteProcess(int *);
extern int NVRAM_AnalyzeCommand(int);
extern int NVRAM_Init(int);
extern int fn_02388B80(void);
extern int fn_02388798(int *);

void fn_02388720(int a1);
void fn_023886C0(int a1, int a2);
void SPI_Init(int a1);
void SPI_Lock(int a1);
void SPI_Unlock(int result);
void fn_023883FC(int a1, int a2);
int fn_023883E0(int owner);
void fn_023883C8(int result);
void fn_02388384(int result);
int fn_023882B0(int a1, int a2, unsigned short a3, ...);
int fn_02388288(void);
void fn_0238821C(void);
void fn_023881AC(int result, int a2, int a3);

#pragma dont_inline on

/* fn_02388720: touch-panel alarm callback. */
void fn_02388720(int a1)
{
    int v1 = a1;
    int v2;
    union {
        unsigned int w;
        unsigned short h[2];
    } v3;
    v2 = fn_023882B0(0, 0x10, 1, v1);
    if (v2 == 0) {
        v3.w = (v3.w & 0xF9FFFFFF) | 0x6000000;
        *(short *)0x27FFFAA = (short)v3.h[0];
        *(short *)0x27FFFAC = (short)v3.h[1];
        fn_023883FC(0x10, (unsigned short)(v1 & 0xFF));
    }
}

/* fn_023886C0: set touch-panel stability bounds. */
void fn_023886C0(int a1, int a2)
{
    if (a1 == 0) {
        fn_023883FC(3, 2);
        return;
    }
    if (a2 == 0) {
        fn_023883FC(3, 2);
        return;
    }
    word_3809424[9] = a1;
    word_3809424[10] = a2;
    fn_023883FC(3, 0);
}

/* SPI_Init: one-shot SPI server initialization. */
void SPI_Init(int a1)
{
    int result;
    int v8;
    char *v9;

    if (spiInitialized == 0) {
        spiInitialized = 1;
        spiWork.exception = 0;
        spiWork.type = 5;
        result = fn_02388B80();
        result = NVRAM_Init(result);
        result = fn_0238B8C0(result);
        result = PM_Init(result);
        fn_02382EF8(result);
        PXI_SetFifoRecvCallback(6, (void *)fn_023881AC);
        PXI_SetFifoRecvCallback(9, (void *)fn_023881AC);
        PXI_SetFifoRecvCallback(8, (void *)fn_023881AC);
        PXI_SetFifoRecvCallback(4, (void *)fn_023881AC);
        OS_InitMessageQueue((int *)&spiWork.message, (int *)spiWork.msg_buf, SPI_MESSAGE_ARRAY_MAX);
        v8 = 0;
        v9 = (char *)spiWork.entry;
        do {
            fn_02382D2C(&v9[24 * v8], 0, 24);
            ++v8;
        } while (v8 < 16);
        spiWork.entryIndex = 0;
        OS_InitThreadQueue(&spiWork.lock);
        result = OS_CreateThread((int *)&spiWork.thread, (void *)fn_0238821C, 0,
                             (int *)(spiWork.stack + SPI_THREAD_STACK_SIZE / sizeof(u64)), SPI_THREAD_STACK_SIZE, a1);
        OS_WakeupThreadDirect((int *)&spiWork.thread);
    }
}

/* SPI_Lock: acquire the SPI lock. */
void SPI_Lock(int a1)
{
    int v5;
    for (;;) {
        v5 = OS_DisableInterrupts();
        if (spiWork.exception == 0)
            break;
        OS_RestoreInterrupts(v5);
        OS_SleepThread((short *)&spiWork.lock);
    }
    fn_023883C8(4);
    spiWork.lockId = a1;
    OS_RestoreInterrupts(v5);
}

/* SPI_Unlock: release the SPI lock when the owner matches. */
void SPI_Unlock(int result)
{
    int v1;
    if (spiWork.exception != 0 && spiWork.type == 4 && spiWork.lockId == result) {
        v1 = OS_DisableInterrupts();
        spiWork.type = 5;
        spiWork.exception = 0;
        spiWork.lockId = 0;
        OS_RestoreInterrupts(v1);
        OS_WakeupThread((int *)&spiWork.lock);
    }
}

/* fn_023883FC: return a result word over PXI, retrying until accepted. */
void fn_023883FC(int a1, int a2)
{
    int v2 = a1 & 0x70;
    int v4;
    int v5;
    int v6;
    int result;

    switch (v2) {
    case 0x00:
    case 0x10:
        v4 = 6;
        break;
    case 0x40:
    case 0x50:
        v4 = 9;
        break;
    case 0x60:
    case 0x70:
        v4 = 8;
        break;
    case 0x20:
    case 0x30:
        v4 = 4;
        break;
    }
    v6 = ((a1 & 0xFF | 0x80) << 8) | 0x3000000 | (a2 & 0xFF);
    do {
        v5 = 0;
        result = PXI_SendWordByFifo(v4, v6, v5);
    } while (result < 0);
}

/* fn_023883E0: report whether the SPI server is idle. */
int fn_023883E0(int owner)
{
    return spiWork.exception == 0;
}

/* fn_023883C8: mark the SPI server busy for an owner. */
void fn_023883C8(int result)
{
    spiWork.exception = 1;
    spiWork.type = result;
}

/* fn_02388384: release ownership when the owner matches. */
void fn_02388384(int result)
{
    if (spiWork.type == result) {
        spiWork.type = 5;
        spiWork.exception = 0;
        OS_WakeupThread((int *)&spiWork.lock);
    }
}

/* fn_023882B0: enqueue a command with up to four payload words. */
int fn_023882B0(int a1, int a2, unsigned short a3, ...)
{
    va_list v7;
    int v5;
    int v4;

    if (a3 > 4u)
        return 0;
    v5 = OS_DisableInterrupts();
    spiWork.entry[spiWork.entryIndex].type = a1;
    spiWork.entry[spiWork.entryIndex].process = a2;
    va_start(v7, a3);
    for (int i = 0; i < a3; i++)
        spiWork.entry[spiWork.entryIndex].arg[i] = va_arg(v7, int);
    v4 = spiWork.entryIndex;
    spiWork.entryIndex = (v4 + 1) & 0xF;
    OS_RestoreInterrupts(v5);
    return OS_SendMessage((int *)&spiWork.message, (int *)&spiWork.entry[v4], 0);
}

/* fn_02388288: check whether a command entry is pending. */
int fn_02388288(void)
{
    int *v0;
    return OS_ReadMessage((int *)&spiWork.message, &v0, 0);
}

/* fn_0238821C: service loop for queued module commands. */
void fn_0238821C(void)
{
    int *v0;
    for (;;) {
        OS_ReceiveMessage((int *)&spiWork.message, &v0, 1);
        switch (*v0) {
        case 0:
            fn_02388798(v0);
            break;
        case 2:
            fn_0238B3E8(v0);
            break;
        case 3:
            PM_ExecuteProcess(v0);
            break;
        case 1:
            NVRAM_ExecuteProcess(v0);
            break;
        }
    }
}

/* fn_023881AC: dispatch PXI commands to module handlers. */
void fn_023881AC(int result, int a2, int a3)
{
    if (a3 == 0) {
        result -= 4;
        switch (result) {
        case 2:
            fn_023889BC(a2);
            break;
        case 5:
            fn_0238B644(a2);
            break;
        case 4:
            PMi_SetRegister(a2);
            break;
        case 0:
            NVRAM_AnalyzeCommand(a2);
            break;
        }
    }
}

#pragma dont_inline reset
