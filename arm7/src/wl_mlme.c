/* MLME control, genuine MLME.c-shaped monolithic translation unit: indication
 * issuers, task routines, and command issuers. Retail ascending memory order is
 * reverse genuine source order under mwccarm emission. SM64DS is a small-build
 * vintage: MLME_ReAssReqCmd/MLME_DisAssReqCmd/MLME_ReAssTimeOut are absent here,
 * matching the genuine tree's SDK_SMALL_BUILD_WL ifdef population (retail
 * MLME_ReAssTask is the 4-byte empty shell that ifdef leaves).
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef volatile unsigned short vu16;
typedef void (*OSAlarmHandler)(void *arg);

/* ---- member forward declarations: no-prototype spellings, mirroring the
 * genuine MLME.h/MLME.c environment (the timeouts are forward-declared in
 * the header's __MLME_C_ section in the 4.x tree). ---- */
int MLME_ResetReqCmd(int a1, int a2);
int MLME_PwrMgtReqCmd(unsigned short *rec, unsigned short *out);
int MLME_ScanReqCmd(unsigned short *a1, unsigned short *a2);
int MLME_JoinReqCmd(unsigned short *a1, int a2);
int MLME_AuthReqCmd(unsigned short *a1, unsigned short *a2);
int MLME_DeAuthReqCmd(int a1, int a2);
int MLME_AssReqCmd(unsigned short *a1, int a2);
int MLME_StartReqCmd(unsigned short *in, unsigned short *out);
int MLME_MeasChanReqCmd(unsigned short *a1, unsigned short *a2);
void MLME_ScanTask(void);
static void MLME_ScanTimeOut(void *arg);
void MLME_JoinTask(void);
static void MLME_JoinTimeOut(void *arg);
void MLME_AuthTask(void);
static void MLME_AuthTimeOut(void *arg);
void MLME_AssTask(void);
static void MLME_AssTimeOut(void *arg);
void MLME_ReAssTask(void);
void MLME_MeasChannelTask(void);
static void MLME_MeasChanTimeOut(void *arg);
void MLME_BeaconLostTask(void);
void IssueMlmeConfirm(void);
int MLME_IssueAuthIndication(void *src, unsigned short val);
int MLME_IssueDeAuthIndication(void *src, unsigned short val);
int MLME_IssueAssIndication(void *src, unsigned int val, unsigned char *bytes);
int MLME_IssueReAssIndication(void *src, unsigned short val, unsigned char *bytes);
int MLME_IssueDisAssIndication(void *src, unsigned short val);
int MLME_IssueBeaconLostIndication(void *src);
int MLME_IssueBeaconSendIndication(void);
int MLME_IssueBeaconRecvIndication(unsigned short *src);
void InitializeMLME(void);

/* ---- cross-TU externs: one no-prototype spelling per symbol, so every
 * proven call site compiles with identical argument passing.  Return types
 * replicate the byte-proven production spellings (extern return type can be
 * load-bearing for caller allocation -- cf. the rxctrl fn_0239A96C bisect). ---- */
extern const u16 BC_ADRS[3];
extern void fn_0239477C();
extern void fn_0239554C();
extern int fn_02395334();
extern void fn_02395354();
extern int fn_023A43D8();
extern void fn_023969F4();
extern void fn_023970C8();
extern void fn_02395DA8();
extern void fn_02395CB8();
extern unsigned short *fn_0239EB98();
extern unsigned short *fn_0239E9C0();
extern unsigned short *fn_0239EF88();
extern void fn_0239F778();
extern void fn_0239FA98();
extern void fn_0239FB20();
extern void fn_0239F7F8();
extern int fn_02395C74();
extern void fn_02397738();
extern void fn_02396EE8();
extern void fn_02395BE0();
extern int fn_02396914();
extern void fn_02386F44();
extern void fn_02386EFC();
extern void fn_0239763C();
extern void fn_02397508();
extern void fn_023978A4();
extern void fn_023974A8();
extern void fn_0239707C();
extern void fn_02397468();
extern void fn_02396C74();
extern void fn_02396A98();
extern void *fn_0239E91C();
extern void fn_0239F948();
extern int *fn_02394E7C();
extern void fn_02394FC4();
extern void fn_023969D8();
extern void fn_02382C98();
extern int fn_0238D594();   /* signed div veneer */
extern int fn_0238D7A0();   /* u32 div veneer */
extern int fn_02382C80();   /* dma-clear veneer */
extern int SendMessageToWmDirect();

/* ---- genuine names for the externs (byte-neutral aliases) ---- */
#define AddTask fn_0239477C
#define SetupTimeOut fn_0239554C
#define WL_ReadByte fn_02395334
#define WL_WriteByte fn_02395354
#define FLASH_VerifyCheckSum fn_023A43D8
#define WSetStaState fn_023969F4
#define WSetChannel fn_023970C8
#define WStart fn_02395DA8
#define WStop fn_02395CB8
#define MakeProbeReqFrame fn_0239EB98
#define MakeAuthFrame fn_0239E9C0
#define MakeAssReqFrame fn_0239EF88
#define TxManCtrlFrame fn_0239F778
#define ResetTxqPri fn_0239FA98
#define ClearQueuedPri fn_0239FB20
#define MessageDeleteTx fn_0239F7F8
#define BBP_Read fn_02395C74
#define WSetCCA_ED fn_02397738
#define WSetForcePowerState fn_02396EE8
#define BBP_Write fn_02395BE0
#define WInitCounter fn_02396914
#define WSetPowerMgtMode fn_02386F44
#define WSetPowerState fn_02386EFC
#define WSetBssid fn_0239763C
#define WSetSsid fn_02397508
#define WSetPreambleType fn_023978A4
#define WSetBeaconPeriod fn_023974A8
#define WSetRateSet fn_0239707C
#define WSetDTIMPeriod fn_02397468
#define WInitGameInfo fn_02396C74
#define WClearAids fn_02396A98
#define MakeDeAuthFrame fn_0239E91C
#define DeleteTxFrameByAdrs fn_0239F948
#define AllocateHeapBuf fn_02394E7C
#define SetFatalErr fn_02394FC4
#define WSetMacAdrs1 fn_023969D8
#define MI_CpuCopy16 fn_02382C98

