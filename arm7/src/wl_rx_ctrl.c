/* Receive control, genuine RxCtrl.c-shaped monolithic translation unit:
 * init/defrag machinery, authentication challenge helpers, management-frame
 * handlers, beacon processing, and data-frame receive paths. Retail ascending
 * memory order is reverse genuine source order under mwccarm emission, matching
 * the leak-derived NitroSDK RxCtrl.c lineage (SM64DS is the older SDK-1 vintage).
 * Remaining reconstruction artifacts: no-prototype forward declarations and K&R
 * definition heads are compile shims for not-yet-recovered exact signatures
 * (documented in proto_work/RXCTRL_MONOLITH_REPORT.md); bodies are byte-exact.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile unsigned short vu16;

/* ---- extern data ---- */
extern char *unk_380FFF4;
extern int off_380FFF4;
extern int dword_380FFF4[];
extern volatile unsigned short half_4808044;
extern unsigned short unk_023A458C[];

/* ---- member forward declarations: no-prototype spellings so that the
 * period-authentic arity/type mismatches inside the proven bodies compile
 * unchanged (cf. wl_txctrl_monolithic_verified.c). ---- */
void RxDataFrameTask();
int RxMpFrame();
void RxKeyDataFrame();
int RxMpAckFrame();
void RxBeaconFrame();
int RxDisAssFrame();
int RxAssReqFrame();
void RxAssResFrame();
int RxReAssReqFrame();
void RxReAssResFrame();
int RxProbeReqFrame();
void RxProbeResFrame();
void RxAuthFrame();
unsigned int RxDeAuthFrame();
void RxPsPollFrame();
void RxCfEndFrame();
void ElementChecker();
void RxManCtrlTask();
void SetChallengeText();
int CheckChallengeText();
void DefragTask();
void NewDefragment();
void MoreDefragment();
void DefragTimerTask();
void InitRxCtrl();

/* ---- cross-TU externs: one spelling per symbol.  Where production files
 * disagreed in codegen-neutral ways (pointer types, param names, ignored
 * int results) the no-prototype spelling keeps every proven call site
 * compiling with identical argument passing. ---- */
extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int mask);
extern void MIi_WaitDma(int);
extern void fn_02382C80(int val, void *dst, int n);
extern int fn_02382C98();
extern void fn_02382CB4(int val, void *dst, int n);
extern int fn_0238D594(int, int);
extern unsigned int fn_0238D7A0(unsigned int, unsigned int);
extern void fn_0239477C(int a, int b);
extern void *fn_02394E7C(void *, int);
extern int fn_02394D84(void *a1, void *a2, unsigned short *node);
extern void fn_02394DF8();
extern void fn_02394FC4(int);
extern unsigned short fn_023952B0(void);
extern void fn_023952E4(unsigned short value);
extern u8 fn_02395334();
extern int fn_02395354();
extern void fn_023954C4();
extern void WElement2RateSet(unsigned char *a1, unsigned short *a2);
extern unsigned int WCheckSSID(unsigned int a1, unsigned char *a2);
extern void fn_023969D8();
extern void fn_023969F4(int a1);
extern void fn_02396A98(void);
extern void fn_02396B68(unsigned short a1);
extern void fn_02396EFC(u32 state);
extern void fn_023970C8(u32 channel, u32 flag);
extern void fn_02397468(u16 value);
extern void fn_023974A8(u16 value);
extern void fn_023979B0(u16 value, u32 flag);
extern void fn_0239A8F8(int a1, int a2);
extern void fn_0239A96C(u16 cam, u16 rssi);
extern void fn_0239A98C(int a1, int a2);
extern int fn_0239AC04();
extern int fn_0239AD50();
extern void fn_0239AE84();
extern int fn_0239B488(short *a1, unsigned short a2);
extern int fn_0239B6F0(unsigned short *a1, unsigned int a2);
extern void fn_0239E8C8(unsigned short a1);
extern int fn_0239E91C();
extern int fn_0239EA94(unsigned short *a1);
extern int fn_0239EC48(int a1, int a2, int a3);
extern int fn_0239EDE0(int a1, int a2, unsigned short *a3);
extern int fn_0239F064();
extern void fn_0239F6D8(void);
extern int fn_0239F778();
extern int fn_0239F9AC(int a1);
extern unsigned short *fn_0239E9C0(short *a1, int a2);
extern void fn_023A07BC(int which);
extern void MLME_IssueBeaconRecvIndication();
extern void UpdateApList();

/* ---- wl_rx_data.c local environment (first four members) ---- */
#define CAM_Search fn_0239AD50
#define CAM_SetPowerMgtMode fn_0239A8F8
#define CAM_SetRSSI fn_0239A96C
#define WSetMacAdrs1 fn_023969D8
#define WSetPowerState fn_02396EFC
#define MakeDisAssFrame fn_0239F064
#define MakeDeAuthFrame fn_0239E91C
#define TxManCtrlFrame fn_0239F778
#define SendMessageToWmDirect fn_0239AE84
#define ReleaseHeapBuf fn_02394DF8
#define AddTask fn_0239477C
#define WL_WriteByte fn_02395354
#define MIi_CpuCopy16 fn_02382C98
#define wl_div fn_0238D594

#define wlWorkBytes (*(u8 **)0x0380FFF4)

enum {
    MA_DATA_IND_CMD = 0x180,
    MA_MP_IND_CMD = 0x182,
    MA_MPACK_IND_CMD = 0x185
};

typedef union WlFrameCtrl {
    u16 w;
    struct {
        u16 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1,
            b8 : 1, b9 : 1, b10 : 1, b11 : 1, b12 : 1, b13 : 1, b14 : 1, b15 : 1;
    } b;
} WlFrameCtrl;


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


typedef struct WlWork300 {
    u8 pad00[0x10];
    u16 STA;         /* +0x10 */
    u16 pad12;
    u16 Mode;        /* +0x14 */
    u8 pad16[0x4a];  /* +0x16..0x5f */
    u16 BSSID[3];    /* +0x60 */
    u16 AID;         /* +0x66 */
    u8 pad68[0x16];  /* +0x68..0x7d */
    u16 LinkAdrs[3]; /* +0x7e */
    u16 APCamAdrs;   /* +0x84 */
} WlWork300;
#define WLWORK300 ((WlWork300 *)(*(u8 **)0x0380FFF4 + 0x300))
typedef struct WlCounterRxF {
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
} WlCounterRxF;
typedef struct WlCounterF {
    u8 tx[0x20];
    WlCounterRxF rx;
} WlCounterF;
#define WLCOUNTERF ((WlCounterF *)(*(u8 **)0x0380FFF4 + 0x4F4))

#undef WLWORK
#define WLWORK (*(u8 **)0x0380FFF4)
#define W16(addr) (*(volatile u16 *)(addr))
#define wlMan (*(RxWlMan **)0x0380FFF4)

