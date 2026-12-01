/* WMSP system initialization and utility routines (ARM7). */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int BOOL;
typedef int s32;
typedef void *OSMessage;

/* Compact OS synchronization object layouts of the SDK vintage in this
 * image: the message queue head is a pair of halfword thread-queue links. */
typedef struct OSMessageQueue {
    u16 queueSend;
    u16 queueReceive;
    OSMessage *msgArray;
    s32 msgCount;
    s32 firstIndex;
    s32 usedCount;
} OSMessageQueue;

typedef struct OSMutex {
    u16 queue;
    u16 padding;
    void *owner;
    s32 count;
    u32 unused[2];
} OSMutex;

#define WMSP_TO_WL_MSGQ_COUNT 8
#define WMSP_FROM_WL_MSGQ_COUNT 32
#define WMSP_REQUEST_MSGQ_COUNT 32
#define WMSP_REQUEST_STACK_SIZE 4096
#define WMSP_INDICATE_STACK_SIZE 1024
#define WMSP_RSSI_HISTORY_MAX 16

typedef struct WMArm7Buf WMArm7Buf;

/* Wireless-Multiplayer-System work area, laid out as the ARM7-side WMSP
 * library keeps it: the message queues first, then the two thread stacks,
 * the fifo mutex and the per-driver state. */
typedef struct WMSPWork {
    OSMessageQueue toWLmsgQ;
    OSMessage toWLmsg[WMSP_TO_WL_MSGQ_COUNT];
    OSMessageQueue fromWLmsgQ;
    OSMessage fromWLmsg[WMSP_FROM_WL_MSGQ_COUNT];
    OSMessageQueue confirmQ;
    OSMessage confirm[WMSP_FROM_WL_MSGQ_COUNT];
    OSMessageQueue requestQ;
    OSMessage request[WMSP_REQUEST_MSGQ_COUNT];
    u32 requestStack[WMSP_REQUEST_STACK_SIZE / sizeof(u32)];
    u32 indicateStack[WMSP_INDICATE_STACK_SIZE / sizeof(u32)];
    OSMutex fifoExclusive;
    u32 dmaNo;
    u32 arenaId;
    u32 heapHandle;
    WMArm7Buf *wm7buf;
    u8 rssiHistory[WMSP_RSSI_HISTORY_MAX];
    u32 rssiIndex;
} WMSPWork;

WMSPWork wmspW;

extern int unk_3805C6C[];
extern int unk_3805BF4[];

extern long long fn_0238D594(int a, int b);
extern u16 *fn_0238DE4C(void);
extern int fn_0238DEF4(int a1);
extern void OS_InitMessageQueue(void *a1, void *a2, int a3);
extern void OS_InitMutex(void *a1);
extern void OS_CreateThread(void *a1, void *a2, int a3, void *a4, int a5, int a6);
extern void OS_WakeupThreadDirect(void *a1);
extern void fn_02382EF8(void);
extern void PXI_SetFifoRecvCallback(int a1, void *a2);
extern void fn_0237E13C(void);
extern void fn_0237E1BC(void);
extern void fn_0237CDA8(void);
extern int fn_0238E43C(int *a1);
extern int OS_SendMessage(int a1, int a2, int a3);
extern int OS_ReceiveMessage(int a1, int **a2, int a3);
extern void fn_023833CC(void);
extern void OS_Terminate(void);
extern int fn_02382C80(int a1, int a2, int a3);
extern int fn_02382DC0(int a1, int a2, int a3);
extern u16 *fn_0238FE18(u16 *a2);

#define WmspError fn_0238E088
#define WMSP_GetLinkLevel fn_0238E0BC
#define WMSP_GetAverageLinkLevel fn_0238E0E4
#define WMSP_FillRssiIntoList fn_0238E120
#define WMSP_AddRssiToList fn_0238E158
#define WMSP_GetRssi8 fn_0238E184
#define WMSP_GetAllowedChannel fn_0238E1A0
#define WMSP_SetAllParams fn_0238E2CC
#define WMSP_CopyParentParam fn_0238E448
#define WMSP_CheckMacAddress fn_0238E500
#define WMSP_CopyMacAddress fn_0238E57C
#define WmspPxiCallback fn_0238E5A8
#define WMSP_WlRequest fn_0238E610
#define WMSP_GetWork fn_0238E688
#define WM_sp_init fn_0238E694

