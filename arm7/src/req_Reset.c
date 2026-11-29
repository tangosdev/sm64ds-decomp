/* req_Reset.c: WMSP reset request.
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

#define WMSP_CopyMacAddress fn_0238E57C
#define WMSP_GetBuffer4Callback2Wm9 fn_0238DE4C
#define WMSP_GetWork fn_0238E688
#define WMSP_Reset fn_02390604
#define WMSP_ReturnResult2Wm9 fn_0238DEF4
#define WMSP_WL_DevGetStationState fn_0238FB00
#define WMSP_WL_DevIdle fn_0238FB88
#define WMSP_WL_MlmeDeAuthenticate fn_02390214
#define WMSP_WL_MlmeReset fn_023904C0
#define WMSP_WL_ParamGetMode fn_0238FBB8
#define WmspError fn_023905CC

extern void *WMSP_GetWork(void);
extern u16 *WMSP_WL_DevGetStationState(u16 *a1);
extern u16 *WMSP_WL_ParamGetMode(u16 *a1);
extern u16 *WMSP_CopyMacAddress(u16 *result, u16 *a2);
extern u16 *WMSP_WL_MlmeDeAuthenticate(u16 *a1, void *src, u16 a3);
extern u16 *WMSP_WL_MlmeReset(u16 *a1, u16 a2);
extern u16 *WMSP_WL_DevIdle(u16 *a1);
extern u16 *fn_0238FA8C(u16 *a1, u16 a2, u16 a3,
                                   u16 a4, u16 a5);
extern int WmspError(int wlCommand, int wlResult);
extern u16 *WMSP_GetBuffer4Callback2Wm9(void);
extern int WMSP_ReturnResult2Wm9(void *ptr);

int WMSP_Reset(void) {
#pragma opt_propagation off
    u16 scratch[4];
    u16 buf[256];
    char *base;
    char *hi;
    volatile int **pp;
    u16 *p;
    u16 *ret;
    u16 st;
    int kind;
    int tag;

    base = (char *)WMSP_GetWork();
    hi = base + 0x1000;
    pp = *(volatile int ***)(hi + 0x610);
    p = buf;
    (*pp)[4] = 0;
    (*pp)[6] = 0;
    (*pp)[5] = 0;

    ret = WMSP_WL_DevGetStationState(p);
    st = ret[2];
    if (st != 0)
        return WmspError(0x308, st);
    kind = ret[3];

    ret = WMSP_WL_ParamGetMode(p);
    st = ret[2];
    if (st != 0)
        return WmspError(0x308, st);
    tag = ret[3];

    switch (kind) {
    case 0x40:
    case 0x30:
        if ((u16)(tag + 0xFFFE) <= 1) {
            WMSP_CopyMacAddress(scratch, (u16 *)((char *)*pp + 0x186));
            ret = WMSP_WL_MlmeDeAuthenticate(p, scratch, 3);
            st = ret[2];
            if (st != 0)
                return WmspError(5, st);
        }
    case 0x20:
        ret = WMSP_WL_MlmeReset(p, 1);
        st = ret[2];
        if (st != 0)
            return WmspError(0, st);
    case 0:
        ret = WMSP_WL_DevIdle(p);
        st = ret[2];
        if (st != 0)
            return WmspError(0x302, st);
    case 0x10:
        if (tag == 0) {
            ret = fn_0238FA8C(p, 0, 0, 0x14, 1);
            st = ret[2];
            if (st != 0)
                return WmspError(0x309, st);
        }
    default:
        *(volatile u16 *)*pp = 2;
        {
            u16 *msg = WMSP_GetBuffer4Callback2Wm9();
            msg[0] = 1;
            msg[1] = 0;
            return WMSP_ReturnResult2Wm9(msg);
        }
    }
}

int WmspError(int wlCommand, int wlResult)
{
    WMCallback *cb = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
    cb->apiid = 1;
    cb->errcode = 1;
    cb->wlCmdID = wlCommand;
    cb->wlResult = wlResult;
    return WMSP_ReturnResult2Wm9(cb);
}