/* ---- RxDataFrameTask (from wl_rx_data.c) ---- */
void RxDataFrameTask(void) {
    u16 *v3;
    u16 *cfg;
    int *v2p;
    int *v2;
    int v0;
    int v4;
    int v8;

    v2 = (int *)(wlWorkBytes + 0x4F4);
    v3 = *(u16 **)(wlWorkBytes + 0x188);
    if (v3 == (u16 *)-1)
        return;
    if (*(u16 *)(wlWorkBytes + 0x310) != 0x40) {
        ReleaseHeapBuf((int)(wlWorkBytes + 0x188), (int)v3);
        return;
    }
    cfg = v3 + 8;
    if (((WlFrameCtrl *)&cfg[10])->b.b8) {
        if (((WlFrameCtrl *)&cfg[18])->w & 1)
            ++v2[11];
        else
            ++v2[10];
    } else if (((WlFrameCtrl *)&cfg[12])->w & 1) {
        ++v2[11];
    } else {
        ++v2[10];
    }
    v2p = v2 + 9;
    *v2p += (cfg[4] & 0xF0) / 16 - 1;
    v4 = 1;
    switch (*(u16 *)(wlWorkBytes + 0x314)) {
    case 1:
        if (!(((WlFrameCtrl *)&cfg[10])->w & 1)) {
            v0 = CAM_Search(cfg + 15);
            if (!(v0 != 0xFF && *(u16 *)(*(int *)(wlWorkBytes + 0x2E0) + 28 * v0) == 0x40)) {
                if (*(u16 *)(*(int *)(wlWorkBytes + 0x2E0) + 28 * v0) == 0x30)
                    v8 = MakeDisAssFrame(cfg + 15, 7);
                else
                    v8 = MakeDeAuthFrame(cfg + 15, 7);
                if (v8 != 0)
                    TxManCtrlFrame(v8);
            } else {
                CAM_SetPowerMgtMode((u16)v0, ((WlFrameCtrl *)&cfg[10])->b.b12);
                if (cfg[21] == *(u16 *)(*(int *)(wlWorkBytes + 0x2E0) + 28 * v0 + 20)) {
                    ++v2[15];
                } else {
                    WSetMacAdrs1(cfg + 12, cfg + 18);
                    v4 = 0;
                }
            }
        }
        break;
    case 2:
    case 3:
        if (!(((WlFrameCtrl *)&cfg[10])->w & 1)) {
            if (((WlFrameCtrl *)(wlWorkBytes + 0x316))->b.b0 && !(((WlFrameCtrl *)&cfg[10])->w & 0x2000)) {
                if (((WlFrameCtrl *)&cfg[12])->w & 1)
                    *(u16 *)(wlWorkBytes + 0x38A) &= ~1;
                else
                    *(u16 *)(wlWorkBytes + 0x38A) = 0;
                if (*(u16 *)(wlWorkBytes + 0x38A) == 0 &&
                    *(u16 *)(*(int *)(wlWorkBytes + 0x2E0) +
                             28 * *(u16 *)(wlWorkBytes + 0x384) + 22) == 0)
                    WSetPowerState(1);
            }
            v0 = *(u16 *)(wlWorkBytes + 0x384);
            if (cfg[21] == *(u16 *)(*(int *)(wlWorkBytes + 0x2E0) + 28 * v0 + 20)) {
                ++v2[15];
            } else {
                WSetMacAdrs1(cfg + 15, cfg + 18);
                v4 = 0;
            }
        }
        break;
    }
    if (v4 == 0) {
        int v10;
        cfg[1] = (u16)v0;
        CAM_SetRSSI(v0, (u16)(cfg[9] & 0xFF));
        *(u16 *)(*(int *)(wlWorkBytes + 0x2E0) + 28 * v0 + 20) = cfg[21];
        v10 = *(int *)(wlWorkBytes + 0x2E0) + 28 * v0;
        *(u16 *)(v10 + 24) = *(u16 *)(v10 + 26);
        cfg[3] = cfg[8] - 24;
        v3[6] = MA_DATA_IND_CMD;
        v3[7] = (u32)(cfg[3] + 45) >> 1;
        SendMessageToWmDirect((int)(wlWorkBytes + 0x188), (int)v3);
    } else {
        ReleaseHeapBuf((int)(wlWorkBytes + 0x188), (int)v3);
    }
    if (*(u16 *)(wlWorkBytes + 0x190) != 0)
        AddTask(2, 6);
}


/* ---- RxMpFrame (from wl_rx_data.c) ---- */
int RxMpFrame(a1)
    u16 *a1;
{
    u8 *base;
    u16 *p;
    u16 *msg;
    u32 n;
    u16 bits;
    u16 out;
    int ok1;
    int ok2;

    base = *(u8 **)0x0380FFF4;
    p = (u16 *)(base + 0x308);
    if (*(u16 *)(base + 0x310) != 64)
        return 1;
    if (*(u16 *)(base + 0x498) == a1[21]) {
        ++*(u32 *)(base + 0x534);
        return 1;
    }
    *(u16 *)(base + 0x498) = a1[21];
    if (a1[17] == p[46] && a1[16] == p[45] && a1[15] == p[44])
        ok1 = 1;
    else
        ok1 = 0;
    if (ok1 == 0)
        goto fail;
    if (a1[20] == p[61] && a1[19] == p[60] && a1[18] == p[59])
        ok2 = 1;
    else
        ok2 = 0;
    if (ok2 == 0)
        goto fail;
    goto body;
fail:
    return 1;
body:
    {
        u16 bit = (u16)(1 << *(u16 *)(*(u8 **)0x0380FFF4 + 0x366));
        if ((bit & a1[23]) == 0)
            *(u16 *)(*(u8 **)0x0380FFF4 + 0x49E) = 0;
        else
            *(u16 *)(*(u8 **)0x0380FFF4 + 0x49E) = 0x2000;
    }
    out = *(u16 *)0x04808098;
    if ((out & 0x8000) != 0 && *(u16 *)(0x04804000 + (u32)(out & 0x7FFF) * 2 + 4) != 0)
        *(u16 *)(*(u8 **)0x0380FFF4 + 0x49E) |= 0x4000;
    {
        u16 *pw = (u16 *)(*(u8 **)0x0380FFF4 + 0x300);
        u32 cam_adrs = pw[0x42];
        wlMan->Config.pCAM[cam_adrs].timer = wlMan->Config.pCAM[cam_adrs].lifeTime;
    }


    a1[3] = a1[8] - 28;
    msg = a1 - 8;
    msg[6] = MA_MP_IND_CMD;
    msg[7] = ((u32)a1[3] + 49) / 2;
    bits = msg[31];
    n = 0;
    while (bits) {
        if (bits & 1)
            ++n;
        bits /= 2;
    }
    msg[12] |= *(u16 *)(*(u8 **)0x0380FFF4 + 0x49E) |
               ((int)(*(u16 *)0x04808098 & 0x8000) >> 4) |
               ((int)(*(u16 *)0x04808094 & 0x8000) >> 3);
    msg[13] = msg[14] + ((n * (msg[30] + 10) + 252) >> 4);
    SendMessageToWmDirect(*(int *)0x0380FFF4 + 0x14C, (int)msg);
    return 0;
}


/* ---- RxKeyDataFrame (from wl_rx_data.c) ---- */
void RxKeyDataFrame(a1)
    u16 *a1;
{
    u8 *base;
    u16 *v3;
    u16 *v4;
    int result;
    u32 camAdrs;

    base = wlWorkBytes;
    v3 = (u16 *)(base + 996);
    v4 = (u16 *)(*(u32 *)(base + 1140) + 16);
    result = *(u16 *)((u8 *)v3 + 0x3C);
    if (result == 0)
        return;
    if (!(a1[14] == WLWORK300->BSSID[2] && a1[13] == WLWORK300->BSSID[1] && a1[12] == WLWORK300->BSSID[0]))
        return;
    if ((u16)a1[8] - 24 > (u16)v4[3] - 8)
        return;
    result = CAM_Search(a1 + 15);
    camAdrs = result;
    if (result != 255 && result != 0) {
        if (wlMan->Config.pCAM[camAdrs].state != 64) {
            result = MakeDeAuthFrame(a1 + 15, 7);
            if (result != 0)
                TxManCtrlFrame(result);
        } else {
            u16 id = (u16)result;
            u32 bit = ((u32)a1[10] << 19) >> 31;
            u16 *walk;
            u32 i;
            CAM_SetPowerMgtMode(id, bit);
            wlMan->Config.pCAM[camAdrs].timer = wlMan->Config.pCAM[camAdrs].lifeTime;
            result = (u16)(1 << wlMan->Config.pCAM[camAdrs].aid);
            if ((result & v3[77]) == 0 && (result & v3[76]) != 0) {
                u16 *flag = v3 + 77;
                u16 s9;
                u16 s7;
                *flag = (u16)(*flag | result);
                *v4 = (u16)(*v4 & ~result);
                walk = v4 + 5;
                for (i = (u32)(result << 15) >> 16; i != 1; i = (u32)(i << 15) >> 16) {
                    if ((i & v3[76]) != 0)
                        walk = (u16 *)((u8 *)walk + v4[3]);
                }
                *walk = (u16)(a1[8] - 24);
                {
                    u32 addr = (u32)((u8 *)walk + 3);
                    u32 v = a1[9] & 0xFFu;
                    s9 = (u16)v;
                    WL_WriteByte(addr, (u8)s9);
                }
                {
                    u32 addr = (u32)(walk + 1);
                    u32 v = a1[7] & 0xFFu;
                    s7 = (u16)v;
                    WL_WriteByte(addr, (u8)s7);
                }
                if (*walk != 0)
                    MIi_CpuCopy16(a1 + 22, walk + 4, (u16)*walk + 1);
            }
        }
    }
}


/* ---- RxMpAckFrame (from wl_rx_data.c) ---- */
int RxMpAckFrame(a1)
    u16 *a1;
{
    u8 *base;
    u16 *p;
    u16 *rec;
    int ok1;
    int ok2;

    base = *(u8 **)0x0380FFF4;
    p = (u16 *)(base + 0x308);
    if (*(u16 *)(base + 0x310) != 64)
        return 1;
    if (a1[17] == p[46] && a1[16] == p[45] && a1[15] == p[44])
        ok1 = 1;
    else
        ok1 = 0;
    if (ok1 == 0)
        goto fail;
    if (a1[20] == p[61] && a1[19] == p[60] && a1[18] == p[59])
        ok2 = 1;
    else
        ok2 = 0;
    if (ok2 == 0)
        goto fail;
    goto body;
fail:
    return 1;
body:
    a1[3] = a1[8] - 28;
    rec = a1 - 8;
    rec[6] = MA_MPACK_IND_CMD;
    rec[7] = 24;
    {
        u16 *slot = (u16 *)((u8 *)rec + 0x18);
        int *gp = (int *)0x0380FFF4;
        u8 *b = (u8 *)(*gp + 0x400);
        *slot = (u16)(*slot | (*(u16 *)(b + 0x9E) | (((*(volatile u16 *)0x04808098) & 0x8000) >> 4) | (((*(volatile u16 *)0x04808094) & 0x8000) >> 3)));
        SendMessageToWmDirect(*gp + 0x14C, (int)rec);
    }
    return 0;
}

