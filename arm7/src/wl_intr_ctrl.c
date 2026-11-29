/* wl_intr.c ctrl-span - wireless interrupt control routines (ARM7), Marionea-shaped.
 * Reverse (Marionea) source order; byte-exact probe against SM64DS ROM.
 * Covers storage 0x02398500..0x02398A20 (ascending ROM order):
 *   InitializeIntr, CheckKeyTxEnd, MultiPollRevicedClearSeq, AdjustRingPointer,
 *   MacBugTxMp, SetParentTbttTxq, WlIntrStartRx. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef volatile unsigned short vu16;

#define WL_REG(offset) (*(vu16 *)(0x04808000 + (offset)))

/* tx queue descriptor, 0x14 bytes (SM64DS layout) */
typedef struct {
    u16 active;         /* 00 */
    u16 pendingCount;   /* 02 */
    u16 count;          /* 04 */
    u16 unk06;          /* 06 */
    u16 *frame;         /* 08: MAC-memory frame; first halfword is the tx status */
    void *heapFrame;    /* 0c */
    void (*callback)(void *frame, u32 result); /* 10 */
} WlTxDesc;

/* tx control block inside the work area at 0x3e4 (SM64DS layout) */
typedef struct {
    WlTxDesc txq[3];    /* 00: priorities 0..2 */
    WlTxDesc mp;        /* 3c: multicast/parent mp */
    WlTxDesc key[2];    /* 50: key data frames */
    u8 pad78[0x2a];
    u16 aidMask;        /* a2: hardware key station bitmap */
    u8 pada4[2];
    u16 bkKeyOut;       /* a6: latched tx-key reply id, 0xffff when idle */
} WlTxCtrl;

/* the driver's work area, partial recovery at SM64DS offsets */
typedef struct {
    u8 pad000[0x360];
    u16 bssid[3];           /* 360 */
    u8 pad366[0x396 - 0x366];
    u16 rxBufSize;          /* 396 */
    u8 pad398[0x3ba - 0x398];
    u16 notPollTxErrCount;  /* 3ba */
    u8 pad3bc[0x3e4 - 0x3bc];
    WlTxCtrl txCtrl;        /* 3e4 */
    u8 pad48c[0x61c - (0x3e4 + 0xa8)];
    u16 wlOperation;        /* 61c */
} WlWork;

#define wlMan (*(WlWork **)0x0380FFF4)

#define GET_TX_BUF_ADDR(p) ((((u32)(p) & 0x3FFF) >> 1) | 0x8000)

extern u32 fn_02380884(u32);   /* OS_DisableIrqMask */
extern int fn_023808C0(int);    /* OS_EnableIrqMask */
extern void fn_02380978(int, int); /* OS_SetIrqFunction */
extern void fn_0239477C(int, int); /* AddTask */
extern void fn_0239FA98(int);   /* ResetTxqPri */
extern void fn_0239FCD4(int);   /* TxEndKeyData */
extern void WlIntr(void);
extern void WlIntrMpEnd(int);

void *AdjustRingPointer(void *p);
void MultiPollRevicedClearSeq(void);

/* 0x02398780 WlIntrStartRx: RX start. When an mp frame for this station starts
 * arriving while tx of the key data frame is busy, stop the tx; the reply id is
 * latched in bkKeyOut and restored by MultiPollRevicedClearSeq. */
void WlIntrStartRx(void) {
    u32 i, tm;
    u16 *p;
    u16 curr, delt;

    WL_REG(0x010) = 0x40;
    if (!(wlMan->wlOperation & 0x20))
        return;
    if (wlMan->txCtrl.bkKeyOut != 0xFFFF)
        return;
    if ((WL_REG(0x19C) & 3) != 3)
        return;
    if ((int)WL_REG(0x268) < (int)(((u32)WL_REG(0x050) >> 1) & 0xFFF))
        return;
    curr = (u16)WL_REG(0x054);
    p = (u16 *)0x04804000 + curr;
    p = (u16 *)AdjustRingPointer(p + 4);
    p = (u16 *)AdjustRingPointer(p + 2);
    if ((*p & 0xE7FF) != 0x228)
        return;
    p = (u16 *)AdjustRingPointer(p + 1);
    tm = WL_REG(0x0F8) - 0x10000;
    for (;;) {
        delt = (u16)(WL_REG(0x268) - curr);
        if (delt & 0x8000)
            delt = (u16)(delt + ((u32)wlMan->rxBufSize >> 1));
        if (delt > 0xE)
            break;
        if ((u16)(WL_REG(0x0F8) - tm) > 0x40)
            return;
    }
    p += 4;
    for (i = 0; i < 3; i++) {
        p = (u16 *)AdjustRingPointer(p);
        if (*p++ != wlMan->bssid[i])
            return;
    }
    p = (u16 *)AdjustRingPointer(p + 5);
    for (;;) {
        delt = (u16)(WL_REG(0x268) - curr);
        if (delt & 0x8000)
            delt = (u16)(delt + ((u32)wlMan->rxBufSize >> 1));
        if (delt > 0x14)
            break;
        if ((u16)(WL_REG(0x0F8) - tm) > 0x70)
            return;
    }
    if (*p & wlMan->txCtrl.aidMask)
        return;
    wlMan->txCtrl.bkKeyOut = WL_REG(0x098);
    WL_REG(0x0B4) = 0x40;
    ++wlMan->notPollTxErrCount;
    while ((WL_REG(0x19C) & 3) == 3) {
    }
    WL_REG(0x244) |= 0x40;
    WL_REG(0x244) &= ~0x40;
    WL_REG(0x228) = 8;
    WL_REG(0x228) = 0;
    MultiPollRevicedClearSeq();
}

