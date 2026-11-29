/* RxBeaconFrame: beacon/probe-response receive processing (Marionea RxCtrl.c
 * lineage). The volatile zero feeding the element-scan clear is load-bearing
 * for the original register allocation; whether it is period-authentic source
 * or a compiler artifact of a shape not yet found is unresolved.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

typedef union CAPA_INFO {
    u16 Data;
    struct {
        u16 ESS : 1;
        u16 IBSS : 1;
        u16 CFPollable : 1;
        u16 CFPollRequest : 1;
        u16 Privacy : 1;
        u16 ShortPreamble : 1;
        u16 rsv : 10;
    } Bit;
} CAPA_INFO;

typedef struct FIRM_HEADER {
    u16 FrameId;
    u16 CamAdrs;
    u16 FrameTime;
    u16 Length;
} FIRM_HEADER;

typedef union MAC_HEADER {
    struct {
        u16 Status;
        u16 Status2;
        u16 rsv_RetryCount;
        u16 rsv_AppRate;
        u16 Service_Rate;
        u16 MPDU;
    } Tx;
    struct {
        u16 Status;
        u16 NextBnry;
        u16 TimeStamp;
        u16 Service_Rate;
        u16 MPDU;
        u16 rsv_RSSI;
    } Rx;
} MAC_HEADER;

typedef union FRAME_CTRL {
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

typedef union SEQ_CTRL {
    u16 Data;
    struct {
        u16 FragNum : 4;
        u16 SeqNum : 12;
    } Bit;
} SEQ_CTRL;

typedef struct MAN_HEADER {
    FRAME_CTRL FrameCtrl;
    u16 Duration;
    u16 DA[3];
    u16 SA[3];
    u16 BSSID[3];
    SEQ_CTRL SeqCtrl;
} MAN_HEADER;

typedef struct DATA_HEADER {
    FRAME_CTRL FrameCtrl;
    u16 DurationID;
    u16 Adrs1[3];
    u16 Adrs2[3];
    u16 Adrs3[3];
    SEQ_CTRL SeqCtrl;
} DATA_HEADER;

typedef struct RXFRM {
    FIRM_HEADER FirmHeader;
    MAC_HEADER MacHeader;
    DATA_HEADER Dot11Header;
    u8 Body[4];
} RXFRM;

typedef struct RxBeaconBody {
    u32 TimeStamp[2];
    u16 BeaconInterval;
    CAPA_INFO CapaInfo;
    u8 Buf[54];
    u8 pad[2];
} RxBeaconBody;

typedef struct BEACON_FRAME {
    FIRM_HEADER FirmHeader;
    MAC_HEADER MacHeader;
    MAN_HEADER Dot11Header;
    RxBeaconBody Body;
} BEACON_FRAME;



extern int fn_0239AC04(u16 *mac);                 /* CAM_SearchAdd */
extern void fn_0239A96C(u16 cam, u16 rssi);       /* CAM_SetRSSI */
extern void fn_02382CB4(int zero, void *dst, int size);
extern void fn_023A17C8(void *chk);               /* ElementChecker */
extern u8 fn_02395334(const void *p);             /* WL_ReadByte */
extern void RxProbeResFrame(BEACON_FRAME *frame, void *chk);
extern void fn_023954C4(void);                    /* ClearTimeOut */
extern void fn_023970C8(u32 channel, u32 flag);   /* WSetChannel */
extern void fn_023979B0(u16 value, u32 flag);     /* WSetActiveZoneTime */
extern void fn_02397468(u16 value);               /* WSetDTIMPeriod */
extern void fn_023974A8(u16 value);               /* WSetBeaconPeriod */
extern void fn_023969D8(u16 *dst, u16 *src);      /* WSetMacAdrs1 */
extern void fn_0239477C(int pri, int task);       /* AddTask */
extern void fn_02382C98(const void *src, void *dst, u32 size);
extern int fn_02382AC4(void);                     /* OS_DisableInterrupts */
extern void fn_02382AD8(int mask);                /* OS_RestoreInterrupts */
extern void fn_0239F6D8(void);                    /* TxPsPollFrame */
extern void fn_02396EFC(u32 state);               /* WSetPowerState */
extern void MLME_IssueBeaconRecvIndication(BEACON_FRAME *frame);
extern void fn_023A40DC(u32 channel, BEACON_FRAME *frame, void *ssid); /* UpdateApList */