/* ---- RxBeaconFrame (from wl_rx_beacon.c) ---- */
void RxBeaconFrame(pFrm)
    RXFRM *pFrm;
{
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
    ElementChecker(&elementCheck);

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
            n = OS_DisableInterrupts();
            t1[0] = W16(0x048080F8);
            t1[1] = W16(0x048080FA);
            t1[2] = W16(0x048080FC);
            t1[3] = W16(0x048080FE);
            t2[0] = W16(0x048080F8);
            t2[1] = W16(0x048080FA);
            t2[2] = W16(0x048080FC);
            t2[3] = W16(0x048080FE);
            OS_RestoreInterrupts(n);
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
        UpdateApList(elementCheck.channel, (BEACON_FRAME *)pFrm, (void *)elementCheck.ssid);
}

/* ---- RxDisAssFrame (from wl_rx_man.c) ---- */
int RxDisAssFrame(a1)
    unsigned short *a1;
{
    int v2;
    char *v3;
    int result;
    int v5;

    v2 = a1[1];
    v3 = *(char **)0x0380FFF4;
    result = *(unsigned short *)(v3 + 0x300 + 0x14);
    switch (result) {
    case 1: {
        v5 = *(unsigned short *)(*(char **)(v3 + 736) + 28 * v2);
        if (v5 == 64) {
            fn_0239A98C((unsigned short)v2, 0x30);
            fn_0239B488((short *)((char *)a1 + 30), a1[22]);
            return fn_0239F9AC(v2);
        } else {
            if (v5 == 48)
                result = fn_0239F064((short *)((char *)a1 + 30), 7);
            else
                result = fn_0239E91C((short *)((char *)a1 + 30), 7);
            if (result != 0)
                return fn_0239F778(result);
        }
        break;
    }
    case 2:
    case 3: {
        result = (int)(v3 + 768);
        if (*(unsigned short *)(result + 16) == 64
            && a1[17] == *(unsigned short *)(result + 130)
            && a1[16] == *(unsigned short *)(result + 128)) {
            v5 = *(volatile unsigned short *)&a1[15];
            result = *(unsigned short *)(result + 126);
            if (v5 == result) {
                fn_023969F4(48);
                fn_02396A98();
                return fn_0239B488((short *)((char *)a1 + 30), a1[22]);
            }
        }
        break;
    }
    }
    return result;
}

/* ---- RxAssReqFrame (from wl_rx_man.c) ---- */
int RxAssReqFrame(a1)
    unsigned short *a1;
{
    volatile int zero;
    int buf[10];
    unsigned short *v3;
    unsigned int v2;
    int v4;
    int v5;
    unsigned int v6;
    int v8;
    int result;

    v2 = a1[3];
    v3 = a1 + 22;
    if (v2 > 4) {
        result = *(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0x14);
        if (result == 1) {
            v4 = a1[1];
            if (v4 != 0) {
                v5 = 28 * v4;
                v6 = *(unsigned short *)(*(char **)(*(char **)0x0380FFF4 + 736) + v5);
                if (v6 >= 0x30)
                    goto big;
            }
            result = fn_0239E91C((short *)(a1 + 15), 6);
            if (result != 0)
                result = fn_0239F778(result);
            return result;
        big:
            if (v6 == 64) {
                fn_0239A98C(v4, 0x30);
                fn_0239B488((short *)(a1 + 15), 1);
            }
            zero = 0;
            fn_02382CB4(zero, buf, 40);
            buf[0] = (int)(v3 + 2);
            ((unsigned short *)buf)[4] = (unsigned short)(v2 - 4);
            ElementChecker(buf);
            result = *v3;
            if ((result & 0xFFC2) != 0
                || (((unsigned int)(result << 31) >> 31) == 0)
                || (*(unsigned short *)(*(char **)0x0380FFF4 + 0x200 + 0xF8) == 0
                    && (((unsigned int)result << 27) >> 31) == 1)
                || (*(unsigned short *)(*(char **)0x0380FFF4 + 0x200 + 0xF8) != 0
                    && (((unsigned int)*(volatile unsigned short *)v3 << 27) >> 31) == 0)
                || ((((unsigned int)*(unsigned short *)(*(char **)0x0380FFF4 + 0x200 + 0xFE) << 29) >> 31) == 1
                    && (((unsigned int)*(volatile unsigned short *)v3 << 26) >> 31) == 0)) {
                v8 = 10;
            } else {
                *(unsigned short *)(*(char **)(*(char **)0x0380FFF4 + 736) + v5 + 12) = (unsigned short)result;
                if ((((unsigned short *)buf)[5] & 1) == 0) {
                    v8 = 1;
                } else if ((((unsigned short *)buf)[5] & 4) == 0) {
                    v8 = 18;
                } else {
                    *(unsigned short *)(*(char **)(*(char **)0x0380FFF4 + 736) + v5 + 16) = ((unsigned short *)buf)[11];
                    v8 = 0;
                }
            }
            result = fn_0239EDE0(v4, v8, (unsigned short *)buf[6]);
            if (result != 0)
                result = fn_0239F778(result);
        }
    }
    return result;
}

/* ---- RxAssResFrame (from wl_rx_man.c) ---- */
void RxAssResFrame(a1, a2, a3, a4)
    unsigned short *a1; int a2; int a3; int a4;
{
    unsigned short *v5;
    char *v6;
    int v7;
    unsigned short *v8;
    short v11;

    v5 = a1 + 22;
    v6 = *(char **)0x0380FFF4;
    v7 = *(unsigned short *)(v6 + 0x300 + 0x14);
    switch (v7) {
    case 2:
    case 3:
        if (*(unsigned short *)(v6 + 0x300 + 0xBC) == 81) {
        v8 = *(unsigned short **)(v6 + 980);
        if (v8[10] == a1[17] && v8[9] == a1[16]) {
            unsigned short t1;
            unsigned short t0;
            if ((t1 = v8[8], t0 = a1[15], t1 == t0)) {
            fn_023954C4(t0, t1, (char *)v8, a4);
            if (v5[1] == 0) {
                fn_02396B68(v5[2] & 0xFFF);
                fn_0239E8C8(*(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0x66));
                fn_023969D8(*(char **)0x0380FFF4 + 894, (short *)(a1 + 15));
                v11 = fn_0239AD50((short *)(a1 + 15));
                *(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0x84) = v11;
                fn_0239A98C(*(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0x84), 0x40);
            }
            if (v5[1] == 0) {
                *(unsigned short *)(*(char **)(*(char **)0x0380FFF4 + 984) + 4) = 0;
                *(unsigned short *)(*(char **)(*(char **)0x0380FFF4 + 984) + 6) = 0;
                fn_023969F4(64);
            } else {
                *(unsigned short *)(*(char **)(*(char **)0x0380FFF4 + 984) + 4) = 12;
                *(unsigned short *)(*(char **)(*(char **)0x0380FFF4 + 984) + 6) = v5[1];
            }
            *(unsigned short *)(*(char **)(*(char **)0x0380FFF4 + 984) + 8) = *(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0x66);
            *(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0xBC) = 83;
            fn_0239477C(2, 3);
            }
        }
        }
        break;
    }
}

