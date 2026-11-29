/* req_EndMP.c: WMSP end-multipoll request.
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

#define OS_CancelVAlarm fn_02382724
#define WMSP_EndMP fn_02391C98
#define WMSP_GetBuffer4Callback2Wm9 fn_0238DE4C
#define WMSP_GetWork fn_0238E688
#define WMSP_ReturnResult2Wm9 fn_0238DEF4

extern char *WMSP_GetWork(int, int); /* runtime 0x027C0600 */
extern void OS_CancelVAlarm(char *); /* runtime 0x037FA5BC */
extern WMCallback *WMSP_GetBuffer4Callback2Wm9(void);
extern void WMSP_ReturnResult2Wm9(void *ptr);

void WMSP_EndMP(int a1, int a2) {
    char *s = WMSP_GetWork(a1, a2);
    char *p2 = *(char **)*(char **)(s + 0x1610);
    *(int *)(p2 + 0x10) = 0;
    if (*(u16 *)p2 == 10)
        *(u16 *)p2 = 8;
    else if (*(u16 *)p2 == 9)
        *(u16 *)p2 = 7;
    OS_CancelVAlarm(*(char **)(s + 0x1610) + 0xD0);
    {
        WMCallback *cb = WMSP_GetBuffer4Callback2Wm9();
        cb->apiid = 0x10;
        cb->errcode = 0;
        WMSP_ReturnResult2Wm9(cb);
    }
}
