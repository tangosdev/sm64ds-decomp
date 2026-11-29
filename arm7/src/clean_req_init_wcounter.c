/* WMSP_InitWirelessCounter and its local error callback (ARM7 candidate). */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct WMCallback {
    u16 apiid;
    u16 errcode;
    u16 wlCmdID;
    u16 wlResult;
} WMCallback;

typedef struct WlDevClrInfoCfm {
    u16 command;
    u16 length;
    u16 resultCode;
} WlDevClrInfoCfm;

#define WMSP_GetWork fn_0238E688
#define WMSP_GetBuffer4Callback2Wm9 fn_0238DE4C
#define WMSP_ReturnResult2Wm9 fn_0238DEF4
#define WMSP_WL_DevSetInitializeWirelessCounter fn_0238FB44
#define WmspError fn_0239252C
#define WMSP_InitWirelessCounter fn_02392568

extern void *WMSP_GetWork(void);
extern WMCallback *WMSP_GetBuffer4Callback2Wm9(void);
extern void WMSP_ReturnResult2Wm9(WMCallback *callback);
extern WlDevClrInfoCfm *WMSP_WL_DevSetInitializeWirelessCounter(u32 *buf);

void WmspError(u16 wlCommand, u16 wlResult);

void WMSP_InitWirelessCounter(void) {
    u32 wlBuf[128];
    WlDevClrInfoCfm *pConfirm;
    WMCallback *cb;

    (void)WMSP_GetWork();
    pConfirm = WMSP_WL_DevSetInitializeWirelessCounter(wlBuf);
    if (pConfirm->resultCode != 0) {
        WmspError(0x305, pConfirm->resultCode);
        return;
    }
    cb = WMSP_GetBuffer4Callback2Wm9();
    cb->apiid = 31;
    cb->errcode = 0;
    WMSP_ReturnResult2Wm9(cb);
}

void WmspError(u16 wlCommand, u16 wlResult) {
    WMCallback *cb = WMSP_GetBuffer4Callback2Wm9();
    cb->apiid = 31;
    cb->errcode = 1;
    cb->wlCmdID = wlCommand;
    cb->wlResult = wlResult;
    WMSP_ReturnResult2Wm9(cb);
}
