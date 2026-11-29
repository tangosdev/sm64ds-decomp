/* req_AutoDeAuth.c single-row request TU at 0x02393E20, the second
 * neighbour below the wmsp_port span.  Copies the six-byte station address out
 * of the request and deauthenticates it; unlike the later library there is no
 * retry loop here. */

#define MI_CpuCopy8 fn_02382C98
#define WMSP_WL_MlmeDeAuthenticate fn_02390214
#define WMSP_GetBuffer4Callback2Wm9 fn_0238DE4C
#define WMSP_ReturnResult2Wm9 fn_0238DEF4
#define WMSP_AutoDeAuth fn_02393E20

extern void MI_CpuCopy8(void *src, void *dst, int size);
extern unsigned short *WMSP_WL_MlmeDeAuthenticate(unsigned short *buf, void *mac, unsigned short reason);
extern unsigned short *WMSP_GetBuffer4Callback2Wm9(void);
extern int WMSP_ReturnResult2Wm9(unsigned short *cb);

void WMSP_AutoDeAuth(unsigned char *request) {
    unsigned char mac[8];
    unsigned short wlBuf[0x100];
    unsigned short *ret;
    unsigned short *cb;
    MI_CpuCopy8(request + 4, mac, 6);
    ret = WMSP_WL_MlmeDeAuthenticate(wlBuf, mac, 0x13);
    cb = WMSP_GetBuffer4Callback2Wm9();
    cb[0] = 0x22;
    if (ret[2] == 0) {
        cb[1] = 0;
    } else {
        cb[1] = 1;
        cb[2] = 5;
        cb[3] = ret[2];
    }
    WMSP_ReturnResult2Wm9(cb);
}
