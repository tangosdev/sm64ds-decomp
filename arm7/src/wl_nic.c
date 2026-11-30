/* WlNic.c: the device control, parameter, state, alarm, DMA, RND/CRC,
 * tx-check and fatal-error machinery of the wireless driver in one genuine
 * translation unit (86 rows, 0x02394F24..0x02397ED4). Membership and order
 * proven 1:1 against the leak-derived SDK lineage with zero inversions;
 * retail ascending order is reverse genuine source order under mwccarm
 * emission. Member forward declarations are no-prototype so period-authentic
 * arity/type mismatches at byte-proven call sites compile unchanged;
 * remaining reconstruction artifacts are documented in
 * proto_work/WLNIC_MONOLITH_REPORT.md. Bodies byte-exact, no pragmas.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile unsigned short vu16;
typedef volatile unsigned int vu32;

typedef void (*OSAlarmHandler)(void *);

/* NitroSDK alarm (0x2C bytes). */
typedef struct OSAlarm {
    OSAlarmHandler handler;
    void *arg;
    u32 tag;
    u64 fire;
    struct OSAlarm *prev;
    struct OSAlarm *next;
    u64 period;
    u64 start;
} OSAlarm;

#define PARAM_OK 0
#define PARAM_RANGE 5
#define WL_REG(offset) (*(vu16 *)(0x04808000 + (offset)))

/* ---- wl_param.c type environment ---- */
typedef union WlParamFlags {
    u16 raw;
    struct {
        u16 beaconType : 1;
        u16 bcSsidResponse : 1;
        u16 preambleType : 1;
        u16 mainAntenna : 1;
        u16 diversity : 1;
        u16 otherAntenna : 1;
        u16 beaconIndicate : 1;
        u16 nullKeyMode : 1;
        u16 unused : 8;
    } bits;
} WlParamFlags;
typedef struct WlParam {
    void *camTable;
    u16 camTableSize;
    u16 maxSta;
    u16 macAddress[3];
    u16 retryLimit;
    u16 enableChannel;
    u16 mode;
    u16 rate;
    u16 authAlgo;
    u16 wepMode;
    u16 wepKeyId;
    u16 frameLifeTime;
    WlParamFlags flags;
    u16 activeZoneTime;
    u16 errors;
    u32 setMask;
} WlParam;

typedef struct WlWork {
    unsigned char padding_before_param[0x2E0];
    WlParam param;
} WlWork;
#define wlWork (*(WlWork *volatile *)0x0380FFF4)

/* ---- wl_device.c type environment (namespaced) ---- */
/* RF settings read from the wireless flash (WConfigDevice). */
typedef struct WlRf {
    u16 type;            /* flash 0x40 */
    u16 bits;            /* flash 0x41: bits per register write */
    u16 initCount;       /* flash 0x42: registers to initialize */
    u16 rfChannelCount;  /* flash 0x43 */
    u16 bbpChannelCount; /* type 3: read from flash after the register data */
    u16 pad_0A;
    u32 unk_0c;          /* type 2: kept register value with the channel bits cleared */
} WlRf;

/* The driver work area, as far as the device block uses it. */
typedef struct WlWorkDev {
    unsigned char pad_0000[0x302];
    u16 errors;                   /* +0x302 param.errors: bit 6 - no alarm available */
    unsigned char pad_0304[0x316 - 0x304];
    u16 bssFlags;                 /* +0x316 bss: bit 2 - joined */
    unsigned char pad_0318[0x5B0 - 0x318];
    WlRf rf;                      /* +0x5B0 */
    OSAlarm periodicTimeOutAlarm; /* +0x5C0 */
    OSAlarm timeOutAlarm;         /* +0x5EC */
} WlWorkDev;

/* Wireless register initialisation table entry: register offset and value. */
typedef struct WlRegInit {
    u16 offset;
    u16 value;
} WlRegInit;

extern const WlRegInit unk_27D65E4[];
extern const u16 unk_27D6574[];
#define macInitRegs unk_27D65E4
#define macTxRxRegAdrs unk_27D6574

/* ---- wl_timer.c type environment (namespaced) ---- */
typedef struct WlWorkTmr {
    unsigned char pad_0000[0x1C0];
    u16 rxBufCount;                     /* +0x1C0 buffered RX frames (heap bufMan[9].count) */
    unsigned char pad_01C2[0x300 - 0x1C2];
    struct {
        unsigned char pad_000[0xA4];
        u32 intervalCount;              /* bss +0xA4: intervals since the BSS started */
        unsigned char pad_0A8[4];
        u16 fatalErr;                   /* bss +0xAC: pending fatal error bits */
    } bss;
    unsigned char pad_03B0[0x5C0 - 0x3B0];
    OSAlarm periodicTimeOutAlarm;       /* +0x5C0 */
} WlWorkTmr;

/* ---- wl_timeout.c type environment (namespaced) ---- */
typedef struct WlWorkTO {
    unsigned char pad_0000[0x5EC];
    OSAlarm timeOutAlarm;
} WlWorkTO;

/* ---- wl_random.c type environment ---- */
typedef struct {
    char pad[0x500];
    struct {
        char pad2[0xA8];
        unsigned short a, b, c;
    } sub;
} RndS;

/* ---- data externs ---- */
extern unsigned short tbl_27D6554[];     /* crc16 nibble table */
extern u16 unk_27D663C[];                /* RateElement2Bit: bit of each rate, 0xFF none */
extern unsigned char *off_380FFF4;       /* driver work area pointer at 0x0380FFF4 */
extern char *unk_380FFF4;                /* the same pointer, byte type */
extern int *dat_0380FFF4;                /* the same pointer (wl_wait_loop_waitus spelling) */
extern int word_380FFF4;                 /* the same pointer, scalar spelling */
extern unsigned short half_4808004;      /* W_MODE_RST MMIO as data */

/* wl_util.c static inline helper (byte-proven shape; inlines at its one use). */
extern int fn_023830B4(int value, void *dst, int len); /* MIi_CpuClear32 */
static inline int MI_CpuClear32(void *dst, int len) {
    vu32 zero = 0;
    return fn_023830B4(zero, dst, len);
}

/* ---- unified no-prototype extern block: non-member callees ----
 * No-prototype spellings are compile shims, codegen-neutral for the
 * byte-proven call shapes (RxCtrl proof pattern); they also absorb the
 * fn_0238219C (OS_CancelAlarm) arity conflict: wl_mac_memory's ClearTimeOut
 * calls it with 2 args, wl_timer's ClearPeriodicTimeOut with 1. */
extern void fn_0238219C();  /* OS_CancelAlarm */
extern int fn_0238222C(int *, int, int, unsigned long long, int, int);  /* OS_SetPeriodicAlarm: production shape load-bearing */
extern int fn_023822A8(OSAlarm *alarm, u64 tick, OSAlarmHandler handler, void *arg);  /* OS_SetAlarm: u64 prototype load-bearing */
extern unsigned long long fn_02381EB0(void);  /* OS_GetTick */
extern int fn_0238244C();  /* OS_CreateAlarm */
extern int fn_0238245C();  /* OS_IsAlarmAvailable */
extern int fn_02380884();  /* OS_DisableIrqMask */
extern void fn_023808C0();  /* OS_EnableIrqMask */
extern unsigned long long fn_0238D38C();  /* 64-bit division runtime */
extern int fn_0238D594();  /* _s32_div_f runtime */
extern int fn_0238D7A0();  /* _u32_div runtime */
extern void fn_02382C80();  /* MIi_CpuClear16 */
extern void fn_02382C98();  /* MIi_CpuCopy16 */
extern void fn_0239477C();  /* AddTask */
extern void *fn_02394E7C();  /* AllocateHeapBuf */
extern void fn_023949DC();  /* ReleaseAllWlHeapBuf */
extern void fn_0239AE84();  /* SendMessageToWmDirect */
extern int fn_0239A37C();  /* InitCAM */
extern int fn_023969F4();  /* extern spelling of member WSetStaState (same runtime via syms.txt): load-bearing for WStart's result-passing nest */
extern void fn_0239A98C();  /* CAM_SetStaState */
extern int fn_0239E06C();  /* InitTxCtrl */
extern void fn_0239E8C8();  /* MakePsPollFrame */
extern void fn_0239F228();  /* MakeBeaconFrame */
extern void fn_0239F664();  /* StopBeaconFrame */
extern void fn_0239F690();  /* StartBeaconFrame */
extern void fn_0239F890();  /* DeleteAllTxFrames */
extern void fn_0239F9AC();  /* DeleteTxFrames helper */
extern void fn_023A05A4();  /* CopyTxFrmToMacBuf */
extern void fn_023A0A94();  /* InitRxCtrl */
extern int fn_023A40A4();  /* InitApList */
extern int fn_023A4340();  /* FLASH_Read */

