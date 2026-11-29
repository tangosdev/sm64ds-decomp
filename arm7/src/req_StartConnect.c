/* req_StartConnect.c: WMSP start-connect request.
 * The fn_* macros keep the retail link names used by neighboring objects;
 * inside the module the recovered wireless-library names are used. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct WlCmdCfm {
    u16 cmdID;
    u16 length;
    u16 resultCode;
} WlCmdCfm;

typedef struct WMCallback {
    u16 apiid;
    u16 errcode;
    u16 wlCmdID;
    u16 wlResult;
} WMCallback;

#define MI_CpuCopy8 fn_02382DC0
#define MIi_CpuClear16 fn_02382C80
#define WMSP_CopyMacAddress fn_0238E57C
#define WMSP_FillRssiIntoList fn_0238E120
#define WMSP_GetBuffer4Callback2Wm9 fn_0238DE4C
#define WMSP_GetLinkLevel fn_0238E0BC
#define WMSP_GetRssi8 fn_0238E184
#define WMSP_GetWork fn_0238E688
#define WMSP_InitSendQueue fn_02393CA8
#define WMSP_ReturnResult2Wm9 fn_0238DEF4
#define WMSP_SetAllParams fn_0238E2CC
#define WMSP_StartConnectEx fn_02391200
#define WMSP_WL_DevClass1 fn_0238FB70
#define WMSP_WL_MlmeAssociate fn_02390194
#define WMSP_WL_MlmeAuthenticate fn_02390298
#define WMSP_WL_MlmeJoin fn_0239031C
#define WmspError fn_023911C4

extern void *WMSP_GetWork(void);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern u16 *WMSP_GetBuffer4Callback2Wm9(void);
extern int WMSP_ReturnResult2Wm9(void *ptr);
extern int WMSP_SetAllParams(int a, u16 *b);
extern u16 *WMSP_WL_DevClass1(u16 *a);
extern int WmspError(int wlCommand, int wlResult);
extern u16 *WMSP_WL_MlmeJoin(u16 *a, u16 b, void *src);
extern void WMSP_CopyMacAddress(void *dst, void *src);
extern u16 *WMSP_WL_MlmeAuthenticate(u16 *a, void *src, int c, int d);
extern u16 *WMSP_WL_MlmeAssociate(u16 *a, void *src, int c, int d);
extern void MIi_CpuClear16(int v, void *dst, int n);
extern void WMSP_InitSendQueue(void);
extern int WMSP_GetRssi8(int a);
extern int WMSP_GetLinkLevel(int a);
extern int WMSP_FillRssiIntoList(int a);

struct Big {
    int w;
    u16 rest[0xF6];
};

void WMSP_StartConnectEx(int *a1) {
    volatile u16 one;
    u16 tmp2[3];
    u16 tmp8[3];
    struct Big big;
    u16 area[0x2C];
    u16 *bp;
    char *base;
    u16 *rec;
    char *obj;
    u16 *p;
    u16 *res;
    int bit;
    int saved;

    bp = (u16 *)&big;
    base = (char *)WMSP_GetWork();
    rec = *(u16 **)(base + 0x1610);
    MI_CpuCopy8(*(void **)((char *)a1 + 4), rec + 8, 0xC0);
    if (rec[0x26] >= 0x10 && (((u8 *)rec)[0x5B] & 1) == 0) {
        p = WMSP_GetBuffer4Callback2Wm9();
        p[0] = 12;
        p[1] = 11;
        p[4] = 6;
        WMSP_ReturnResult2Wm9(p);
        return;
    }

    bit = 1 << rec[0x23];
    if ((bit & *(u16 *)(*(char **)rec + 0x1F0)) == 0
        || ((bit >> 1) & 0x1FFF) == 0) {
        p = WMSP_GetBuffer4Callback2Wm9();
        p[0] = 12;
        p[1] = 6;
        p[4] = 6;
        WMSP_ReturnResult2Wm9(p);
        return;
    }

    p = WMSP_GetBuffer4Callback2Wm9();
    p[0] = 12;
    p[1] = 0;
    p[4] = 6;
    WMSP_ReturnResult2Wm9(p);

    obj = *(char **)rec;
    obj += 0x100;
    if (*(u16 *)(obj + 0xE8) == 1) {
        if (rec[0x1F] & 1)
            *(u16 *)(obj + 0xE8) = 1;
        else
            *(u16 *)(obj + 0xE8) = 2;
    } else if (rec[0x1F] & 2) {
        *(u16 *)(obj + 0xE8) = 2;
    } else {
        *(u16 *)(obj + 0xE8) = 1;
    }

    if (rec[0x1E] & 0x20)
        *(u16 *)(*(char **)rec + 0x1EA) = 1;
    else
        *(u16 *)(*(char **)rec + 0x1EA) = 0;

    if (rec[0x1E] & 0x10)
        *(int *)(*(char **)rec + 0x194) = 1;
    else
        *(int *)(*(char **)rec + 0x194) = 0;

    if (rec[0x26] == 0)
        *(u16 *)(*(char **)rec + 0xE2) = 3;
    else
        *(u16 *)(*(char **)rec + 0xE2) = 2;

    if (WMSP_SetAllParams(12, bp) == 0)
        return;

    res = WMSP_WL_DevClass1(bp);
    if (res[2] != 0) {
        WmspError(0x303, res[2]);
        return;
    }

    MI_CpuCopy8(rec + 8, area + 8, 0x40);
    if (*(u16 *)(*(char **)rec + 0xE2) == 2) {
        area[13] = 0x20;
        area[14] = rec[0x2A];
        area[15] = rec[0x2B];
        area[16] = rec[0x2C];
        area[17] = 0;
        MI_CpuCopy8((char *)a1 + 8, area + 18, 0x18);
    }

    res = WMSP_WL_MlmeJoin(bp, 0x7D0, area + 8);
    if (res[2] != 0 || res[3] != 0) {
        WmspError(3, res[2]);
        return;
    }

    WMSP_CopyMacAddress(*(char **)rec + 0x186, res + 4);
    {
        int add = (((u8 *)rec)[0x5B] & 4) ? 6 : 0;
        *(u16 *)(*(char **)rec + 0x18E) = (u16)(rec[0x2F] + 2 + add);
        add = (((u8 *)rec)[0x5B] & 4) ? 0x2A : 0;
        *(u16 *)(*(char **)rec + 0x190) = (u16)(rec[0x2E] + 4 + add);
    }

    WMSP_CopyMacAddress(tmp2, *(char **)rec + 0x186);
    res = WMSP_WL_MlmeAuthenticate(bp, tmp2, 0, 0x7D0);
    if (res[2] == 12 && res[3] == 19) {
        p = WMSP_GetBuffer4Callback2Wm9();
        p[0] = 12;
        p[1] = 12;
        WMSP_ReturnResult2Wm9(p);
        return;
    }
    if (res[2] != 0 || res[3] != 0) {
        WmspError(4, res[2]);
        return;
    }

    WMSP_CopyMacAddress(tmp8, *(char **)rec + 0x186);
    res = WMSP_WL_MlmeAssociate(bp, tmp8, 1, 0x7D0);
    if (res[2] == 12 && res[3] == 19) {
        p = WMSP_GetBuffer4Callback2Wm9();
        p[0] = 12;
        p[1] = 11;
        WMSP_ReturnResult2Wm9(p);
        return;
    }
    if (res[2] != 0 || res[3] != 0) {
        WmspError(6, res[2]);
        return;
    }

    *(u16 *)(*(char **)rec + 0x184) = res[4];
    *(u16 *)(*(char **)rec + 0xB6) = rec[0x2C];
    one = 1;
    MIi_CpuClear16(one, *(char **)rec + 0x1F4, 0x20);
    WMSP_InitSendQueue();
    saved = WMSP_GetRssi8((u8)rec[9]);
    *(u16 *)(*(char **)rec + 0xB8) = (u16)WMSP_GetLinkLevel(saved);
    WMSP_FillRssiIntoList(saved);
    **(u16 **)rec = 8;
    p = WMSP_GetBuffer4Callback2Wm9();
    p[0] = 12;
    p[1] = 0;
    p[4] = 7;
    p[5] = *(u16 *)(*(char **)rec + 0x184);
    WMSP_ReturnResult2Wm9(p);
}

int WmspError(int wlCommand, int wlResult)
{
    WMCallback *cb = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
    cb->apiid = 12;
    cb->errcode = 1;
    cb->wlCmdID = wlCommand;
    cb->wlResult = wlResult;
    return WMSP_ReturnResult2Wm9(cb);
}