void WmspError(int command, int result, int detail);
u32 WMSP_GetLinkLevel(u32 rssi);
u32 WMSP_GetAverageLinkLevel(void);
void WMSP_FillRssiIntoList(u8 rssi);
void WMSP_AddRssiToList(u32 rssi);
u8 WMSP_GetRssi8(int rssi);
u16 WMSP_GetAllowedChannel(u16 bitField);
int WMSP_SetAllParams(int a1, u16 *a2);
struct WmspParentParamOut;
void WMSP_CopyParentParam(struct WmspParentParamOut *dest, u16 *src);
BOOL WMSP_CheckMacAddress(u16 *address);
u16 *WMSP_CopyMacAddress(u16 *result, u16 *a2);
void WmspPxiCallback(int a1, u16 *a2, int a3);
void *WMSP_WlRequest(void *request);
void *WMSP_GetWork(void);
void WM_sp_init(int *driver, int *config);
void WM_sp_init(int *a1, int *a2) {
    int i;
    u8 *p;
    wmspW.dmaNo = a2[0];
    wmspW.arenaId = a1[9];
    wmspW.heapHandle = a1[10];
    wmspW.wm7buf = 0;
    OS_InitMessageQueue(&wmspW.toWLmsgQ, wmspW.toWLmsg, WMSP_TO_WL_MSGQ_COUNT);
    OS_InitMessageQueue(&wmspW.fromWLmsgQ, wmspW.fromWLmsg, WMSP_FROM_WL_MSGQ_COUNT);
    OS_InitMessageQueue(&wmspW.confirmQ, wmspW.confirm, WMSP_FROM_WL_MSGQ_COUNT);
    OS_InitMessageQueue(&wmspW.requestQ, wmspW.request, WMSP_REQUEST_MSGQ_COUNT);
    a1[4] = (int)&wmspW.toWLmsgQ;
    a1[5] = (int)&wmspW.fromWLmsgQ;
    OS_InitMutex(&wmspW.fifoExclusive);
    OS_CreateThread(unk_3805C6C, fn_0237E13C, 0,
                    wmspW.indicateStack + (WMSP_INDICATE_STACK_SIZE / sizeof(u32)), 1024, a2[1]);
    OS_WakeupThreadDirect(unk_3805C6C);
    OS_CreateThread(unk_3805BF4, fn_0237E1BC, 0,
                    wmspW.requestStack + (WMSP_REQUEST_STACK_SIZE / sizeof(u32)), 4096, a2[2]);
    OS_WakeupThreadDirect(unk_3805BF4);
    i = 0;
    do {
        p = (u8 *)&wmspW + i;
        p += 0x1000;
        p[0x614] = 0;
        i++;
    } while (i < 16);
    wmspW.rssiIndex = 0;
    fn_02382EF8();
    PXI_SetFifoRecvCallback(10, fn_0237CDA8);
    a1[6] = 2;
    fn_0238E43C(a1);
}

void *WMSP_GetWork(void) {
    return &wmspW;
}

void *WMSP_WlRequest(void *request) {
    int *slot;
    u16 *v0;
    u16 index;
    OS_SendMessage((int)&wmspW.toWLmsgQ, (int)request, 1);
    OS_ReceiveMessage((int)&wmspW.confirmQ, &slot, 1);
    index = *(u16 *)((char *)slot + 0xE);
    if (*(u16 *)((char *)slot + (index << 1) + 0x14) == 14) {
        v0 = fn_0238DE4C();
        v0[0] = 128;
        v0[1] = 19;
        fn_0238DEF4((int)v0);
        fn_023833CC();
        OS_Terminate();
    }
    return slot;
}

void WmspPxiCallback(int a1, u16 *a2, int a3) {
    u16 *v5;
    if (a3 == 0) {
        if (OS_SendMessage((int)&wmspW.requestQ, (int)a2, 0) == 0 && wmspW.wm7buf != 0) {
            v5 = fn_0238DE4C();
            v5[0] = *a2;
            v5[1] = 8;
            v5[2] = 0;
            v5[3] = 0;
            fn_0238DEF4((int)v5);
        }
    }
}

u16 *WMSP_CopyMacAddress(u16 *result, u16 *a2) {
    int i;
    for (i = 0; i < 3; i++) {
        u16 v;
        v = *a2;
        *result = (u16)(((int)v >> 8) | ((v & 0xFF) << 8));
        result++;
        a2++;
    }
    return result;
}

int WMSP_CheckMacAddress(u16 *a1) {
    u16 *v1;
    u16 s0;
    u16 s1;
    u16 s2;
    v1 = *(u16 **)wmspW.wm7buf;
    s0 = (u16)(((int)v1[110] >> 8) | ((v1[110] & 255) << 8));
    if (*a1 == s0) {
        s1 = (u16)(((int)v1[111] >> 8) | ((v1[111] & 255) << 8));
        if (a1[1] == s1) {
            s2 = (u16)(((int)v1[112] >> 8) | ((v1[112] & 255) << 8));
            if (a1[2] == s2)
                return 1;
        }
    }
    return 0;
}

struct WmspParentParamOut {
    u16 w0;
    u16 w2;
    u16 w4;
    u16 w6;
    u16 w8;
    u8 bA;
    u8 bB;
    u16 wC;
    u16 wE;
};

#pragma scheduling off
void WMSP_CopyParentParam(struct WmspParentParamOut *a1, u16 *a2) {
    int f2;
    int f1;
    int f4;
    int f8;
    u16 result;
    a1->w4 = a2[3];
    a1->w6 = a2[4];
    a1->w8 = a2[5];
    f2 = a2[8] != 0 ? 2 : 0;
    f1 = a2[6] != 0 ? 1 : 0;
    f4 = a2[9] != 0 ? 4 : 0;
    f8 = a2[10] != 0 ? 8 : 0;
    a1->bB = (u8)(f1 | f2 | f4 | f8);
    a1->bA = (u8)a2[2];
    a1->w0 = 1;
    a1->wC = a2[25];
    result = a2[26];
    a1->wE = result;
    if (a1->bA != 0)
        fn_02382DC0(*(int *)a2, (int)((char *)a1 + 16), (a1->bA + 1) & ~1);
}
#pragma scheduling reset