/* ---- RxReAssReqFrame (from wl_rx_man.c) ---- */
int RxReAssReqFrame(a1)
    unsigned short *a1;
{
    volatile int zero;
    int buf[10];
    unsigned short *v3;
    unsigned int v2;
    int v4;
    int v5;
    unsigned int v6;
    int v7;
    int v8;
    int result;

    v2 = a1[3];
    v3 = a1 + 22;
    if (v2 > 10) {
        result = *(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0x14);
        if (result == 1) {
            v4 = a1[1];
            v5 = 28 * v4;
            v6 = *(unsigned short *)(*(char **)(*(char **)0x0380FFF4 + 736) + 28 * v4);
            if (v6 < 0x30) {
                result = fn_0239E91C((short *)(a1 + 15), 6);
                if (result != 0)
                    result = fn_0239F778(result);
            } else {
                if (v6 == 64) {
                    fn_0239A98C(v4, 0x30);
                    fn_0239B488((short *)(a1 + 15), 1);
                }
                zero = 0;
                fn_02382CB4(zero, buf, 40);
                buf[0] = (int)(v3 + 5);
                ((unsigned short *)buf)[4] = (unsigned short)(v2 - 10);
                ((unsigned short *)buf)[6] = 2048;
                ElementChecker(buf);
                v7 = *v3;
                if ((v7 & 0xFFC2) != 0
                    || (*(unsigned short *)(*(char **)0x0380FFF4 + 0x200 + 0xF8) == 0
                        && (((unsigned int)v7 << 27) >> 31) == 1)
                    || (*(unsigned short *)(*(char **)0x0380FFF4 + 0x200 + 0xF8) != 0
                        && ((((unsigned int)*(volatile unsigned short *)v3 << 27) >> 31) == 0))) {
                    v8 = 10;
                } else {
                    *(unsigned short *)(*(char **)(*(char **)0x0380FFF4 + 736) + v5 + 12) = (unsigned short)v7;
                    if ((((unsigned short *)buf)[5] & 1) == 0) {
                        v8 = 1;
                    } else if ((((unsigned short *)buf)[5] & 4) == 0) {
                        v8 = 18;
                    } else {
                        *(unsigned short *)(*(char **)(*(char **)0x0380FFF4 + 736) + v5 + 16) = ((unsigned short *)buf)[11];
                        v8 = 0;
                    }
                }
                result = fn_0239EC48(v4, v8, buf[6]);
                if (result != 0)
                    result = fn_0239F778(result);
            }
        }
    }
    return result;
}

/* ---- RxReAssResFrame (from wl_rx_man.c) ---- */
void RxReAssResFrame(a1, a2, a3, a4)
    unsigned short *a1; int a2; int a3; int a4;
{
    unsigned short *v5;
    char *v6;
    int v7;
    unsigned short *v8;
    short v11;

    v5 = a1 + 22;
    v6 = *(char **)0x0380FFF4;
    v7 = *(unsigned short *)(v6 + 0x300 + 0x14);
    switch (v7) {
    case 2:
    case 3:
        if (*(unsigned short *)(v6 + 0x300 + 0xBC) == 97) {
        v8 = *(unsigned short **)(v6 + 980);
        if (v8[10] == a1[17] && v8[9] == a1[16]) {
            unsigned short t1;
            unsigned short t0;
            if ((t1 = v8[8], t0 = a1[15], t1 == t0)) {
            fn_023954C4(t0, t1, (char *)v8, a4);
            if (v5[1] == 0) {
                fn_02396B68(v5[2] & 0xFFF);
                fn_0239E8C8(*(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0x66));
                fn_023969D8(*(char **)0x0380FFF4 + 894, (short *)(a1 + 15));
                v11 = fn_0239AD50((short *)(a1 + 15));
                *(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0x84) = v11;
                fn_0239A98C(*(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0x84), 0x40);
                fn_0239A98C(*(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0x84), 0x40);
                fn_023969F4(64);
            }
            if (v5[1] == 0) {
                *(unsigned short *)(*(char **)(*(char **)0x0380FFF4 + 984) + 4) = 0;
                *(unsigned short *)(*(char **)(*(char **)0x0380FFF4 + 984) + 6) = 0;
                fn_023969F4(64);
            } else {
                *(unsigned short *)(*(char **)(*(char **)0x0380FFF4 + 984) + 4) = 12;
                *(unsigned short *)(*(char **)(*(char **)0x0380FFF4 + 984) + 6) = v5[1];
            }
            *(unsigned short *)(*(char **)(*(char **)0x0380FFF4 + 984) + 8) = *(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0x66);
            *(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0xBC) = 99;
            fn_0239477C(2, 4);
            }
        }
        }
        break;
    }
}

/* ---- RxProbeReqFrame (from wl_rx_man.c) ---- */
int RxProbeReqFrame(a1)
    unsigned short *a1;
{
    volatile int zero;
    int buf[10];
    int result;

    if ((a1[18] & 1) != 0 || (result = (a1[4] & 0x8000)) != 0) {
        zero = 0;
        fn_02382CB4(zero, buf, 40);
        buf[0] = (int)(a1 + 22);
        ((unsigned short *)buf)[4] = a1[3];
        if ((((unsigned int)*(unsigned short *)(*(char **)0x0380FFF4 + 0x200 + 0xFE) << 30) >> 31) == 0)
            ((unsigned short *)buf)[6] = 2048;
        ElementChecker(buf);
        result = ((unsigned short *)buf)[5] & 1;
        if (result == 1) {
            result = fn_0239EA94(a1 + 15);
            if (result != 0)
                result = fn_0239F778(result);
        }
    }
    return result;
}

/* ---- RxProbeResFrame (from wl_rx_man_task.c) ---- */
void RxProbeResFrame(a1, a2)
    unsigned short *a1; int *a2;
{
    unsigned short *v4;
    unsigned short *v5;
    unsigned short *state;
    unsigned int v7;
    unsigned short *v6;
    unsigned int v8;
    unsigned short *v9;
    char *v9b, *v9c;
    unsigned short *v4a, *v4b;
    unsigned short *ctr;
    unsigned int i, j, k, v18;
    unsigned int v11;
    unsigned int v23, v24;
    int v12;
    int v15, v19, v20;
    volatile unsigned short v25;
    volatile int v26;
    int req[10];

    state = (unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x3BC);
    if (*(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x300 + 0xBC) == 0x13) {
        v4 = *(unsigned short **)(*(char **)0x0380FFF4 + 0x3D8);
        v5 = a1 + 22;
        v6 = (unsigned short *)((char *)*(unsigned char **)((char *)state + 0x18) + 0x4E);
        v7 = 0;
        v8 = *(unsigned short *)((char *)*(unsigned char **)((char *)state + 0x18) + 0x4C);
        while (v7 < v8) {
            if (v6[2] == a1[20] && v6[1] == a1[19] && *v6 == a1[18]) {
                *(unsigned short *)((char *)*(unsigned char **)((char *)state + 0x1C) + 6) |= 1 << v7;
                return;
            }
            v6 += 3;
            v7++;
        }
        v9 = v4 + 5;
        for (v8 = 0; v8 < v4[4]; v8++) {
            if (a1[20] == v9[4] && a1[19] == v9[3] && a1[18] == v9[2])
                return;
            v9 += *v9;
        }
        v25 = 0;
        fn_02382C80(v25, v9, 68);
        v11 = a1[3];
        if (v11 > 0xC) {
            if (a2 == 0) {
                v26 = 0;
                fn_02382CB4(v26, req, 40);
                req[0] = (int)(v5 + 6);
                ((unsigned short *)req)[4] = (unsigned short)(v11 - 12);
                ((unsigned short *)req)[5] = 3;
                ((unsigned short *)req)[6] = 56;
                ((unsigned short *)req)[2] = a1[4];
                ((unsigned short *)req)[3] = v5[5];
                ElementChecker(req);
                a2 = req;
            }
            v12 = a2[9];
            if (v12 != 0)
                v9[30] = fn_02395334((char *)v12 + 1) - 8;
            if ((((unsigned short *)a2)[5] & 1) == 1
                && *(unsigned short *)(*(char **)0x0380FFF4 + 0x3C0) >= (((unsigned int)v9[30] + 0x41) >> 1)) {
                v9[22] = v5[5];
                fn_023969D8(v9 + 2, a1 + 18);
                v9[25] = v5[4];
                v9[1] = (unsigned char)a1[9];
                if (a2[9] != 0) {
                    for (j = 0, v9b = (char *)v9 + 64; j < v9[30]; j++)
                        fn_02395354(v9b + j,
                                    fn_02395334((char *)a2[9] + 10 + j));
                }
                v15 = a2[6];
                if (v15 != 0) {
                    v9[5] = fn_02395334((char *)v15 + 1);
                    for (k = 0, v9c = (char *)v9 + 12; k < v9[5]; k++)
                        fn_02395354(v9c + k,
                                    fn_02395334((char *)a2[6] + 2 + k));
                } else {
                    v18 = 0;
                    v9[5] = 0;
                    v9c = (char *)v9 + 12;
                    do {
                        fn_02395354(v9c + v18, 0);
                    } while (++v18 < 0x20);
                }
                v9[23] = ((unsigned short *)a2)[10];
                v9[24] = ((unsigned short *)a2)[11];
                v9[27] = ((unsigned short *)a2)[9];
                v19 = a2[7];
                if (v19 != 0)
                    v9[28] = fn_02395334((char *)v19 + 3);
                v20 = a2[8];
                if (v20 != 0)
                    v9[26] = fn_02395334((char *)v20 + 3);
                *v9 = (unsigned short)(((unsigned int)v9[30] + 0x41) >> 1);
                v4a = v4 + 1;
                *v4a = (unsigned short)(*v4a + *v9);
                v4b = v4 + 4;
                ++*v4b;
                ctr = (unsigned short *)(*(char **)0x0380FFF4 + 0x3C0);
                v23 = *ctr;
                *ctr = (unsigned short)(v23 - *v9);
                v24 = *(unsigned short *)(*(char **)0x0380FFF4 + 0x3C0);
                if (v24 < 0x20) {
                    fn_023954C4(v24, v23, 0x380FFF4, (int)ctr);
                    *(unsigned short *)(*(char **)0x0380FFF4 + 0x3BC) = 21;
                    fn_0239477C(2, 0);
                }
            } else {
                fn_023969D8(v9 + 2, unk_023A458C);
            }
        }
    }
}

