/* Wireless ParamCmd request/confirm types (prototype cleanup candidate). */
#ifndef CLEAN_PARAMCMD_INTERNAL_H
#define CLEAN_PARAMCMD_INTERNAL_H

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef volatile unsigned short vu16;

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

typedef struct WlParamSetAllReq {
    WlCmdRequest header;
    u16 macAdrs[3];
    u16 retryLimit;
    u16 enableChannel;
    u16 unk_1a;
    u16 mode;
    u16 rate;
    u16 wepMode;
    u16 wepKeyId;
    u8 wepKey[80];
    u16 beaconType;
    u16 bcSsidResponse;
    u16 beaconLostThreshold;
    u16 activeZoneTime;
    u16 ssidMask[16];
    u16 preambleType;
    u16 authAlgo;
} WlParamSetAllReq;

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

typedef struct WlStation {
    u16 state;
    u16 aid;
    u16 macAdrs[3];
    u16 rssi;
    u16 capaInfo;
    u16 authSeed;
    u16 supRate;
    u16 unk_12;
    u16 lastSeqCtrl;
    u16 frameCount;
    u16 timer;
    u16 lifeTime;
} WlStation;

typedef struct WlParam {
    WlStation *camTable;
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

typedef union WlBssFlags {
    u16 raw;
    struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 joined : 1;
        u16 unused : 13;
    } bits;
} WlBssFlags;

/* SM64DS's WL work layout puts WlParam at 0x2e0 and the BSS block at 0x308.
 * Only the fields needed by these command files are named; the padding is the
 * surrounding driver state owned by the other WL translation units. */
typedef struct WlBss {
    u8 unk_00[8];
    u16 state;
    u16 unk_0a;
    u16 mode;
    WlBssFlags flags;
    u8 unk_10[0x5e];
    u16 channel;
} WlBss;

typedef struct WlWork {
    u8 beforeParam[0x2e0];
    WlParam param;
    WlBss bss;
} WlWork;

#define WL_WORK_ADDR 0x0380FFF4
#define wlWork (*(WlWork *volatile *)WL_WORK_ADDR)
#define wlWorkPlain (*(WlWork **)WL_WORK_ADDR)

#define STA_IDLE 0x10
#define STA_CLASS1 0x20
#define PARAM_RANGE 5
#define PARAM_WRONG_MODE 11

#endif
