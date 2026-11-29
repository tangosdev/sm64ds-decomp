/* req_StartDCF.c: WMSP start-DCF request.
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

#define WMSP_GetBuffer4Callback2Wm9 fn_0238DE4C
#define WMSP_GetWork fn_0238E688
#define WMSP_ReturnResult2Wm9 fn_0238DEF4
#define WMSP_StartDCF fn_02391D0C

#pragma opt_propagation off

extern int *WMSP_GetWork(void);
extern int WMSP_GetBuffer4Callback2Wm9(int a1);
extern int WMSP_ReturnResult2Wm9(int a1);

typedef struct WmspDcfStatus {
    short state;
    char _2[0x12];
    int dcf_flag;
    char _18[8];
    int dcf_sendFlag;
    char _24[0x80];
    int dcf_sendData;
    short dcf_sendSize;
    short dcf_recvBufSel;
    int dcf_recvBuf0;
    int dcf_recvBuf1;
    u16 dcf_recvBufSize;
} WmspDcfStatus;

typedef struct WMStartDCFRequest {
    int command;
    int recvBuf;
    int recvSize;
} WMStartDCFRequest;

int WMSP_StartDCF(WMStartDCFRequest *request) {
    WmspDcfStatus *status;
    int recvBuf;
    int recvSize;
    int halfSize;
    int msg;

    status = *(WmspDcfStatus **)*(int *)((char *)WMSP_GetWork() + 0x1610);
    recvBuf = request->recvBuf;
    recvSize = request->recvSize;
    halfSize = (u16)recvSize;
    status->dcf_flag = 1;
    status->dcf_recvBuf0 = recvBuf;
    status->dcf_recvBufSize = (u16)halfSize;
    status->dcf_recvBuf1 = recvBuf + halfSize;
    status->dcf_recvBufSel = 0;
    status->dcf_sendData = 0;
    status->dcf_sendSize = 0;
    status->dcf_sendFlag = 0;
    status->state = 11;
    msg = WMSP_GetBuffer4Callback2Wm9(11);
    *(short *)(msg + 0) = 0x11;
    *(short *)(msg + 2) = 0;
    *(short *)(msg + 4) = 14;
    return WMSP_ReturnResult2Wm9(msg);
}
