/* req_MeasureChannel.c candidate: recovered names, retail link symbols preserved by macros. */

#define WMSP_GetWork fn_0238E688
#define WMSP_WL_DevGetStationState fn_0238FB00
#define WMSP_SetAllParams fn_0238E2CC
#define WMSP_WL_DevClass1 fn_0238FB70
#define WMSP_WL_MlmePowerManagement fn_0239045C
#define MI_CpuFill8 fn_02382D2C
#define WMSP_WL_MlmeMeasureChannel fn_02390034
#define WMSP_WL_DevIdle fn_0238FB88
#define WMSP_GetBuffer4Callback2Wm9 fn_0238DE4C
#define WMSP_ReturnResult2Wm9 fn_0238DEF4
#define WmspError fn_02392360
#define WMSP_MeasureChannel fn_0239239C

extern void *fn_0238E688(void);
extern unsigned short *fn_0238FB00(void *buf);
extern int fn_02392360(int a1, int a2);
extern int fn_0238E2CC(int a1, void *buf);
extern unsigned short *fn_0238FB70(void *buf);
extern unsigned short *fn_0239045C(void *buf, int a1, int a2, int a3);
extern void fn_02382D2C(void *, int, int);
extern unsigned short *fn_02390034(void *buf, unsigned short a1, unsigned short a2, unsigned short a3, void *extra);
extern unsigned short *fn_0238FB88(void *buf);
extern unsigned short *fn_0238DE4C(void);
extern int fn_0238DEF4(int a1);

void WMSP_MeasureChannel(unsigned short *arg) {
    char tmp[0x10];
    char buf[0x200];
    struct {
        int *slot;
        char *bufp;
    } pair;
    char *base;
    int *inner;
    unsigned short *res;
    unsigned short st;
    unsigned short mode;
    unsigned short *v;
    unsigned short lo;
    unsigned short hi;
    unsigned short mid;
    unsigned short top;
    base = (char *)WMSP_GetWork();
    base += 0x1000;
    pair.slot = *(int **)(base + 0x610);
    pair.bufp = buf;
    res = WMSP_WL_DevGetStationState(pair.bufp);
    st = res[2];
    if (st != 0) {
        WmspError(0x308, st);
        return;
    }
    mode = res[3];
    inner = (int *)*pair.slot;
    ((unsigned short *)inner)[0x71] = 2;
    if (mode != 0x10)
        goto build;
    if (WMSP_SetAllParams(0xA, pair.bufp) == 0)
        return;
    res = WMSP_WL_DevClass1(pair.bufp);
    st = res[2];
    if (st != 0) {
        WmspError(0x303, st);
        return;
    }
    inner = (int *)*pair.slot;
    *(unsigned short *)inner = 3;
    res = WMSP_WL_MlmePowerManagement(pair.bufp, 1, 0, 1);
    st = res[2];
    if (st != 0) {
        WmspError(1, st);
        return;
    }
build:
    lo = arg[1];
    hi = arg[2];
    mid = arg[3];
    top = arg[4];
    MI_CpuFill8(tmp, 0, 0x10);
    tmp[0] = (char)mid;
    res = WMSP_WL_MlmeMeasureChannel(pair.bufp, lo, hi, top, tmp);
    st = res[2];
    if (st != 0) {
        WmspError(0xA, st);
        return;
    }
    lo = (unsigned short)(res[4] & 0xFF);
    hi = (unsigned short)(res[4] >> 8);
    res = WMSP_WL_DevIdle(pair.bufp);
    st = res[2];
    if (st != 0) {
        WmspError(0x302, st);
        return;
    }
    inner = (int *)*pair.slot;
    *(unsigned short *)inner = 2;
    v = WMSP_GetBuffer4Callback2Wm9();
    v[0] = 0x1E;
    v[1] = 0;
    v[4] = lo;
    v[5] = hi;
    WMSP_ReturnResult2Wm9((int)v);
}



int WmspError(int a1, int a2) {
    unsigned short *v;
    v = WMSP_GetBuffer4Callback2Wm9();
    v[0] = 0x1E;
    v[1] = 1;
    v[2] = (unsigned short)a1;
    v[3] = (unsigned short)a2;
    return WMSP_ReturnResult2Wm9((int)v);
}
