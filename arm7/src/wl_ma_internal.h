/* Wireless MA types, reconstructed from Marionea MA.c and the HG wl_internal.h layout. */
#ifndef WL_MA_INTERNAL_H
#define WL_MA_INTERNAL_H

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef volatile unsigned short vu16;

#define WL_REG(offset) (*(vu16 *)(0x04808000 + (offset)))
#define W_TXBUF_REPLY1 WL_REG(0x094)
#define W_TXBUF_CMD WL_REG(0x090)
#define W_CMD_TOTALTIME WL_REG(0x0C0)
#define W_CMD_REPLYTIME WL_REG(0x0C4)
#define W_US_COUNT0 WL_REG(0x0F8)
#define W_CMD_COUNT WL_REG(0x118)

typedef struct WlHeapBuf WlHeapBuf;
struct WlHeapBuf {
    WlHeapBuf *prev;
    WlHeapBuf *next;
    u16 owner;
    u16 magic;
};

typedef struct WlHeapBufMan {
    WlHeapBuf *first;
    WlHeapBuf *last;
    vu16 count;
    u16 id;
} WlHeapBufMan;

typedef struct WlHeapParam {
    u32 mode;
    union {
        u32 arena;
        void *(*alloc)(u32 size);
    } source;
    union {
        u32 heap;
        void (*free)(void *ptr);
    } sink;
} WlHeapParam;

/* Manager layout of the target's heap: temporary, three TX priorities,
 * MA-data confirm, RX data/beacon/management/defragmentation, indications to
 * the WMSP, command requests, and four unused managers. */
typedef struct WlHeap {
    WlHeapParam param;
    WlHeapBufMan tmpBuf;
    WlHeapBufMan txPri[3];
    WlHeapBufMan maDataCfm;
    WlHeapBufMan rxData;
    WlHeapBufMan rxBeacon;
    WlHeapBufMan rxManCtrl;
    WlHeapBufMan defrag;
    WlHeapBufMan toWm;
    WlHeapBufMan requestCmd;
    WlHeapBufMan reserved[4];
} WlHeap;

typedef struct WlTxFrame {
    u16 status;
    u16 clientBits;
    u16 retry;
    u16 reqRate;
    u16 rate;
    u16 length;
    u16 frameCtrl;
    u16 duration;
    u16 addr1[3];
    u16 addr2[3];
    u16 addr3[3];
    u16 seqCtrl;
    u16 body0;
    u16 body1;
    u16 body2;
} WlTxFrame;

typedef struct WlTxHeapFrame {
    u16 deAuthAction;
    u16 station;
    u16 time;
    u16 bodyLength;
    WlTxFrame frame;
} WlTxHeapFrame;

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

typedef struct WlIndHeader {
    WlHeapBuf buf;
    u16 command;
    u16 length;
} WlIndHeader;

typedef struct WlMpEntry {
    u16 length;
    u16 unk_02;
    u16 aid;
    u16 missCount;
} WlMpEntry;

typedef struct WlMpState {
    WlIndHeader header;
    u16 remainBitmap;
    u16 unk_12;
    u16 count;
    u16 entrySize;
    u16 retryOverCount;
    u8 entries[8];
} WlMpState;

typedef struct WlMaDataReq {
    WlCmdRequest header;
    WlTxHeapFrame frame;
} WlMaDataReq;

typedef struct WlMaDataConfirm {
    WlCmdCfm cfm;
    u16 status;
} WlMaDataConfirm;

typedef struct WlMaKeyDataReq {
    WlCmdRequest header;
    u16 length;
    u16 keyHeader;
    void *data;
} WlMaKeyDataReq;

typedef struct WlMaMpReq {
    WlCmdRequest header;
    u16 flags;
    u16 retryLimit;
    u16 interval;
    u16 bitmap;
    u16 period;
    u16 offset;
    u16 payloadBytes;
    u16 sequence;
    void *payload;
} WlMaMpReq;

typedef struct WlParamReq {
    WlCmdRequest header;
    u16 param[72];
} WlParamReq;

typedef struct WlTxDesc {
    u16 active;
    u16 pendingCount;
    u16 count;
    u16 unk_06;
    u8 *frame;
    WlTxHeapFrame *heapFrame;
    void (*callback)(void *frame, u32 result);
} WlTxDesc;

typedef struct WlTxCtrl {
    WlTxDesc txq[3];
    WlTxDesc mp;
    WlTxDesc key[2];
    WlTxDesc beacon;
    u32 pendingFlags;
    WlMpState *mpState;
    u16 mpInterval;
    u16 mpPeriod;
    u16 mpBitmap;
    u16 mpAnsweredBitmap;
    u16 mpPayloadBytes;
    u16 mpRetryLimit;
    u16 mpLastRemainBitmap;
    u16 keyBackupActive;
    u16 keyBackupDone;
    u16 keyBackupSeqNum;
    u16 mpRetryOverCount;
    u16 mpEndCount;
    u16 mpEndPendingCount;
    u16 txTimeOutCount;
} WlTxCtrl;

/* The part of the target's configuration used by the MA commands.  The mode
 * values are 1 parent, 2 child and 3 hotspot. */
