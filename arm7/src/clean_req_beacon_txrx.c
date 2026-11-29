/* WMSP_SetBeaconTxRxInd and its local error callback (ARM7 candidate). */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct WMCallback {
    u16 apiid;
    u16 errcode;
    u16 wlCmdID;
    u16 wlResult;
} WMCallback;

typedef struct WlParamSetCfm {
    u16 command;
    u16 length;
    u16 resultCode;
} WlParamSetCfm;

#define WMSP_GetWork fn_0238E688
#define WMSP_GetBuffer4Callback2Wm9 fn_0238DE4C
#define WMSP_ReturnResult2Wm9 fn_0238DEF4
#define WMSP_WL_ParamSetBeaconSendRecvInd fn_0238FC90
#define WMSP_SetBeaconTxRxInd fn_02392094
#define WmspError fn_02392058

extern void *WMSP_GetWork(void);
extern WMCallback *WMSP_GetBuffer4Callback2Wm9(void);
extern void WMSP_ReturnResult2Wm9(WMCallback *callback);
extern WlParamSetCfm *WMSP_WL_ParamSetBeaconSendRecvInd(u32 *buf, u16 enableMessage);

void WmspError(u16 wlCommand, u16 wlResult);

void WMSP_SetBeaconTxRxInd(u32 *request) {
    u32 wlBuf[128];
    WlParamSetCfm *pConfirm;
    WMCallback *cb;

    (void)WMSP_GetWork();
    pConfirm = WMSP_WL_ParamSetBeaconSendRecvInd(wlBuf, (u16)request[1]);
    if (pConfirm->resultCode != 0) {
        WmspError(0x215, pConfirm->resultCode);
    } else {
        cb = WMSP_GetBuffer4Callback2Wm9();
        cb->apiid = 25;
        cb->errcode = 0;
        WMSP_ReturnResult2Wm9(cb);
    }
}

void WmspError(u16 wlCommand, u16 wlResult) {
    WMCallback *cb = WMSP_GetBuffer4Callback2Wm9();
    cb->apiid = 25;
    cb->errcode = 1;
    cb->wlCmdID = wlCommand;
    cb->wlResult = wlResult;
    WMSP_ReturnResult2Wm9(cb);
}
