/* req_PowerOff.c WMSP_PowerOff, the powered-off counterpart of
 * req_PowerOn.c.  State must be WM_STATE_IDLE(2); a successful
 * WMSP_WL_DevShutdown drops it back to WM_STATE_STOP(1). */

#define WMSP_GetWork fn_0238E688
#define WMSP_WL_DevShutdown fn_0238FBA0
#define WMSP_GetBuffer4Callback2Wm9 fn_0238DE4C
#define WMSP_ReturnResult2Wm9 fn_0238DEF4
#define WMSP_PowerOff fn_0239430C

extern void *WMSP_GetWork(void);
extern unsigned short *WMSP_WL_DevShutdown(unsigned short *buf);
extern unsigned short *WMSP_GetBuffer4Callback2Wm9(void);
extern int WMSP_ReturnResult2Wm9(unsigned short *cb);

void WMSP_PowerOff(void) {
    unsigned short buf[0x100];
    char *base = (char *)WMSP_GetWork();
    char *hi = base + 0x1000;
    unsigned short **pp = *(unsigned short ***)(hi + 0x610);
    if (**pp != 2) {
        unsigned short *cb = WMSP_GetBuffer4Callback2Wm9();
        cb[0] = 6;
        cb[1] = 3;
        WMSP_ReturnResult2Wm9(cb);
    } else {
        unsigned short *ret = WMSP_WL_DevShutdown(buf);
        if (ret[2] != 0) {
            unsigned short *cb = WMSP_GetBuffer4Callback2Wm9();
            cb[0] = 6;
            cb[1] = 1;
            cb[2] = 0x301;
            cb[3] = ret[2];
            WMSP_ReturnResult2Wm9(cb);
        } else {
            **pp = 1;
            unsigned short *cb = WMSP_GetBuffer4Callback2Wm9();
            cb[0] = 6;
            cb[1] = 0;
            WMSP_ReturnResult2Wm9(cb);
        }
    }
}
