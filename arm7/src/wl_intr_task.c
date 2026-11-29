/* wl_intr_task.c - wireless interrupt task routines (ARM7), Marionea-shaped.
 * Reverse (Marionea) source order; byte-exact against SM64DS ROM. */


typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef volatile unsigned short vu16;
typedef volatile unsigned int vu32;

#define WL_REG(offset) (*(vu16 *)(0x04808000 + (offset)))

unsigned short *fn_023999D0(unsigned short *, int);
int fn_02399A44(void);
void fn_02399B30(void);
void fn_02399C24(void);
void fn_0239A00C(void);
int fn_0239A230(void);

extern int fn_02394E7C();
extern void fn_02395434(unsigned short *, unsigned short *, int);
extern int fn_023A06F0(void);
extern int fn_023A07BC(int);
extern void fn_02396CF0(void);
extern void fn_0239AE84(int, int);
extern void fn_02394FC4(int);
extern void fn_02394D84(int, int, int);
extern void fn_02394DF8(int, int);
extern void fn_0239477C(int, int);
extern void fn_023A2F48(unsigned short *);
extern void fn_023A3848(unsigned short *);
extern int fn_023A3A3C(unsigned short *);
extern int fn_023A3714(unsigned short *);
extern void fn_0239F108(void);
extern int fn_0239B3A4(void);
extern int *dat_0380FFF4;

/* ---- genuine-shaped wireless driver types (SM64DS offsets) ---- */

typedef struct {
    u32 prev;
    u32 next;
    u16 owner;
    u16 magic;
} WlHeapBuf;

typedef struct {
    WlHeapBuf *first;
    WlHeapBuf *last;
    u16 count;
    u16 id;
} WlHeapBufMan;

typedef union {
    u16 Data;
    struct {
        u16 Version : 2;
        u16 Type : 2;
        u16 SubType : 4;
        u16 ToDS : 1;
        u16 FromDS : 1;
        u16 MoreFrag : 1;
        u16 Retry : 1;
        u16 PowerMan : 1;
        u16 MoreData : 1;
        u16 WEP : 1;
        u16 Order : 1;
    } Bit;
} FRAME_CTRL;

typedef union {
    u16 Data;
    struct {
        u16 FragNum : 4;
        u16 SeqNum : 12;
    } Bit;
} SEQ_CTRL;

typedef struct {
    FRAME_CTRL FrameCtrl;
    u16 DurationID;
    u16 Adrs1[3];
    u16 Adrs2[3];
    u16 Adrs3[3];
    SEQ_CTRL SeqCtrl;
} DATA_HEADER;

typedef struct {
    u16 Status;
    u16 NextBnry;
    u16 TimeStamp;
    u16 Service_Rate;
    u16 MPDU;
    u16 rsv_RSSI;
} RX_MAC_HEADER;

typedef struct {
    RX_MAC_HEADER MacHeader;
    DATA_HEADER Dot11Header;
} RXFRM_MAC;

typedef struct {
    u16 FrameId;
    u16 CamAdrs;
    u16 FrameTime;
    u16 Length;
    RX_MAC_HEADER MacHeader;
    DATA_HEADER Dot11Header;
} RXFRM;


/* the driver's work area, partial recovery at SM64DS offsets */
typedef struct {
    u8 pad000[0x140];
    struct {
        u8 param[0xC];
        WlHeapBufMan bufMan[11];
    } heap;                 /* 140, bufMan at 14c */
    u8 pad1d0[0x316 - 0x1d0];
    u16 powerStateLo;       /* 316: bit 1 tested in RxEndTask case 12 */
    u8 pad318[0x388 - 0x318];
    u16 txLifeTime;         /* 388 */
    u8 pad38a[0x396 - 0x38a];
    u16 rxBufSize;          /* 396 */
    u8 pad398[0x3a2 - 0x398];
    u16 tmpttPowerSaveOff;  /* 3a2 */
    u32 intervalCount;      /* 3a4 */
    u8 pad3a8[0x498 - 0x3a8];
    u16 lastMpSeq;          /* 498 */
    u16 icvOkCntFlag;       /* 49a */
    u16 readIndex;          /* 49c */
    u8 pad49e[0x4f4 - 0x49e];
    u32 counter[45];        /* 4f4: counter[28]=564 rxMp, [29]=568 rxMpAck, [25]=558 txMp */
    u8 pad5a8[0x61c - 0x5a8];
    u16 wlOperation;        /* 61c: bit 3 (8): wep icv check, bit 0 (1): rx ring clear */
} WlWork;

