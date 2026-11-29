/* Wireless device command handlers (DevCmd).  This is the genuine-C
 * consolidation pilot for storage 0x0239CF0C..0x0239D638.  The fn_* spellings
 * are temporary link names for sibling ARM7 rows whose wireless names have not
 * been enrolled yet. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef volatile unsigned short vu16;

#pragma force_active on
#pragma dont_inline on

typedef struct WlHeapBuf WlHeapBuf;
struct WlHeapBuf {
    WlHeapBuf *prev;
    WlHeapBuf *next;
    u16 owner;
    u16 magic;
};

typedef struct WlCmdRequest {
    WlHeapBuf buf;
    u16 command;
    vu16 length;
} WlCmdRequest;

typedef struct WlCmdCfm {
    u16 command;
    u16 length;
    u16 result;
} WlCmdCfm;

typedef struct WlParamReq {
    WlCmdRequest header;
    u16 param[72];
} WlParamReq;

typedef struct WlParamCfm {
    WlCmdCfm header;
    u16 param[64];
} WlParamCfm;

enum {
    STA_SHUTDOWN = 0,
    STA_IDLE = 0x10,
    STA_TEST_SIGNAL = 0x11,
    STA_TEST_CARRIER = 0x12,
    STA_CLASS1 = 0x20
};

#define wlWorkBytes off_380FFF4
extern unsigned char *wlWorkBytes; /* 0x0380FFF4: the driver's work pointer */

#define WL_REG(offset) (*(vu16 *)(0x04808000 + (offset)))
#define WL_MACMEM(offset) (*(vu16 *)(0x04804000 + (offset)))

/* Wireless-library entry points used by this translation unit. */
#define WStart fn_02395DA8
#define WStop fn_02395CB8
#define BBP_Read fn_02395C74
#define BBP_Write fn_02395BE0
#define CalcBbpCRC fn_02395B2C
#define WSetChannel fn_023970C8
#define ClearPeriodicTimeOut fn_02395640
#define WSetStaState fn_023969F4
#define WlessLibReboot fn_0239462C
#define WInitCounter fn_02396914
#define WUpdateCounter fn_023965A8
#define FLASH_VerifyCheckSum fn_023A43D8
#define MIi_CpuClear16 fn_02382C80
#define MIi_CpuCopy16 fn_02382C98
#define MIi_CpuCopy32 fn_02382CC8
#define wlVersion off_27D6A74

extern int WStart(void);
extern void WStop(void);
extern u32 BBP_Read(u32 reg);
extern int BBP_Write(u32 reg, u32 value);
extern u32 CalcBbpCRC(void);
extern int WSetChannel(u16 channel, int direct);
extern void ClearPeriodicTimeOut(void);
extern void WSetStaState(u32 state);
extern void WlessLibReboot(void);
extern void WInitCounter(void);
extern void WUpdateCounter(void);
extern u32 FLASH_VerifyCheckSum(u32 *out);
extern void MIi_CpuClear16(u16 data, void *dest, u32 size);
extern void MIi_CpuCopy16(const void *src, void *dest, u32 size);
extern void MIi_CpuCopy32(const void *src, void *dest, u32 size);
extern const u8 wlVersion[8];

/* The SDK public clear wrapper keeps its zero in a volatile halfword. */
static inline void MI_CpuClear16(void *dest, u32 size) {
    vu16 zero = 0;
    MIi_CpuClear16(zero, dest, size);
}

static void StartCarrierSuppressionSignal(WlParamReq *req);

int DEV_ShutdownReqCmd(WlParamReq *req, WlParamCfm *cfm) {
    u16 state;
    int result = 1;

    cfm->header.length = 1;
    state = *(u16 *)(wlWorkBytes + 0x300 + 0x10);
    if (state == STA_SHUTDOWN || state == STA_IDLE) {
        WSetStaState(STA_SHUTDOWN);
        return 0;
    }
    return result;
}

