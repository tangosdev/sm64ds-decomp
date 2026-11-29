/* req_SetMPData.c: WMSP set-multipoll-data request.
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
#define WMSP_PutSendQueue fn_02393C1C
#define WMSP_GetWork fn_0238E688
#define WMSP_ReturnResult2Wm9 fn_0238DEF4
#define WMSP_SetMPData fn_02391BB8

extern int *WMSP_GetWork(void); /* =0x027C0600 */
extern int WMSP_PutSendQueue(int priority, int port, int destBitmap, int data, int size, int callback, int arg);
extern short *WMSP_GetBuffer4Callback2Wm9(void); /* =0x03805CE4 alloc */
extern int WMSP_ReturnResult2Wm9(short *); /* =0x03805D8C send */

void WMSP_SetMPData(int *p) {
    int *t0 = WMSP_GetWork();
    int w1 = p[1];
    u16 w2 = p[2];
    u16 w3 = p[3];
    u16 w4 = p[4];
    u16 w5 = p[5];
    int w6 = p[6];
    int w7 = p[7];
    char *qb = (char *)t0 + 0x1000;
    char *sb = *(char **)(qb + 0x610);
    char *fb = *(char **)sb;
    int v;
    short *q;
    if (*(u16 *)(fb + 0x184) != 0)
        w3 = 1;
    v = WMSP_PutSendQueue(w5, w4, w3, w1, w2, w6, w7);
    if (v != 2) {
        q = WMSP_GetBuffer4Callback2Wm9();
        q[0] = 0x81;
        q[1] = v;
        q[4] = 0x14;
        q[5] = w4;
        q[6] = w3;
        q[7] = w2;
        *(int *)(q + 8) = w1;
        *(int *)(q + 10) = w6;
        *(int *)(q + 12) = w7;
        *(u16 *)(q + 14) = 0xFFFF;
        WMSP_ReturnResult2Wm9(q);
    }
}