/* ---- wl_mlme_ind.c local helper (byte-proven inline shape) ---- */
static inline int MI_CpuClear16(char *dst, int len) {
    vu16 zero = 0;
    return fn_02382C80(zero, dst, len);
}


/* ---- MLME_ResetReqCmd (from wl_mlme_cmd.c) ---- */
int MLME_ResetReqCmd(int a1, int a2) {
    *(unsigned short *)(a2 + 2) = 1;
    if (*(unsigned short *)(a1 + 16) > 1)
        return 5;
    WStop();
    if (*(unsigned short *)(a1 + 16) == 1)
        WInitCounter();
    return 0;
}

/* ---- MLME_PwrMgtReqCmd (from wl_mlme_cmd.c) ---- */
int MLME_PwrMgtReqCmd(unsigned short *rec, unsigned short *out) {
    unsigned short flag;
    out[1] = 9;
    flag = rec[8];
    if (flag > 1)
        return 5;
    if (rec[9] > 1)
        return 5;
    if (rec[10] > 1)
        return 5;
    WSetPowerMgtMode(flag);
    if (rec[8] == 1) {
        unsigned short *reg;
        if (rec[9] == 1)
            WSetForcePowerState(0x8001);
        else
            WSetForcePowerState(0);
        reg = (unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x316);
        *reg = (*reg & ~8) | ((rec[10] & 1) << 3);
    } else {
        WSetForcePowerState(0x8000);
        WSetPowerState(2);
    }
    return 0;
}

/* ---- MLME_ScanReqCmd (from wl_mlme_cmd.c) ---- */
int MLME_ScanReqCmd(unsigned short *a1, unsigned short *a2) {
    unsigned char *base;
    unsigned short v7;
    unsigned short v9;
    unsigned int v10;
    int v12;

    *(unsigned short *)(*(char **)0x0380FFF4 + 960) = (unsigned short)(a2[1] - 2);
    a2[1] = 3;
    base = *(unsigned char **)0x0380FFF4;
    v7 = *(unsigned short *)(base + 754);
    if (v7 != 1 && v7 != 3 && v7 != 2)
        return 11;
    if (*(unsigned short *)(base + 784) < 0x20)
        return 1;
    if (a1[11] > 0x20)
        return 5;
    if (a1[28] > 1)
        return 5;
    if (WL_ReadByte(a1 + 29) == 0)
        return 5;
    v9 = a1[37];
    if (v9 > 0x3E8)
        return 5;
    if (v9 < 0xA)
        return 5;
    if (a1[38] > 0x10)
        return 5;
    v10 = 0;
    while (v10 < 0x10) {
        v12 = WL_ReadByte((char *)(a1 + 29) + v10);
        if (v12 == 0)
            break;
        if ((v12 & 0xF0) != 0)
            return 5;
        if (((1 << v12) & *(unsigned short *)(*(char **)0x0380FFF4 + 752)) == 0)
            return 5;
        ++v10;
    }
    WSetBssid(a1 + 8);
    WSetSsid(a1[11], a1 + 12);
    *(int *)(*(char **)0x0380FFF4 + 980) = (int)a1;
    *(int *)(*(char **)0x0380FFF4 + 984) = (int)a2;
    *(unsigned short *)(*(char **)0x0380FFF4 + 956) = 16;
    AddTask(2, 0);
    return 128;
}

/* ---- MLME_JoinReqCmd (from wl_mlme_cmd.c) ---- */
int MLME_JoinReqCmd(unsigned short *a1, int a2) {
    unsigned char *base;
    unsigned short v4;
    unsigned short v6;
    unsigned short v7;
    unsigned short v8;
    unsigned short v9;

    *(unsigned short *)(a2 + 2) = 5;
    base = *(unsigned char **)0x0380FFF4;
    v4 = *(unsigned short *)(base + 754);
    if (v4 != 3 && v4 != 2)
        return 11;
    if (*(unsigned short *)(base + 784) < 0x20)
        return 1;
    WSetStaState(32);
    if ((a1[12] & 1) != 0)
        return 5;
    if (a1[15] == 0)
        return 5;
    if (a1[15] > 0x20)
        return 5;
    v6 = a1[35];
    if (v6 < 0xA)
        return 5;
    if (v6 > 0x3E8)
        return 5;
    if (a1[36] > 0xFF)
        return 5;
    v7 = a1[37];
    if ((v7 & 0xFFF0) != 0)
        return 5;
    if (((1 << v7) & *(unsigned short *)(*(char **)0x0380FFF4 + 752)) == 0)
        return 5;
    v8 = a1[33];
    if ((v8 & ~0xFFF) != 0)
        return 5;
    v9 = a1[34];
    if ((v9 & ~0xFFF) != 0)
        return 5;
    if (v8 == 0)
        return 5;
    if ((v9 | v8) == 0)
        return 5;
    if (a1[8] > 0x7D0)
        return 5;
    if (FLASH_VerifyCheckSum(0) != 0)
        return 14;
    if ((a1[32] & 0x20) == 0)
        WSetPreambleType(0);
    WSetBssid(a1 + 12);
    WSetSsid(a1[15], a1 + 16);
    WSetBeaconPeriod(a1[35]);
    WSetChannel(a1[37], 0);
    WSetRateSet(a1 + 33);
    *(int *)(*(char **)0x0380FFF4 + 980) = (int)a1;
    *(int *)(*(char **)0x0380FFF4 + 984) = a2;
    *(unsigned short *)(*(char **)0x0380FFF4 + 956) = 32;
    AddTask(2, 1);
    return 128;
}