/* ---- RxAuthFrame (from wl_rx_man_task.c) ---- */
void RxAuthFrame(a1)
    unsigned short *a1;
{
    unsigned short *v3 = a1 + 22;
    int v8;
    int v6;
    unsigned short v7;
    int v1;
    {
        unsigned short v4;
        if (*(unsigned short *)(*(unsigned char **)(void *)0x0380FFF4 + 1564) & 8) {
            unsigned char *q = *(unsigned char **)(void *)0x0380FFF4 + 996;
            v4 = *(unsigned short *)0x048080B0;
            if (((v4 & 1) == 0 || *(unsigned short *)q == 0)
                && ((v4 & 4) == 0 || *(unsigned short *)(q + 20) == 0)
                && ((v4 & 8) == 0 || *(unsigned short *)(q + 40) == 0)
                && ((*(unsigned short *)0x0480819C & 1) == 0)) {
                *(unsigned short *)0x04808032 = 0;
                *(unsigned short *)0x04808032 = 0x8000;
                *(unsigned short *)(*(unsigned char **)(void *)0x0380FFF4 + 1178) = 0;
            }
        }
    }
    v6 = 0;
    v7 = v3[1] + 1;
    v8 = a1[1];
    if (v8 == 0) {
        v1 = 19;
        v6 = 1;
        goto tail;
    }
    {
        unsigned char *base = *(unsigned char **)(void *)0x0380FFF4;
        int v9;
        if (*(unsigned short *)(base + 788) == 1) {
            v9 = 28 * v8;
            if (*(unsigned short *)(*(unsigned char **)(base + 736) + v9) > 0x20) {
                fn_0239A98C((unsigned short)v8, 0x20);
                fn_0239B6F0(a1 + 15, 1);
            }
            if (a1[4] & 0x400) {
                unsigned char *v23 = *(unsigned char **)((*(unsigned char **)(void *)0x0380FFF4) + 736);
                if (*(unsigned short *)(v23 + v9 + 14) != 0) {
                    v6 = 1;
                    *v3 = v6;
                    v1 = 15;
                    v7 = 4;
                    *(unsigned short *)(*(unsigned char **)((*(unsigned char **)(void *)0x0380FFF4) + 736) + v9 + 14) = 0;
                    goto tail;
                }
            }
        }
    }
    switch (*v3) {
    case 0:
        goto zero;
    case 1:
        goto one;
    default:
        goto not1;
    }
zero:
        if (*(unsigned short *)((*(unsigned char **)(void *)0x0380FFF4) + 788) != 1)
            goto recheck;
        if (*(unsigned short *)((*(unsigned char **)(void *)0x0380FFF4) + 758) == 1) {
            v1 = 13;
            v6 = 1;
            goto tail;
        }
recheck:
        if (*(unsigned short *)((*(unsigned char **)(void *)0x0380FFF4) + 788) != 1)
            goto gate13;
        if (v3[1] == 1) {
            v1 = 0;
            v6 = 1;
        } else {
            v1 = 14;
            v7 = 2;
            v6 = 1;
        }
        goto tail;
gate13:
        if (*(unsigned short *)((*(unsigned char **)(void *)0x0380FFF4) + 788) == 1)
            goto tail;
        if (v3[1] != 2)
            goto tail;
        {
            unsigned short *v13 = *(unsigned short **)((*(unsigned char **)(void *)0x0380FFF4) + 980);
            if (v13[11] != 0)
                goto tail;
            if (v13[10] != a1[17])
                goto tail;
            if (v13[9] != a1[16])
                goto tail;
            if (v13[8] != a1[15])
                goto tail;
            if (*(unsigned short *)((*(unsigned char **)(void *)0x0380FFF4) + 956) != 49)
                goto tail;
            fn_023954C4();
            if (v3[2] == 0) {
                fn_023969F4(48);
                *(unsigned short *)(*(unsigned int *)((*(unsigned char **)(void *)0x0380FFF4) + 984) + 4) = 0;
                *(unsigned short *)(*(unsigned int *)((*(unsigned char **)(void *)0x0380FFF4) + 984) + 6) = 0;
            } else {
                *(unsigned short *)(*(unsigned int *)((*(unsigned char **)(void *)0x0380FFF4) + 984) + 4) = 12;
                *(unsigned short *)(*(unsigned int *)((*(unsigned char **)(void *)0x0380FFF4) + 984) + 6) = v3[2];
            }
            *(unsigned short *)((*(unsigned char **)(void *)0x0380FFF4) + 956) = 53;
            fn_0239477C(2, 2);
            goto tail;
        }
one:
        {
        int v19;
        if (*(unsigned short *)((*(unsigned char **)(void *)0x0380FFF4) + 788) == 1) {
            fn_0239A98C((unsigned short)v8, 0x20);
            v19 = v3[1];
            if (v19 == 1) {
                unsigned short *v20 = fn_0239E9C0((short *)(a1 + 15), 128);
                unsigned short *v21 = v20;
                if (v21 != 0) {
                    v20[22] = *v3;
                    v20[23] = v7;
                    v20[24] = 0;
                    SetChallengeText(v8, (char *)v20);
                    fn_0239F778(v21);
                }
            } else if (v19 == 3) {
                int t28 = 28 * v8;
                unsigned char *v23 = *(unsigned char **)((*(unsigned char **)(void *)0x0380FFF4) + 736);
                if (*(unsigned short *)(v23 + t28) != 32)
                    goto else3;
                {
                    unsigned v22 = t28;
                    if (*(unsigned short *)(v23 + v22 + 14) == 0)
                        goto else3;
                goto true3;
else3:
                v1 = 1;
                v6 = v1;
                goto tail;
true3:
                if (CheckChallengeText(a1) != 0)
                    goto true3in;
                v1 = 15;
                v6 = 1;
                *(unsigned short *)(*(unsigned char **)((*(unsigned char **)(void *)0x0380FFF4) + 736) + v22 + 14) = 0;
                goto tail;
true3in:
                v1 = 0;
                *(unsigned short *)(*(unsigned char **)((*(unsigned char **)(void *)0x0380FFF4) + 736) + v22 + 14) = 0;
                v6 = 1;
                goto tail;
                }
            } else {
                *(unsigned short *)(*(unsigned char **)((*(unsigned char **)(void *)0x0380FFF4) + 736) + 28 * v8 + 14) = 0;
                v1 = 14;
                v7 = 2;
                v6 = 1;
            }
            goto tail;
        }
        {
            unsigned short *v24 = *(unsigned short **)((*(unsigned char **)(void *)0x0380FFF4) + 980);
            int v26;
            int v27;
            unsigned int v30;
            unsigned short *v32;
            if (v24[11] != 1)
                goto tail;
            v26 = (v24[10] == a1[17] && v24[9] == a1[16] && v24[8] == a1[15]);
            if (v26 == 0)
                goto tail;
            v27 = v3[1];
                if (v27 == 2) {
                if (*(unsigned short *)((*(unsigned char **)(void *)0x0380FFF4) + 956) != 49)
                    goto tail;
                if (v3[2] != 0) {
                    fn_023954C4();
                    *(unsigned short *)((*(unsigned char **)(void *)0x0380FFF4) + 956) = 53;
                    *(unsigned short *)(*(unsigned int *)((*(unsigned char **)(void *)0x0380FFF4) + 984) + 4) = 12;
                    *(unsigned short *)(*(unsigned int *)((*(unsigned char **)(void *)0x0380FFF4) + 984) + 6) = v3[2];
                    fn_0239477C(2, 2);
                    fn_023969F4(32);
                } else {
                    *(unsigned short *)((*(unsigned char **)(void *)0x0380FFF4) + 956) = 51;
                    v30 = fn_02395334((unsigned int)((char *)a1 + 51));
                    v32 = fn_0239E9C0((short *)(a1 + 15), v30);
                    if (v32 == 0)
                        goto tail;
                    v32[10] |= 0x4000;
                    fn_02382C98(a1 + 22, v32 + 22, a1[3] + 1);
                    v32[22] = *v3;
                    v32[23] = 3;
                    v32[24] = 0;
                    fn_0239F778(v32);
                }
            } else if (v27 == 4) {
                if (*(unsigned short *)((*(unsigned char **)(void *)0x0380FFF4) + 956) != 51)
                    goto tail;
                fn_023954C4();
                if (v3[2] == 0) {
                    fn_023969F4(48);
                    *(unsigned short *)(*(unsigned int *)((*(unsigned char **)(void *)0x0380FFF4) + 984) + 4) = 0;
                    *(unsigned short *)(*(unsigned int *)((*(unsigned char **)(void *)0x0380FFF4) + 984) + 6) = 0;
                } else {
                    *(unsigned short *)(*(unsigned int *)((*(unsigned char **)(void *)0x0380FFF4) + 984) + 4) = 12;
                    *(unsigned short *)(*(unsigned int *)((*(unsigned char **)(void *)0x0380FFF4) + 984) + 6) = v3[2];
                }
                *(unsigned short *)((*(unsigned char **)(void *)0x0380FFF4) + 956) = 53;
                fn_0239477C(2, 2);
            }
            goto tail;
        }
    }
not1:
    {
        if (*(unsigned short *)((*(unsigned char **)(void *)0x0380FFF4) + 788) == 1) {
            v1 = 13;
            v6 = 1;
        }
    }
tail:
    if (v6 != 0) {
        unsigned short *v34 = fn_0239E9C0((short *)(a1 + 15), 0);
        if (v34 != 0) {
            v34[22] = *v3;
            v34[23] = v7;
            v34[24] = v1;
            fn_0239F778(v34);
        }
    }
}