/* Linker-name bridges: the tx_check/fatal bodies textually use the genuine
 * callee names; the enrolled symbols carry fn_ storage names. Byte-neutral. */
#define CopyTxFrmToMacBuf fn_023A05A4
#define MakeBeaconFrame fn_0239F228
#define MakePsPollFrame fn_0239E8C8
#define OS_DisableIrqMask fn_02380884
#define OS_EnableIrqMask fn_023808C0
#define AddTask fn_0239477C
#define AllocateHeapBuf fn_02394E7C
#define SendMessageToWmDirect fn_0239AE84

/* forward declarations of the members: no-prototype spellings
 * (compile shims, codegen-neutral) */

void InitializeParam();
u32 WSetMacAdrs();
u32 WSetRetryLimit(u16 value);
u32 WSetEnableChannel();
u32 WSetMode(u16 value);
u32 WSetRate();
u32 WSetWepMode();
u32 WSetWepKeyId();
u32 WSetWepKey();
u32 WSetBeaconType();
u32 WSetBcSsidResponse();
u32 WSetBeaconLostThreshold();
u32 WSetActiveZoneTime(u16 a1, u32 a2);
u32 WSetSsidMask();
u32 WSetPreambleType();
u32 WSetAuthAlgo();
u32 WSetCCA_ED();
u32 WSetMainAntenna();
u32 WSetDiversity();
u32 WSetBeaconSendRecvIndicate();
u32 WSetBssid();
u32 WSetSsid();
u32 WSetBeaconPeriod(u16 a1);
u32 WSetDTIMPeriod(u16 a1);
void WSetDefaultParameters();
int WSetChannel();
int WSetRateSet();
void WSetTxTimeStampOffset();
int WSetPowerMgtMode();
int WSetPowerState();
int WSetForcePowerState(unsigned short value);
void WShutdown();
void WWakeUp();
int WSetFrameLifeTime();
void WDisableTmpttPowerSave();
unsigned int WEnableTmpttPowerSave();
int WInitGameInfo();
int WSetGameInfo();
unsigned short WSetAids(unsigned short a1);
void WClearAids();
void WSetStaState();
unsigned short * WSetMacAdrs1();
unsigned short * WSetMacAdrs2();
unsigned short * WSetMacAdrs3();
int WInitCounter();
int WUpdateCounter();
u32 WCheckSSID();
void WElement2RateSet();
int WCalcManRate();
int WStart();
void WStop();
u32 BBP_Read();
int BBP_Write();
int RF_Write();
u32 CalcBbpCRC();
void WConfigDevice();
int InitMac();
int InitBaseBand();
int InitRF();
int InitializeAlarm();
void TimeoutDummy();
int WWait();
int WWaitus();
int SetupPeriodicTimeOut();
void ClearPeriodicTimeOut();
void WIntervalTimer();
void SetupTimeOut();
void SetupUsTimeOut();
void ClearTimeOut();
void DMA_Read();
void DMA_WriteCore();
void DMA_Write();
void DMA_WriteHeaderData();
void DMA_WepWriteHeaderData();
void WL_WriteByte();
unsigned int WL_ReadByte();
void RND_init();
unsigned short RND_seed(unsigned short value);
int RND_rand();
unsigned short calc_NextCRC();
int WCheckTxBufIdBeforeFrame();
void WaitMacStop();
int RestoreTxFrame();
int WCheckTxBuf();
void SetFatalErr();
void SendFatalErrMsgTask();

void InitializeParam(void *camTable, u32 camTableSize) {
    unsigned char *base = *(unsigned char **)0x0380FFF4;
    int saved = *(int *)(base + 0x398);
    {
        volatile unsigned short zero = 0;
        fn_02382C80(zero, base + 0x2E0, 0x28);
    }
    {
        volatile unsigned short zero = 0;
        fn_02382C80(zero, *(unsigned char **)0x0380FFF4 + 0x308, 0xB4);
    }
    *(void **)(*(unsigned char **)0x0380FFF4 + 0x2E0) = camTable;
    {
        unsigned short half = camTableSize;
        *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x2E4) = half;
        *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x2E6) = half;
    }
    base = *(unsigned char **)0x0380FFF4;
    *(int *)(base + 0x398) = saved;
}

u32 WSetMacAdrs(const u16 *src) {
    if (*src & 1)
        return 5;
    WSetMacAdrs1(*(unsigned char **)0x0380FFF4 + 0x2E8, src);
    WSetMacAdrs1((void *)0x04808018, src);
    *(unsigned int *)(*(unsigned char **)0x0380FFF4 + 0x304) |= 2;
    return 0;
}

u32 WSetRetryLimit(u16 value) {
    if (value > 0xFF)
        return 5;
    *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x2EE) = value;
    *(unsigned short *)0x0480802C = value;
    return 0;
}

u32 WSetEnableChannel(u32 value) {
    if ((value & 0x7FFE) == 0)
        return 5;
    *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x2F0) = value;
    *(unsigned int *)(*(unsigned char **)0x0380FFF4 + 0x304) |= 4;
    return 0;
}

u32 WSetMode(u16 value) {
    unsigned short bit;
    int shifted;
    if (value > 3)
        return 5;
    *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x2F2) = value;
    *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x314) = value;
    *(unsigned short *)0x04808006 = (*(unsigned short *)0x04808006 & 0xFFF8) | value;
    bit = *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x316);
    shifted = bit << 31;
    WSetPowerMgtMode((unsigned int)shifted >> 31);
    *(unsigned int *)(*(unsigned char **)0x0380FFF4 + 0x304) |= 8;
    return 0;
}

u32 WSetRate(u32 value) {
    if (value > 2)
        return 5;
    *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x2F4) = value;
    WSetTxTimeStampOffset();
    return 0;
}

u32 WSetWepMode(u32 value) {
    unsigned char *base;
    unsigned short *reg;
    if (value > 3)
        return 5;
    *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x2F8) = value;
    if (value == 0) {
        reg = (unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x378);
        *reg &= ~0x10;
        reg = (unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x386);
        *reg &= ~0x4000;
    } else {
        reg = (unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x378);
        *reg |= 0x10;
        reg = (unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x386);
        *reg |= 0x4000;
    }
    base = *(unsigned char **)0x0380FFF4;
    if (*(unsigned short *)(base + 0x310) == 64 && *(unsigned short *)(base + 0x2F2) == 1) {
        unsigned short mirrored = *(unsigned short *)(base + 0x378);
        *(unsigned short *)(*(unsigned int *)(base + 0x464) + 0x2E) = mirrored;
    }
    if (value == 0)
        value = 1;
    *(unsigned short *)0x04808006 =
        (*(unsigned short *)0x04808006 & 0xFFC7) | (value << 3);
    return 0;
}

u32 WSetWepKeyId(u32 value) {
    if (value > 3)
        return 5;
    *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x2FA) = value;
    return 0;
}

u32 WSetWepKey(const unsigned char *src) {
    DMA_Write((void *)0x04805F80, src, 20);
    DMA_Write((void *)0x04805FA0, src + 20, 20);
    DMA_Write((void *)0x04805FC0, src + 40, 20);
    DMA_Write((void *)0x04805FE0, src + 60, 20);
    return 0;
}

u32 WSetBeaconType(u32 value) {
    unsigned char *base;
    unsigned short *reg;
    if (value > 1)
        return 5;
    base = *(unsigned char **)0x0380FFF4;
    reg = (unsigned short *)(base + 0x2FE);
    *reg = (*reg & ~1) | (value & 1);
    return 0;
}

u32 WSetBcSsidResponse(u32 value) {
    unsigned char *base;
    unsigned short *reg;
    if (value > 1)
        return 5;
    base = *(unsigned char **)0x0380FFF4;
    reg = (unsigned short *)(base + 0x2FE);
    *reg = (*reg & ~2) | ((value & 1) << 1);
    return 0;
}

u32 WSetBeaconLostThreshold(u32 a1) {
    if (a1 > 0xFF)
        return 5;
    *(unsigned short *)(*(unsigned char *volatile *)0x0380FFF4 + 0x300 + 0x7C) = 0;
    *(unsigned short *)(*(unsigned char *volatile *)0x0380FFF4 + 0x300 + 0x7A) = (unsigned short)a1;
    return 0;
}

