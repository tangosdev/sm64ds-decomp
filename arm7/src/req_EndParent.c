/* req_EndParent.c: WMSP end-parent request.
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

#define WMSP_CopyMacAddress fn_0238E57C
#define WMSP_EndParent fn_02390C64
#define WMSP_GetBuffer4Callback2Wm9 fn_0238DE4C
#define WMSP_GetWork fn_0238E688
#define WMSP_ReturnResult2Wm9 fn_0238DEF4
#define WMSP_WL_DevIdle fn_0238FB88
#define WMSP_WL_MlmeDeAuthenticate fn_02390214
#define WMSP_WL_MlmeReset fn_023904C0
#define WmspError fn_02390C28

extern int WMSP_GetWork(void);
extern void WMSP_CopyMacAddress(void *, void *);
extern void WMSP_WL_MlmeDeAuthenticate(void *, void *, int);
extern u16 *WMSP_WL_MlmeReset(void *, int);
extern int WmspError(int wlCommand, int wlResult);
extern u16 *WMSP_WL_DevIdle(void *);
extern u16 *WMSP_GetBuffer4Callback2Wm9(void);
extern int WMSP_ReturnResult2Wm9(void *ptr);

void WMSP_EndParent(void)
{
    u8 buf0[8];
    u8 buf8[0x200];
    int *v10;
    int i;
    u32 bit;
    u16 *p;
    u16 *v3;
    int v1;
    int v0 = WMSP_GetWork() + 0x1000;
    v10 = *(int **)(v0 + 0x610);
    for (i = 1; i < 0x10; i++) {
        v3 = (u16 *)*v10;
        bit = 1 << i;
        if (v3[0xBF] & bit) {
            WMSP_CopyMacAddress(buf0, (void *)(*v10 + 0x124 + (i - 1) * 6));
            WMSP_WL_MlmeDeAuthenticate(buf8, buf0, 3);
            bit = ~bit;
            *(u16 *)(*v10 + 0x17E) &= bit;
            *(u16 *)(*v10 + 0x86) &= bit;
        }
    }
    p = WMSP_WL_MlmeReset(buf8, 1);
    v1 = p[2];
    if (v1 != 0) {
        WmspError(0, v1);
    } else {
        p = WMSP_WL_DevIdle(buf8);
        v1 = p[2];
        if (v1 != 0) {
            WmspError(0x302, v1);
        } else {
            v3 = (u16 *)*v10;
            v3[0] = 2;
            v1 = 0;
            ((u16 *)*v10)[0xC7] = v1;
            ((u16 *)*v10)[0xC8] = v1;
            p = WMSP_GetBuffer4Callback2Wm9();
            p[0] = 9;
            p[1] = 0;
            WMSP_ReturnResult2Wm9(p);
        }
    }
}

int WmspError(int wlCommand, int wlResult)
{
    WMCallback *cb = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
    cb->apiid = 9;
    cb->errcode = 1;
    cb->wlCmdID = wlCommand;
    cb->wlResult = wlResult;
    return WMSP_ReturnResult2Wm9(cb);
}
