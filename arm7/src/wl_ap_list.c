/* Access-point list management, genuine ApList.c-shaped translation unit
 * (SDK lineage: source order UpdateApList, InitApList, UpdateApListTask).
 * UpdateApListTask's aging loop never advances the entry pointer — the pass
 * decrements entry 0 up to four times per call; whether the original was a
 * buggy scan missing the pointer bump or intentional cannot be told from
 * bytes, and the simple reproducing shape is what is enrolled.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef volatile unsigned short vu16;

extern u8 fn_02385334(const void *p);                  /* WL_ReadByte */
extern int fn_02385354(void *p, int data);             /* WL_WriteByte */
extern int fn_02382C80(u16 data, void *destp, u32 size); /* MIi_CpuClear16 */
extern u16 *fn_023969D8(u16 *dst, const u16 *src1);    /* WSetMacAdrs1 */

#define MatchMacAdrs(a, b) ((a)[2] == (b)[2] && (a)[1] == (b)[1] && (a)[0] == (b)[0])

typedef struct {
    u16 rssi;           /* +0x00 */
    u16 channel;        /* +0x02 */
    u16 capaInfo;       /* +0x04 */
    u16 bssid[3];       /* +0x06 */
    u16 ssidLength;     /* +0x0C */
    u8 ssid[32];        /* +0x0E */
    u16 beaconInterval; /* +0x2E */
    u16 lifeTime;       /* +0x30 */
} WlApElement;          /* size 0x32 */

typedef struct {
    char _pad[0x200];
    WlApElement ApList[4]; /* +0x200 */
} WlMan;

#define wlMan (*(WlMan **)0x0380FFF4)

typedef struct {
    u16 _a[4];
} FIRM_HEADER;

typedef union {
    struct {
        u16 _p[5];
        u16 rsv_RSSI;   /* +0x12 */
    } Rx;
} MAC_HEADER;

typedef struct {
    u16 FrameCtrl;      /* +0x00 */
    u16 Duration;       /* +0x02 */
    u16 DA[3];          /* +0x04 */
    u16 SA[3];          /* +0x0A */
    u16 BSSID[3];       /* +0x24 within the received frame */
    u16 SeqCtrl;
} MAN_HEADER;

typedef union {
    u16 Data;
    u16 Bit;
} CAPA_INFO;

typedef struct {
    u32 TimeStamp[2];
    u16 BeaconInterval; /* +0x34 within the received frame */
    CAPA_INFO CapaInfo; /* +0x36 within the received frame */
    u8 Buf[54];
    u8 pad[2];
} BEACON_BODY;

typedef struct {
    FIRM_HEADER FirmHeader;
    MAC_HEADER MacHeader;
    MAN_HEADER Dot11Header;
    BEACON_BODY Body;
} BEACON_FRAME;

typedef struct {
    u8 ID;
    u8 Length;
    u8 SSID[32];
} SSID_ELEMENT;

static inline int MI_CpuClear16(void *dst, int len) {
    vu16 zero = 0;
    return fn_02382C80(zero, dst, len);
}


void UpdateApList(u16 channel, BEACON_FRAME *pFrm, SSID_ELEMENT *pSSID)
{
    WlApElement *pApList = wlMan->ApList;
    u32 i, j;
    u32 free0, free1, life1;

    if (fn_02385334(&pSSID->Length) > 0x20)
        return;

    free0 = 4;
    free1 = 4;
    life1 = 1024;

    for (i = 0; i < 4; i++, pApList++)
    {
        if (pApList->rssi)
        {
            if (MatchMacAdrs(pApList->bssid, pFrm->Dot11Header.BSSID))
                goto lbl;
            if (pApList->lifeTime < life1)
            {
                life1 = pApList->lifeTime;
                free1 = i;
            }
        }
        else
        {
            free0 = i;
        }
    }

    if (free0 != 4)
        i = free0;
    else if (free1 != 4)
        i = free1;
    else
        return;

lbl:
    pApList = &wlMan->ApList[i];
    MI_CpuClear16(pApList, sizeof(*pApList));
    pApList->lifeTime = 1024;
    pApList->rssi = pFrm->MacHeader.Rx.rsv_RSSI & 0xFF;
    pApList->channel = channel;
    fn_023969D8(pApList->bssid, pFrm->Dot11Header.BSSID);

    pApList->ssidLength = fn_02385334(&pSSID->Length);
    for (j = 0; j < pApList->ssidLength; ++j)
    {
        fn_02385354(&pApList->ssid[j], fn_02385334(&pSSID->SSID[j]));
    }

    pApList->beaconInterval = pFrm->Body.BeaconInterval;
    pApList->capaInfo = pFrm->Body.CapaInfo.Data;
}

int InitApList(void) {
    return MI_CpuClear16(wlMan->ApList, sizeof(wlMan->ApList));
}

void UpdateApListTask(void) {
    unsigned short *ap = (unsigned short *)(*(char **)0x0380FFF4 + 0x200);
    unsigned int i;
    for (i = 0; i < 4; i++) {
        if (ap[0x18] != 0) {
            ap[0x18] -= 1;
            if (ap[0x18] == 0)
                ap[0] = 0;
        }
    }
}