u32 WSetActiveZoneTime(u16 a1, u32 a2) {
    int *base;
    int inner;
    int mid;
    unsigned short idx;
    int slot;
    unsigned short flag;
    unsigned int bit;

    if (a1 < 0xA)
        return 5;
    base = *(int **)0x0380FFF4;
    *(unsigned short *)((char *)base + 0x300) = a1;
    if (a2 != 0)
        *(unsigned short *)0x04808134 = a1;
    base = *(int **)0x0380FFF4;
    if (*(unsigned short *)((char *)base + 0x45C) != 0) {
        inner = *(int *)((char *)base + 0x464);
        mid = inner + 0x24;
        idx = *(unsigned short *)((char *)base + 0x392);
        slot = mid + idx + 6;
        flag = *(unsigned short *)((char *)base + 0x316);
        bit = (unsigned int)((int)flag << 31) >> 31;
        if (bit == 1) {
            WL_WriteByte(slot, a1 & 0xFF);
            WL_WriteByte(slot + 1, ((int)a1 >> 8) & 0xFF);
        } else {
            WL_WriteByte(slot, 0xFF);
            WL_WriteByte(slot + 1, 0xFF);
        }
    }
    return 0;
}

u32 WSetSsidMask(const u16 *src) {
    unsigned int i;
    unsigned short *dst = (unsigned short *)(word_380FFF4 + 828);
    for (i = 0; i < 16; i++)
        *dst++ = *src++;
    return 0;
}

u32 WSetPreambleType(u32 a1) {
    int *base;
    unsigned short *slot;
    unsigned int cur;
    unsigned char *blk;

    if (a1 > 1)
        return 5;
    base = *(int **)0x0380FFF4;
    slot = (unsigned short *)((char *)base + 0x2FE);
    cur = *slot;
    cur &= ~4u;
    *slot = cur | ((a1 & 1) << 2);
    if (a1 == 0) {
        slot = (unsigned short *)((char *)*(int **)0x0380FFF4 + 0x378);
        *slot &= ~0x20u;
    } else {
        slot = (unsigned short *)((char *)*(int **)0x0380FFF4 + 0x378);
        *slot |= 0x20;
    }
    base = *(int **)0x0380FFF4;
    blk = (unsigned char *)base + 0x300;
    if (*(unsigned short *)(blk + 0x10) == 0x40 &&
        *(unsigned short *)((char *)base + 0x2F2) == 1) {
        *(unsigned short *)(*(int *)((char *)base + 0x464) + 0x2E) =
            *(unsigned short *)(blk + 0x78);
    }
    if (a1 == 0)
        *(unsigned short *)0x048080BC &= ~6u;
    else
        *(unsigned short *)0x048080BC |= 6;
    WSetTxTimeStampOffset();
    return 0;
}

u32 WSetAuthAlgo(u32 a1) {
    int *base;
    int result;
    if (a1 > 1) {
        result = 5;
    } else {
        base = *(int **)0x0380FFF4;
        *(unsigned short *)((char *)base + 0x200 + 0xF6) = (unsigned short)a1;
        result = 0;
    }
    return result;
}

u32 WSetCCA_ED(u32 a1, u32 a2) {
    if (a1 > 3)
        return 5;
    if (a2 > 0x3F)
        return 5;
    BBP_Write(0x13, (int)a1);
    BBP_Write(0x35, (int)a2);
    return 0;
}

u32 WSetMainAntenna(u32 antenna) {
    if (antenna > 1) {
        return PARAM_RANGE;
    }
    {
        WlWork *w = wlWork;
        w->param.flags.bits.mainAntenna = (u16)antenna;
    }
    {
        WlWork *w = wlWork;
        WL_REG(0x290) = w->param.flags.bits.otherAntenna ^ w->param.flags.bits.mainAntenna;
    }
    return PARAM_OK;
}

u32 WSetDiversity(u32 enable, u32 otherAntenna) {
    if (enable > 1 || otherAntenna > 1) {
        return PARAM_RANGE;
    }
    switch (enable) {
    case 0: {
        WlWork *w = wlWork;
        w->param.flags.bits.otherAntenna = (u16)otherAntenna;
    } break;
    case 1: {
        WlWork *w = wlWork;
        if (w->param.mode != 1) {
            return 11;
        }
        w->param.flags.bits.otherAntenna = 0;
    } break;
    }
    {
        WlWork *w = wlWork;
        w->param.flags.bits.diversity = (u16)enable;
    }
    {
        WlWork *w = wlWork;
        WL_REG(0x290) = w->param.flags.bits.otherAntenna ^ w->param.flags.bits.mainAntenna;
    }
    return PARAM_OK;
}

u32 WSetBeaconSendRecvIndicate(u32 a1) {
    int *base;
    unsigned short *hp;
    unsigned int bit;
    unsigned int w;
    if (a1 > 1)
        return 5;
    base = *(int **)0x0380FFF4;
    hp = (unsigned short *)((char *)base + 0x2FE);
    w = *hp;
    w &= ~0x40u;
    bit = (unsigned short)a1;
    bit &= 1;
    *hp = w | (bit << 6);
    return 0;
}

u32 WSetBssid(const u16 *arg) {
    int *base;
    unsigned int v;
    base = *(int **)0x0380FFF4;
    WSetMacAdrs1((unsigned short *)((char *)base + 0x360), (unsigned short *)arg);
    WSetMacAdrs1((unsigned short *)0x04808020, (unsigned short *)arg);
    if ((*arg & 1) != 0) {
        v = *(volatile unsigned short *)0x048080D0;
        v &= ~0x400u;
        *(volatile unsigned short *)0x048080D0 = v;
    } else {
        v = *(volatile unsigned short *)0x048080D0;
        v |= 0x400u;
        *(volatile unsigned short *)0x048080D0 = v;
    }
    return 0;
}

u32 WSetSsid(u32 a1, u32 src) {
    int flag;
    int *base;
    unsigned int i;
    int *pp;
    unsigned int zero;
    unsigned int dest;
    unsigned int n;

    flag = 0;
    if (a1 > 0x20)
        return 5;
    base = *(int **)0x0380FFF4;
    if (*(unsigned short *)((char *)base + 0x310) == 0x40 &&
        *(unsigned short *)((char *)base + 0x2F2) == 1) {
        if (*(unsigned short *)((char *)base + 0x31A) != a1)
            return 6;
        if (*(unsigned short *)((char *)base + 0x38E) != 0)
            flag = 1;
    }
    i = 0;
    while (i < a1) {
        WL_WriteByte(*(int *)0x0380FFF4 + 0x31C + i, WL_ReadByte(src));
        src += 1;
        i++;
    }
    zero = 0;
    while (i < 0x20) {
        WL_WriteByte(*(int *)0x0380FFF4 + 0x31C + i, zero);
        i++;
    }
    pp = (int *)0x0380FFF4;
    *(unsigned short *)((char *)*pp + 0x300 + 0x1A) = a1;
    if (flag != 0) {
        base = (int *)*pp;
        dest = *(unsigned int *)((char *)base + 0x464) + 0x26 +
               *(unsigned short *)((char *)base + 0x38E);
        n = 0;
        while (n < a1) {
            WL_WriteByte(dest + n, WL_ReadByte(*pp + 0x31C + n));
            n++;
        }
    }
    return 0;
}

u32 WSetBeaconPeriod(u16 a1) {
    int *base;
    if (a1 < 0xA || a1 > 0x3E8)
        return 5;
    base = *(int *volatile *)0x0380FFF4;
    *(unsigned short *)((char *)base + 0x300 + 0x6A) = a1;
    *(volatile unsigned short *)0x0480808C = a1;
    base = *(int *volatile *)0x0380FFF4;
    WSetFrameLifeTime(*(unsigned short *)((char *)base + 0x200 + 0xFC));
    return 0;
}

u32 WSetDTIMPeriod(u16 a1) {
    int *base;
    if (a1 < 1 || a1 > 0xFF)
        return 5;
    base = *(int **)0x0380FFF4;
    *(unsigned short *)((char *)base + 0x300 + 0x70) = a1;
    *(volatile unsigned short *)0x0480808E = a1;
    return 0;
}