typedef struct CF_PARAM_ELEMENT {
    u8 ID;
    u8 Length;
    u8 CFPCount;
    u8 CFPPeriod;
    union { u16 u16; u8 u8[2]; } CFPMaxDuration;
    union { u16 u16; u8 u8[2]; } CFPDurRemain;
} CF_PARAM_ELEMENT;

typedef struct TIM_ELEMENT {
    u8 ID;
    u8 Length;
    u8 DTIMCount;
    u8 DTIMPeriod;
    u8 BitmapCtrl;
    u8 VitrualBitmap[5];
} TIM_ELEMENT;

typedef struct GAME_INFO_ELEMENT {
    u8 ID;
    u8 Length;
    u8 OUI[3];
    u8 SubType;
    u8 ActZone[2];
    u8 VTSF[2];
    u8 GameInfo[3];
} GAME_INFO_ELEMENT;

typedef struct SSID_ELEMENT {
    u8 ID;
    u8 Length;
    u8 SSID[32];
} SSID_ELEMENT;

typedef struct RxBeaconElements {
    u8 *elements;
    u16 rxStatus;
    u16 capaInfo;
    u16 length;
    u16 match;
    u16 found;
    u16 activeZone;
    u16 vtsf;
    u16 channel;
    u16 rateBasic;
    u16 rateSupport;
    SSID_ELEMENT *ssid;
    CF_PARAM_ELEMENT *cf;
    TIM_ELEMENT *tim;
    GAME_INFO_ELEMENT *gameInfo;
} RxBeaconElements;

typedef struct RxBeaconBssFlags {
    u16 powerMgtMode : 1;
    u16 powerState : 1;
    u16 bSynchro : 1;
    u16 flag3 : 1;
    u16 flag4 : 1;
    u16 flag5 : 1;
    u16 bFirstTbtt : 1;
    u16 rest : 9;
} RxBeaconBssFlags;

#define WLWORK (*(u8 **)0x0380FFF4)
#define W16(addr) (*(volatile u16 *)(addr))

typedef struct RxCamStation {
    u16 state;
    u16 aid;
    u16 macAdrs[3];
    u16 rssi;
    u16 capaInfo;
    u16 authSeed;
    u16 supRate;
    u16 unk12;
    u16 lastSeqCtrl;
    u16 frameCount;
    u16 timer;
    u16 lifeTime;
} RxCamStation;

typedef struct RxConfigParam {
    RxCamStation *pCAM;      /* +0x00 */
    u16 pad04[13];           /* +0x04..0x1d */
    u16 flags;               /* +0x1e */
    u16 ActiveZone;          /* +0x20 */
    u16 pad22[3];            /* +0x22..0x27 */
} RxConfigParam;             /* size 0x28 */

typedef union RxWorkFlags {
    u16 Data;
    RxBeaconBssFlags Bit;
} RxWorkFlags;

typedef struct RxWorkParam {
    u16 reserved00[4];       /* +0x00 */
    u16 STA;                 /* +0x08 */
    u16 RSSI;                /* +0x0a */
    u16 Mode;                /* +0x0c */
    RxWorkFlags flags;       /* +0x0e */
    u16 field10;             /* +0x10 */
    u16 SSIDLength;          /* +0x12 */
    u8 pad14[0x4a];          /* +0x14..0x5d */
    u16 AID;                 /* +0x5e */
    u16 pad60;               /* +0x60 */
    u16 BeaconPeriod;        /* +0x62 */
    u16 pad64[3];            /* +0x64..0x69 */
    u16 DTIMCount;           /* +0x6a */
    u16 pad6c[4];            /* +0x6c..0x73 */
    u16 BeaconLostCnt;       /* +0x74 */
    u16 pad76[6];            /* +0x76..0x81 */
    u16 bExistTIM;           /* +0x82 */
    u8 pad84[12];            /* +0x84..0x8f */
    void *GameInfoAdrs;      /* +0x90 */
    u16 GameInfoLength;      /* +0x94 */
    u16 GameInfoAlign;       /* +0x96 */
    u8 pad98[0x1c];          /* +0x98..0xb3 */
} RxWorkParam;               /* size 0xb4 */

