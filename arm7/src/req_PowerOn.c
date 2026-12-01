/* req_PowerOn.c candidate: recovered names, retail link symbols preserved by macros. */

#define WMSP_GetWork fn_0238E688
#define WMSPi_CommonWlIdle fn_02394054
#define WMSP_GetBuffer4Callback2Wm9 fn_0238DE4C
#define WMSP_ReturnResult2Wm9 fn_0238DEF4
#define WMSP_WL_DevRestart fn_0238FB5C
#define WMSP_WL_DevIdle fn_0238FB88
#define WmspStabilizeBeacon fn_0239401C
#define WMSP_WL_ParamGetEnableChannel fn_0238FBCC
#define WMSP_GetAllowedChannel fn_0238E1A0
#define WMSP_WL_ParamSetLifeTime fn_0238FD50
#define WMSP_WL_DevGetVersion fn_0238FB2C
#define MIi_CpuCopy16 fn_02382C98
#define WMSP_WL_ParamGetMacAddress fn_0238FBE4
#define WMSP_CopyMacAddress fn_0238E57C
#define WMSP_WL_ParamSetBeaconSendRecvInd fn_0238FC90
#define WMSP_PowerOn fn_0239425C

extern void *fn_0238E688(void);
extern int fn_02394054(unsigned short *a, unsigned short *b);
extern unsigned short *fn_0238DE4C(void);
extern int fn_0238DEF4(unsigned short *msg);
extern unsigned short *fn_0238FB5C(unsigned short *msg);
extern unsigned short *fn_0238FB88(unsigned short *msg);
extern unsigned short *fn_0238FBCC(unsigned short *msg);
extern unsigned short fn_0238E1A0(unsigned value);
extern void fn_0238FD50(unsigned short *msg, unsigned short a, int b, int c);
extern unsigned short *fn_0238FB2C(unsigned short *msg);
extern void fn_02382C98(void *src, void *dst, int n);
extern unsigned short *fn_0238FBE4(unsigned short *msg);
extern void fn_0238E57C(void *dst, void *src);
extern unsigned short *fn_0238FC90(unsigned short *msg, unsigned short enable);
extern void fn_0239401C(void);

void WMSP_PowerOn(void) {
    unsigned short tmp[2];
    char *base = (char *)WMSP_GetWork();
    char *hi = base + 0x1000;
    unsigned short **pp = *(unsigned short ***)(hi + 0x610);
    if (**pp != 1) {
        unsigned short *msg = WMSP_GetBuffer4Callback2Wm9();
        msg[0] = 5;
        msg[1] = 3;
        WMSP_ReturnResult2Wm9(msg);
    } else if (WMSPi_CommonWlIdle(&tmp[0], &tmp[1]) == 0) {
        unsigned short *msg = WMSP_GetBuffer4Callback2Wm9();
        msg[0] = 5;
        msg[1] = 1;
        msg[2] = tmp[0];
        msg[3] = tmp[1];
        WMSP_ReturnResult2Wm9(msg);
    } else {
        **pp = 2;
        unsigned short *msg = WMSP_GetBuffer4Callback2Wm9();
        msg[0] = 5;
        msg[1] = 0;
        WMSP_ReturnResult2Wm9(msg);
    }
}

#pragma opt_propagation off












int WMSPi_CommonWlIdle(unsigned short *outCode, unsigned short *outVal) {
    unsigned short buf[0x100];
    char *base = (char *)WMSP_GetWork();
    char *hi = base + 0x1000;
    char **pp = *(char ***)(hi + 0x610);
    unsigned short *ret = WMSP_WL_DevRestart(buf);
    if (ret[2] != 0) {
        *outCode = 0x304;
        *outVal = ret[2];
        return 0;
    }
    ret = WMSP_WL_DevIdle(buf);
    if (ret[2] != 0) {
        *outCode = 0x302;
        *outVal = ret[2];
        return 0;
    }
    WmspStabilizeBeacon();
    ret = WMSP_WL_ParamGetEnableChannel(buf);
    if (ret[2] != 0) {
        *outCode = 0x283;
        *outVal = ret[2];
        return 0;
    }
    {
        unsigned short h = ret[3];
        *(unsigned short *)(*pp + 0x1F0) = h;
        *(unsigned short *)(*pp + 0x1F2) = WMSP_GetAllowedChannel(((unsigned)h << 15) >> 16);
    }
    WMSP_WL_ParamSetLifeTime(buf, 0xFFFF, 0x28, 5);
    *(unsigned short *)(*pp + 0x1E8) = 2;
    *(unsigned short *)(*pp + 0x1EA) = 1;
    ret = WMSP_WL_DevGetVersion(buf);
    if (ret[2] != 0) {
        *outCode = 0x306;
        *outVal = ret[2];
        return 0;
    }
    MIi_CpuCopy16(ret + 3, *pp + 0x28, 8);
    *(unsigned short *)(*pp + 0x30) = ret[7];
    *(unsigned short *)(*pp + 0x34) = ret[8];
    *(unsigned short *)(*pp + 0x36) = ret[9];
    *(unsigned short *)(*pp + 0x32) = ret[10];
    ret = WMSP_WL_ParamGetMacAddress(buf);
    if (ret[2] != 0) {
        *outCode = 0x281;
        *outVal = ret[2];
        return 0;
    }
    WMSP_CopyMacAddress(*pp + 0xDC, ret + 3);
    ret = WMSP_WL_ParamSetBeaconSendRecvInd(buf, 1);
    if (ret[2] == 0)
        goto ok;
    *outCode = 0x215;
    *outVal = ret[2];
    return 0;
ok:
    return 1;
}

void WmspStabilizeBeacon(void) {
    *(volatile unsigned short *)0x04808124 = 200;
    *(volatile unsigned short *)0x04808128 = 2000;
    *(volatile unsigned short *)0x04808150 = 0x202;
}
