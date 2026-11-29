/* req_SetParentParam.c: WMSP set-parent-parameter request.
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
#define WMSP_GetBuffer4Callback2Wm9 fn_0238DE4C
#define WMSP_GetWork fn_0238E688
#define WMSP_ReturnResult2Wm9 fn_0238DEF4
#define WMSP_SetParentParam fn_023908FC
#define WMSP_WL_ParamSetMaxConnectableChild fn_0238FCF0
#define WmspError fn_023908C0

extern int WMSP_GetWork(void);
extern void MI_CpuCopy8(void *, void *, u32);
extern u16 *WMSP_GetBuffer4Callback2Wm9(void);
extern int WMSP_ReturnResult2Wm9(void *ptr);
extern u16 *WMSP_WL_ParamSetMaxConnectableChild(u16 *, u16);
extern int WmspError(int wlCommand, int wlResult);

void WMSP_SetParentParam(int *a1)
{
    u16 buf[0x102];
    u16 *v3;
    u16 *p;
    int v1;
    int *v4;
    int v0 = WMSP_GetWork() + 0x1000;
    v4 = *(int **)(v0 + 0x610);
    WMSP_GetWork();
    MI_CpuCopy8((void *)a1[1], (void *)(*v4 + 0xE4), 0x40);
    v3 = (u16 *)*v4;
    if (((1 << v3[0x8A]) & v3[0xF8]) == 0) {
        p = WMSP_GetBuffer4Callback2Wm9();
        p[0] = 7;
        p[1] = 6;
        WMSP_ReturnResult2Wm9(p);
    } else {
        p = WMSP_WL_ParamSetMaxConnectableChild(buf, v3[0x79]);
        v1 = p[2];
        if (v1 != 0) {
            WmspError(0x212, v1);
        } else {
            p = WMSP_GetBuffer4Callback2Wm9();
            p[0] = 7;
            p[1] = 0;
            WMSP_ReturnResult2Wm9(p);
        }
    }
}

int WmspError(int wlCommand, int wlResult)
{
    WMCallback *cb = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
    cb->apiid = 7;
    cb->errcode = 1;
    cb->wlCmdID = wlCommand;
    cb->wlResult = wlResult;
    return WMSP_ReturnResult2Wm9(cb);
}