void WSetDefaultParameters(void) {
    unsigned short buf[6];
    unsigned int masked;
    volatile unsigned short *reg;
    int *base;
    unsigned short *hp;
    int zero;
    fn_023A4340(0x36, 6, &buf[1]);
    fn_023A4340(0x3C, 2, &buf[0]);
    WSetMacAdrs(&buf[1]);
    WSetRetryLimit(7);
    masked = buf[0] & 0x7FFE;
    masked = (unsigned short)masked;
    WSetEnableChannel((int)masked);
    WSetMode(2);
    WSetRate(0);
    WSetWepMode(0);
    WSetWepKeyId(0);
    WSetWepKey((unsigned char *)0x027D6594);
    WSetBeaconPeriod(0x1F4);
    WSetBeaconType(0);
    WSetBcSsidResponse(0);
    WSetBeaconLostThreshold(0x10);
    WSetActiveZoneTime(0xFFFF, 0);
    WSetSsidMask((unsigned short *)0x027D6534);
    WSetPreambleType(1);
    WSetAuthAlgo(0);
    WSetChannel(0xA, 0);
    WSetRateSet((unsigned short *)0x027D64F0);
    WSetCCA_ED(0, 0x1F);
    WSetFrameLifeTime(5);
    zero = 0;
    WSetDiversity(zero, zero);
    WSetMainAntenna(0);
    WSetBeaconSendRecvIndicate(0);
    reg = (volatile unsigned short *)0x04808044;
    RND_init((int)(*reg + (*reg << 8)), *reg);
    base = *(int **)0x0380FFF4;
    hp = (unsigned short *)((char *)base + 0x316);
    *hp = (unsigned short)(*hp | 8);
}

int WSetChannel(unsigned int arg1, unsigned int arg2) {
    char *base;
    char *hi;
    unsigned int tmp;
    unsigned int tmp2;
    unsigned int idx;
    unsigned int scaled;
    unsigned int flags;
    unsigned int n;
    unsigned int i;

    base = *(char **)0x0380FFF4;
    if (((1u << arg1) & *(unsigned short *)(base + 0x200 + 0xF0)) == 0)
        return 5;
    *(unsigned short *)(base + 0x300 + 0x76) = (unsigned short)arg1;
    hi = *(char **)0x0380FFF4;
    hi = hi + 0x500;
    switch (*(unsigned short *)(hi + 0xB0)) {
    case 0:
        break;
    case 1:
        break;
    case 2:
    case 5:
        tmp = 0;
        idx = arg1 - 1;
        scaled = idx * 6;
        fn_023A4340(scaled + 0xF2, 3, &tmp);
        RF_Write(tmp);
        fn_023A4340(scaled + 0xF5, 3, &tmp);
        RF_Write(tmp);
        if (arg2 != 0)
            WWaitus(0x5DC);
        tmp = 0;
        flags = *(unsigned int *)(*(char **)0x0380FFF4 + 0x5BC);
        if ((flags & 0x10000) != 0) {
            if ((flags & 0x8000) == 0) {
                fn_023A4340(idx + 0x154, 1, &tmp);
                tmp = *(unsigned int *)(*(char **)0x0380FFF4 + 0x5BC) | ((tmp & 0x1F) << 10);
                RF_Write(tmp);
            }
        } else {
            fn_023A4340(idx + 0x146, 1, &tmp);
            BBP_Write(0x1E, tmp);
        }
        break;
    case 3:
        n = *(unsigned short *)(hi + 0xB4) + 0xCF;
        i = 0;
        while (i < *(unsigned short *)(*(char **)0x0380FFF4 + 0x500 + 0xB8)) {
            tmp = 0;
            tmp2 = 0;
            fn_023A4340(n, 1, &tmp2);
            fn_023A4340(n + arg1, 1, &tmp);
            BBP_Write(tmp2, tmp);
            n = n + 0xF;
            i = i + 1;
        }
        i = 0;
        while (i < *(unsigned short *)(*(char **)0x0380FFF4 + 0x500 + 0xB6)) {
            tmp = 0;
            fn_023A4340(n, 1, &tmp);
            tmp <<= 8;
            fn_023A4340(n + arg1, 1, &tmp);
            tmp |= 0x50000;
            RF_Write(tmp);
            n = n + 0xF;
            i = i + 1;
        }
        if (arg2 != 0)
            WWaitus(0x5DC);
        break;
    case 4:
        break;
    default:
        break;
    }
    return 0;
}

int WSetRateSet(unsigned short *arg) {
    char **pp;
    volatile unsigned short *src;

    src = arg;
    pp = (char **)0x0380FFF4;
    *(unsigned short *)(*pp + 0x300 + 0x5C) = src[0];
    *(unsigned short *)(*pp + 0x300 + 0x5E) = (unsigned short)(src[1] | src[0]);
    WSetTxTimeStampOffset();
    return 0;
}

void WSetTxTimeStampOffset(void) {
    unsigned int value;

    value = 0xE2E2;
    fn_023A4340(0x58, 2, &value);
    value = value + 0x202;
    if (WCalcManRate() == 0x14) {
        unsigned int delta = 0x6161;
        value = value - delta;
        if ((*(unsigned short *)0x048080BC & 2) != 0) {
            unsigned int delta2 = 0x6060;
            value = value - delta2;
        }
    }
    *(unsigned short *)0x04808140 = (unsigned short)value;
}

int WSetPowerMgtMode(unsigned int arg) {
    char **pp;
    char *base;
    unsigned short *slot;
    unsigned short *reg;
    unsigned int bit;

    pp = (char **)0x0380FFF4;
    base = *pp;
    slot = (unsigned short *)(base + 0x316);
    bit = (unsigned int)(arg << 16);
    bit >>= 16;
    *slot = (unsigned short)((*slot & ~1u) | (bit & 1));
    if (arg != 0 && *(unsigned short *)(*pp + 0x200 + 0xF2) != 1) {
        reg = (unsigned short *)0x04808006;
        *reg = (unsigned short)(*reg | 0x40);
    } else {
        reg = (unsigned short *)0x04808006;
        *reg = (unsigned short)(*reg & ~0x40);
        fn_023979B0(*(unsigned short *)(*(char **)0x0380FFF4 + 0x300), 0);
    }
    return 0;
}

int WSetPowerState(unsigned int arg) {
    unsigned short *slot;
    unsigned int bit;

    slot = (unsigned short *)(*(char **)0x0380FFF4 + 0x316);
    bit = (unsigned int)(arg << 15);
    bit >>= 16;
    *slot = (unsigned short)((*slot & ~2u) | ((bit & 1) << 1));
    *(unsigned short *)0x0480803C = (unsigned short)arg;
    return 0;
}

int WSetForcePowerState(unsigned short value) {
    *(unsigned short *)0x04808040 = value;
    return 0;
}

void WShutdown(void) {
    unsigned int mode;
    unsigned int value;

    mode = *(unsigned short *)(*(char **)0x0380FFF4 + 0x500 + 0xB0);
    switch (mode) {
    case 2:
        RF_Write(0xC008);
        break;
    case 3:
        break;
    }
    value = BBP_Read(0x1E) | 0x3F;
    BBP_Write(0x1E, value);
    *(unsigned short *)0x04808168 = 0x800D;
    *(unsigned short *)0x04808036 = 1;
}

void WWakeUp(void) {
    unsigned int mode;
    unsigned int value;

    *(unsigned short *)0x04808036 = 0;
    WWait(8);
    *(unsigned short *)0x04808168 = 0;
    mode = *(unsigned short *)(*(char **)0x0380FFF4 + 0x500 + 0xB0);
    switch (mode) {
    case 2:
        value = BBP_Read(1);
        BBP_Write(1, value & 0x7F);
        BBP_Write(1, value);
        WWait(0x28);
        InitRF();
        break;
    case 3:
        InitRF();
        break;
    }
}

int WSetFrameLifeTime(unsigned int arg) {
    char *base;
    unsigned int quot;

    if (arg == 0xFFFF) {
        char **pp = (char **)0x0380FFF4;
        *(unsigned short *)(*pp + 0x200 + 0xFC) = 0xFF;
        *(unsigned short *)(*pp + 0x300 + 0x88) = 0xFFFF;
    } else {
        base = *(char **)0x0380FFF4;
        quot = (arg * *(unsigned short *)(base + 0x300 + 0x6A)) / 100;
        if (quot > 0x10000)
            return 5;
        *(unsigned short *)(base + 0x200 + 0xFC) = (unsigned short)arg;
        *(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0x88) = (unsigned short)quot;
    }
    return 0;
}

void WDisableTmpttPowerSave(void) {
    char **pp;
    unsigned short *reg;

    pp = (char **)0x0380FFF4;
    *(unsigned short *)(*pp + 0x300 + 0xA2) = 1;
    if (*(unsigned short *)(*pp + 0x400 + 0x20) != 0)
        return;
    reg = (unsigned short *)0x04808038;
    *reg = (unsigned short)(*reg & ~2);
    *(unsigned short *)0x04808048 = 0;
}

unsigned int WEnableTmpttPowerSave(void) {
    unsigned short *reg;
    unsigned int value;

    *(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0xA2) = 0;
    reg = (unsigned short *)0x04808038;
    value = *reg | 2;
    *reg = (unsigned short)value;
    return value;
}