#pragma scheduling off
#pragma opt_common_subs off
int WMSP_SetAllParams(int a1, u16 *a2) {
    int *rec;
    u16 v;
    volatile u16 z0, z1, z2;
    rec = *(int **)((char *)WMSP_GetWork() + 0x1610);
    WMSP_CopyMacAddress(a2 + 8, (u16 *)(*rec + 0xDC));
    a2[11] = 7;
    a2[12] = *(u16 *)((char *)*rec + 0x1F0);
    a2[15] = *(u16 *)((char *)*rec + 0x1E8);
    a2[14] = *(u16 *)((char *)*rec + 0xE2);
    if (*(int *)((char *)*rec + 0x194) == 0) {
        a2[16] = 0;
        a2[17] = 0;
        z0 = 0;
        fn_02382C80(z0, (int)(a2 + 18), 0x50);
        a2[79] = 0;
    } else {
        WMSP_GetWork();
        a2[16] = *(u16 *)((char *)*rec + 0x192);
        a2[17] = 0;
        fn_02382DC0(*rec + 0x198, (int)(a2 + 18), 0x50);
        a2[79] = 1;
    }
    a2[58] = 1;
    a2[59] = 1;
    if (*(u16 *)((char *)*rec + 0xE2) == 1)
        a2[60] = 0;
    else
        a2[60] = 16;
    a2[61] = 10;
    z1 = 0;
    fn_02382C80(z1, (int)(a2 + 62), 8);
    z2 = (u16)0xFFFF;
    fn_02382C80(z2, (int)(a2 + 66), 0x18);
    a2[78] = *(u16 *)((char *)*rec + 0x1EA);
    v = *(u16 *)((char *)fn_0238FE18(a2) + 4);
    if (v == 0)
        return 1;
    WmspError(a1, 0x200, v);
    return 0;
}
#pragma opt_common_subs on
#pragma scheduling reset

u16 WMSP_GetAllowedChannel(u16 a1) {
    int two;
    int j;
    int i;
    int mid;
    int k;
    int mask;
    int span;
    int one;
    long long quot;

    mask = (u16)(a1 & 0x1FFF);
    if (mask == 0)
        return 0;
    i = 0;
    while (i < 16) {
        if ((mask & (1 << i)) != 0)
            break;
        i++;
    }
    j = 15;
    while (j != 0) {
        if ((mask & (1 << j)) != 0)
            break;
        j--;
    }
    span = j - i;
    if (span < 5)
        return (u16)(1 << i);
    mid = (int)fn_0238D594(j + i, 2);
    k = 0;
    two = 2;
    one = 1;
    while (k < span) {
        quot = fn_0238D594(k, two);
        mid += k * (((int)(quot >> 32) << 1) - 1);
        if ((mask & (one << mid)) != 0)
            break;
        k++;
    }
    if (j - mid < 5)
        goto ends;
    if (mid - i >= 5)
        goto middle;
ends:
    return (u16)((1 << i) | (1 << j));
middle:
    return (u16)((1 << j) | (1 << mid) | (1 << i));
}

u8 WMSP_GetRssi8(int a1) {
    if (a1 & 2)
        return (u8)(a1 >> 2);
    else
        return (u8)((a1 >> 2) + 25);
}

void WMSP_AddRssiToList(u32 a1) {
    int result;
    wmspW.rssiHistory[wmspW.rssiIndex] = (u8)a1;
    result = (wmspW.rssiIndex + 1) & 15;
    wmspW.rssiIndex = result;
}

void WMSP_FillRssiIntoList(u8 a1) {
    int i;
    u8 *base;
    u8 *p;
#pragma scheduling off
    i = 0;
    base = (u8 *)&wmspW;
#pragma scheduling reset
    do {
        p = base + i;
        p += 0x1000;
        p[0x614] = a1;
        i++;
    } while (i < 16);
    wmspW.rssiIndex = 0;
}

u32 WMSP_GetAverageLinkLevel(void) {
    int i;
    u32 sum = 0;
    for (i = 0; i < 16; i++) {
        sum += wmspW.rssiHistory[i];
    }
    return WMSP_GetLinkLevel(sum >> 4);
}

u32 WMSP_GetLinkLevel(u32 a1) {
    if (a1 < 8)
        return 0;
    if (a1 < 14)
        return 1;
    if (a1 < 20)
        return 2;
    return 3;
}

void WmspError(int a1, int a2, int a3) {
    short *p = (short *)fn_0238DE4C();
    p[0] = a1;
    p[1] = 1;
    p[2] = a2;
    p[3] = a3;
    fn_0238DEF4((int)p);
}