typedef struct WlConfig {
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
} WlConfig;

/* BSS/work state used by these commands.  The field order is the Marionea
 * WORK_PARAM order; the first timestamp is kept as halfwords to preserve the
 * target layout at its unaligned work-area address. */
typedef struct WlBssWork {
    u16 nextTbttTsf[4];
    u16 sta;
    u16 rssi;
    u16 mode;
    u16 powerMgtMode;
    u16 powerState;
    u16 synchronized;
    u16 receiveDtims;
    u16 testSignalRate;
    u16 signalTest2;
    u16 firstTbtt;
    u16 manCtrlRetry;
    u16 ssidLength;
    u8 ssid[32];
    u8 ssidMask[32];
    u16 rateSetBasic;
    u16 rateSetSupported;
    u16 bssid[3];
    u16 aid;
    u16 seqNum;
    u16 beaconPeriod;
    u16 listenInterval;
    u16 currListenInterval;
    u16 dtimPeriod;
    u16 dtimCount;
    u16 reserved78;
    u16 currChannel;
    u16 capaInfo;
    u16 beaconLostThreshold;
    u16 beaconLostCount;
    u16 parentMacAddress[3];
    u16 parentStation;
    u16 frameCtrl;
    u16 frameLifeTime;
    u16 timPresent;
    u16 txPower;
    u16 beaconSsidOffset;
    u16 beaconTimOffset;
    u16 beaconGameInfoOffset;
    u16 probeReqSsidOffset;
    u16 rxBufSize;
    void *gameInfo;
    u16 gameInfoLength;
    u16 gameInfoAlign;
    u16 gameInfoUpdated;
    u16 tmpttPowerSave;
    u32 intervalCount;
    u16 scrambler;
    u16 debugSeqNum;
    u16 fatalErr;
    u16 reservedB2;
    u16 rxDropCount;
    u16 txBufRepairCount;
    u16 txFrameRetryCount;
    u16 txResetCount;
    u16 mpTimeOutCount;
    u16 keyRestoreCount;
} WlBssWork;

/* Work-area layout for the fields used here.  The leading task/heap area and
 * the later RX/CAM/counter state are owned by their own modules, so only the
 * module-boundary offsets needed by MA are materialized as padding. */
typedef struct WlWork {
    u8 pad_000[0x140];
    WlHeap heap;
    u8 pad_200[0xE0];
    WlConfig config;
    WlBssWork bss;
    u8 pad_3BC[0x28];
    WlTxCtrl txCtrl;
    u8 pad_494[0x188];
    u16 hwWorkarounds;
} WlWork;

#define WL_WORK_ADDR 0x0380FFF4
#define wlWorkPlain (*(WlWork **)WL_WORK_ADDR)
#define wlWork (*(WlWork *volatile *)WL_WORK_ADDR)

#define MP_ADRS ((const u16 *)0x027D650C)
#define MPKEY_ADRS ((const u16 *)0x027D64FC)

/* Cross-TU linkage names in this prototype. */
#define WSetMacAdrs1 fn_023969D8
#define WSetMacAdrs3 fn_02386958
#define DMA_Write fn_02385400
#define AllocateHeapBuf fn_02394E7C
#define ReleaseHeapBuf fn_02394DF8
#define MoveHeapBuf fn_02394D84
#define CAM_IncFrameCount fn_0239AB20
#define CAM_AddBcFrame fn_0239ABA0
#define CAM_Search fn_0239AD50
#define CAM_GetTxRate_ fn_0238AB20
#define TxqPri0 fn_023A07BC
#define TxqPri2 fn_023A06F0
#define SendMessageToWmDirect fn_0238AE84
#define ClearTxKeyData fn_0239FC90
#define ClearTxMp fn_0238FC40
#define ClearTxData fn_0238FB90
#define OS_DisableInterrupts_MA fn_02382AC4
#define OS_RestoreInterrupts_MA fn_02382AD8
#define U32Div_MA fn_0238D7A0

extern void fn_023969D8(u16 *dest, const u16 *src);
extern void fn_02386958(u16 *dest, const u16 *addr1, const u16 *addr2, const u16 *addr3);
extern void fn_02385400(void *dest, const void *src, u32 size);
extern void *fn_02394E7C(WlHeapBufMan *man, u32 size);
extern int fn_02394DF8(WlHeapBufMan *man, void *buf);
extern int fn_02394D84(WlHeapBufMan *from, WlHeapBufMan *to, void *buf);
extern void fn_0239AB20(void *frame);
extern void fn_0239ABA0(WlHeapBufMan *from, void *frame);
extern u32 fn_0239AD50(const u16 *addr);
extern void fn_0238AB20(void *frame);
extern void fn_023A07BC(u32 pri);
extern void fn_023A06F0(void);
extern int fn_0238AE84(WlHeapBufMan *man, void *buf);
extern void fn_0239FC90(void);
extern void fn_0238FC40(void);
extern void fn_0238FB90(void);
extern u32 fn_02382AC4(void);
extern void fn_02382AD8(u32 state);
extern u32 fn_0238D7A0(u32 dividend, u32 divisor);

#endif
