/* TX end callback for the PS-Poll queue (TxqEndPsPoll). */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef volatile unsigned short vu16;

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

typedef struct WlTxHeapFrame WlTxHeapFrame;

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
    WlTxDesc txq[6];
    WlTxDesc beacon;
    u32 pendingFlags;
    void *mpState;
    u16 mpInterval;
    u16 mpPeriod;
    u16 mpBitmap;
    u16 mpAnsweredBitmap;
    u16 mpPayloadBytes;
    u16 mpRetryLimit;
    u16 mpLastRemainBitmap;
    u16 unk_a2;
    u16 savedTxPointer;
    u16 unk_a6;
    u16 mpRetryOverCount;
    u16 mpEndCount;
    u16 mpEndPendingCount;
    u16 txTimeOutCount;
} WlTxCtrl;

typedef struct WlCounter {
    struct {
        u32 success;
        u32 failed;
        u32 retry;
        u32 ackErr;
        u32 unicast;
        u32 multicast;
        u32 wep;
        u32 beacon;
    } tx;
    struct {
        u32 rts;
        u32 fragment;
        u32 unicast;
        u32 multicast;
        u32 wep;
        u32 beacon;
        u32 fcsErr;
        u32 duplicateErr;
        u32 mpDuplicateErr;
        u32 icvErr;
        u32 fcErr;
        u32 lengthErr;
        u32 plcpErr;
        u32 bufOvfErr;
        u32 pathErr;
        u32 rateErr;
        u32 fcsOk;
    } rx;
    struct {
        u32 txMp;
        u32 txKey;
        u32 txNull;
        u32 rxMp;
        u32 rxMpAck;
        u32 keyResponseErr[15];
    } multiPoll;
} WlCounter;

typedef struct WlWork {
    u8 unk_000[0x3e4];
    WlTxCtrl txCtrl;
    u8 unk_494[0x60]; /* RX control and CAM state in the full work struct. */
    WlCounter counter;
} WlWork;

#define WL_WORK_ADDR 0x0380FFF4
#define wlWork (*(WlWork *volatile *)WL_WORK_ADDR)

void TxqEndPsPoll(void *arg, u32 next) {
    WlTxFrame *frame = arg;
    WlCounter *counter = &wlWork->counter;
    u16 retry = frame->retry & 0xff;

    counter->tx.retry += retry;
    if (frame->status & 2) {
        counter->tx.failed++;
    } else {
        counter->tx.success++;
        counter->tx.unicast++;
    }
    wlWork->txCtrl.txq[2].active = 0;
}
