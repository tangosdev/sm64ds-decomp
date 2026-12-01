/* req_StartMP.c: WMSP start-multipoll request.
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
#define WMSP_InitSendQueue fn_02393CA8
#define WMSP_ReturnResult2Wm9 fn_0238DEF4
#define WMSP_SetVAlarm fn_02392BBC
#define WMSP_StartMP fn_02391A00

extern int *WMSP_GetWork(void); /* =0x027C0600 */
extern short *WMSP_GetBuffer4Callback2Wm9(void); /* =0x03805CE4 alloc */
extern int WMSP_ReturnResult2Wm9(short *); /* =0x03805D8C send */
extern void WMSP_InitSendQueue(void); /* =0x027C5C20 */
extern void WMSP_SetVAlarm(void); /* =0x027C4B34 */

void WMSP_StartMP(int *p) {
    char *q = (char *)WMSP_GetWork() + 0x1000;
    char *s = *(char **)(q + 0x610);
    char *f = *(char **)s;
    u32 w1;
    u16 h;
    short *m;
    if (*(u16 *)(f + 0xE2) == 2) {
        u16 flags = *(u16 *)(f + 0x1F2);
        u16 n = *(u16 *)(s + 0x46);
        if ((flags & ((1 << n) >> 1)) == 0) {
            m = WMSP_GetBuffer4Callback2Wm9();
            m[0] = 14;
            m[1] = 6;
            m[2] = 10;
            WMSP_ReturnResult2Wm9(m);
        }
    }
    w1 = p[1];
    h = (u16)p[2];
    *(int *)(f + 0x10) = 1;
    *(int *)(f + 0x0C) = 0;
    *(u16 *)(f + 0x84) = 0;
    *(u16 *)(f + 0x38) = 0;
    *(u16 *)(f + 0x3A) = 1;
    *(u16 *)(f + 0x88) = 0;
    *(u16 *)(f + 0x9A) = 0;
    *(u16 *)(f + 0x9C) = 0x3C;
    *(int *)(f + 0x92C) = 0;
    *(u16 *)(f + 0x8A) = 0;
    *(u16 *)(f + 0x8C) = 0;
    *(u16 *)(f + 0x8E) = 0;
    *(u16 *)(f + 0x90) = 0;
    *(int *)(f + 0x48) = w1;
    *(u16 *)(f + 0x46) = h;
    *(int *)(f + 0x4C) = w1 + h;
    *(u16 *)(f + 0x42) = 0;
    *(int *)(f + 0x50) = p[3];
    *(u16 *)(f + 0x54) = p[4];
    *(u16 *)(f + 0x3C) = p[5];
    if (*(u16 *)(f + 0x3C) == 0)
        *(u16 *)(f + 0x3C) = 16;
    *(u16 *)(f + 0x98) = p[6];
    *(u16 *)(f + 0x92) = (p[7] != 0);
    *(u16 *)(f + 0x94) = (p[8] != 0);
    *(u16 *)(f + 0x96) = (p[9] != 0);
    *(u16 *)(f + 0x3E) = 0;
    *(u16 *)(f + 0xBA) = 0xFFFF;
    *(u16 *)(f + 0xBC) = 4;
    *(u16 *)(f + 0xDA) = (p[10] != 0);
    WMSP_InitSendQueue();
    WMSP_SetVAlarm();
    if (*(u16 *)f == 8)
        *(u16 *)f = 10;
    else if (*(u16 *)f == 7)
        *(u16 *)f = 9;
    m = WMSP_GetBuffer4Callback2Wm9();
    m[0] = 14;
    m[1] = 0;
    m[2] = 10;
    WMSP_ReturnResult2Wm9(m);
}