/* ---- RxDeAuthFrame (from wl_rx_man_task.c) ---- */
unsigned int RxDeAuthFrame(a1)
    unsigned short *a1;
{
    int idx = a1[1];
    int base = off_380FFF4;
    unsigned short *p300 = (unsigned short *)((char *)base + 0x300);
    unsigned int result = p300[10];
    switch (result) {
    case 1: {
        unsigned short *prow = *(unsigned short **)(base + 736);
        result = *(unsigned short *)((char *)prow + idx * 28);
        if (result > 0x20) {
            fn_0239A98C((unsigned short)(idx & 0xFFFF), 0x20);
            fn_0239B6F0(a1 + 15, a1[22]);
            result = (unsigned int)fn_0239F9AC(idx);
        }
        break;
    }
    case 2:
    case 3: {
        unsigned int gate, p15, memD;
        result = (unsigned int)base + 768;
        gate = *(unsigned short *)(result + 16);
        if (gate > 0x20
            && a1[17] == *(unsigned short *)(result + 0x82)
            && a1[16] == *(unsigned short *)(result + 0x80)) {
            p15 = *(volatile unsigned short *)(a1 + 15);
            memD = *(unsigned short *)(result + 0x7E);
            if (p15 != memD)
                return memD;
            fn_023969F4(0x20);
            fn_02396A98();
            result = (unsigned int)fn_0239B6F0(a1 + 15, a1[22]);
        }
        break;
    }
    }
    return result;
}

/* ---- RxPsPollFrame (from wl_rx_man_task.c) ---- */
void RxPsPollFrame(packet)
    unsigned short *packet;
{
    unsigned idx;
    char *base;
    char **pp;

    idx = packet[1];
    pp = &unk_380FFF4;
    base = *pp;
    if (*(unsigned short *)(*(int *)(base + 0x2E0) + idx * 0x1C) != 0x40)
        return;
    {
        unsigned short *bits = (unsigned short *)(base + 0x4EC);
        *bits = (unsigned short)(*bits | (1u << idx));
    }
    if (*(unsigned short *)(*pp + 0x16C) != 0)
        fn_023A07BC(1);
    if (*(unsigned short *)(unk_380FFF4 + 0x160) != 0)
        fn_023A07BC(0);
}

/* ---- RxCfEndFrame (from wl_rx_man_task.c) ---- */
void RxCfEndFrame(a1)
    unsigned short *a1;
{
}

typedef struct {
    unsigned char *cur;
    unsigned short f4;
    unsigned short f6;
    unsigned short f8;
    unsigned short fA;
    unsigned short fC;
    unsigned short fE;
    unsigned short f10;
    unsigned short f12;
    unsigned short f14;
    unsigned short f16;
    unsigned char *f18;
    unsigned char *f1C;
    unsigned char *f20;
    unsigned char *f24;
} T;

/* ---- ElementChecker (from wl_rx_man_task.c) ---- */
void ElementChecker(a1)
    T *a1;
{
    unsigned char *v2 = *(unsigned char **)a1;
    int v3;
    unsigned char *v7;
    unsigned int len;
    unsigned int tag;
    char *q;

    q = *(char **)dword_380FFF4 + 0x300;
    a1->f12 = *(unsigned short *)(q + 0x76);
    if ((a1->fC & 0x800) != 0)
        a1->fA |= 1;
    v3 = a1->f8;
    while (v3 > 0) {
        tag = fn_02395334(v2);
        v7 = v2 + 1;
        v2 += 2;
        len = fn_02395334(v7);
        switch (tag) {
        case 0:
            if (len <= 0x20) {
                a1->fC |= 1;
                a1->f18 = v2 - 2;
                if (len == 0 && (a1->fC & 0x800)) {
                    a1->fA |= 1;
                } else {
                    a1->fA &= ~1;
                    if (WCheckSSID((unsigned short)len, v2) != 0)
                        a1->fA |= 1;
                }
            } else {
                a1->fC &= ~1;
                a1->f18 = 0;
            }
            break;
        case 2:
            break;
        case 3:
            if (len >= 1) {
                a1->fC |= 2;
                a1->f12 = fn_02395334(v2);
                if (a1->f12 == *(unsigned short *)((char *)(*(int **)(*(char **)dword_380FFF4 + 0x3D4)) + 0x4A))
                    a1->fA |= 2;
                else
                    a1->fA &= ~2;
            }
            break;
        case 1:
            if (len >= 1) {
                unsigned int t14;
                unsigned int x;
                unsigned int y;
                a1->fC |= 4;
                WElement2RateSet(v2 - 2, &a1->f14);
                q = *(char **)dword_380FFF4;
                t14 = a1->f14;
                q += 0x300;
                x = *(unsigned short *)(q + 0x5C);
                y = *(unsigned short *)(q + 0x5E);
                if ((t14 & ~(x | y)) == 0 &&
                    x == (x & (t14 | a1->f16)))
                    a1->fA |= 4;
                else
                    a1->fA &= ~4;
            }
            break;
        case 5:
            if (len >= 3) {
                a1->fC |= 0x100;
                a1->f20 = v2 - 2;
            }
            break;
        case 4:
            if (len >= 6) {
                a1->fC |= 0x200;
                a1->f1C = v2 - 2;
            }
            break;
        case 0xDD:
            if (len < 8)
                break;
            if (fn_02395334(v2) != 0)
                break;
            if (fn_02395334(v2 + 1) != 9)
                break;
            if (fn_02395334(v2 + 2) != 0xBF)
                break;
            if (fn_02395334(v2 + 3) != 0)
                break;
            a1->fC |= 0x400;
            a1->f24 = v2 - 2;
        }
        v2 += len;
        v3 -= len + 2;
    }
    if ((a1->fC & 8) != 0) {
        q = *(char **)dword_380FFF4 + 0x300;
        if (((*(unsigned short *)(q + 0x60) & 1) != 0) ||
            ((a1->f4 & 0x8000) != 0))
            a1->fA |= 8;
    }
    if ((a1->fC & 0x30) != 0) {
        if ((a1->f6 & 3) == (*(unsigned short *)(*(char **)dword_380FFF4 + 0x300 + 0x78) & 3))
            a1->fA |= 0x10;
        if ((a1->f6 & 0x10) == (*(unsigned short *)(*(char **)dword_380FFF4 + 0x300 + 0x78) & 0x10))
            a1->fA |= 0x20;
    }
}

struct PktBits {
    unsigned short low:2;
    unsigned short kind:2;
    unsigned short nib:4;
    unsigned short mid:4;
    unsigned short b12:1;
    unsigned short rest:3;
};

