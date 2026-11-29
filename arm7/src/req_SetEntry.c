/* req_SetEntry.c single-row request TU sitting at 0x02393D84,
 * immediately above the wmsp_port span - a neighbour, not a member.
 * request[1] is the parent-param entry flag; the game info is rebuilt from
 * the updated parent parameters through WMSP_WL_ParamSetGameInfo. */

#define WMSP_GetWork fn_0238E688
#define WMSP_CopyParentParam fn_0238E448
#define WMSP_WL_ParamSetGameInfo fn_0238FBFC
#define WMSP_GetBuffer4Callback2Wm9 fn_0238DE4C
#define WMSP_ReturnResult2Wm9 fn_0238DEF4
#define WMSP_SetEntry fn_02393D84

extern void *WMSP_GetWork(void);
extern void WMSP_CopyParentParam(void *dst, void *src);
extern unsigned short *WMSP_WL_ParamSetGameInfo(void *buf, unsigned short length, void *gameInfo);
extern unsigned short *WMSP_GetBuffer4Callback2Wm9(void);
extern int WMSP_ReturnResult2Wm9(unsigned short *cb);

void WMSP_SetEntry(int *request) {
    unsigned char wlBuf[0x200];
    unsigned char gameInfo[0x84];
    char *base = (char *)WMSP_GetWork();
    char *hi = base + 0x1000;
    char *status = *(char **)(*(int *)(hi + 0x610));
    unsigned short length;
    unsigned short *ret;
    unsigned short *cb;
    *(unsigned short *)(status + 0xF0) = (unsigned short)request[1];
    WMSP_CopyParentParam(gameInfo, status + 0xE4);
    length = *(unsigned short *)(status + 0xE8);
    ret = WMSP_WL_ParamSetGameInfo(wlBuf, (unsigned short)(length + 0x10), gameInfo);
    cb = WMSP_GetBuffer4Callback2Wm9();
    cb[0] = 0x21;
    if (ret[2] == 0) {
        cb[1] = 0;
    } else {
        cb[1] = 1;
        cb[2] = 0x245;
        cb[3] = ret[2];
    }
    WMSP_ReturnResult2Wm9(cb);
}