/* ---- MLME_AuthReqCmd (from wl_mlme_cmd.c) ---- */
int MLME_AuthReqCmd(unsigned short *a1, unsigned short *a2) {
    unsigned char *base;
    unsigned short v4;
    unsigned short v;

    a2[1] = 6;
    base = *(unsigned char **)0x0380FFF4;
    v4 = *(unsigned short *)(base + 754);
    if (v4 != 3 && v4 != 2)
        return 11;
    if (*(unsigned short *)(base + 784) < 0x20)
        return 1;
    if ((a1[8] & 1) != 0)
        return 5;
    if (a1[11] > 1)
        return 5;
    v = a1[12];
    if (v > 0x7D0)
        return 5;
    if (v < 0xA)
        return 5;
    WSetStaState(32);
    *(int *)(*(char **)0x0380FFF4 + 980) = (int)a1;
    *(int *)(*(char **)0x0380FFF4 + 984) = (int)a2;
    *(unsigned short *)(*(char **)0x0380FFF4 + 956) = 48;
    a2[7] = *(unsigned short *)(*(int *)(*(char **)0x0380FFF4 + 980) + 22);
    WSetMacAdrs1(a2 + 4, (void *)(*(int *)(*(char **)0x0380FFF4 + 980) + 16));
    MLME_AuthTask();
    return 128;
}

/* ---- MLME_DeAuthReqCmd (from wl_mlme_cmd.c) ---- */
int MLME_DeAuthReqCmd(int a1, int a2) {
    unsigned char *base;
    unsigned short v4;
    void *v6;

    *(unsigned short *)(a2 + 2) = 4;
    base = *(unsigned char **)0x0380FFF4;
    v4 = *(unsigned short *)(base + 754);
    if (v4 != 3 && v4 != 2 && v4 != 1)
        return 11;
    if (*(unsigned short *)(base + 784) < 0x30)
        return 1;
    if ((unsigned short)(v4 + 0xFFFE) <= 1 && (*(unsigned short *)(a1 + 16) & 1) != 0)
        return 5;
    WSetMacAdrs1((void *)(a2 + 6), (void *)(a1 + 16));
    v6 = MakeDeAuthFrame((void *)(a2 + 6), *(unsigned short *)(a1 + 22));
    if (v6 == 0)
        return 8;
    DeleteTxFrameByAdrs((void *)(a1 + 16));
    *(int *)(*(char **)0x0380FFF4 + 980) = a1;
    *(int *)(*(char **)0x0380FFF4 + 984) = a2;
    *(unsigned short *)(*(char **)0x0380FFF4 + 956) = 65;
    TxManCtrlFrame(v6);
    return 128;
}

/* ---- MLME_AssReqCmd (from wl_mlme_cmd.c) ---- */
int MLME_AssReqCmd(unsigned short *a1, int a2) {
    unsigned char *base;
    unsigned short v4;
    unsigned short v;

    *(unsigned short *)(a2 + 2) = 3;
    base = *(unsigned char **)0x0380FFF4;
    v4 = *(unsigned short *)(base + 754);
    if (v4 != 3 && v4 != 2)
        return 11;
    if (*(unsigned short *)(base + 784) < 0x30)
        return 1;
    if ((a1[8] & 1) != 0)
        return 5;
    v = a1[11];
    if (v == 0)
        return 5;
    if (v > 0xFF)
        return 5;
    v = a1[12];
    if (v > 0x7D0)
        return 5;
    if (v < 0xA)
        return 5;
    WSetStaState(48);
    WClearAids();
    *(unsigned short *)(*(char **)0x0380FFF4 + 876) = a1[11];
    *(unsigned short *)(*(char **)0x0380FFF4 + 878) = a1[11];
    *(int *)(*(char **)0x0380FFF4 + 980) = (int)a1;
    *(int *)(*(char **)0x0380FFF4 + 984) = a2;
    *(unsigned short *)(*(char **)0x0380FFF4 + 956) = 80;
    MLME_AssTask();
    return 128;
}

