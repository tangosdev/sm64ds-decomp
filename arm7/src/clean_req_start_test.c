/* req_StartTestMode.c candidate: recovered names, retail link symbols preserved by macros. */

#define WMSP_GetWork fn_0238E688
#define WMSP_WL_DevTestSignal fn_0238FA8C
#define WMSP_WL_ParamSetMode fn_0238FDBC
#define WMSP_GetBuffer4Callback2Wm9 fn_0238DE4C
#define WMSP_ReturnResult2Wm9 fn_0238DEF4
#define WmspError fn_023920F8
#define WMSP_StartTestMode fn_02392134

extern void *fn_0238E688(void);
extern unsigned short *fn_0238FA8C(unsigned short *a1, unsigned short a2, unsigned short a3, int a4, int a5);
extern unsigned short *fn_0238FDBC(unsigned short *a1, short a2);
extern int fn_023920F8(unsigned short a1, unsigned short a2);
extern unsigned short *fn_0238DE4C(void);
extern int fn_0238DEF4(unsigned short *msg);

typedef struct {
    int command;
    unsigned short signal;
    unsigned short use2Mbit;
    unsigned short channel;
} WmspStartTestModeRequest;
void WMSP_StartTestMode(WmspStartTestModeRequest *a) {
    unsigned short buf[256];
    char *base = (char *)WMSP_GetWork();
    char *hi = base + 0x1000;
    int *outer = *(int **)(hi + 0x610);
    unsigned short *r = WMSP_WL_DevTestSignal(buf, 1, a->signal, (a->use2Mbit == 1) ? 10 : 20, a->channel);
    if (r[2] != 0) {
        WmspError(0x309, r[2]);
    } else {
        unsigned short *q = (unsigned short *)*outer;
        if (*q == 4)
            goto plain;
        *q = 4;
        r = WMSP_WL_ParamSetMode(buf, 0);
        if (r[2] != 0)
            WmspError(0x204, r[2]);
        else {
plain:
            unsigned short *msg = WMSP_GetBuffer4Callback2Wm9();
            msg[0] = 0x1A;
            msg[1] = 0;
            WMSP_ReturnResult2Wm9(msg);
        }
    }
}



int WmspError(unsigned short a1, unsigned short a2) {
    unsigned short *msg = WMSP_GetBuffer4Callback2Wm9();
    msg[0] = 0x1A;
    msg[1] = 1;
    msg[2] = a1;
    msg[3] = a2;
    return WMSP_ReturnResult2Wm9(msg);
}
