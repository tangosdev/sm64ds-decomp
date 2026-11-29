/* Shared wireless-driver types for the clean WL candidates. */

#ifndef CLEAN_WL_INTERNAL_H
#define CLEAN_WL_INTERNAL_H

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef volatile unsigned short vu16;

typedef struct OSMessageQueue OSMessageQueue;

/* The ARM7 OS thread object is owned by the OS module.  Its storage is 0x78
 * bytes in this image; the WL driver only passes its address to OS calls. */
typedef struct OSThread {
    u32 storage[30];
} OSThread;

typedef struct WlHeapBuf WlHeapBuf;
struct WlHeapBuf {
    WlHeapBuf *prev;
    WlHeapBuf *next;
    u16 owner;
    u16 magic;
};

#define WL_HEAP_BUF_MAGIC 0xBF1D
#define WL_HEAP_BUF_NONE ((WlHeapBuf *)-1)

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

typedef struct WlTask {
    vu16 next;
    vu16 queued;
    void (*func)(void);
} WlTask;

typedef struct WlApEntry {
    u16 rssi;
    u16 channel;
    u16 capaInfo;
    u16 bssid[3];
    u16 ssidLength;
    u8 ssid[32];
    u16 beaconPeriod;
    u16 lifeTime;
} WlApEntry;

typedef struct WlStation WlStation;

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
        u16 unk_8 : 8;
    } bits;
} WlParamFlags;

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

/* Only the end of WlBss is needed by these two translation units.  The
 * preceding BSS-management state occupies 0x90 bytes. */
typedef struct WlBss {
    u8 unk_00[0x90];
    u8 *gameInfo;
    u16 gameInfoLength;
    u16 gameInfoOdd;
    u16 gameInfoUpdated;
    u16 unk_9a;
} WlBss;

typedef struct WlWork {
    vu16 taskHead[4];
    vu16 taskTail[4];
    vu16 taskPriority;
    vu16 taskSelected;
    vu16 taskCurrent;
    u16 unk_16;
    OSThread thread;
    WlTask task[22];
    WlHeap heap;
    u8 unk_1d0[0x30];
    WlApEntry apList[4];
    OSMessageQueue *indicateQueue;
    OSMessageQueue *requestQueue;
    u32 dmaNo;
    u32 dmaMaxCount;
    u32 lockId;
    u8 *flashImage;
    WlParam param;
    WlBss bss;
    u8 subsystems[0x618 - 0x308 - sizeof(WlBss)];
    u32 debugLevel;
    u16 hwWorkarounds;
    u16 enableChannel;
    u8 trailing[0x678 - 0x620];
} WlWork;

typedef struct WlInitParam {
    void *work;
    void *stack;
    u32 stackSize;
    u32 priority;
    OSMessageQueue *requestQueue;
    OSMessageQueue *indicateQueue;
    u32 dmaNo;
    u32 dmaMaxSize;
    WlHeapParam heap;
    void *camTable;
    u32 camTableSize;
} WlInitParam;

#define WL_WORK_ADDR 0x0380FFF4
#define wlWork (*(WlWork *volatile *)WL_WORK_ADDR)
#define wlWorkPlain (*(WlWork **)WL_WORK_ADDR)

#endif