/* ---- MLME_StartReqCmd (from wl_mlme_cmd.c) ---- */
int MLME_StartReqCmd(unsigned short *in, unsigned short *out) {
    char *base;
    unsigned int v;

    out[1] = 1;
    base = *(char **)0x0380FFF4;
    v = *(unsigned short *)(base + 0x2F2);
    if (v != 1 && v != 0)
        return 11;
    if (*(unsigned short *)(base + 0x310) != 0x20)
        return 1;
    v = in[8];
    if (v > 0x20u)
        return 5;
    if (v == 0)
        return 5;
    v = in[25];
    if (v < 10u)
        return 5;
    if (v > 0x3E8u)
        return 5;
    v = in[26];
    if (v == 0)
        return 5;
    if (v > 0xFFu)
        return 5;
    v = in[27];
    if ((v & 0xFFF0u) != 0)
        return 5;
    if (((1u << v) & *(unsigned short *)(base + 0x2F0)) == 0)
        return 5;
    {
        unsigned int hi;
        unsigned int field;

        hi = 0xFFFFF000u;
        field = in[28];
        if (field == 0)
            return 5;
        if ((field & hi) != 0)
            return 5;
        field = in[29];
        if (field == 0)
            return 5;
        if ((field & hi) != 0)
            return 5;
    }
    if (in[30] > 0x80u)
        return 5;
    if (FLASH_VerifyCheckSum(0) != 0)
        return 14;
    base = *(char **)0x0380FFF4;
    if (*(unsigned short *)(base + 0x2F2) == 0)
        WSetBssid((unsigned short *)BC_ADRS);
    else
        WSetBssid((unsigned short *)(base + 0x2E8));
    WSetSsid(in[8], in + 9);
    WSetBeaconPeriod(in[25]);
    WSetDTIMPeriod(in[26]);
    WSetChannel(in[27], 0);
    WSetRateSet(in + 28);
    WInitGameInfo(in[30], in + 31);
    *(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0xA0) = 0;
    WStart();
    return 0;
}

/* ---- MLME_MeasChanReqCmd (from wl_mlme_cmd.c) ---- */
int MLME_MeasChanReqCmd(unsigned short *a1, unsigned short *a2)
{
    int **v4 = (int **)0x380FFF4;
    unsigned int i;
    int v8;

    a2[1] = 0x12;
    if (*(unsigned short *)((char *)*v4 + 0x310) != 0x20)
        return 1;
    if (a1[9] > 3u)
        return 5;
    if (a1[10] > 0x3Fu)
        return 5;
    if (a1[11] == 0)
        return 5;
    if (a1[11] > 0x3E8u)
        return 5;
    for (i = 0; i < 0x10; ++i) {
        v8 = WL_ReadByte((char *)a1 + 0x18 + i);
        if (v8 == 0)
            break;
        if ((v8 & 0xF0) != 0)
            return 5;
        if (((1 << v8) & *(unsigned short *)((char *)*v4 + 0x2F0)) == 0)
            return 5;
    }
    if (i == 0)
        return 5;
    {
        int **v9 = (int **)0x380FFF4;
        *(unsigned short **)((char *)*v9 + 0x3D4) = a1;
        *(unsigned short **)((char *)*v9 + 0x3D8) = a2;
        a2[2] = 0x80;
        *(unsigned short *)((char *)*v9 + 0x3BC) = 0x80;
    }
    MLME_MeasChannelTask();
    return 0x80;
}

/* ---- MLME_ScanTask (from wl_mlme_task.c) ---- */
void MLME_ScanTask(void) {
    unsigned short *state;
    int fail;
    unsigned int note;

    state = (unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x3BC);
    fail = 0;
    switch (*state) {
    case 0x10:
        WSetStaState(0x20);
        *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x300 + 0x14) = 2;
        *(unsigned short *)(*(unsigned char **)((char *)state + 0x1C) + 8) = (unsigned short)fail;
        *(unsigned short *)(*(unsigned char **)((char *)state + 0x1C) + 6) = (unsigned short)fail;
        state[3] = (unsigned short)fail;
        state[4] = (unsigned short)fail;
        {
            unsigned char *rec;

            rec = *(unsigned char **)((char *)state + 0x18);
            if (*(unsigned short *)(rec + 0x38) == 0) {
                state[6] = (unsigned short)((*(unsigned short *)(rec + 0x4A) + 3) / 4);
                if (state[6] < 10u)
                    state[6] = 10;
            } else {
                state[6] = *(unsigned short *)(rec + 0x4A);
            }
        }
        *(unsigned short *)(*(unsigned char **)((char *)state + 0x1C) + 4) = 0;
        /* fall through */
    case 0x11:
        note = WL_ReadByte((unsigned short *)(*(unsigned char **)((char *)state + 0x18) + 0x3A + state[3]));
        if (note == 0) {
            *state = 0x15;
            fail = 1;
            break;
        }
        {
            unsigned short *step;

            step = state + 3;
            *step = (unsigned short)(*step + 1);
        }
        state[5] = 0;
        if (FLASH_VerifyCheckSum(0) != 0) {
            *(unsigned short *)(*(unsigned char **)((char *)state + 0x1C) + 4) = 14;
            *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x300 + 0xBC) = 0x15;
            fail = 1;
            break;
        }
        if (*state == 0x10) {
            WSetChannel(note, 0);
            WStart();
        } else {
            WSetChannel(note, 1);
        }
        *state = 0x12;
        /* fall through */
    case 0x12:
    case 0x13:
        *state = 0x13;
        {
            unsigned char *rec;

            rec = *(unsigned char **)((char *)state + 0x18);
            if (*(unsigned short *)(rec + 0x38) == 0) {
                unsigned short *created;

                created = MakeProbeReqFrame((unsigned short *)(rec + 0x10));
                if (created == 0) {
                    *(unsigned short *)(*(unsigned char **)((char *)state + 0x1C) + 4) = 8;
                    *state = 0x15;
                    fail = 1;
                    break;
                }
                TxManCtrlFrame(created);
            }
        }
        SetupTimeOut(state[6], (OSAlarmHandler)MLME_ScanTimeOut);
        break;
    case 0x15:
        *state = (unsigned short)fail;
        WStop();
        {
            unsigned char *base;

            base = *(unsigned char **)0x0380FFF4;
            *(unsigned short *)(base + 0x300 + 0x14) = *(unsigned short *)(base + 0x200 + 0xF2);
        }
        IssueMlmeConfirm();
        break;
    case 0x14:
    default:
        break;
    }
    if (fail != 0)
        AddTask(2, 0);
}

