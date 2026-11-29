/* req_End.c: WMSP end request.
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

enum {
    WM_STATE_READY = 0,
    WM_STATE_STOP = 1,
    WM_STATE_IDLE = 2
};

enum {
    WM_ERRCODE_SUCCESS = 0,
    WM_ERRCODE_FAILED = 1,
    WM_ERRCODE_ILLEGAL_STATE = 3
};

enum {
    WM_APIID_END = 2,
    DEV_SHUTDOWN_REQ_CMD = 0x301
};

#define PM_SetLEDPattern fn_02389D60
#define WMSP_End fn_0239081C
#define WMSP_GetBuffer4Callback2Wm9 fn_0238DE4C
#define WMSP_GetWork fn_0238E688
#define WMSP_ReturnResult2Wm9 fn_0238DEF4
#define WMSP_WL_DevShutdown fn_0238FBA0
#define WmspError fn_023907E0

extern void *WMSP_GetWork(void);
extern void *WMSP_GetBuffer4Callback2Wm9(void);
extern void WMSP_ReturnResult2Wm9(void *ptr);
extern WlCmdCfm *WMSP_WL_DevShutdown(u16 *buf);
extern void WmspError(u16 wlCommand, u16 wlResult);
extern void PM_SetLEDPattern(int pattern);

void WMSP_End(void) {
    u16 buf[0x100];
    char *base = (char *)WMSP_GetWork();
    char *hi = base + 0x1000;
    u16 **pp = *(u16 ***)(hi + 0x610);
    if (**pp != WM_STATE_IDLE) {
        WMCallback *cb = WMSP_GetBuffer4Callback2Wm9();
        cb->apiid = WM_APIID_END;
        cb->errcode = WM_ERRCODE_ILLEGAL_STATE;
        WMSP_ReturnResult2Wm9(cb);
    } else {
        WlCmdCfm *confirm = WMSP_WL_DevShutdown(buf);
        if (confirm->resultCode != 0) {
            WmspError(DEV_SHUTDOWN_REQ_CMD, confirm->resultCode);
        } else {
            WMCallback *cb;

            **pp = WM_STATE_STOP;
            PM_SetLEDPattern(1);
            **pp = WM_STATE_READY;
            cb = WMSP_GetBuffer4Callback2Wm9();
            cb->apiid = WM_APIID_END;
            cb->errcode = WM_ERRCODE_SUCCESS;
            WMSP_ReturnResult2Wm9(cb);
        }
    }
}

void WmspError(u16 wlCommand, u16 wlResult) {
    WMCallback *cb = WMSP_GetBuffer4Callback2Wm9();
    cb->apiid = WM_APIID_END;
    cb->errcode = WM_ERRCODE_FAILED;
    cb->wlCmdID = wlCommand;
    cb->wlResult = wlResult;
    WMSP_ReturnResult2Wm9(cb);
}
