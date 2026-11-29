/* Wireless RX data path (wl_rx_data): received data frames, MP frames, key
 * data frames and MP acknowledgements.  Genuine-C consolidation candidate for
 * storage 0x023A3714..0x023A4054.  The fn_* spellings are temporary link names
 * for sibling ARM7 rows whose wireless names have not been enrolled yet. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef volatile unsigned short vu16;

#pragma force_active on
#pragma opt_propagation off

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

extern int CAM_Search(u16 *macAdrs);
extern int MakeDisAssFrame(u16 *macAdrs, int reason);
extern int MakeDeAuthFrame(u16 *macAdrs, int reason);
extern int TxManCtrlFrame(int frame);
extern void CAM_SetPowerMgtMode(u32 station, u32 mode);
extern int WL_WriteByte(u32 addr, u32 value);
extern int MIi_CpuCopy16(u16 *src, u16 *dest, u32 size);
extern void CAM_SetRSSI(u16 station, u16 rssi);
extern void WSetMacAdrs1(u16 *dst, u16 *src);
extern void WSetPowerState(u32 state);
extern void SendMessageToWmDirect(int bufMan, int buf);
extern void ReleaseHeapBuf(int bufMan, int buf);
extern void AddTask(int priority, int task);
extern int wl_div(int a, int b);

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

/* Task 6: hands the next received data frame to the WMSP as indication
 * 0x180, or drops it (wrong state, unknown or unassociated sender: answered
 * with a disassociation or deauthentication, duplicate). */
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
    *v2p += wl_div(cfg[4] & 0xF0, 16) - 1;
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

/* MP frame from the parent: indication 0x182 to the WMSP (with the key data
 * state and the time the MP sequence takes).  Returns 0 when the frame was
 * handed on, 1 to drop it. */
int RxMpFrame(u16 *a1) {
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
        u8 *w2 = *(u8 **)0x0380FFF4;
        u32 station = *(u16 *)(w2 + 0x384);
        u32 scale = station * 0x1C;
        u32 table = *(u32 *)(w2 + 0x2E0);
        u16 *entry = (u16 *)(table + scale);
        entry[0xC] = entry[0xD];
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

/* Key data frame from a child during the parent's MP sequence: copies it into
 * the child's entry of the MP state (unknown or unassociated senders get a
 * deauthentication). */
int RxKeyDataFrame(u16 *a1) {
    u8 *base;
    u16 *v3;
    u16 *v4;
    int result;
    u16 h14;
    u16 *row;
    u16 h13;
    u16 h12;
    int left;

    base = wlWorkBytes;
    v3 = (u16 *)(base + 996);
    v4 = (u16 *)(*(u32 *)(base + 1140) + 16);
    result = *(u16 *)((u8 *)v3 + 0x3C);
    if (result == 0)
        return result;
    h14 = a1[14];
    row = (u16 *)(base + 0x300);
    if (h14 != *(u16 *)((u8 *)row + 0x64))
        return (int)row;
    h13 = a1[13];
    if (h13 != *(u16 *)((u8 *)row + 0x62))
        return (int)row;
    h12 = a1[12];
    result = *(u16 *)((u8 *)row + 0x60);
    if (h12 != (u16)result)
        return result;
    left = (u16)a1[8] - 24;
    result = (u16)v4[3] - 8;
    if (left > result)
        return result;
    result = CAM_Search(a1 + 15);
    if (result != 255 && result != 0) {
        int scale = 28 * result;
        if (*(u16 *)(*(int *)(*(int *)0x0380FFF4 + 736) + scale) != 64) {
            result = MakeDeAuthFrame(a1 + 15, 7);
            if (result != 0)
                return TxManCtrlFrame(result);
        } else {
            u16 id = (u16)result;
            u32 bit = ((u32)a1[10] << 19) >> 31;
            u8 *slot;
            u16 *walk;
            u32 i;
            CAM_SetPowerMgtMode(id, bit);
            slot = *(u8 **)(*(int *)0x0380FFF4 + 736) + scale;
            *(u16 *)(slot + 24) = *(u16 *)(slot + 26);
            result = (u16)(1 << *(u16 *)(*(u8 **)(*(int *)0x0380FFF4 + 736) + scale + 2));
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
                    result = WL_WriteByte(addr, (u8)s7);
                }
                if (*walk != 0)
                    return MIi_CpuCopy16(a1 + 22, walk + 4, (u16)*walk + 1);
            }
        }
    }
    return result;
}

/* MP ACK frame from the parent: indication 0x185 to the WMSP. */
int RxMpAckFrame(u16 *a1) {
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
        u16 cur = *slot;
        int bit94 = *(u16 *)0x04808094 & 0x8000;
        int *gp = (int *)0x0380FFF4;
        u8 *b = (u8 *)(*gp + 0x400);
        u16 mid = *(u16 *)(b + 0x9E);
        int bit98 = *(u16 *)0x04808098 & 0x8000;
        int mixed = mid | (bit98 >> 4);
        mixed = mixed | (bit94 >> 3);
        *slot = (u16)(cur | mixed);
        SendMessageToWmDirect(*gp + 0x14C, (int)rec);
    }
    return 0;
}
