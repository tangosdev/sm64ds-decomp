/* RTC external thread, PXI interface, and initialization (ARM7). */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

typedef struct RtcStatus1 {
    u16 reset:1;
    u16 hour24:1;
    u16 unused2:2;
    u16 alarm1Flag:1;
    u16 alarm2Flag:1;
    u16 lowVoltage:1;
    u16 powerLost:1;
    u16 unused8:8;
} RtcStatus1;

typedef struct RtcStatus2 {
    u16 alarm1Mode:4;
    u16 unused4:2;
    u16 alarm2Enable:1;
    u16 testMode:1;
    u16 unused8:8;
} RtcStatus2;

typedef struct {
    u16 b0:1;
    u16 b1:1;
    u16 b2:1;
    u16 b3:1;
    u16 b4:1;
    u16 b5:1;
    u16 b6:1;
    u16 b7:1;
    u16 rest:8;
} RtcStatusBits;

typedef union {
    u16 h;
    RtcStatusBits b;
} RtcStatusWord;

struct ChWord {
    unsigned int lo:8;
    unsigned int mode:6;
    unsigned int en:1;
    unsigned int hi:17;
};

struct Nib {
    u16 lo:4;
    short hi:12;
};

extern int unk_3809520[];
extern unsigned short unk_3809620[];
extern unsigned short word_380951C;
extern int unk_3809534;
extern int unk_3809544;
extern unsigned short unk_3809720[];
extern int unk_38096C4;
extern int unk_3809840;
extern int dword_38096BC;
extern int unk_380973C;

extern int OS_SleepThread(int *a1);
extern int OS_ReceiveMessage(int *a1, int *a2, int a3);
extern int OS_SendMessage(int *, int, int);
extern void fn_02382EF8(int *);
extern int PXI_SendWordByFifo(int a1, int a2, int a3);
extern void PXI_SetFifoRecvCallback(int, void *);
extern void EXIi_SelectRcnt(unsigned int);
extern void OS_InitMessageQueue(int *, int *, int);
extern void OS_CreateThread(int *, void *, int, int *, int, int);
extern void OS_WakeupThreadDirect(int *);
extern int OS_IsAlarmAvailable(void);
extern void OS_InitAlarm(void);
extern void OS_CreateAlarm(int *);
extern unsigned long long OS_GetTick(void);
extern int OS_SetPeriodicAlarm(int *, unsigned long long, unsigned long long, void *, void *);
extern int OS_WakeupThread(int *);

void RtcInitialize(void);
int fn_02389F1C(void);
void RtcPollingThread(void);
#pragma opt_loop_invariants off
#pragma opt_propagation off
void RtcThread(void);
int RtcReturnResult(int a1, int a2);
void RtcPxiCallback(int a1, int a2, int a3);
int RTC_Init(int a1);
int RtcGpioTransfer(int a1, int a2, void *a3, int a4);
int *fn_0238A7E0(int *result);
int *fn_0238A8F8(int *p);
int RTC_WriteFree(void *a1);
int RTC_ReadFree(void *a1);
int RTC_WriteAdjust(void *a1);
int RTC_ReadAdjust(void *a1);
int RTC_WriteStatus2(void *a1);
int RTC_ReadStatus2(void *a1);
int RTC_WriteStatus1(void *a1);
int RTC_ReadStatus1(void *a1);
int RTC_WriteAlarm2(void *a1);
int RTC_ReadAlarm2(void *a1);
int RTC_WriteAlarm1(void *a1);
int RTC_ReadAlarm1(void *a1);
int RTC_WritePulse(void *a1);
int RTC_ReadPulse(void *a1);
int RTC_WriteTime(void *arg);
int RTC_ReadTime(void *arg);
int fn_0238ADB8(void *arg);
int RTC_ReadDate(void *arg);
int RTC_WriteDateTime(void *arg);
int RTC_ReadDateTime(void *arg);
void RTC_SetHourFormat(int format);
int RTC_Reset(void);
void fn_0238AFA8(void);
int fn_0238AFE8(int a1);
int fn_0238B01C(int a1, int a2);
int fn_0238B08C(const void *a1, int a2);
int fn_0238B11C(void *a1, int a2);