#define wlMan (*(WlWork **)0x0380FFF4)


/* queue a received packet to a heap manager and wake its task */
static inline void QueueRxPacket(WlHeapBufMan *from, WlHeapBufMan *to, WlHeapBuf *packet, u32 priority, u32 task) {
    fn_02394D84((int)from, (int)to, (int)packet);
    fn_0239477C(priority, task);
}

/* 0x0239A230 WlIntrTxBeaconTask */
int fn_0239A230(void)
{
    unsigned short *q;
    unsigned int result;

    q = (unsigned short *)((int)dat_0380FFF4 + 0x300);
    if (q[0x50] != 0)
        fn_0239F108();
    q = (unsigned short *)((int)dat_0380FFF4 + 0x200);
    result = ((unsigned int)q[0x7F] << 25) >> 31;
    if (result)
        return fn_0239B3A4();
    return result;
}

/* 0x0239A00C WlIntrTxEndTask */
typedef struct {
    unsigned short status;
    unsigned short clientBits;
    unsigned short retry;
    unsigned short reqRate;
    unsigned short rate;
    unsigned short length;
    unsigned short frameCtrl;
    unsigned short duration;
} WlTxFrame;

typedef struct {
    unsigned short deAuthAction;
    unsigned short station;
    unsigned short time;
    unsigned short bodyLength;
    WlTxFrame frame;
} WlTxHeapFrame;

typedef struct {
    unsigned short active;
    unsigned short pendingCount;
    unsigned short count;
    unsigned short unk_06;
    unsigned char *frame;
    WlTxHeapFrame *heapFrame;
    void (*callback)(void *frame, unsigned int result);
} WlTxDesc;

void fn_0239A00C(void) {
    char *txqbase = *(char **)0x0380FFF4 + 0x3E4;
    int i;
    WlTxDesc *desc;
    unsigned int diff;

    for (i = 2; i >= 0; i--) {
        desc = &((WlTxDesc *)(*(char **)0x0380FFF4 + 0x3E4))[i];
        if (*(volatile unsigned short *)(0x048080A0 + i * 4) & 0x8000)
            continue;
        if (!desc->active)
            continue;
        if (desc->heapFrame) {
            desc->heapFrame->frame.status = ((WlTxFrame *)desc->frame)->status;
            desc->heapFrame->frame.frameCtrl = ((WlTxFrame *)desc->frame)->frameCtrl;
            if (((WlTxFrame *)desc->frame)->frameCtrl & 0x4000) {
                WlTxFrame *frame = (WlTxFrame *)desc->frame;
                if (*(unsigned short *)(*(char **)0x0380FFF4 + 0x61C) & 8) {
                    unsigned short *icv = (unsigned short *)(((unsigned int)&frame->frameCtrl + frame->length - 7) & ~1u);
                    if (icv[0] == 0 && icv[1] == 0) {
                        diff = (unsigned short)(*(unsigned int *)(*(char **)0x0380FFF4 + 0x3A4) - desc->heapFrame->time);
                        *(volatile unsigned short *)0x04808032 = 0;
                        *(volatile unsigned short *)0x04808032 = 0x8000;
                        *(unsigned short *)(*(char **)0x0380FFF4 + 0x3B6) += 1;
                        if (diff > *(unsigned short *)(*(char **)0x0380FFF4 + 0x388)) {
                            desc->heapFrame->frame.status = 2;
                            desc->count++;
                            *(unsigned short *)(txqbase + 0xB0) += 1;
                            desc->callback(desc->heapFrame, 1);
                            continue;
                        }
                        desc->heapFrame->frame.retry = 0;
                        *(volatile unsigned short *)(0x048080A0 + i * 4) |= 0x8000;
                        continue;
                    }
                }
                desc->heapFrame->frame.retry += (unsigned short)(frame->retry & 255);
            } else {
                desc->heapFrame->frame.retry = ((WlTxFrame *)desc->frame)->retry & 255;
            }
            desc->count++;
            desc->callback(desc->heapFrame, 2);
        } else {
            desc->count++;
            desc->callback(desc->frame, 3);
        }
    }
}