typedef struct RxHeapBufMan {
    void *Head;
    void *Tail;
    u16 Count;
    u16 Flag;
} RxHeapBufMan;

typedef struct RxHeapMan {
    u8 pad00[0x18];
    RxHeapBufMan TxPri[3];
    u8 rest[0x84];
} RxHeapMan;                 /* size 0xc0 */

typedef struct RxMLMEMan {
    u16 State;               /* +0x00 */
    u16 pad02;               /* +0x02 */
    u16 MaxConfirmLength;    /* +0x04 */
    u16 ChannelCount;        /* +0x06 */
    u8 pad08[0x10];          /* +0x08..0x17 */
    void *pReq;              /* +0x18 */
    void *pCfm;              /* +0x1c */
} RxMLMEMan;                 /* size 0x20 */

typedef struct RxScanReq { u8 pad[0x38]; u16 scanType; } RxScanReq;
typedef struct RxAuthCfm { u8 pad[8]; u16 peerMacAdrs[3]; } RxAuthCfm;

typedef struct RxCounterRx { u32 pad[5]; u32 beacon; } RxCounterRx;
typedef struct RxCounter { u8 tx[0x20]; RxCounterRx rx; } RxCounter;

typedef struct RxWlMan {
    u8 pad000[0x140];
    RxHeapMan HeapMan;       /* +0x140 */
    u8 pad200[0xe0];         /* through +0x2df */
    RxConfigParam Config;    /* +0x2e0, size 0x28 */
    RxWorkParam Work;        /* +0x308, size 0xb4 */
    RxMLMEMan MLME;          /* +0x3bc, size 0x20 */
    u8 pad3dc[0x118];        /* through +0x4f3 */
    RxCounter Counter;       /* +0x4f4; rx.beacon at +0x528 */
} RxWlMan;

#define wlMan (*(RxWlMan **)0x0380FFF4)


static inline void CAM_UpdateLifeTimeInline(u32 index) {
    RxCamStation *sta = &wlMan->Config.pCAM[index];
    sta->timer = sta->lifeTime;
}