/* ---- MLME_ScanTimeOut (from wl_mlme_task.c) ---- */
static void MLME_ScanTimeOut(void *arg) {
    unsigned short *state;
    unsigned short *elapsed;

    state = (unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x3BC);
    elapsed = state + 5;
    *elapsed = (unsigned short)(*elapsed + state[6]);
    if (state[5] >= *(unsigned short *)(*(unsigned char **)((char *)state + 0x18) + 0x4A)) {
        if (state[3] < 0x10)
            *state = 0x11;
        else
            *state = 0x15;
    }
    AddTask(2, 0);
}


/* ---- MLME_JoinTask (from wl_mlme_task.c) ---- */
void MLME_JoinTask(void) {
    unsigned short *state;
    unsigned short status;

    state = (unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x3BC);
    status = *state;
    switch (status) {
    case 0x20:
        goto hit20;
    case 0x21:
        goto done;
    case 0x25:
        goto hit25;
    default:
        goto done;
    }
hit20:
    WStart();
    state[2] = 0;
    state[3] = 0;
    *state = 0x21;
    SetupTimeOut(*(unsigned short *)(*(unsigned char **)((char *)state + 0x18) + 0x10), (OSAlarmHandler)MLME_JoinTimeOut);
    goto done;
hit25:
    *(unsigned short *)(*(unsigned char **)((char *)state + 0x1C) + 4) = state[2];
    *(unsigned short *)(*(unsigned char **)((char *)state + 0x1C) + 6) = state[3];
    if (state[2] != 0)
        WStop();
    *state = 0;
    IssueMlmeConfirm();
done:
    ;
}

/* ---- MLME_JoinTimeOut (from wl_mlme_task.c) ---- */
static void MLME_JoinTimeOut(void *arg) {
    unsigned char *base = *(unsigned char **)0x0380FFF4;
    *(unsigned short *)(base + 0x3C0) = 7;
    *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x3BC) = 0x25;
    AddTask(2, 1);
}


/* ---- MLME_AuthTask (from wl_mlme_task.c) ---- */
void MLME_AuthTask(void) {
    unsigned short *state;
    unsigned short status;

    state = (unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x3BC);
    status = *state;
    switch (status) {
    case 0x30:
        goto hit30;
    case 0x31:
        goto done;
    case 0x35:
        goto hit35;
    default:
        goto done;
    }
hit30: {
        unsigned short *node;

        node = MakeAuthFrame((unsigned short *)(*(unsigned char **)((char *)state + 0x18) + 0x10), 0);
        if (node == 0) {
            *(unsigned short *)(*(unsigned char **)((char *)state + 0x1C) + 4) = 8;
            *state = 0x35;
            AddTask(2, 2);
        } else {
            node[22] = *(unsigned short *)(*(unsigned char **)((char *)state + 0x18) + 0x16);
            node[23] = 1;
            node[24] = 0;
            *state = 0x31;
            TxManCtrlFrame(node);
            SetupTimeOut(*(unsigned short *)(*(unsigned char **)((char *)state + 0x18) + 0x18), (OSAlarmHandler)MLME_AuthTimeOut);
        }
        goto done;
    }
hit35:
    ResetTxqPri(1);
    ClearQueuedPri(1);
    MessageDeleteTx(1, 0);
    *state = 0;
    IssueMlmeConfirm();
done:
    ;
}

/* ---- MLME_AuthTimeOut (from wl_mlme_task.c) ---- */
static void MLME_AuthTimeOut(void *arg) {
    unsigned char *base = *(unsigned char **)0x0380FFF4;
    *(unsigned short *)(*(int *)(base + 0x3D8) + 4) = 7;
    *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x3BC) = 0x35;
    AddTask(2, 2);
}


/* ---- MLME_AssTask (from wl_mlme_task.c) ---- */
void MLME_AssTask(void) {
    unsigned short *state;
    unsigned short status;

    state = (unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x3BC);
    status = *state;
    switch (status) {
    case 0x50:
        goto hit50;
    case 0x51:
        goto done;
    case 0x53:
        goto hit53;
    default:
        goto done;
    }
hit50: {
        unsigned short *node;

        node = MakeAssReqFrame((unsigned short *)(*(unsigned char **)((char *)state + 0x18) + 0x10));
        if (node == 0) {
            *(unsigned short *)(*(unsigned char **)((char *)state + 0x1C) + 4) = 8;
            *state = 0x53;
            AddTask(2, 3);
        } else {
            *state = 0x51;
            TxManCtrlFrame(node);
            SetupTimeOut(*(unsigned short *)(*(unsigned char **)((char *)state + 0x18) + 0x18), (OSAlarmHandler)MLME_AssTimeOut);
        }
        goto done;
    }
hit53:
    ResetTxqPri(1);
    ClearQueuedPri(1);
    MessageDeleteTx(1, 0);
    *state = 0;
    IssueMlmeConfirm();
done:
    ;
}