int DEV_IdleReqCmd(WlParamReq *req, WlParamCfm *cfm) {
    cfm->header.length = 1;
    if (*(u16 *)(wlWorkBytes + 0x300 + 0x10) > STA_CLASS1)
        return 1;
    if ((u32)(*(u16 *)(wlWorkBytes + 0x300 + 0x16) << 29) >> 31)
        return 1;
    if (FLASH_VerifyCheckSum(0) != 0)
        return 14;
    WSetStaState(STA_IDLE);
    return 0;
}

int DEV_Class1ReqCmd(WlParamReq *req, WlParamCfm *cfm) {
    u16 state;

    cfm->header.length = 1;
    state = *(u16 *)(wlWorkBytes + 0x300 + 0x10);
    if (state != STA_IDLE) {
        if (state != STA_CLASS1)
            goto ret1;
        if ((u32)(*(u16 *)(wlWorkBytes + 0x300 + 0x16) << 29) >> 31)
            goto ret1;
    }
    WSetStaState(STA_CLASS1);
    return 0;
ret1:
    return 1;
}

int DEV_RebootReqCmd(WlParamReq *req, WlParamCfm *cfm) {
    u16 state;

    cfm->header.length = 1;
    state = *(u16 *)(wlWorkBytes + 0x300 + 0x10);
    if (state >= STA_CLASS1)
        WStop();
    WlessLibReboot();
    return 0;
}

int DEV_ClearWlInfoReqCmd(WlParamReq *req, WlParamCfm *cfm) {
    if (*(u16 *)(wlWorkBytes + 0x300 + 0x10) == STA_SHUTDOWN)
        return 1;
    cfm->header.length = 1;
    WInitCounter();
    return 0;
}

int DEV_GetVerInfoReqCmd(WlParamReq *req, WlParamCfm *cfm) {
    cfm->header.length = 9;
    MIi_CpuCopy16(wlVersion, cfm->param, sizeof(wlVersion));
    cfm->param[4] = WL_REG(0x000);
    cfm->param[5] = (u16)BBP_Read(0);
    cfm->param[6] = (u16)CalcBbpCRC();
    cfm->param[7] = *(u16 *)(wlWorkBytes + 0x500 + 0xB0);
    return 0;
}

int DEV_GetWlInfoReqCmd(WlParamReq *req, WlParamCfm *cfm) {
    if (*(u16 *)(wlWorkBytes + 0x300 + 0x10) == STA_SHUTDOWN)
        return 1;
    cfm->header.length = 0x5C;
    WUpdateCounter();
    MIi_CpuCopy32(wlWorkBytes + 0x4F4, cfm->param + 1, 0xB4);
    return 0;
}

int DEV_GetStateReqCmd(WlParamReq *req, WlParamCfm *cfm) {
    cfm->header.length = 2;
    cfm->param[0] = *(u16 *)(wlWorkBytes + 0x300 + 0x10);
    return 0;
}

