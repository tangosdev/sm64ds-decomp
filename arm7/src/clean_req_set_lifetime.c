/* WMSP_SetLifeTime and its local error callback (ARM7 candidate). */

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
#define WMSP_WL_ParamSetLifeTime fn_0238FD50
#define WmspError fn_023922A8
#define WMSP_SetLifeTime fn_023922E4

extern void *WMSP_GetWork(void);
extern WMCallback *WMSP_GetBuffer4Callback2Wm9(void);
extern void WMSP_ReturnResult2Wm9(WMCallback *callback);
extern WlParamSetCfm *WMSP_WL_ParamSetLifeTime(u32 *buf, u16 tableNumber, u16 camLifeTime, u16 frameLifeTime);

void WmspError(u16 wlCommand, u16 wlResult);

void WMSP_SetLifeTime(u32 *request) {
    u32 wlBuf[128];
    WlParamSetCfm *pConfirm;
    WMCallback *cb;

    (void)WMSP_GetWork();
    pConfirm = WMSP_WL_ParamSetLifeTime(wlBuf, (u16)request[1], (u16)request[2], (u16)request[3]);
    if (pConfirm->resultCode != 0) {
        WmspError(0x211, pConfirm->resultCode);
        return;
    }
    cb = WMSP_GetBuffer4Callback2Wm9();
    cb->apiid = 29;
    cb->errcode = 0;
    WMSP_ReturnResult2Wm9(cb);
}

void WmspError(u16 wlCommand, u16 wlResult) {
    WMCallback *cb = WMSP_GetBuffer4Callback2Wm9();
    cb->apiid = 7; /* retail uses the parent-param api id here */
    cb->errcode = 1;
    cb->wlCmdID = wlCommand;
    cb->wlResult = wlResult;
    WMSP_ReturnResult2Wm9(cb);
}