/* ---- RxManCtrlTask (from wl_rx_man_task.c) ---- */
void RxManCtrlTask(void) {
    int *base;
    int *ctx;
    unsigned short *p7;
    unsigned short *entry;
    unsigned short *p5;
    unsigned int bits;
    unsigned int nib;
    unsigned short mode;

    base = *(int **)0x0380FFF4;
    ctx = (int *)((char *)base + 0x4F4);
    entry = *(unsigned short **)((char *)base + 0x1A0);
    if (entry == (unsigned short *)0xFFFFFFFF)
        return;
    p7 = (unsigned short *)((char *)entry + 0x10);
    p5 = (unsigned short *)((char *)p7 + 0x14);
    if (p7[12] & 1)
        ++*(int *)((char *)ctx + 0x2C);
    else
        ++*(int *)((char *)ctx + 0x28);
    {
        int *ctr = (int *)((char *)ctx + 0x24);
        *ctr += (p7[4] & 0xF0) / 16 - 1;
    }
    int idx = fn_0239AC04((char *)p5 + 0xA);
    p7[1] = (unsigned short)idx;
    if (idx == 0xFF) {
        p7[1] = 0;
        if (*(unsigned short *)((char *)*(int **)0x0380FFF4 + 0x314) == 1) {
            {
                struct PktBits *pk = (struct PktBits *)p5;
            if (pk->kind == 0) {
                nib = pk->nib;
                if (nib == 0)
                    goto nib0;
                if (nib == 4)
                    goto nib4;
                if (nib != 11)
                    goto nibend;
                RxAuthFrame(p7);
                goto nibend;
            nib4:
                RxProbeReqFrame(p7);
                goto nibend;
            nib0:
                RxAssReqFrame(p7);
            nibend:;
            }
            }
        }
    } else {
        fn_0239A96C((unsigned short)idx, (unsigned short)(p7[9] & 0xFF));
        if (((struct PktBits *)p5)->kind == 0 &&
            p7[21] == *(unsigned short *)(*(int *)((char *)*(int **)0x0380FFF4 + 0x2E0) +
                                          idx * 0x1C + 0x14)) {
            ++*(int *)((char *)ctx + 0x3C);
        } else {
            base = *(int **)0x0380FFF4;
            mode = *(unsigned short *)((char *)base + 0x314);
            if (mode == 1)
                goto mode1;
            if (mode == 2)
                goto mode23;
            if (mode != 3)
                goto modeend;
            goto mode23;
        mode1:
                fn_0239A8F8((int)((unsigned int)(idx << 16) >> 16),
                            ((struct PktBits *)p5)->b12);
                {
                    struct PktBits *pk = (struct PktBits *)p5;
                if (pk->kind == 0) {
                    *(unsigned short *)(*(int *)((char *)*(int **)0x0380FFF4 + 0x2E0) +
                                        idx * 0x1C + 0x14) = p5[11];
                    switch (pk->nib) {
                    case 8:
                        RxBeaconFrame(p7);
                        break;
                    case 0:
                        RxAssReqFrame(p7);
                        break;
                    case 2:
                        RxReAssReqFrame(p7);
                        break;
                    case 4:
                        RxProbeReqFrame(p7);
                        break;
                    case 5:
                        RxProbeResFrame(p7, 0);
                        break;
                    case 10:
                        RxDisAssFrame(p7);
                        break;
                    case 11:
                        RxAuthFrame(p7);
                        break;
                    case 12:
                        RxDeAuthFrame(p7);
                        break;
                    default:
                        break;
                    }
                } else if (pk->kind == 1 && pk->nib == 0xA) {
                    RxPsPollFrame(p7);
                }
                }
                goto modeend;
        mode23:
                *(unsigned short *)(*(int *)((char *)base + 0x2E0) + idx * 0x1C + 0x14) = p5[11];
                {
                    struct PktBits *pk = (struct PktBits *)p5;
                if (pk->kind == 0) {
                    switch (pk->nib) {
                    case 8:
                        RxBeaconFrame(p7);
                        break;
                    case 1:
                        RxAssResFrame(p7);
                        break;
                    case 3:
                        RxReAssResFrame(p7);
                        break;
                    case 5:
                        RxProbeResFrame(p7, 0);
                        break;
                    case 10:
                        RxDisAssFrame(p7);
                        break;
                    case 11:
                        RxAuthFrame(p7);
                        break;
                    case 12:
                        RxDeAuthFrame(p7);
                        break;
                    default:
                        break;
                    }
                } else if (pk->kind == 1) {
                    nib = pk->nib;
                    if (nib == 0xE)
                        goto call_ba8;
                    if (nib != 0xF)
                        goto skip_ba8;
                call_ba8:
                    RxCfEndFrame(p7);
                skip_ba8:;
                }
                }
        modeend:;
            }
        }
    fn_02394DF8((char *)*(int **)0x0380FFF4 + 0x1A0, (int)entry);
    if (*(unsigned short *)((char *)*(int **)0x0380FFF4 + 0x1A8) != 0)
        fn_0239477C(1, 7);
}


/* ---- SetChallengeText (from wl_rx_challenge.c) ---- */
void SetChallengeText(index, packet)
    int index; char *packet;
{
    unsigned i;
    unsigned short mixed;
    unsigned count;
    unsigned short *dst;

    mixed = (unsigned short)(half_4808044 + (half_4808044 << 8));
    if (mixed == 0)
        mixed = 1;
    fn_023952E4(mixed);
    *(unsigned short *)(*(int *)(unk_380FFF4 + 0x2E0) + index * 0x1C + 0xE) = mixed;
    dst = (unsigned short *)(packet + 0x34);
    count = fn_02395334(packet + 0x33);
    for (i = 0; i < count; i += 2)
        *dst++ = fn_023952B0();
}

/* ---- CheckChallengeText (from wl_rx_challenge.c) ---- */
int CheckChallengeText(packet)
    unsigned short *packet;
{
    unsigned i;
    unsigned count;
    unsigned short *cursor;

    fn_023952E4(*(unsigned short *)(*(int *)(unk_380FFF4 + 0x2E0) + packet[1] * 0x1C + 0xE));
    cursor = (unsigned short *)((char *)packet + 0x34);
    count = fn_02395334((char *)packet + 0x33);
    for (i = 0; i < (count >> 1); i++) {
        if (*cursor++ != fn_023952B0())
            return 0;
    }
    if ((count & 1) != 0 && (unsigned char)*cursor != (unsigned char)fn_023952B0())
        return 0;
    return 1;
}

typedef struct {
    unsigned short fragNo : 4;
    unsigned short seqNo : 12;
} SeqCtrl;

typedef struct {
    unsigned short fragNo : 4;
    unsigned short seqNo : 12;
} WlSeqCtrlBits;

typedef struct {
    unsigned short addr1[3];
    unsigned short addr2[3];
    WlSeqCtrlBits seqCtrl;
    unsigned short padding;
} WlDefragKey;

typedef struct {
    unsigned short timer;
    unsigned short fragLength;
    WlDefragKey key;
    void *buf;
} WlDefrag;


/* ---- DefragTask ---- */
void DefragTask(void) {
    unsigned short buf[3];
    unsigned short extra[7];
    int *base;
    unsigned short *rec;
    unsigned short *p;
    unsigned int flags;
    unsigned int bit;
    unsigned int nib;

    base = *(int **)0x0380FFF4;
    rec = *(unsigned short **)((char *)base + 0x1AC);
    if (rec == (unsigned short *)0xFFFFFFFF)
        return;
    p = (unsigned short *)((char *)rec + 0x10);
    if (*(unsigned short *)((char *)base + 0x310) == 0x40 && p[8] <= 0x5FC) {
        flags = p[10];
        bit = (unsigned int)((int)flags << 23) >> 31;
        if (bit != 0) {
            fn_023969D8(buf, (char *)p + 0x24);
            flags = p[10];
            bit = (unsigned int)((int)flags << 22) >> 31;
            if (bit != 0)
                goto cleanup;
            fn_023969D8(extra, (char *)p + 0x1E);
        } else {
            fn_023969D8(buf, (char *)p + 0x18);
            flags = p[10];
            bit = (unsigned int)((int)flags << 22) >> 31;
            if (bit != 0)
                fn_023969D8(extra, (char *)p + 0x24);
            else
                fn_023969D8(extra, (char *)p + 0x1E);
        }
        extra[3] = p[21];
        flags = p[10];
        bit = (unsigned int)((int)flags << 21) >> 31;
        if (bit != 1)
            goto use_ce0;
        nib = (unsigned int)((int)p[21] << 28) >> 28;
        if (nib != 0)
            goto use_ce0;
        NewDefragment((char *)p + 8, buf);
        goto cleanup;
    use_ce0:
        MoreDefragment((char *)p + 8, buf);
    }
cleanup:
    fn_02394DF8((char *)*(int **)0x0380FFF4 + 0x1AC, (int)rec);
    if (*(unsigned short *)((char *)*(int **)0x0380FFF4 + 0x1B4) != 0)
        fn_0239477C(2, 9);
}
#undef WLWORK
#define WLWORK (*(char **)0x0380FFF4)