int WInitGameInfo(unsigned int count, unsigned char *src) {
    if (count > 0x80)
        return 4;
    fn_02382C98(src, *(unsigned int *)(*(char **)0x0380FFF4 + 0x398), count + 1);
    *(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0x9C) = (unsigned short)count;
    return 0;
}

int WSetGameInfo(unsigned int count, unsigned char *src) {
    char *base;
    unsigned int cursor;
    unsigned int i;

    if (count > 0x80)
        return 4;
    if (count != 0) {
        base = *(char **)0x0380FFF4;
        if ((*(unsigned short *)(base + 0x300 + 0x9E) & 1) != 0) {
            cursor = *(unsigned int *)(base + 0x398);
            WL_WriteByte(cursor, 0xFF);
            cursor = cursor + 1;
            i = 0;
            while (i < count) {
                WL_WriteByte(cursor, WL_ReadByte((unsigned int)src));
                cursor = cursor + 1;
                src = src + 1;
                i = i + 1;
            }
        } else {
            fn_02382C98(src, *(unsigned int *)(base + 0x398), count + 1);
        }
    }
    {
        char **pp = (char **)0x0380FFF4;
        *(unsigned short *)(*pp + 0x300 + 0x9C) = (unsigned short)count;
        *(unsigned short *)(*pp + 0x300 + 0xA0) = 1;
    }
    return 0;
}

unsigned short WSetAids(unsigned short a1) {
    unsigned char * volatile *pp = &off_380FFF4;
    unsigned int bit;
    *(unsigned short *)(*pp + 0x300 + 0x66) = a1;
    bit = 1 << a1;
    *(unsigned short *)(*pp + 0x400 + 0x86) = bit;
    *(volatile unsigned short *)0x480802A = a1;
    *(volatile unsigned short *)0x4808028 = a1;
    return a1;
}

void WClearAids(void) {
    unsigned int zero = 0;
    unsigned char *b = off_380FFF4 + 0x300;
    volatile unsigned short *p8214 = (volatile unsigned short *)0x4808214;
    volatile unsigned short *p819C = (volatile unsigned short *)0x480819C;
    *(unsigned short *)(b + 0x66) = zero;
    *(unsigned short *)(off_380FFF4 + 0x400 + 0x86) = zero;
    do {
        while (*p819C & 1)
            ;
    } while (*p8214 == 6 || *p8214 == 5);
    *(volatile unsigned short *)0x4808028 = zero;
    *(volatile unsigned short *)0x480802A = zero;
    if (*(unsigned short *)(off_380FFF4 + 0x300 + 0x84) != 0) {
        unsigned short v;
        fn_0239F9AC();
        v = *(unsigned short *)(off_380FFF4 + 0x300 + 0x84);
        fn_0239A98C(v, 32);
        *(unsigned short *)(off_380FFF4 + 0x300 + 0x84) = 0;
    }
}

void WSetStaState(int a1) {
    unsigned short cur = *(unsigned short *)(off_380FFF4 + 0x300 + 0x10);
    if (cur == a1)
        return;
    if (cur == 64)
        ClearTimeOut();
    switch (a1) {
    case 0:
        WShutdown();
        break;
    case 16:
        WStop();
        WWakeUp();
        break;
    case 64:
        if (*(unsigned short *)(off_380FFF4 + 0x300 + 0x14) == 2)
            WEnableTmpttPowerSave();
        SetupPeriodicTimeOut(100, (int)WIntervalTimer);
    }
    *(unsigned short *)(off_380FFF4 + 0x300 + 0x10) = a1;
}

unsigned short *WSetMacAdrs1(unsigned short *result, unsigned short *a2) {
    result[0] = a2[0];
    result[1] = a2[1];
    result[2] = a2[2];
    return result;
}

unsigned short *WSetMacAdrs2(unsigned short *result, unsigned short *a2, unsigned short *a3) {
    result[0] = a2[0];
    result[1] = a2[1];
    result[2] = a2[2];
    result[3] = a3[0];
    result[4] = a3[1];
    result[5] = a3[2];
    return result;
}

unsigned short *WSetMacAdrs3(unsigned short *result, unsigned short *a2, unsigned short *a3, unsigned short *a4) {
    result[0] = a2[0];
    result[1] = a2[1];
    result[2] = a2[2];
    result[3] = a3[0];
    result[4] = a3[1];
    result[5] = a3[2];
    result[6] = a4[0];
    result[7] = a4[1];
    result[8] = a4[2];
    return result;
}

int WInitCounter(void) {
    WUpdateCounter();
    return MI_CpuClear32((char *)unk_380FFF4 + 0x4F4, 0xB4);
}

int WUpdateCounter(void) {
    int *counter = (int *)(*(int *)0x0380FFF4 + 0x4F4);
    u32 value;

    value = *(u16 *)0x48081B0;
    counter[20] += (u16)(value & 0xFF);
    value = *(u16 *)0x48081B2;
    counter[19] += (value << 8) >> 16;
    counter[23] += (u16)(value & 0xFF);
    value = *(u16 *)0x48081B4;
    counter[22] += (value << 8) >> 16;
    counter[21] += (u16)(value & 0xFF);
    value = *(u16 *)0x48081B6;
    counter[24] += (value << 8) >> 16;
    counter[14] += (u16)(value & 0xFF);
    value = *(u16 *)0x48081B8;
    value &= 0xFF;
    counter[18] += (u16)value;
    value = *(u16 *)0x48081BA;
    value &= 0xFF;
    counter[8] += (u16)value;
    value = *(u16 *)0x48081BC;
    counter[12] += (value << 8) >> 16;
    counter[17] += (u16)(value & 0xFF);
    value = *(u16 *)0x48081BE;
    counter[15] += (u16)(value & 0xFF);
    counter[16] += (value << 8) >> 16;
    value = *(u16 *)0x48081C0;
    value &= 0xFF;
    counter[3] += (u16)value;
    value = *(u16 *)0x48081D0;
    counter[30] += (value << 8) >> 16;
    value = *(u16 *)0x48081D2;
    counter[31] += (u16)(value & 0xFF);
    counter[32] += (value << 8) >> 16;
    value = *(u16 *)0x48081D4;
    counter[33] += (u16)(value & 0xFF);
    counter[34] += (value << 8) >> 16;
    value = *(u16 *)0x48081D6;
    counter[35] += (u16)(value & 0xFF);
    counter[36] += (value << 8) >> 16;
    value = *(u16 *)0x48081D8;
    counter[37] += (u16)(value & 0xFF);
    counter[38] += (value << 8) >> 16;
    value = *(u16 *)0x48081DA;
    counter[39] += (u16)(value & 0xFF);
    counter[40] += (value << 8) >> 16;
    value = *(u16 *)0x48081DC;
    counter[41] += (u16)(value & 0xFF);
    counter[42] += (value << 8) >> 16;
    value = *(u16 *)0x48081DE;
    counter[43] += (u16)(value & 0xFF);
    {
        int *slot = &counter[44];
        int r = *slot + ((value << 8) >> 16);
        *slot = r;
        return r;
    }
}

u32 WCheckSSID(u32 length, unsigned char *ssid) {
    unsigned char *volatile *pp;
    unsigned char *base;
    u16 ownLength;
    unsigned char *own;
    unsigned char *mask;
    u32 i;

    if (length > 0x20)
        return 0;
    pp = &off_380FFF4;
    base = *pp;
    ownLength = *(u16 *)(base + 0x31A);
    if (ownLength == 0)
        return 1;
    if (length != ownLength)
        return 0;
    own = base + 796;
    mask = base + 828;
    for (i = 0; i < length; i++) {
        u32 maskByte = WL_ReadByte(mask);
        u32 byte;
        u32 ownByte;
        mask++;
        byte = WL_ReadByte(ssid);
        ssid++;
        ownByte = WL_ReadByte(own);
        own++;
        if ((byte | maskByte) != (ownByte | maskByte))
            return 0;
    }
    return 1;
}

void WElement2RateSet(unsigned char *element, u16 *rateSet) {
    u32 i;
    u32 count;
    unsigned char *rates;
    u16 *table;

    rateSet[0] = 0;
    rateSet[1] = 0;
    count = WL_ReadByte(element + 1);
    i = 0;
    table = unk_27D663C;
    rates = element + 2;
    for (; i < count; i++) {
        u32 rate = WL_ReadByte(rates + i);
        u32 index = (rate & 0x7F) - 1;
        u32 bit;
        if (index < 0x78 && (bit = table[index]) != 0xFF) {
            *(rateSet + 1) |= 1u << bit;
            if (rate & 0x80)
                rateSet[0] |= 1u << bit;
        } else {
            *(rateSet + 1) |= 0x8000;
            if (rate & 0x80)
                rateSet[0] |= 0x8000;
        }
    }
}

