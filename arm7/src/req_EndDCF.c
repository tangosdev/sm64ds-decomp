/* req_EndDCF.c: WMSP end-DCF request.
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

#define WMSP_EndDCF fn_02391E94
#define WMSP_GetBuffer4Callback2Wm9 fn_0238DE4C
#define WMSP_ReturnResult2Wm9 fn_0238DEF4

extern WMCallback *WMSP_GetBuffer4Callback2Wm9(void);
extern int WMSP_ReturnResult2Wm9(void *ptr);

void WMSP_EndDCF(void) {
    WMCallback *cb = WMSP_GetBuffer4Callback2Wm9();
    cb->apiid = 0x13;
    cb->errcode = 0;
    WMSP_ReturnResult2Wm9(cb);
}