/* 0x0238A648 */
int RTC_Init(int a1) {
    word_380951C = 1;
    unk_3809520[103] = 1;
    RtcInitialize();
    unk_3809520[103] = 0;
    fn_02382EF8(unk_3809520);
    PXI_SetFifoRecvCallback(5, (void *)RtcPxiCallback);
    OS_InitMessageQueue(unk_3809520, &unk_3809534, 4);
    OS_CreateThread(&unk_3809544, (void *)RtcThread, 0, &dword_38096BC, 0x100, a1);
    OS_WakeupThreadDirect(&unk_3809544);
    unk_3809720[14] = 0;
    OS_CreateThread(&unk_38096C4, (void *)RtcPollingThread, 0, &unk_3809840, 0x100, a1 - 1);
    OS_WakeupThreadDirect(&unk_38096C4);
    if (OS_IsAlarmAvailable() == 0)
        OS_InitAlarm();
    OS_CreateAlarm(&unk_3809840);
    return OS_SetPeriodicAlarm(&unk_3809840, OS_GetTick(), 0x1388, (void *)fn_02389F1C, 0);
}

/* 0x0238A50C */
void RtcPxiCallback(int a1, int a2, int a3) {
    if (a3 == 0) {
        unsigned int v4 = ((unsigned int)(a2 & 0x7F00) << 8) >> 16;
        switch (v4) {
        case 0:
        case 1:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 32:
        case 33:
        case 34:
        case 35:
        case 36:
        case 37:
        case 38:
        case 39:
        case 40:
        case 41:
            {
                int *p = unk_3809520;
                if (p[103] != 0) {
                    RtcReturnResult((int)v4, 3);
                } else {
                    p[103] = 1;
                    unk_3809620[80] = (unsigned short)v4;
                    if (OS_SendMessage(p, 0, 0) == 0)
                        RtcReturnResult((int)v4, 4);
                }
            }
            break;
        default:
            RtcReturnResult((int)v4, 1);
            break;
        }
    }
}

/* 0x0238A4E0 */
int RtcReturnResult(int a1, int a2) {
    return PXI_SendWordByFifo(5, ((a1 << 8) & 0x7F00) | 0x8000 | (a2 & 0xFF), 0);
}