int WCalcManRate(void) {
    int rate;
    int base = *(int *)0x0380FFF4;
    u16 *param;
    u16 *bss;

    param = (u16 *)(base + 0x200);
    rate = param[0x7A];
    switch (rate) {
    case 0:
        bss = (u16 *)(base + 0x300);
        if ((bss[0x2E] & 1) != 0)
            return 10;
        break;
    case 1:
        return 10;
    default:
        break;
    }
    return 20;
}

int WStart(void) {
    int result;
    int bit;
    int i;

    WStop();
    RND_init(*(volatile unsigned short *)0x4808044 + (*(volatile unsigned short *)0x4808044 << 8),
                *(volatile unsigned short *)0x4808044);
    *(unsigned short *)(*(char **)0x0380FFF4 + 0x378) = 1;
    if (((((unsigned int)*(unsigned short *)(*(char **)0x0380FFF4 + 0x2FE)) << 29) >> 31) == 1)
        *(unsigned short *)(*(char **)0x0380FFF4 + 0x378) |= 0x20;
    if (*(unsigned short *)(*(char **)0x0380FFF4 + 0x2F8) != 0)
        *(unsigned short *)(*(char **)0x0380FFF4 + 0x378) |= 0x10;
    *(unsigned short *)(*(char **)0x0380FFF4 + 0x316) &= ~4;
    *(unsigned short *)0x4808032 = 0x8000;
    *(unsigned short *)0x4808134 = 0xFFFF;
    *(unsigned short *)0x480802A = 0;
    *(unsigned short *)0x4808028 = 0;
    *(unsigned short *)0x48080E8 = 1;
    *(unsigned short *)0x4808038 = 15;
    fn_023A0A94(fn_0239E06C(fn_023A40A4(fn_0239A37C())));
    *(unsigned short *)0x4808030 = 0x8000;
    switch (*(unsigned short *)(*(char **)0x0380FFF4 + 0x314)) {
    case 0:
        *(unsigned short *)0x4808010 = 0xFFFF;
        *(unsigned short *)0x4808012 = 63;
        *(unsigned short *)0x48081AE = 0x1FFF;
        if (*(unsigned short *)(*(char **)0x0380FFF4 + 0x61C) & 8)
            *(unsigned short *)0x48081AA = 0x400;
        *(unsigned short *)0x48080D0 = 0xFFFF;
        *(unsigned short *)0x48080E0 = 8;
        *(unsigned short *)0x4808008 = 0;
        *(unsigned short *)0x480800A = 0;
        *(unsigned short *)0x48080E8 = 0;
        *(unsigned short *)0x4808004 = 1;
        WSetStaState(64);
        break;
    case 1: {
        unsigned short *pp;
        unsigned long long v7;
        unsigned long long t;

        *(unsigned short *)0x4808010 = 0xFFF;
        *(unsigned short *)0x4808012 = 0x703F;
        *(unsigned short *)0x48081AE = 0x1FFF;
        *(unsigned short *)0x48081AA = 0;
        if (*(unsigned short *)(*(char **)0x0380FFF4 + 0x61C) & 8)
            *(unsigned short *)0x48081AA |= 0x400;
        *(unsigned short *)0x48080D0 = 0x301;
        *(unsigned short *)0x48080E0 = 13;
        *(unsigned short *)0x4808008 = 0xE000;
        *(unsigned short *)0x480800A = 0;
        *(unsigned short *)0x4808004 = 1;
        pp = (unsigned short *)&t;
        pp[0] = *(unsigned short *)0x48080F8;
        pp[1] = *(unsigned short *)0x48080FA;
        pp[2] = *(unsigned short *)0x48080FC;
        pp[3] = *(unsigned short *)0x48080FE;
        v7 = (unsigned int)(*(unsigned short *)(*(char **)0x0380FFF4 + 0x36A) << 10);
        t = fn_0238D38C(t, v7);
        t = t + 1;
        t *= v7;
        *(unsigned short *)0x48080F6 = pp[3];
        *(unsigned short *)0x48080F4 = pp[2];
        *(unsigned short *)0x48080F2 = pp[1];
        *(unsigned short *)0x48080F0 = pp[0] | 1;
        *(unsigned short *)0x48080EA = 1;
        fn_0239F690(fn_023969F4(64));
        *(unsigned short *)0x48080AE = 2;
        break;
    }
    case 2:
        *(unsigned short *)0x4808010 = 0xFFFF;
        *(unsigned short *)0x4808012 = 0xE03F;
        if (*(unsigned short *)(*(char **)0x0380FFF4 + 0x61C) & 0x20)
            *(unsigned short *)0x4808012 |= 0xC0;
        *(unsigned short *)0x48081AE = 0x1FFF;
        *(unsigned short *)0x48081AA = 0;
        if (*(unsigned short *)(*(char **)0x0380FFF4 + 0x61C) & 8)
            *(unsigned short *)0x48081AA |= 0x400;
        if (*(unsigned short *)(*(char **)0x0380FFF4 + 0x61C) & 0x20)
            *(unsigned short *)0x48081AA |= 0x68;
        if (*(unsigned short *)(*(char **)0x0380FFF4 + 0x360) & 1)
            *(unsigned short *)0x48080D0 = 0x581;
        else
            *(unsigned short *)0x48080D0 = 0x181;
        *(unsigned short *)0x48080E0 = 11;
        *(unsigned short *)0x4808008 = 0;
        *(unsigned short *)0x480800A = 0;
        *(unsigned short *)0x4808004 = 1;
        *(unsigned short *)0x48080E8 = 1;
        *(unsigned short *)0x48080EA = 1;
        WSetStaState(32);
        break;
    case 3:
        *(unsigned short *)0x4808010 = 0xFFFF;
        *(unsigned short *)0x4808012 = 0xC03F;
        *(unsigned short *)0x48081AE = 0x1FFF;
        *(unsigned short *)0x48081AA = 0;
        if (*(unsigned short *)(*(char **)0x0380FFF4 + 0x61C) & 8)
            *(unsigned short *)0x48081AA |= 0x400;
        if (*(unsigned short *)(*(char **)0x0380FFF4 + 0x360) & 1)
            *(unsigned short *)0x48080D0 = 0x401;
        else
            *(unsigned short *)0x48080D0 = 1;
        *(unsigned short *)0x48080E0 = 11;
        *(unsigned short *)0x4808008 = 0;
        *(unsigned short *)0x480800A = 0;
        *(unsigned short *)0x4808004 = 1;
        *(unsigned short *)0x48080E8 = 1;
        *(unsigned short *)0x48080EA = 1;
        *(unsigned short *)0x4808048 = 0;
        WSetStaState(32);
        break;
    case 4:
        *(unsigned short *)0x4808010 = 0xFFFF;
        *(unsigned short *)0x4808012 = 0;
        *(unsigned short *)0x48081AE = 0;
        *(unsigned short *)0x4808008 = 0;
        *(unsigned short *)0x480800A = 0;
        *(unsigned short *)0x4808004 = 1;
        WSetStaState(32);
        break;
    default:
        break;
    }
    *(unsigned short *)0x4808048 = 0;
    WDisableTmpttPowerSave();
    result = 2;
    *(unsigned short *)0x48080AE = result;
    bit = *(unsigned short *)(*(char **)0x0380FFF4 + 0x316) << 31;
    bit = (unsigned int)bit >> 31;
    if (bit == 1)
        result = WSetPowerState(result);
    for (i = 4000; i != 0; --i) {
        result = *(unsigned short *)0x480819C & 0x80;
        if (result != 0)
            break;
    }
    return result;
}

#undef wlWorkPlain
#define wlWorkPlain (*(WlWorkDev **)0x0380FFF4)

void WStop(void) {
    ClearPeriodicTimeOut();
    WSetStaState(32);
    *(u16 *)((char *)wlWorkPlain + 0x3A0) = 0;
    *(u16 *)((char *)wlWorkPlain + 0x316) &= ~4;
    WL_REG(0x012) = 0;
    WL_REG(0x004) = 0;
    WL_REG(0x0EA) = 0;
    WL_REG(0x0E8) = 0;
    WL_REG(0x008) = 0;
    WL_REG(0x00A) = 0;
    switch (*(u16 *)((char *)wlWorkPlain + 0x314)) {
    case 1:
        fn_0239F664();
        break;
    case 0:
    case 2:
    case 3:
    case 4:
        break;
    }
    WL_REG(0x0AC) = 0xFFFF;
    WL_REG(0x0B4) = 0xFFFF;
    fn_0239F890();
    fn_023949DC();
}