/* 0x02399C24 WlIntrRxEndTask: genuine Marionea-typed body */
void fn_02399C24(void) {
    u32 i;
    RXFRM_MAC *pMFrm;
    RXFRM *pFrm;
    u32 bnry, length, status, bRelease, next_bnry;
    u16 *pClr;
    u32 j;

    for (i = 0;; i++) {
        bnry = WL_REG(0x05A);
        if (bnry == wlMan->readIndex)
            return;
        pMFrm = (RXFRM_MAC *)((u16 *)0x04804000 + bnry);
        if ((u32)&pMFrm->MacHeader.NextBnry < 0x04805F60)
            next_bnry = pMFrm->MacHeader.NextBnry;
        else
            next_bnry = *(u16 *)((u8 *)&pMFrm->MacHeader.NextBnry - wlMan->rxBufSize);
        if (pMFrm->MacHeader.Status == 0xFFFF) {
            WL_REG(0x05A) = next_bnry;
            continue;
        }
        if ((u32)&pMFrm->MacHeader.MPDU < 0x04805F60)
            length = pMFrm->MacHeader.MPDU;
        else
            length = *(u16 *)((u8 *)&pMFrm->MacHeader.MPDU - wlMan->rxBufSize);
        pFrm = (RXFRM *)fn_023999D0((unsigned short *)pMFrm, length);
        WL_REG(0x05A) = next_bnry;
        if (!pFrm) {
            if ((pMFrm->MacHeader.Status & 0xF) == 0xC)
                fn_02394FC4(16);
            else
                fn_02394FC4(8);
        } else {
            if ((wlMan->wlOperation & 8) && (pFrm->Dot11Header.FrameCtrl.Data & 0x4000))
                wlMan->icvOkCntFlag = 0;
            status = pFrm->MacHeader.Status;
            bRelease = 1;
            if (status & 0x200) {
                if (pFrm->Dot11Header.FrameCtrl.Bit.MoreFrag == 1 || pFrm->Dot11Header.SeqCtrl.Bit.FragNum != 0) {
                    bRelease = 0;
                    QueueRxPacket(&wlMan->heap.bufMan[0], &wlMan->heap.bufMan[8],
                                  (WlHeapBuf *)((u8 *)pFrm - 16), 2, 9);
                }
            } else {
                switch (status & 0xF) {
                case 8:
                    if ((pFrm->Dot11Header.FrameCtrl.Data & 0xF) == 8) {
                        bRelease = 0;
                        QueueRxPacket(&wlMan->heap.bufMan[0], &wlMan->heap.bufMan[5],
                                      (WlHeapBuf *)((u8 *)pFrm - 16), 2, 6);
                    }
                    break;
                case 1:
                    if (pFrm->Dot11Header.FrameCtrl.Data == 0x80)
                        fn_023A2F48((unsigned short *)pFrm);
                    break;
                case 0:
                    if ((pFrm->Dot11Header.FrameCtrl.Data & 0xF) == 0) {
                        bRelease = 0;
                        QueueRxPacket(&wlMan->heap.bufMan[0], &wlMan->heap.bufMan[7],
                                      (WlHeapBuf *)((u8 *)pFrm - 16), 1, 7);
                    }
                    break;
                case 5:
                    if ((pFrm->Dot11Header.FrameCtrl.Data & 0xE7FF) == 0xA4) {
                        bRelease = 0;
                        QueueRxPacket(&wlMan->heap.bufMan[0], &wlMan->heap.bufMan[7],
                                      (WlHeapBuf *)((u8 *)pFrm - 16), 1, 7);
                    }
                    break;
                case 14:
                case 15:
                    if ((pFrm->Dot11Header.FrameCtrl.Data & 0xE7BF) == 0x118)
                        fn_023A3848((unsigned short *)pFrm);
                    break;
                case 12:
                    if ((pFrm->Dot11Header.FrameCtrl.Data & 0xE7FF) == 0x228) {
                        if (((u32)(wlMan->powerStateLo << 30) >> 31) == 0)
                            WL_REG(0x03C) = 1;
                        wlMan->counter[28]++;
                        bRelease = fn_023A3A3C((unsigned short *)pFrm);
                    }
                    break;
                case 13:
                    if ((pFrm->Dot11Header.FrameCtrl.Data & 0xE7FF) == 0x218) {
                        wlMan->counter[29]++;
                        bRelease = fn_023A3714((unsigned short *)pFrm);
                    }
                    break;
                }
            }
            if (bRelease)
                fn_02394DF8((int)&wlMan->heap.bufMan[0], (int)((u8 *)pFrm - 16));
            if (wlMan->wlOperation & 1) {
                pClr = (u16 *)pMFrm;
                for (j = 0; j < 7; j++) {
                    if ((u32)pClr >= 0x04805F60)
                        pClr = (u16 *)((u8 *)pClr - wlMan->rxBufSize);
                    *pClr++ = 0xFFFF;
                }
            }
        }
    }
}