/* ---- MLME_AssTimeOut (from wl_mlme_task.c) ---- */
static void MLME_AssTimeOut(void *arg) {
    unsigned char *base = *(unsigned char **)0x0380FFF4;
    *(unsigned short *)(*(int *)(base + 0x3D8) + 4) = 7;
    *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x3BC) = 0x53;
    AddTask(2, 3);
}


/* ---- MLME_ReAssTask (from wl_mlme_task.c) ---- */
void MLME_ReAssTask(void) {
}

/* ---- MLME_MeasChannelTask (from wl_mlme_task.c) ---- */
void MLME_MeasChannelTask(void) {
    unsigned short *st;
    int *g;
    int ret;
    unsigned short idx;
    int *obj;
    unsigned int n;
    unsigned int d;
    unsigned int q;
    unsigned int i;

    st = (unsigned short *)((char *)*(int **)0x0380FFF4 + 0x3BC);
    switch (*st) {
    case 0x80:
        *(unsigned short *)((char *)st + 0x14) = 0;
        *(unsigned short *)((char *)st + 0xE) = (unsigned short)BBP_Read(0x13);
        *(unsigned short *)((char *)st + 0x10) = (unsigned short)BBP_Read(0x35);
        obj = *(int **)((char *)st + 0x18);
        WSetCCA_ED(*(unsigned short *)((char *)obj + 0x12),
                    *(unsigned short *)((char *)obj + 0x14));
        g = *(int **)0x0380FFF4;
        *(unsigned short *)((char *)g + 0x314) = 4;
        *(unsigned short *)((char *)st + 0x16) = 0;
    case 0x81:
        {
            int **pp = (int **)0x0380FFF4;
            *(int *)((char *)*pp + 0x3C0) = 0;
            *(int *)((char *)*pp + 0x3C4) = 0;
        }
        obj = *(int **)((char *)st + 0x18);
        ret = WL_ReadByte((char *)obj + 0x18 + *(unsigned short *)((char *)st + 0x14));
        if (ret == 0)
            goto fail84;
        idx = *(unsigned short *)((char *)st + 0x14);
        if (idx >= 0x10) {
        fail84:
            *st = 0x84;
            break;
        }
        if (FLASH_VerifyCheckSum(0) != 0) {
            *(unsigned short *)((char *)st + 0x16) = 0xE;
            g = *(int **)0x0380FFF4;
            *(unsigned short *)((char *)g + 0x3BC) = 0x84;
            break;
        }
        if (*st == 0x80) {
            WSetChannel((unsigned short)ret, 0);
            WStart();
            *(unsigned short *)((char *)st + 0xC) = *(unsigned short *)0x04808040;
            WSetForcePowerState(0x8000);
        } else {
            WSetChannel((unsigned short)ret, 0);
        }
        *st = 0x82;
        obj = *(int **)((char *)st + 0x18);
        SetupTimeOut(*(unsigned short *)((char *)obj + 0x16), (OSAlarmHandler)MLME_MeasChanTimeOut);
    case 0x82:
        {
            int *counter = (int *)((char *)st + 4);
            *counter += 1;
        }
        if (*(unsigned short *)0x0480819C & 1) {
            int *step = (int *)((char *)st + 8);
            *step += 100;
        }
        break;
    case 0x83:
        obj = *(int **)((char *)st + 0x18);
        ret = WL_ReadByte((char *)obj + 0x18 + *(unsigned short *)((char *)st + 0x14));
        n = *(unsigned int *)((char *)st + 4);
        if (n != 0) {
            d = *(unsigned int *)((char *)st + 8);
            if (d != 0) {
                q = d / n + 1;
                if (q > 100)
                    q = 100;
            } else {
                q = 0;
            }
            obj = *(int **)((char *)st + 0x1C);
            idx = *(unsigned short *)((char *)st + 0x14);
            *(unsigned short *)((char *)obj + idx * 2 + 8) =
                (unsigned short)(ret | (q << 8));
        } else {
            obj = *(int **)((char *)st + 0x1C);
            idx = *(unsigned short *)((char *)st + 0x14);
            *(unsigned short *)((char *)obj + idx * 2 + 8) = (unsigned short)ret;
        }
        {
            unsigned short *hp = (unsigned short *)((char *)st + 0x14);
            *hp = (unsigned short)(*hp + 1);
        }
        *st = 0x81;
        break;
    case 0x84:
        WStop();
        g = *(int **)0x0380FFF4;
        *(unsigned short *)((char *)g + 0x314) =
            *(unsigned short *)((char *)g + 0x2F2);
        BBP_Write(0x13, *(unsigned short *)((char *)st + 0xE));
        BBP_Write(0x35, *(unsigned short *)((char *)st + 0x10));
        WSetForcePowerState(*(unsigned short *)((char *)st + 0xC));
        obj = *(int **)((char *)st + 0x1C);
        *(unsigned short *)((char *)obj + 4) = *(unsigned short *)((char *)st + 0x16);
        *st = 0;
        for (i = *(unsigned short *)((char *)st + 0x14); i < 0x10; i++) {
            obj = *(int **)((char *)st + 0x1C);
            *(unsigned short *)((char *)obj + i * 2 + 8) = 0;
        }
        IssueMlmeConfirm();
        break;
    default:
        break;
    }
    if (*st != 0)
        AddTask(2, 5);
}