u32 BBP_Read(u32 reg) {
    while (WL_REG(0x15E) & 1) {
    }
    WL_REG(0x158) = reg | 0x6000;
    while (WL_REG(0x15E) & 1) {
    }
    return WL_REG(0x15C);
}

int BBP_Write(u32 reg, u32 value) {
    u32 timeout;

    timeout = 0;
    while (WL_REG(0x15E) & 1) {
        if (timeout++ > 0x2710)
            return -1;
    }
    WL_REG(0x15A) = value;
    WL_REG(0x158) = reg | 0x5000;
    timeout = 0;
    while (WL_REG(0x15E) & 1) {
        if (timeout++ > 0x2710)
            return -1;
    }
    return 0;
}

int RF_Write(u32 value) {
    int ready;

    while (WL_REG(0x180) & 1) {
    }
    WL_REG(0x17E) = value;
    WL_REG(0x17C) = value >> 16;
    do {
        ready = WL_REG(0x180) & 1;
    } while (ready != 0);
    return ready;
}

u32 CalcBbpCRC(void) {
    int value;
    int address;
    u32 ordinal;
    int crc;
    int result;

    address = 0x64;
    crc = 0;
    value = 0;
    for (ordinal = 0; ordinal < 0x69; ++ordinal) {
        fn_023A4340(address, 1, &value);
        if (ordinal == 1)
            value &= 0x80;
        result = calc_NextCRC(value & 0xFF, crc);
        crc = result;
        ++address;
    }
    return result;
}

void WConfigDevice(void) {
    vu16 zero;

    zero = 0;
    fn_02382C80(zero, &wlWorkPlain->rf, sizeof(WlRf));
    fn_023A4340(0x40, 1, &wlWorkPlain->rf.type);
    fn_023A4340(0x41, 1, &wlWorkPlain->rf.bits);
    fn_023A4340(0x42, 1, &wlWorkPlain->rf.initCount);
    fn_023A4340(0x43, 1, &wlWorkPlain->rf.rfChannelCount);
}

int InitMac(void) {
    u32 i;
    int addr;

    i = 0;
    do {
        const WlRegInit *entry = (const WlRegInit *)&macInitRegs[i];
        u16 value = *(vu16 *)((volatile char *)entry + 2);
        int byteOffset = (int)(i * 4);
        u16 offset = *(vu16 *)((volatile char *)macInitRegs + byteOffset);
        addr = offset + 0x4800000;
        addr += 0x8000;
        *(u16 *)addr = value;
        i++;
    } while (i < 22);
    return addr;
}

int InitBaseBand(void) {
    u32 value;
    u32 i;
    u32 address;
    int result;

    WL_REG(0x160) = 0x100;
    address = 100;
    i = 0;
    value = 0;
    do {
        fn_023A4340(address, 1, &value);
        result = BBP_Write(i, value);
        address++;
        i++;
    } while (i < 105);
    return result;
}

int InitRF(void) {
    u32 value;
    int data;
    const u16 *table;
    u32 i;
    int two;
    int addr;
    unsigned char *base;
    int bytes;
    u32 count;
    int type;
    int result;

    i = 0;
    data = 0;
    two = 2;
    do {
        table = macTxRxRegAdrs;
        fn_023A4340((int)(i * 2 + 68), two, &data);
        {
            u32 regAddr = (u32)table[i] + 0x4800000;
            *(u16 *)(regAddr + 0x8000) = (u16)data;
        }
        i++;
    } while (i < 0x10);
    {
        unsigned char **pp = (unsigned char **)&wlWorkPlain;
        u32 hi = ((u32)*(u16 *)(*pp + 0x5B2) >> 7);
        value = hi << 8;
        {
            u32 lo = *(u16 *)(*pp + 0x5B2) & 0x7F;
            value = lo | (hi << 8);
        }
        WL_REG(0x184) = value;
        addr = 206;
        base = *pp;
        bytes = fn_0238D594((int)((*(u16 *)(base + 0x5B2) & 0x7F) + 7), 8);
        {
            unsigned char *pflash = base + 0x500;
            count = *(u16 *)(pflash + 0xB4);
            type = *(u16 *)(pflash + 0xB0);
        }
    }
    if (type == 3) {
        result = fn_023A4340((int)(count + 206), 1, base + 0x5B8);
        {
            u32 j = 0;
            int zero = 0;
            int one = 1;
            for (; j < count;) {
                value = (u32)zero;
                fn_023A4340(addr, one, &value);
                value |= (j << 8) + 0x50000;
                result = RF_Write((int)value);
                j++;
                addr++;
            }
        }
    } else {
        u32 *pvalue;
        unsigned char **pp2;

        result = 0;
        value = 0;
        pvalue = &value;
        pp2 = (unsigned char **)&wlWorkPlain;
        while (count != 0) {
            fn_023A4340(addr, bytes, pvalue);
            RF_Write((int)value);
            {
                unsigned char *b = *pp2;
                result = *(u16 *)(b + 0x5B0);
                if (result == 2) {
                    result = (int)(value >> 18);
                    if (result == 9) {
                        result = (int)(value & ~0x7C00);
                        *(int *)(b + 0x5BC) = result;
                    }
                }
            }
            count--;
            addr += bytes;
        }
    }
    return result;
}

int InitializeAlarm(void) {
    int result;

    if (fn_0238245C() != 0) {
        fn_0238244C((OSAlarm *)((char *)wlWorkPlain + 0x5C0));
        result = fn_0238244C((OSAlarm *)((char *)wlWorkPlain + 0x5EC));
    } else {
        u16 *errors = (u16 *)((char *)wlWorkPlain + 0x302);
        result = *errors | 0x40;
        *errors = (u16)result;
    }
    return result;
}

void TimeoutDummy(void *arg) {
    *(volatile int *)arg = 0;
}

int WWait(u32 us) {
    volatile int waiting;
    int tick;
    int r;

    waiting = 1;
    tick = fn_0238D594((int)us * 0x82EA, 0x40);
    fn_023822A8(&wlWorkPlain->timeOutAlarm, (u64)tick, TimeoutDummy, (void *)&waiting);
    do {
        r = waiting;
    } while (r != 0);
    return r;
}

#undef wlWorkPlain

int WWaitus(int a1)
{
    volatile int v3;
    int r;
    v3 = 1;
    fn_023822A8((OSAlarm *)((char *)dat_0380FFF4 + 0x5EC),
                (u64)(u32)fn_0238D7A0((unsigned int)(a1 * 0x82EA) >> 6, 1000),
                TimeoutDummy, (void *)&v3);
    do {
        r = v3;
    } while (r != 0);
    return r;
}

int SetupPeriodicTimeOut(int a1, int a2) {
    unsigned v4;
    unsigned long long now;
    unsigned long long start;

    fn_0238219C(*(int *)0x0380FFF4 + 0x5C0);
    v4 = ((unsigned)a1 * 0x82EA) >> 6;
    now = fn_02381EB0();
    start = (unsigned long long)v4 + now;
    return fn_0238222C((int *)(*(int *)0x0380FFF4 + 0x5C0), (unsigned)start,
                       (unsigned)(start >> 32), (unsigned long long)v4, a2, 0);
}

#undef wlWorkPlain
#define wlWorkPlain (*(WlWorkTmr **)0x0380FFF4)

void ClearPeriodicTimeOut(void) {
    fn_0238219C(&wlWorkPlain->periodicTimeOutAlarm);
}

void WIntervalTimer(void) {
    wlWorkPlain->bss.intervalCount++;
    fn_0239477C(1, 10);
    fn_0239477C(2, 18);
    fn_0239477C(1, 17);
    if (wlWorkPlain->rxBufCount != 0)
        fn_0239477C(2, 19);
    if (wlWorkPlain->bss.fatalErr != 0)
        fn_0239477C(2, 21);
}

#undef wlWorkPlain
#define wlWorkPlain (*(WlWorkTO **)0x0380FFF4)

void SetupTimeOut(u32 ms, OSAlarmHandler handler) {
    ClearTimeOut();
    fn_023822A8(&wlWorkPlain->timeOutAlarm, (ms * 33514) >> 6, handler, 0);
}

void SetupUsTimeOut(u32 us, OSAlarmHandler handler) {
    u32 tick;

    ClearTimeOut();
    tick = (us * 33514) >> 6;
    tick = tick / 1000;
    fn_023822A8(&wlWorkPlain->timeOutAlarm, tick, handler, 0);
}

#undef wlWorkPlain