int DEV_TestSignalReqCmd(WlParamReq *req, WlParamCfm *cfm) {
    int result = 1;

    cfm->header.length = result;
    if ((*(u16 *)(wlWorkBytes + 0x300 + 0x10) & 0xF0) != STA_IDLE)
        return result;
    if (req->param[0] > 1)
        return 5;
    if (req->param[2] != 10 && req->param[2] != 20)
        return 5;
    if (((1 << req->param[3]) & *(u16 *)(wlWorkBytes + 0x200 + 0xF0)) == 0)
        return 5;
    if (req->param[1] > 4)
        return 5;
    if (FLASH_VerifyCheckSum(0) != 0)
        return 14;

    if (req->param[0] != 0) {
        if (req->param[0] == 1) {
            if (*(u16 *)(wlWorkBytes + 0x300 + 0x10) != STA_IDLE)
                return 1;
            switch (req->param[1]) {
            case 0:
            case 1:
            case 2:
                *(u16 *)(wlWorkBytes + 0x300 + 0x10) = STA_TEST_SIGNAL;
                WL_REG(0x040) = 0x8000;
                WSetChannel(req->param[3], 1);
                {
                    u16 *flags = (u16 *)(wlWorkBytes + 0x316);
                    *flags = (u16)((*flags & ~0x10) |
                        (16 * ((((u32)req->param[2] << 12) >> 16) & 1)));
                }
                {
                    u32 bbp = BBP_Read(2);
                    if (req->param[1] <= 1)
                        bbp |= 0x10;
                    WL_REG(0x1A4) = req->param[2];
                    if (req->param[1] == 1) {
                        bbp |= 0x20;
                        WL_REG(0x1A2) = 3;
                    } else {
                        WL_REG(0x1A2) = req->param[1];
                    }
                    BBP_Write(2, bbp);
                }
                WL_REG(0x1A0) = 0x823;
                break;
            case 3:
            case 4:
                StartCarrierSuppressionSignal(req);
                break;
            }
        }
    } else {
        if (*(u16 *)(wlWorkBytes + 0x300 + 0x10) == STA_TEST_SIGNAL) {
            u32 bbp;

            ClearPeriodicTimeOut();
            WL_REG(0x1A0) = 0;
            WL_REG(0x1A2) = 1;
            WL_REG(0x040) = 0;
            bbp = BBP_Read(2);
            BBP_Write(2, bbp & ~0x30);
        } else if (*(u16 *)(wlWorkBytes + 0x300 + 0x10) == STA_TEST_CARRIER) {
            vu16 *txreq = &WL_REG(0x004);

            *(u16 *)(wlWorkBytes + 0x300 + 0x16) &= ~0x20;
            while (*txreq != 0)
                ;
            BBP_Write(6, *(u16 *)(wlWorkBytes + 0x300 + 0xA8));
        } else {
            return 1;
        }
        *(u16 *)(wlWorkBytes + 0x300 + 0x10) = STA_IDLE;
    }
    return 0;
}

/* Start the carrier-suppression test frame used by modes 3 and 4. */
static void StartCarrierSuppressionSignal(WlParamReq *req) {
    u16 *frame;
    u32 i;
    u16 *dest;

    WStart();
    WStop();
    *(u16 *)(wlWorkBytes + 0x300 + 0xA8) = (u16)BBP_Read(6);
    if (req->param[1] == 4)
        BBP_Write(6, 0);

    MI_CpuClear16((void *)0x04804000, 12);
    frame = (u16 *)0x04804000;
    frame[4] = 20;
    frame[5] = 2000;
    dest = frame + 6;
    i = 0;
    do {
        *dest++ = 0x5555;
        i += 2;
    } while (i < 0x5F8);
    frame[6] = 8;
    WL_REG(0x194) = 6;
    *(u16 *)(wlWorkBytes + 0x300 + 0x10) = STA_TEST_CARRIER;
    *(u16 *)(wlWorkBytes + 0x300 + 0x16) |= 0x20;
    WL_REG(0x040) = 0x8000;
    WSetChannel(req->param[3], 1);
    WL_REG(0x012) = 2;
    WL_REG(0x004) = 1;
    WL_REG(0x0AE) = 1;
    WL_REG(0x0A0) = (u16)(((u32)frame & 0x3FFF) >> 1) | 0x8000;
}

void IntrCarrierSuppresionSignal(void) {
    if ((u32)(*(u16 *)(wlWorkBytes + 0x300 + 0x16) << 26) >> 31) {
        vu16 *frame = &WL_MACMEM(0);
        frame[0] = 0;
        frame[2] = 0;
        WL_REG(0x0A0) |= 0x8000;
    } else {
        WL_REG(0x0AC) = 1;
        WL_REG(0x004) = 0;
        WL_REG(0x012) = 2;
        WL_REG(0x010) = 0xFFFF;
        WL_REG(0x194) = 0;
        WL_REG(0x040) = 0;
    }
}

#pragma dont_inline reset