void RxBeaconFrame(RXFRM *pFrm) {
    RxBeaconBody *pBeacon;
    u32 n, n1, n2, ofst;
    u64 lltsf;
    u32 cam_adrs;
    u32 BodyLen;
    u16 *ptsf;
    u16 t1[4], t2[4];
    u16 *pWork;
    u16 mode;
    RxBeaconElements elementCheck;
    volatile int zero;

    ++*(u32 *)(WLWORK + 0x528);
    cam_adrs = fn_0239AC04(pFrm->Dot11Header.Adrs2);
    pFrm->FirmHeader.CamAdrs = (u16)cam_adrs;
    if (cam_adrs == 0xFF)
        return;
    fn_0239A96C(cam_adrs, pFrm->MacHeader.Rx.rsv_RSSI);
    pBeacon = (RxBeaconBody *)pFrm->Body;
    BodyLen = pFrm->FirmHeader.Length;
    if (BodyLen <= 12)
        return;

    zero = 0;
    fn_02382CB4(zero, &elementCheck, sizeof(elementCheck));
    elementCheck.elements = pBeacon->Buf;
    elementCheck.length = (u16)(BodyLen - 12);
    elementCheck.match = 2;
    if (*(u16 *)(WLWORK + 0x31A) == 0)
        elementCheck.match |= 1;
    elementCheck.found = 0x38;
    elementCheck.rxStatus = pFrm->MacHeader.Rx.Status;
    elementCheck.capaInfo = pBeacon->CapaInfo.Data;
    fn_023A17C8(&elementCheck);

    n = (u32)elementCheck.cf;
    if (n != 0 && (pFrm->Dot11Header.DurationID & 0x8000) != 0)
        W16(0x0480810C) = (u16)(fn_02395334(&((CF_PARAM_ELEMENT *)n)->CFPDurRemain.u8[0]) + (fn_02395334(&((CF_PARAM_ELEMENT *)n)->CFPDurRemain.u8[1]) << 8));

    pWork = (u16 *)(WLWORK + 0x308);
    mode = *(u16 *)(WLWORK + 0x3BC);
    if (mode == 0x13 && *(u16 *)(*(u32 *)(WLWORK + 0x3D4) + 0x38) == 1) {
        if ((elementCheck.match & 9) == 9)
            RxProbeResFrame((BEACON_FRAME *)pFrm, &elementCheck);
        goto tail;
    }
    if ((elementCheck.match & 8) == 0)
        goto tail;
    if ((elementCheck.found & 1) != 0) {
        if ((elementCheck.found & 1) == 0)
            goto tail;
        if ((elementCheck.match & 1) == 0)
            goto tail;
    }

    if (mode == 0x21) {
        fn_023954C4();
        if ((elementCheck.match & 0x30) != 0x30) {
            *(u16 *)(WLWORK + 0x3C0) = 12;
            *(u16 *)(WLWORK + 0x3C2) = 10;
        } else if ((elementCheck.match & 4) == 0) {
            *(u16 *)(WLWORK + 0x3C0) = 12;
            *(u16 *)(WLWORK + 0x3C2) = 18;
        } else if (((RxBeaconBody *)pFrm->Body)->BeaconInterval > 1000) {
            *(u16 *)(WLWORK + 0x3C0) = 12;
            *(u16 *)(WLWORK + 0x3C2) = 1;
        } else {
            *(u16 *)(WLWORK + 0x3C0) = 0;
            if ((elementCheck.found & 2) != 0 && (elementCheck.match & 2) == 0)
                fn_023970C8(elementCheck.channel, 0);
            if (pWork[6] == 2) {
                if (elementCheck.gameInfo != 0) {
                    {
                        u32 actZone = fn_02395334(&elementCheck.gameInfo->ActZone[0]) + (fn_02395334(&elementCheck.gameInfo->ActZone[1]) << 8);
                        fn_023979B0((u16)actZone, 1);
                    }
                    W16(0x0380FFF0) = (u16)(fn_02395334(&elementCheck.gameInfo->VTSF[0]) + (fn_02395334(&elementCheck.gameInfo->VTSF[1]) << 8));
                } else {
                    fn_023979B0(0xFFFF, 1);
                    W16(0x0380FFF0) = 0;
                }
            }
            fn_02397468((u16)fn_02395334(&elementCheck.tim->DTIMPeriod));
            pWork[0x35] = (u16)fn_02395334(&elementCheck.tim->DTIMCount);
            fn_023974A8(((RxBeaconBody *)pFrm->Body)->BeaconInterval);
            pWork[7] |= 4;
            pWork[7] |= 0x40;
            if (pWork[6] == 2)
                W16(0x04808048) = 3;
            W16(0x04808038) |= 1;
        }
        fn_023969D8((u16 *)(*(u32 *)(WLWORK + 0x3D8) + 8), pFrm->Dot11Header.Adrs2);
        *(u16 *)(WLWORK + 0x3BC) = 0x25;
        fn_0239477C(2, 1);
    }

    switch (pWork[6]) {
    case 1:
        break;
    case 2:
        if (elementCheck.gameInfo != 0) {
            {
                        u32 actZone = fn_02395334(&elementCheck.gameInfo->ActZone[0]) + (fn_02395334(&elementCheck.gameInfo->ActZone[1]) << 8);
                        fn_023979B0((u16)actZone, 0);
                    }
            W16(0x0380FFF0) = (u16)(fn_02395334(&elementCheck.gameInfo->VTSF[0]) + (fn_02395334(&elementCheck.gameInfo->VTSF[1]) << 8));
            pWork[0x4A] = (u16)(fn_02395334(&elementCheck.gameInfo->Length) - 8);
            if (pWork[0x4A] != 0) {
                if (((u32)elementCheck.gameInfo & 1) != 0) {
                    fn_02382C98(&elementCheck.gameInfo->GameInfo[-1], *(void **)(pWork + 0x48), pWork[0x4A] + 2);
                    pWork[0x4B] = 1;
                } else {
                    fn_02382C98(&elementCheck.gameInfo->GameInfo[0], *(void **)(pWork + 0x48), pWork[0x4A] + 1);
                    pWork[0x4B] = 0;
                }
            }
        }
    case 3:
        pWork[0x3A] = 0;
        wlMan->Config.pCAM[cam_adrs].timer = wlMan->Config.pCAM[cam_adrs].lifeTime;
        lltsf = *(u64 *)((RxBeaconBody *)pFrm->Body)->TimeStamp;
        n = *(u16 *)(WLWORK + 0x36A) << 10;
        lltsf /= n;
        lltsf++;
        lltsf *= n;
        ptsf = (u16 *)&lltsf;
        W16(0x048080F6) = ptsf[3];
        W16(0x048080F4) = ptsf[2];
        W16(0x048080F2) = ptsf[1];
        W16(0x048080F0) = ptsf[0] | 1;

        if ((((u32)pWork[7] << 25) >> 31) != 0) {
            lltsf -= n;
            n = fn_02382AC4();
            t1[0] = W16(0x048080F8);
            t1[1] = W16(0x048080FA);
            t1[2] = W16(0x048080FC);
            t1[3] = W16(0x048080FE);
            t2[0] = W16(0x048080F8);
            t2[1] = W16(0x048080FA);
            t2[2] = W16(0x048080FC);
            t2[3] = W16(0x048080FE);
            fn_02382AD8(n);
            if (t1[0] < t2[0])
                n = (u32)((*(u64 *)t1 - lltsf) >> 10);
            else
                n = (u32)((*(u64 *)t2 - lltsf) >> 10);
            n1 = *(u16 *)(WLWORK + 0x300);
            if (n < n1)
                W16(0x04808134) = (u16)(n1 - n);
            else
                W16(0x04808134) = 0;
        }

        if (*(u16 *)(WLWORK + 0x310) == 0x40 && elementCheck.tim != 0 && wlMan->Work.flags.Bit.powerMgtMode == 1) {
            {
                u16 dtimCnt = fn_02395334(&elementCheck.tim->DTIMCount);
                n = dtimCnt;
                if (pWork[0x35] != dtimCnt)
                    pWork[0x35] = dtimCnt;
                pWork[0x41] = 0;
                if (dtimCnt == 0 && (fn_02395334(&elementCheck.tim->BitmapCtrl) & 1) != 0)
                pWork[0x41] |= 1;
            ofst = fn_02395334(&elementCheck.tim->BitmapCtrl) & 0xFE;
            n1 = ofst * 8;
            n2 = (ofst + fn_02395334(&elementCheck.tim->Length) - 3) * 8;
            if (n1 <= pWork[0x2F] && pWork[0x2F] <= n2) {
                n = pWork[0x2F] - n1;
                if ((fn_02395334(&elementCheck.tim->VitrualBitmap[n >> 3]) & (1 << (n & 7))) != 0) {
                    pWork[0x41] |= 2;
                    fn_0239F6D8();
                }
            }
            }
            if (*(u16 *)(WLWORK + 0x160) == 0 && *(u16 *)(WLWORK + 0x16C) == 0 && pWork[0x41] == 0)
                fn_02396EFC(1);
        }
        break;
    }
    if ((((u32)*(u16 *)(WLWORK + 0x2FE) << 25) >> 31) != 0)
        MLME_IssueBeaconRecvIndication((BEACON_FRAME *)pFrm);
tail:
    if (elementCheck.ssid != 0)
        fn_023A40DC(elementCheck.channel, (BEACON_FRAME *)pFrm, (void *)elementCheck.ssid);
}