/* ---- MLME_MeasChanTimeOut (from wl_mlme_task.c) ---- */
static void MLME_MeasChanTimeOut(void *arg) {
    *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x3BC) = 0x83;
    AddTask(2, 5);
}


/* ---- MLME_BeaconLostTask (from wl_mlme_ind.c) ---- */
void MLME_BeaconLostTask(void) {
    MLME_IssueBeaconLostIndication((void *)(*(char **)0x0380FFF4 + 0x37E));
}

/* ---- IssueMlmeConfirm (from wl_mlme_ind.c) ---- */
void IssueMlmeConfirm(void)
{
    int **v0 = (int **)0x380FFF4;
    *(unsigned short *)((char *)*v0 + 0x3E0) &= ~1;
    SendMessageToWmDirect((char *)*v0 + 0x1C4, *(int *)((char *)*v0 + 0x3DC));
    if (*(unsigned short *)((char *)*v0 + 0x1CC) != 0)
        AddTask(2, 11);
}

/* ---- MLME_IssueAuthIndication (from wl_mlme_ind.c) ---- */
int MLME_IssueAuthIndication(void *src, unsigned short val) {
    int *base;
    int *obj;
    base = *(int *volatile *)0x0380FFF4;
    obj = AllocateHeapBuf((int)((char *)base + 0x14C), 0x18);
    if (obj == 0) {
        SetFatalErr(1);
        return 0;
    }
    *(unsigned short *)((char *)obj + 0xC) = 0x84;
    *(unsigned short *)((char *)obj + 0xE) = 4;
    WSetMacAdrs1((char *)obj + 0x10, src);
    *(unsigned short *)((char *)obj + 0x16) = val;
    base = *(int *volatile *)0x0380FFF4;
    SendMessageToWmDirect((int)((char *)base + 0x14C), obj);
    return 1;
}

/* ---- MLME_IssueDeAuthIndication (from wl_mlme_ind.c) ---- */
int MLME_IssueDeAuthIndication(void *src, unsigned short val) {
    int *base;
    int *obj;
    base = *(int *volatile *)0x0380FFF4;
    obj = AllocateHeapBuf((int)((char *)base + 0x14C), 0x18);
    if (obj == 0) {
        SetFatalErr(1);
        return 0;
    }
    *(unsigned short *)((char *)obj + 0xC) = 0x85;
    *(unsigned short *)((char *)obj + 0xE) = 4;
    WSetMacAdrs1((char *)obj + 0x10, src);
    *(unsigned short *)((char *)obj + 0x16) = val;
    base = *(int *volatile *)0x0380FFF4;
    SendMessageToWmDirect((int)((char *)base + 0x14C), obj);
    return 1;
}

/* ---- MLME_IssueAssIndication (from wl_mlme_ind.c) ---- */
int MLME_IssueAssIndication(void *src, unsigned int val, unsigned char *bytes) {
    int *base;
    int *obj;
    unsigned int i;
    unsigned char *srcb;
    unsigned char *dst;
    base = *(int *volatile *)0x0380FFF4;
    obj = AllocateHeapBuf((int)((char *)base + 0x14C), 0x3A);
    if (obj == 0) {
        SetFatalErr(1);
        return 0;
    }
    *(unsigned short *)((char *)obj + 0xC) = 0x86;
    *(unsigned short *)((char *)obj + 0xE) = 0x15;
    WSetMacAdrs1((char *)obj + 0x10, src);
    *(unsigned short *)((char *)obj + 0x16) = (unsigned short)(val & 0xFFF);
    *(unsigned short *)((char *)obj + 0x18) = (unsigned short)WL_ReadByte(bytes + 1);
    i = 0;
    srcb = bytes + 2;
    dst = (unsigned char *)obj + 0x1A;
    while (i < *(unsigned short *)((char *)obj + 0x18)) {
        if (i >= 0x20)
            break;
        WL_WriteByte(dst + i, WL_ReadByte(srcb + i));
        i++;
    }
    while (i < 0x20) {
        WL_WriteByte((unsigned char *)obj + 0x1A + i, 0);
        i++;
    }
    base = *(int *volatile *)0x0380FFF4;
    SendMessageToWmDirect((int)((char *)base + 0x14C), obj);
    return 1;
}

/* ---- MLME_IssueReAssIndication (from wl_mlme_ind.c) ---- */
int MLME_IssueReAssIndication(void *src, unsigned short val, unsigned char *bytes) {
    int *base;
    int *obj;
    unsigned int i;
    unsigned char *srcb;
    unsigned char *dst;
    base = *(int *volatile *)0x0380FFF4;
    obj = AllocateHeapBuf((int)((char *)base + 0x14C), 0x3A);
    if (obj == 0) {
        SetFatalErr(1);
        return 0;
    }
    *(unsigned short *)((char *)obj + 0xC) = 0x87;
    *(unsigned short *)((char *)obj + 0xE) = 0x15;
    WSetMacAdrs1((char *)obj + 0x10, src);
    *(unsigned short *)((char *)obj + 0x16) = val;
    *(unsigned short *)((char *)obj + 0x18) = (unsigned short)WL_ReadByte(bytes + 1);
    i = 0;
    srcb = bytes + 2;
    dst = (unsigned char *)obj + 0x1A;
    while (i < *(unsigned short *)((char *)obj + 0x18)) {
        if (i >= 0x20)
            break;
        WL_WriteByte(dst + i, WL_ReadByte(srcb + i));
        i++;
    }
    while (i < 0x20) {
        WL_WriteByte((unsigned char *)obj + 0x1A + i, 0);
        i++;
    }
    base = *(int *volatile *)0x0380FFF4;
    SendMessageToWmDirect((int)((char *)base + 0x14C), obj);
    return 1;
}