/* ---- NewDefragment ---- */
void NewDefragment(a1, a2)
    unsigned short *a1; WlDefragKey *a2;
{
    WlDefrag *defrag;
    WlDefrag *slot;
    unsigned short *frame;
    unsigned short *buf;
    unsigned int i;
    unsigned int fragCount;
    int free;
    int fragDiff;
    int length;
    unsigned int buflen;

    defrag = (WlDefrag *)(WLWORK + 0x4A0);
    free = -1;
    for (i = 0; i < 3; i++) {
        slot = &defrag[i];
        if (defrag[i].timer != 0) {
            if (a2->addr1[2] != slot->key.addr1[2]) continue;
            if (a2->addr1[1] != slot->key.addr1[1]) continue;
            if (a2->addr1[0] != slot->key.addr1[0]) continue;
            if (a2->addr2[2] != slot->key.addr2[2]) continue;
            if (a2->addr2[1] != slot->key.addr2[1]) continue;
            if (a2->addr2[0] != slot->key.addr2[0]) continue;
            if (a2->seqCtrl.seqNo != slot->key.seqCtrl.seqNo) continue;
            fragCount = fn_0238D594(*a1 & 0xF0, 16);
            fragDiff = fragCount - slot->key.seqCtrl.fragNo;
            if (fragDiff == 0 || (fragDiff & 0x80000000))
                goto done;
            buf = (unsigned short *)defrag[i].buf;
            frame = buf + 8;
            buflen = frame[8];
            length = (int)a1[4] - (int)buflen - 24;
            if (length == 0 || (length & 0x80000000))
                goto done;
            fn_02382C98((char *)a1 + 0x24 + buflen, (char *)frame + 0x2C + buflen, length);
            frame[8] += length;
            slot->key.seqCtrl.fragNo = (unsigned short)fragCount;
            *(int *)(WLWORK + 0x518) += fragCount;
            goto done;
        } else {
            free = i;
        }
    }
    if (free == -1)
        goto done;
    buf = (unsigned short *)fn_02394E7C((WLWORK + 0x14C), 0x622);
    if (buf) {
        slot = &defrag[free];
        fn_02382C98(a2, &slot->key, sizeof(WlDefragKey));
        defrag[free].timer = 5;
        defrag[free].buf = buf;
        frame = buf + 8;
        fn_02382C98(a1, frame + 4, a1[4] + 0xC);
        MIi_WaitDma(*(int *)(WLWORK + 0x2D0));
        fragCount = fn_0238D594(frame[4] & 0xF0, 16);
        slot->key.seqCtrl.fragNo = (unsigned short)fragCount;
        *(int *)(WLWORK + 0x518) += fragCount;
        frame[8] = a1[4] - 24;
        defrag[free].fragLength = (unsigned short)fn_0238D7A0(frame[8], fragCount);
    } else {
        fn_02394FC4(4);
    }
done:;
}

/* ---- MoreDefragment ---- */
void MoreDefragment(a1, a2, unused)
    unsigned short *a1; WlDefragKey *a2; int unused;
{
    WlDefrag *defrag;
    WlDefrag *slot;
    unsigned short *frame;
    unsigned int i;
    unsigned int total;
    int offset;
    int length;
    unsigned int curLen;
    int fragDiff;
    unsigned int frameType;
    int fragCount;

    defrag = (WlDefrag *)(*(char **)0x0380FFF4 + 0x4A0);
    a1[4] -= 24;
    for (i = 0; i < 3; i++) {
        slot = &defrag[i];
        if (defrag[i].timer != 0) {
            if (a2->addr1[2] != slot->key.addr1[2]) continue;
            if (a2->addr1[1] != slot->key.addr1[1]) continue;
            if (a2->addr1[0] != slot->key.addr1[0]) continue;
            if (a2->addr2[2] != slot->key.addr2[2]) continue;
            if (a2->addr2[1] != slot->key.addr2[1]) continue;
            if (a2->addr2[0] != slot->key.addr2[0]) continue;
            if (a2->seqCtrl.seqNo != slot->key.seqCtrl.seqNo) continue;
            fragDiff = (int)*(unsigned short *)&slot->key.seqCtrl - (int)*(unsigned short *)&a2->seqCtrl;
            if ((fragDiff & 0x80000000) != 0)
                return;
            offset = fragDiff * slot->fragLength;
            length = (int)a1[4] - offset;
            if (length == 0)
                return;
            if ((length & 0x80000000) == 0)
                break;
            return;
        }
    }
    if (i != 3) {
        frame = (unsigned short *)defrag[i].buf + 8;
        curLen = frame[8];
        total = curLen + length;
        if (total > 0x5E4) {
            fn_02394DF8((*(char **)0x0380FFF4 + 0x14C), (frame - 8));
            defrag[i].timer = 0;
        } else {
            fn_02382C98((char *)a1 + 0x24 + offset, (char *)frame + 0x2C + curLen, length + 1);
            frame[8] = (unsigned short)total;
            fragCount = fn_0238D594(*a1 & 0xF0, 16);
            defrag[i].key.seqCtrl.fragNo += fragCount - fragDiff;
            *(int *)(*(char **)0x0380FFF4 + 0x518) += fragCount;
            if ((*a1 & 0x100) == 0) {
                defrag[i].timer = 0;
                frame[4] = (unsigned short)((frame[4] & ~0xF0) + 0x10);
                frame[8] += 24;
                frameType = frame[4] & 0xF;
                if (frameType == 0)
                    goto do17;
                if (frameType != 8)
                    goto doC;
                fn_02394D84((*(char **)0x0380FFF4 + 0x14C), (*(char **)0x0380FFF4 + 0x188), (frame - 8));
                fn_0239477C(2, 6);
                goto done;
            do17:
                fn_02394D84((*(char **)0x0380FFF4 + 0x14C), (*(char **)0x0380FFF4 + 0x1A0), (frame - 8));
                fn_0239477C(1, 7);
                goto done;
            doC:
                fn_02394DF8((*(char **)0x0380FFF4 + 0x14C), (frame - 8));
            done:;
            }
        }
    }
}


/* ---- DefragTimerTask (from wl_rx_init.c) ---- */
void DefragTimerTask(void) {
    char *base;
    unsigned i;
    int stride;
    char **pp;

    pp = &unk_380FFF4;
    base = *pp + 0x4A0;
    stride = 0x18;
    for (i = 0; i < 3; i++) {
        int off = i * stride;
        unsigned short *slot = (unsigned short *)(base + off);
        if (*(unsigned short *)(base + off) != 0) {
            *slot = (unsigned short)(*slot - 1);
            if (*slot == 0)
                fn_02394DF8(*pp + 0x14C, *(int *)((char *)slot + 0x14));
        }
    }
}

/* ---- InitRxCtrl (from wl_rx_init.c) ---- */
void InitRxCtrl(void) {
    volatile int zero = 0;
    int **pp;
    volatile unsigned short *out;
    unsigned short mode;
    unsigned short half;

    fn_02382CB4(zero, (char *)*(int **)0x0380FFF4 + 0x498, 0x50);
    *(unsigned short *)0x04808030 = 0x8000;
    pp = (int **)0x0380FFF4;
    mode = *(unsigned short *)((char *)*pp + 0x314);
    switch (mode) {
    case 0:
        *(unsigned short *)0x04808050 = 0x4794;
        *(unsigned short *)0x04808056 = 0x3CA;
        *(unsigned short *)((char *)*pp + 0x396) = 0x17CC;
        break;
    case 1:
        *(unsigned short *)0x04808050 = 0x50C4;
        *(unsigned short *)0x04808056 = 0x862;
        *(unsigned short *)((char *)*pp + 0x396) = 0xE9C;
        break;
    case 2:
        *(unsigned short *)0x04808050 = 0x4BFC;
        *(unsigned short *)0x04808056 = 0x5FE;
        *(unsigned short *)((char *)*pp + 0x396) = 0x1364;
        break;
    case 3:
        *(unsigned short *)0x04808050 = 0x4794;
        *(unsigned short *)0x04808056 = 0x3CA;
        *(unsigned short *)((char *)*pp + 0x396) = 0x17CC;
        break;
    default:
        break;
    }
    *(unsigned short *)0x04808052 = 0x5F60;
    out = (volatile unsigned short *)0x0480805A;
    *out = fn_0238D594(*(unsigned short *)0x04808050 & 0x3FFF, 2);
    half = *out;
    pp = (int **)0x0380FFF4;
    *(unsigned short *)((char *)*pp + 0x49C) = half;
    *(unsigned short *)0x04808062 = 0x5F5E;
    *(unsigned short *)0x04808030 = 0x8001;
    *(unsigned short *)((char *)*pp + 0x498) = 0xFFFF;
}