void ClearTimeOut(void) {
    int base;

    base = *(int *)0x0380FFF4;
    fn_0238219C(base + 0x5EC, base);
}

void DMA_Read(unsigned short *dst, unsigned short *src, int count) {
    unsigned int total;
    unsigned int first;
    unsigned int rest;
    unsigned int i;
    unsigned short *wrapped;
    unsigned int end;

    total = (unsigned int)(count + 1) >> 1;
    end = (unsigned int)src + (total << 1);
    if (end > 0x04805F60) {
        first = (0x04805F60 - (unsigned int)src) >> 1;
        rest = total - first;
    } else {
        first = total;
        rest = 0;
    }
    i = 0;
    while (i < first) {
        *dst++ = *src++;
        i = i + 1;
    }
    wrapped = (unsigned short *)((char *)src - *(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0x96));
    i = 0;
    while (i < rest) {
        *dst++ = *wrapped++;
        i = i + 1;
    }
}

void DMA_WriteCore(int dst, int src, unsigned int count) {
    unsigned short *d = (unsigned short *)dst;
    unsigned short *s = (unsigned short *)src;
    unsigned int i;

    i = 0;
    while (i < count) {
        *d++ = *s++;
        i = i + 1;
    }
}

void DMA_Write(int dst, int src, int count) {
    DMA_WriteCore(dst, src, (unsigned int)(count + 1) >> 1);
}

void DMA_WriteHeaderData(int dst, int src, int src2, int count) {
    DMA_WriteCore(dst, src, 0x12);
    if (count != 0)
        DMA_WriteCore(dst + 0x24, src2, (unsigned int)(count + 1) >> 1);
}

void DMA_WepWriteHeaderData(int dst, int src, int src2, int count) {
    DMA_WriteCore(dst, src, 0x12);
    if (count != 0)
        DMA_WriteCore(dst + 0x28, src2, (unsigned int)(count + 1) >> 1);
}

void WL_WriteByte(unsigned int addr, unsigned int val) {
    if (addr & 1) {
        unsigned short *p = (unsigned short *)(addr - 1);
        *p = (*p & 0xFF) | (val << 8);
        return;
    }
    *(unsigned short *)addr = (*(unsigned short *)addr & 0xFF00) | (val & 0xFF);
}

unsigned int WL_ReadByte(unsigned int addr) {
    unsigned int value;

    if ((addr & 1) != 0)
        value = ((int)*(unsigned short *)(addr - 1) >> 8) & 0xFF;
    else
        value = *(unsigned short *)addr & 0xFF;
    return value & 0xFF;
}

void RND_init(unsigned int first, unsigned int second) {
    unsigned int mul;
    unsigned int add;
    char *base;

    mul = (first & 0xFFF8) + 5;
    base = *(char **)0x0380FFF4 + 0x500;
    *(unsigned short *)(base + 0xA8) = (unsigned short)mul;
    add = second | 1;
    base = *(char **)0x0380FFF4 + 0x500;
    *(unsigned short *)(base + 0xAA) = (unsigned short)add;
}

unsigned short RND_seed(unsigned short value) {
    char *base;

    base = *(char **)0x0380FFF4;
    base = base + 0x500;
    *(unsigned short *)(base + 0xAC) = value;
    return value;
}

int RND_rand(void) {
    RndS **pp = (RndS **)&unk_380FFF4;
    RndS *s = *pp;
    s->sub.c = s->sub.b + s->sub.c * s->sub.a;
    return (*pp)->sub.c;
}

unsigned short calc_NextCRC(int a, int b) {
    unsigned short t0;
    unsigned short mixed;
    unsigned short part;

    t0 = tbl_27D6554[b & 0xF];
    part = (unsigned short)(0xFFF & (b >> 4));
    mixed = (unsigned short)(t0 ^ part ^ tbl_27D6554[a & 0xF]);
    return (unsigned short)(tbl_27D6554[mixed & 0xF] ^
                            (unsigned short)(0xFFF & ((int)mixed >> 4)) ^
                            tbl_27D6554[(a >> 4) & 0xF]);
}

int WCheckTxBufIdBeforeFrame(int *block) {
    unsigned short *head;
    unsigned short *body;
    unsigned short *p;
    int one;

    body = *(unsigned short **)((char *)block + 8);
    head = body - 2;
    if (head[0] != 0xB6B8 || head[1] != 0x1D46) {
        one = 1;
        body[5] = (unsigned short)one;
        head[0] = 0xB6B8;
        head[1] = 0x1D46;
        p = *(unsigned short **)((char *)block + 8);
        p = (unsigned short *)((char *)p + 0xC);
        p[0] = 0xB6B8;
        p[1] = 0x1D46;
        {
            unsigned short *counter = (unsigned short *)(unk_380FFF4 + 0x3B2);
            *counter = (unsigned short)(*counter + 1);
        }
        return one;
    }
    return 0;
}

void WaitMacStop(void) {
    volatile unsigned short *flag = (volatile unsigned short *)0x04808004;
    volatile unsigned short *poll = (volatile unsigned short *)0x04808214;
    int left;
    unsigned short s;

    *flag = 0;
    left = 16;
    goto test;
body:
    s = *poll;
    if (s == 0)
        return;
    if (s == 9)
        return;
    left = left - 1;
test:
    if (left != 0)
        goto body;
}

int RestoreTxFrame(unsigned short *block) {
    int value;
    unsigned short *counter;

    value = block[0];
    if (value != 0) {
        WaitMacStop();
        CopyTxFrmToMacBuf(*(int *)((char *)block + 8), *(int *)((char *)block + 12) - 0x10);
        counter = (unsigned short *)(unk_380FFF4 + 0x3B4);
        value = *counter + 1;
        *counter = (unsigned short)value;
    }
    return value;
}

int WCheckTxBuf(void) {
    char *base;
    char *blk;
    unsigned short mode;

    base = unk_380FFF4;
    blk = base + 0x3E4;
    mode = *(unsigned short *)(base + 0x314);
    switch (mode) {
    case 1:
        if (WCheckTxBufIdBeforeFrame((int *)(blk + 0x78)) != 0) {
            WaitMacStop();
            MakeBeaconFrame();
        }
        if (WCheckTxBufIdBeforeFrame((int *)(blk + 0x28)) != 0)
            RestoreTxFrame((unsigned short *)(blk + 0x28));
        break;
    case 2:
        WCheckTxBufIdBeforeFrame((int *)(blk + 0x64));
        if (WCheckTxBufIdBeforeFrame((int *)(blk + 0x28)) != 0) {
            if (*(unsigned short *)(blk + 0x28) != 0)
                WaitMacStop();
            base = unk_380FFF4;
            MakePsPollFrame(*(unsigned short *)(base + 0x366));
            base = unk_380FFF4;
            {
                unsigned short *counter = (unsigned short *)(base + 0x3B4);
                *counter = (unsigned short)(*counter + 1);
            }
        }
        break;
    case 3:
        break;
    }
    if (WCheckTxBufIdBeforeFrame((int *)(blk + 0x14)) != 0)
        RestoreTxFrame((unsigned short *)(blk + 0x14));
    if (WCheckTxBufIdBeforeFrame((int *)blk) != 0)
        RestoreTxFrame((unsigned short *)blk);
    {
        unsigned short flag = half_4808004;
        if (flag == 0) {
            flag = 1;
            half_4808004 = flag;
        }
        return flag;
    }
}

void SetFatalErr(int bit) {
    int token;
    unsigned short *flag;

    token = OS_DisableIrqMask(0x1000000);
    flag = (unsigned short *)(unk_380FFF4 + 0x3AC);
    *flag = (unsigned short)(*flag | bit);
    OS_EnableIrqMask(token);
    AddTask(2, 0x15);
}

void SendFatalErrMsgTask(void) {
    char *base = *(char **)0x0380FFF4;
    void *node;
    int token;
    unsigned short flag;

    if (*(unsigned short *)(base + 0x300 + 0xAC) == 0)
        return;
    node = AllocateHeapBuf(base + 0x14C, 0x12);
    if (node == 0) {
        SetFatalErr(1);
        return;
    }
    ((unsigned short *)node)[6] = 0x186;
    ((unsigned short *)node)[7] = 1;
    token = OS_DisableIrqMask(0x1000000);
    {
        ((unsigned short *)node)[8] = *(unsigned short *)(*(char **)0x0380FFF4 + 0x3AC);
        *(unsigned short *)(*(char **)0x0380FFF4 + 0x3AC) = 0;
    }
    OS_EnableIrqMask(token);
    SendMessageToWmDirect(*(char **)0x0380FFF4 + 0x14C, node);
}