/* 0x0238A02C */
#pragma opt_loop_invariants off
#pragma opt_propagation off
void RtcThread(void) {
    int *v2;
    int one;
    int zero;
    unsigned short *v0;
    char *vB;
    v0 = (unsigned short *)0x027FFDE8;
    vB = (char *)v0 + 4;
    zero = 0;
    v2 = unk_3809520;
    one = 1;
    int c16 = 0x10;
    int c17 = 0x11;
    int c18 = 0x12;
    int c19 = 0x13;
    int two = 2;
    int c20 = 0x14;
    int c21 = 0x15;
    int c22 = 0x16;
    int c23 = 0x17;
    int c24 = 0x18;
    int c25 = 0x19;
    int c32 = 0x20;
    int c33 = 0x21;
    int c34 = 0x22;
    int c35 = 0x23;
    int c36 = 0x24;
    int c37 = 0x25;
    int c38 = 0x26;
    int c39 = 0x27;
    int c40 = 0x28;
    int c41 = 0x29;
    int x19;
    for (;;) {
        unsigned short cmd;
        OS_ReceiveMessage(v2, &x19, one);
        cmd = unk_3809620[0x50];
        switch (cmd) {
        case 0:
            RTC_Reset();
            v2[103] = zero;
            RtcReturnResult(zero, zero);
            break;
        case 1:
            RTC_SetHourFormat(((unsigned)*v0 << 30) >> 31);
            v2[103] = zero;
            RtcReturnResult(one, zero);
            break;
        case 16:
            RTC_ReadDateTime((void *)v0);
            v2[103] = zero;
            RtcReturnResult(c16, zero);
            break;
        case 17:
            RTC_ReadDate((void *)v0);
            v2[103] = zero;
            RtcReturnResult(c17, zero);
            break;
        case 18:
            RTC_ReadTime((void *)(v0 + 2));
            v2[103] = zero;
            RtcReturnResult(c18, zero);
            break;
        case 19:
            if (RTC_ReadPulse((void *)vB) == 0) {
                v2[103] = zero;
                RtcReturnResult(c19, two);
            } else {
                v2[103] = zero;
                RtcReturnResult(c19, zero);
            }
            break;
        case 20:
            if (RTC_ReadAlarm1((void *)vB) == 0) {
                v2[103] = zero;
                RtcReturnResult(c20, two);
            } else {
                v2[103] = zero;
                RtcReturnResult(c20, zero);
            }
            break;
        case 21:
            if (RTC_ReadAlarm2((void *)vB) == 0) {
                v2[103] = zero;
                RtcReturnResult(c21, two);
            } else {
                v2[103] = zero;
                RtcReturnResult(c21, zero);
            }
            break;
        case 22:
            RTC_ReadStatus1((void *)v0);
            v2[103] = zero;
            RtcReturnResult(c22, zero);
            break;
        case 23:
            RTC_ReadStatus2((void *)(v0 + 1));
            v2[103] = zero;
            RtcReturnResult(c23, zero);
            break;
        case 24:
            RTC_ReadAdjust((void *)(v0 + 2));
            v2[103] = zero;
            RtcReturnResult(c24, zero);
            break;
        case 25:
            RTC_ReadFree((void *)(v0 + 2));
            v2[103] = zero;
            RtcReturnResult(c25, zero);
            break;
        case 32:
            RTC_WriteDateTime((void *)v0);
            v2[103] = zero;
            RtcReturnResult(c32, zero);
            break;
        case 33:
            fn_0238ADB8((void *)v0);
            v2[103] = zero;
            RtcReturnResult(c33, zero);
            break;
        case 34:
            RTC_WriteTime((void *)(v0 + 2));
            v2[103] = zero;
            RtcReturnResult(c34, zero);
            break;
        case 35:
            if (RTC_WritePulse((void *)vB) == 0) {
                v2[103] = zero;
                RtcReturnResult(c35, two);
            } else {
                v2[103] = zero;
                RtcReturnResult(c35, zero);
            }
            break;
        case 36:
            if (RTC_WriteAlarm1((void *)vB) == 0) {
                v2[103] = zero;
                RtcReturnResult(c36, two);
            } else {
                v2[103] = zero;
                RtcReturnResult(c36, zero);
            }
            break;
        case 37:
            if (RTC_WriteAlarm2((void *)vB) == 0) {
                v2[103] = zero;
                RtcReturnResult(c37, two);
            } else {
                v2[103] = zero;
                RtcReturnResult(c37, zero);
            }
            break;
        case 38:
            RTC_WriteStatus1((void *)v0);
            v2[103] = zero;
            RtcReturnResult(c38, zero);
            break;
        case 39:
            RTC_WriteStatus2((void *)(v0 + 1));
            v2[103] = zero;
            RtcReturnResult(c39, zero);
            break;
        case 40:
            RTC_WriteAdjust((void *)(v0 + 2));
            v2[103] = zero;
            RtcReturnResult(c40, zero);
            break;
        case 41:
            RTC_WriteFree((void *)(v0 + 2));
            v2[103] = zero;
            RtcReturnResult(c41, zero);
            break;
        default:
            v2[103] = zero;
            RtcReturnResult(cmd, one);
            break;
        }
    }
}

#pragma opt_loop_invariants reset
#pragma opt_propagation reset

/* 0x02389F30 */
void RtcPollingThread(void) {
    RtcStatus1 status1;
    RtcStatus1 prevStatus1;
    RtcStatus2 status2;
    u32 flags;

    prevStatus1.alarm1Flag = 0;
    prevStatus1.alarm2Flag = 0;

    for (;;) {
        do {
            OS_SleepThread(&unk_380973C);
        } while (((int *)unk_3809520)[103] != 0);

        RTC_ReadStatus1(&status1);
        if ((status1.alarm1Flag - prevStatus1.alarm1Flag == 1) ||
            (status1.alarm2Flag - prevStatus1.alarm2Flag == 1)) {
            RTC_ReadStatus2(&status2);
            flags = 0;
            if (status1.alarm1Flag) {
                flags |= 1;
                status2.alarm1Mode = 0;
            }
            if (status1.alarm2Flag) {
                flags |= 2;
                status2.alarm2Enable = 0;
            }
            RTC_WriteStatus2(&status2);
            RtcReturnResult(0x30, flags);
        }
        prevStatus1 = status1;
    }
}

/* 0x02389F1C */
int fn_02389F1C(void) {
    return OS_WakeupThread(&unk_380973C);
}

/* 0x02389EAC */
void RtcInitialize(void) {
    RtcStatusWord v1;
    RtcStatusWord v2;
    RTC_ReadStatus1(&v1);
    RTC_ReadStatus2(&v2);
    if (v1.b.b7 != 0 || v1.b.b6 != 0 || v2.b.b7 != 0) {
        v1.h = (v1.h & ~1u) | 1u;
        RTC_WriteStatus1(&v1);
    }
    RTC_SetHourFormat(1);
}
