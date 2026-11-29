/* req_SetMPParameter.c the early (WM 1.x) form of the MP parameter
 * request.  request[1] is the MP frequency directly (0 means the default 16);
 * it is stored at status+0x3C and the running MP count at +0x3E is clamped
 * down to it, all under interrupt protection.  Answers apiid 0x23 success
 * unconditionally. */

#define WMSP_GetWork fn_0238E688
#define OS_DisableInterrupts fn_02382AC4
#define OS_RestoreInterrupts fn_02382AD8
#define WMSP_GetBuffer4Callback2Wm9 fn_0238DE4C
#define WMSP_ReturnResult2Wm9 fn_0238DEF4
#define WMSP_SetMPParameter fn_023943C4

extern void *WMSP_GetWork(void);
extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int state);
extern unsigned short *WMSP_GetBuffer4Callback2Wm9(void);
extern int WMSP_ReturnResult2Wm9(unsigned short *cb);

void WMSP_SetMPParameter(int *request) {
    char *base = (char *)WMSP_GetWork();
    char *hi = base + 0x1000;
    unsigned short *status = *(unsigned short **)(*(int *)(hi + 0x610));
    unsigned short freq = (unsigned short)request[1];
    int state;
    unsigned short *cb;
    if (freq == 0)
        freq = 0x10;
    state = OS_DisableInterrupts();
    status[0x1E] = freq;
    if (status[0x1F] > freq)
        status[0x1F] = freq;
    OS_RestoreInterrupts(state);
    cb = WMSP_GetBuffer4Callback2Wm9();
    cb[0] = 0x23;
    cb[1] = 0;
    WMSP_ReturnResult2Wm9(cb);
}
