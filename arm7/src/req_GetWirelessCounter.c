/* WMSP_GetWirelessCounter and its local error callback (ARM7 candidate). */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct WMCallback {
    u16 apiid;
    u16 errcode;
    u16 wlCmdID;
    u16 wlResult;
} WMCallback;

typedef struct WlDevGetInfoCfm {
    u16 command;
    u16 length;
    u16 resultCode;
    u16 reserved;
    u32 counter[45];
} WlDevGetInfoCfm;

#define WMSP_GetWork fn_0238E688
#define WMSP_GetBuffer4Callback2Wm9 fn_0238DE4C
#define WMSP_ReturnResult2Wm9 fn_0238DEF4
#define WMSP_WL_DevGetWirelessCounter fn_0238FB14
#define MIi_CpuCopy16 fn_02382C98
#define WmspError fn_023925BC
#define WMSP_GetWirelessCounter fn_023925F8

extern void *WMSP_GetWork(void);
extern WMCallback *WMSP_GetBuffer4Callback2Wm9(void);
extern void WMSP_ReturnResult2Wm9(WMCallback *callback);
extern WlDevGetInfoCfm *WMSP_WL_DevGetWirelessCounter(u32 *buf);
extern void MIi_CpuCopy16(const void *src, void *dest, u32 size);

void WmspError(u16 wlCommand, u16 wlResult);

void WMSP_GetWirelessCounter(void) {
    u32 wlBuf[128];
    WlDevGetInfoCfm *pConfirm;
    WMCallback *cb;

    (void)WMSP_GetWork();
    pConfirm = WMSP_WL_DevGetWirelessCounter(wlBuf);
    if (pConfirm->resultCode != 0) {
        WmspError(0x307, pConfirm->resultCode);
        return;
    }
    cb = WMSP_GetBuffer4Callback2Wm9();
    cb->apiid = 32;
    cb->errcode = 0;
    MIi_CpuCopy16(pConfirm->counter, (u16 *)cb + 4, 0xB4);
    WMSP_ReturnResult2Wm9(cb);
}

void WmspError(u16 wlCommand, u16 wlResult) {
    WMCallback *cb = WMSP_GetBuffer4Callback2Wm9();
    cb->apiid = 32;
    cb->errcode = 1;
    cb->wlCmdID = wlCommand;
    cb->wlResult = wlResult;
    WMSP_ReturnResult2Wm9(cb);
}
