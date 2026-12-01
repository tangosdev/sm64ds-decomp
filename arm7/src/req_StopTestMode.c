/* WMSP_StopTestMode and its local error callback (ARM7 candidate). */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct WMCallback {
    u16 apiid;
    u16 errcode;
    u16 wlCmdID;
    u16 wlResult;
} WMCallback;

typedef struct WlCmdCfm {
    u16 command;
    u16 length;
    u16 resultCode;
} WlCmdCfm;

typedef struct WmspStatus {
    u16 state;
} WmspStatus;

typedef struct WmspArm9Buf {
    WmspStatus *status;
} WmspArm9Buf;

typedef struct WmspWork {
    u8 reserved[0x1610];
    WmspArm9Buf *arm9Buf;
} WmspWork;

#define WMSP_GetWork fn_0238E688
#define WMSP_GetBuffer4Callback2Wm9 fn_0238DE4C
#define WMSP_ReturnResult2Wm9 fn_0238DEF4
#define WMSP_WL_DevTestSignal fn_0238FA8C
#define WmspError fn_023921F0
#define WMSP_StopTestMode fn_0239222C

extern WmspWork *WMSP_GetWork(void);
extern WMCallback *WMSP_GetBuffer4Callback2Wm9(void);
extern void WMSP_ReturnResult2Wm9(WMCallback *callback);
extern WlCmdCfm *WMSP_WL_DevTestSignal(u32 *buf, u16 control, u16 signal, u16 rate, u16 channel);

void WmspError(u16 wlCommand, u16 wlResult);

void WMSP_StopTestMode(void) {
    u32 wlBuf[128];
    WmspWork *work = WMSP_GetWork();
    WmspArm9Buf *arm9Buf = work->arm9Buf;
    WlCmdCfm *pConfirm = WMSP_WL_DevTestSignal(wlBuf, 0, 0, 20, 1);
    WMCallback *cb;

    if (pConfirm->resultCode != 0) {
        WmspError(0x309, pConfirm->resultCode);
        return;
    }
    arm9Buf->status->state = 2;
    cb = WMSP_GetBuffer4Callback2Wm9();
    cb->apiid = 27;
    cb->errcode = 0;
    WMSP_ReturnResult2Wm9(cb);
}

void WmspError(u16 wlCommand, u16 wlResult) {
    WMCallback *cb = WMSP_GetBuffer4Callback2Wm9();
    cb->apiid = 27;
    cb->errcode = 1;
    cb->wlCmdID = wlCommand;
    cb->wlResult = wlResult;
    WMSP_ReturnResult2Wm9(cb);
}