/* ---- MLME_IssueDisAssIndication (from wl_mlme_ind.c) ---- */
int MLME_IssueDisAssIndication(void *src, unsigned short val) {
    int *base;
    int *obj;
    base = *(int *volatile *)0x0380FFF4;
    obj = AllocateHeapBuf((int)((char *)base + 0x14C), 0x18);
    if (obj == 0) {
        SetFatalErr(1);
        return 0;
    }
    *(unsigned short *)((char *)obj + 0xC) = 0x88;
    *(unsigned short *)((char *)obj + 0xE) = 4;
    WSetMacAdrs1((char *)obj + 0x10, src);
    *(unsigned short *)((char *)obj + 0x16) = val;
    base = *(int *volatile *)0x0380FFF4;
    SendMessageToWmDirect((int)((char *)base + 0x14C), obj);
    return 1;
}

/* ---- MLME_IssueBeaconLostIndication (from wl_mlme_ind.c) ---- */
int MLME_IssueBeaconLostIndication(void *src) {
    int *base;
    int *obj;
    base = *(int *volatile *)0x0380FFF4;
    obj = AllocateHeapBuf((int)((char *)base + 0x14C), 0x16);
    if (obj == 0) {
        SetFatalErr(1);
        return 0;
    }
    *(unsigned short *)((char *)obj + 0xC) = 0x8B;
    *(unsigned short *)((char *)obj + 0xE) = 3;
    WSetMacAdrs1((char *)obj + 0x10, src);
    base = *(int *volatile *)0x0380FFF4;
    SendMessageToWmDirect((int)((char *)base + 0x14C), obj);
    return 1;
}

/* ---- MLME_IssueBeaconSendIndication (from wl_mlme_ind.c) ---- */
int MLME_IssueBeaconSendIndication(void) {
    int *base;
    int *obj;
    base = *(int *volatile *)0x0380FFF4;
    obj = AllocateHeapBuf((int)((char *)base + 0x14C), 0x10);
    if (obj == 0) {
        SetFatalErr(1);
        return 0;
    }
    *(unsigned short *)((char *)obj + 0xC) = 0x8C;
    *(unsigned short *)((char *)obj + 0xE) = 0;
    base = *(int *volatile *)0x0380FFF4;
    SendMessageToWmDirect((int)((char *)base + 0x14C), obj);
    return 1;
}

/* ---- MLME_IssueBeaconRecvIndication (from wl_mlme_ind.c) ---- */
int MLME_IssueBeaconRecvIndication(unsigned short *src) {
    int *base;
    int *obj;
    unsigned int n;
    unsigned int i;
    unsigned char *p;
    unsigned char *dst;
    base = *(int **)0x0380FFF4;
    obj = AllocateHeapBuf((int)((char *)base + 0x14C),
                      *(unsigned short *)((char *)base + 0x300 + 0x9C) + 0x3E);
    if (obj == 0) {
        SetFatalErr(1);
        return 0;
    }
    *(unsigned short *)((char *)obj + 0xC) = 0x8D;
    base = *(int **)0x0380FFF4;
    *(unsigned short *)((char *)obj + 0xE) = (unsigned short)(
        fn_0238D594(*(unsigned short *)((char *)base + 0x300 + 0x9C) + 1, 2) + 0x16);
    WL_WriteByte((unsigned char *)obj + 0x1F, *(unsigned short *)((char *)src + 0x12) & 0xFF);
    WL_WriteByte((unsigned char *)obj + 0x1E, *(unsigned short *)((char *)src + 0xE) & 0xFF);
    WSetMacAdrs1((char *)obj + 0x2E, (char *)src + 0x1E);
    base = *(int **)0x0380FFF4;
    *(volatile unsigned short *)((char *)obj + 0x16) =
        *(unsigned short *)((char *)base + 0x300 + 0x9C);
    n = *(volatile unsigned short *)((char *)obj + 0x16);
    if (n != 0) {
        base = *(int **)0x0380FFF4;
        if ((*(unsigned short *)((char *)base + 0x300 + 0x9E) & 1) != 0) {
            p = (unsigned char *)(*(int *)((char *)base + 0x398) + 1);
            dst = (unsigned char *)obj + 0x3C;
            i = 0;
            while (i < *(volatile unsigned short *)((char *)obj + 0x16)) {
                WL_WriteByte(dst, WL_ReadByte(p));
                p++;
                dst++;
                i++;
            }
        } else {
            MI_CpuCopy16(*(int *)((char *)base + 0x398), (int)((char *)obj + 0x3C), (int)(n + 1));
        }
    }
    base = *(int *volatile *)0x0380FFF4;
    SendMessageToWmDirect((int)((char *)base + 0x14C), obj);
    return 1;
}

/* ---- InitializeMLME (from wl_mlme_ind.c) ---- */
void InitializeMLME(void) {
    (void)MI_CpuClear16(*(char **)0x0380FFF4 + 0x3BC, 0x20);
}