/* 0x02399B30 WlIntrMpEndTask */
struct Sub300_9B30 {
    unsigned char pad00[0xA2];
    unsigned short fA2;
};

struct Sub3E4_9B30 {
    unsigned char pad00[0x3C];
    unsigned short f3C;
    unsigned char pad3E[2];
    unsigned short f40;
    unsigned char pad42[2];
    int f44;
    unsigned char pad48[0x48];
    int f90;
    unsigned char pad94[0xC];
    unsigned short fA0;
};

struct Base_9B30 {
    unsigned char pad00[0x300];
    struct Sub300_9B30 s3;
    unsigned char pad3A4[0x40];
    struct Sub3E4_9B30 sE;
};


void fn_02399B30(void) {
    struct Sub3E4_9B30 *v0;
    int *v1;
    unsigned short v2;

    v0 = &((struct Base_9B30 *)*(int *)0x380FFF4)->sE;
    if (*(unsigned short *)(v0->f90 + 0x10) != *(unsigned short *)(v0->f44 + 2))
        fn_02399C24();
    v2 = *(unsigned short *)(v0->f44 + 4) & 0xFF;
    if (v2 != 0)
        *(int *)(*(int *)0x380FFF4 + 0x558) += v2;
    else
        ++*(int *)(*(int *)0x380FFF4 + 0x558);
    ++v0->f40;
    *(unsigned short *)(v0->f90 + 0x12) =
        *(unsigned short *)(v0->f90 + 0x10) ^ *(unsigned short *)(v0->f44 + 2);
    v0->fA0 = *(unsigned short *)(v0->f90 + 0x10);
    v0->f3C = 0;
    v1 = (int *)0x380FFF4;
    if (((struct Base_9B30 *)*v1)->s3.fA2 != 0)
        fn_02396CF0();
    fn_0239AE84(*(int *)0x380FFF4 + 0x14C, v0->f90);
}

/* 0x02399A44 SetParentTbttTxqTask */
struct Sub100_9A44 {
    unsigned char pad00[0x60];
    unsigned short f60;
    unsigned char pad62[0xA];
    unsigned short f6C;
    unsigned char pad6E[0xA];
    unsigned short f78;
};

struct Sub400_9A44 {
    unsigned char pad00[0xEA];
    unsigned short fEA, fEC, fEE;
};

struct Base_9A44 {
    unsigned char pad00[0x100];
    struct Sub100_9A44 s1;
    unsigned char pad180[0x286];
    struct Sub400_9A44 s4;
};


int fn_02399A44(void) {
    int result;
    int *v1;

    if (*(unsigned short *)0x4808088 == 0 && ((struct Base_9A44 *)*(int *)0x380FFF4)->s1.f78 != 0) {
        *(unsigned short *)0x48080AE = 8;
        return fn_023A06F0();
    }
    v1 = (int *)0x380FFF4;
    if ((((struct Base_9A44 *)*v1)->s4.fEA & ~((struct Base_9A44 *)*v1)->s4.fEE) == 0) {
        *(unsigned short *)0x48080AE = 8;
        if (((struct Base_9A44 *)*v1)->s1.f78 != 0)
            fn_023A06F0();
    }
    *(unsigned short *)0x48080AE = 5;
    if (((struct Base_9A44 *)*(int *)0x380FFF4)->s1.f6C != 0)
        fn_023A07BC(1);
    result = ((struct Base_9A44 *)*(int *)0x380FFF4)->s1.f60;
    if (result != 0)
        return fn_023A07BC(0);
    return result;
}

/* 0x023999D0 TakeoutRxFrame */
unsigned short *fn_023999D0(unsigned short *a1, int a2) {
    int v4;
    unsigned short *v6;
    v4 = fn_02394E7C((unsigned short *)(*(int *)0x380FFF4 + 0x14C), a2 + 0x22);
    if (v4 == 0)
        return 0;
    v6 = (unsigned short *)(v4 + 0x10);
    fn_02395434(v6 + 4, a1, a2 + 0xC);
    v6[3] = a2 - 0x18;
    v6[7] = ((unsigned char)v6[7] | (unsigned int)((unsigned char)v6[9] << 16) >> 8);
    return v6;
}
