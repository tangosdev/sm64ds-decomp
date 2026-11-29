/* req_EndScan.c: WMSP end-scan request.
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

#define WMSP_EndScan fn_0239112C
#define WMSP_GetBuffer4Callback2Wm9 fn_0238DE4C
#define WMSP_GetWork fn_0238E688
#define WMSP_ReturnResult2Wm9 fn_0238DEF4
#define WMSP_WL_DevIdle fn_0238FB88
#define WmspError fn_023910F0

extern int WMSP_GetWork(void);
extern u16 *WMSP_GetBuffer4Callback2Wm9(void);
extern int WMSP_ReturnResult2Wm9(void *ptr);
extern u16 *WMSP_WL_DevIdle(u16 *);
extern int WmspError(int wlCommand, int wlResult);

void WMSP_EndScan(void)
{
    u16 buf[0x102];
    u16 *v5 = buf;
    u16 *p;
    int v1;
    int v0 = WMSP_GetWork() + 0x1000;
    int *v4 = *(int **)(v0 + 0x610);
    if (*(u16 *)*v4 != 5) {
        p = WMSP_GetBuffer4Callback2Wm9();
        p[0] = 0xB;
        p[1] = 3;
        WMSP_ReturnResult2Wm9(p);
    } else {
        u16 *p = WMSP_WL_DevIdle(v5);
        v1 = p[2];
        if (v1 != 0) {
            WmspError(0x302, v1);
        } else {
            *(short *)*v4 = 2;
            p = WMSP_GetBuffer4Callback2Wm9();
            p[0] = 0xB;
            p[1] = 0;
            WMSP_ReturnResult2Wm9(p);
        }
    }
}

int WmspError(int wlCommand, int wlResult)
{
    WMCallback *cb = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
    cb->apiid = 11;
    cb->errcode = 1;
    cb->wlCmdID = wlCommand;
    cb->wlResult = wlResult;
    return WMSP_ReturnResult2Wm9(cb);
}
