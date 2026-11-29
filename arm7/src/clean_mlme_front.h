/* MLME indication issuer types for the clean ARM7 wireless candidates. */

#ifndef CLEAN_MLME_FRONT_H
#define CLEAN_MLME_FRONT_H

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

typedef struct WlHeap {
    WlHeapParam param;
    WlHeapBufMan bufMan[11];
} WlHeap;

/* Indication messages have the heap-node header before the command header. */
typedef struct WlIndHeader {
    WlHeapBuf buf;
    u16 command;
    u16 length;
} WlIndHeader;

typedef struct WlMlmePeerInd {
    WlIndHeader header;
    u16 peerMacAdrs[3];
    u16 param;
} WlMlmePeerInd;

typedef struct WlMlmeAssInd {
    WlIndHeader header;
    u16 peerMacAdrs[3];
    u16 aid;
    u16 ssidLength;
    u8 ssid[32];
} WlMlmeAssInd;

typedef struct WlMlmeBeaconLostInd {
    WlIndHeader header;
    u16 macAdrs[3];
} WlMlmeBeaconLostInd;

typedef struct WlMlmeBeaconRecvInd {
    WlIndHeader header;
    u8 reserved10[6];
    u16 gameInfoLength;
    u8 reserved18[6];
    u8 rate;
    u8 rssi;
    u8 reserved20[14];
    u16 srcMacAdrs[3];
    u8 reserved34[8];
    u8 gameInfo[128];
} WlMlmeBeaconRecvInd;

typedef struct WlRxFrame {
    u16 frameId;
    u16 station;
    u16 reserved04;
    u16 length;
    u16 status;
    u16 reserved0a;
    u16 reserved0c;
    u16 service;
    u16 frameLength;
    u16 rssi;
    u16 frameCtrl;
    u16 duration;
    u16 addr1[3];
    u16 addr2[3];
    u16 addr3[3];
    u16 seqCtrl;
} WlRxFrame;

/* The parts of the BSS and command-interface state used by this translation
 * unit.  The padding is real driver state owned by the other WL modules. */
typedef struct WlBss {
    u8 driverState00[0x90];
    u8 *gameInfo;
    u16 gameInfoLength;
    u16 gameInfoOdd;
    u16 gameInfoUpdated;
    u16 tmpttPowerSaveOff;
    u32 intervalCount;
    u16 unk_a0;
    u16 unk_a2;
    u16 fatalErr;
    u16 unk_a6;
    u16 rxDropCount;
    u16 txBufRepairCount;
    u16 txFrameRetryCount;
    u16 txResetCount;
    u16 mpTimeOutCount;
    u16 keyRestoreCount;
} WlBss;

typedef struct WlMlme {
    u8 state[0x20];
} WlMlme;

typedef struct WlCmdIf {
    void *request;
    vu16 busy;
    u16 reserved06;
} WlCmdIf;

typedef struct WlWork {
    u8 taskState00[0x140];
    WlHeap heap;
    u8 driverState1d0[0x138];
    WlBss bss;
    WlMlme mlme;
    WlCmdIf cmdIf;
} WlWork;

#define WL_WORK_ADDR 0x0380FFF4
#define wlWorkPlain (*(WlWork **)WL_WORK_ADDR)
#define wlWork (*(WlWork *volatile *)WL_WORK_ADDR)

/* Cross-TU linkage still uses the unrecovered storage names enrolled for the
 * callees.  The macros keep the bodies in production form. */
extern void *fn_02394E7C(WlHeapBufMan *man, u32 size);
extern void fn_02394FC4(u32 bits);
extern void fn_0239477C(u32 priority, u32 task);
extern void fn_023969D8(u16 *dest, const u16 *src);
extern u8 fn_02395334(const void *src);
extern void fn_02395354(void *dest, u32 value);
extern int fn_02382C80(u32 value, void *dest, u32 size);
extern void fn_02382C98(const void *src, void *dest, u32 size);
extern void SendMessageToWmDirect(WlHeapBufMan *man, void *msg);

#define AllocateHeapBuf fn_02394E7C
#define SetFatalErr fn_02394FC4
#define AddTask fn_0239477C
#define WSetMacAdrs1 fn_023969D8
#define WL_ReadByte fn_02395334
#define WL_WriteByte fn_02395354
#define MI_CpuCopy16 fn_02382C98
#define MI_CpuCopy16Source fn_02382C80

void IssueMlmeConfirm(void);
int MLME_IssueAuthIndication(const u16 *macAdrs, int algorithm);
int MLME_IssueDeAuthIndication(const u16 *macAdrs, int reason);
int MLME_IssueAssIndication(const u16 *macAdrs, u32 aid, const u8 *ssidElement);
int MLME_IssueReAssIndication(const u16 *macAdrs, u32 aid, const u8 *ssidElement);
int MLME_IssueDisAssIndication(const u16 *macAdrs, int reason);
int MLME_IssueBeaconLostIndication(const u16 *macAdrs);
int MLME_IssueBeaconSendIndication(void);
int MLME_IssueBeaconRecvIndication(WlRxFrame *frame);
void InitializeMLME(void);

#endif