/* 0x023986F4 SetParentTbttTxq: reset priority queues 1/0, drop the ones whose
 * frame is done; queue task 14 when one still has a frame, then always task 20. */
void SetParentTbttTxq(void) {
    u32 bTask = 0;

    fn_0239FA98(1);
    fn_0239FA98(0);
    if (*(u16 *)wlMan->txCtrl.txq[1].frame)
        bTask = 1;
    else
        wlMan->txCtrl.txq[1].active = 0;
    if (*(u16 *)wlMan->txCtrl.txq[0].frame)
        bTask = 1;
    else
        wlMan->txCtrl.txq[0].active = 0;
    if (bTask)
        fn_0239477C(0, 14);
    fn_0239477C(0, 20);
}

/* 0x02398688 MacBugTxMp: hardware workaround polling the tx sequence number. */
void MacBugTxMp(void) {
    u32 x, i;
    u16 seqCtrl, seqCtrl2;

    x = fn_02380884(0x1000000);
    seqCtrl = WL_REG(0x210);
    WL_REG(0x244) = 0x1000;
    for (i = 100; i; --i) {
        seqCtrl2 = WL_REG(0x210);
        if (seqCtrl != seqCtrl2)
            break;
    }
    WL_REG(0x244) = 0;
    WlIntrMpEnd(0);
    fn_023808C0(x);
}

/* 0x02398660 AdjustRingPointer: clamp a MAC-memory ring pointer back by the
 * ring size once it reaches the end of the rx buffer. */
void *AdjustRingPointer(void *p) {
    if (p >= (void *)0x04805F60)
        p = (u8 *)p - wlMan->rxBufSize;
    return p;
}

/* 0x023985F4 MultiPollRevicedClearSeq: restore the txbuf reply register that
 * WlIntrStartRx borrowed for the latched key-data frame. */
void MultiPollRevicedClearSeq(void) {
    u16 bkKeyIn;

    if (wlMan->txCtrl.bkKeyOut != 0xFFFF) {
        bkKeyIn = WL_REG(0x094);
        WL_REG(0x094) = wlMan->txCtrl.bkKeyOut;
        WL_REG(0x030) |= 0x80;
        WL_REG(0x094) = bkKeyIn;
        wlMan->txCtrl.bkKeyOut = 0xFFFF;
    }
}

/* 0x0239852C CheckKeyTxEnd: poll both key-data tx queues; if the hardware has
 * moved past a frame whose tx status is set, finish it and report. */
int CheckKeyTxEnd(void) {
    WlTxCtrl *pTxCtrl = &wlMan->txCtrl;

    if (pTxCtrl->key[0].active != 0
        && (*pTxCtrl->key[0].frame & 1) != 0
        && GET_TX_BUF_ADDR(pTxCtrl->key[0].frame) != WL_REG(0x098)) {
        fn_0239FCD4((int)&pTxCtrl->key[0]);
        return 1;
    }
    if (pTxCtrl->key[1].active != 0
        && (*pTxCtrl->key[1].frame & 1) != 0
        && GET_TX_BUF_ADDR(pTxCtrl->key[1].frame) != WL_REG(0x098)) {
        fn_0239FCD4((int)&pTxCtrl->key[1]);
        return 1;
    }
    return 0;
}

/* 0x02398500 InitializeIntr: register the wireless interrupt handler and
 * enable its irq line. */
void InitializeIntr(void) {
    fn_02380978(0x1000000, (int)WlIntr);
    fn_023808C0(0x1000000);
}
