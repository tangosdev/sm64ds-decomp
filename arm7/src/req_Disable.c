/* req_Disable.c: powered-down counterpart of req_Enable.c.  State must be
 * WM_STATE_STOP(1); PM_SetLEDPattern(1) is the original LED-on request and
 * success drops the WM state back to WM_STATE_READY(0). */

#define WMSP_GetWork fn_0238E688
#define PM_SetLEDPattern fn_02389D60
#define WMSP_GetBuffer4Callback2Wm9 fn_0238DE4C
#define WMSP_ReturnResult2Wm9 fn_0238DEF4
#define WMSP_Disable fn_02393FAC

extern void *WMSP_GetWork(void);
extern void PM_SetLEDPattern(int code);
extern unsigned short *WMSP_GetBuffer4Callback2Wm9(void);
extern int WMSP_ReturnResult2Wm9(unsigned short *msg);

void WMSP_Disable(void) {
    char *base = (char *)WMSP_GetWork();
    char *hi = base + 0x1000;
    unsigned short **pp = *(unsigned short ***)(hi + 0x610);
    if (**pp != 1) {
        unsigned short *msg = WMSP_GetBuffer4Callback2Wm9();
        msg[0] = 4;
        msg[1] = 3;
        WMSP_ReturnResult2Wm9(msg);
    } else {
        PM_SetLEDPattern(1);
        **pp = 0;
        unsigned short *msg = WMSP_GetBuffer4Callback2Wm9();
        msg[0] = 4;
        msg[1] = 0;
        WMSP_ReturnResult2Wm9(msg);
    }
}
