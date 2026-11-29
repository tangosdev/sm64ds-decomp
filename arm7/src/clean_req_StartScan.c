/* req_StartScan.c: WMSP start-scan request.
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

#define MI_CpuCopy8 fn_02382DC0
#define MI_CpuFill8 fn_02382D2C
#define MIi_CpuClear16 fn_02382C80
#define MIi_CpuCopy16 fn_02382C98
#define WMSP_CopyMacAddress fn_0238E57C
#define WMSP_GetBuffer4Callback2Wm9 fn_0238DE4C
#define WMSP_GetLinkLevel fn_0238E0BC
#define WMSP_GetRssi8 fn_0238E184
#define WMSP_GetWork fn_0238E688
#define WMSP_ReturnResult2Wm9 fn_0238DEF4
#define WMSP_SetAllParams fn_0238E2CC
#define WMSP_StartScan fn_02390DD8
#define WMSP_WL_DevClass1 fn_0238FB70
#define WMSP_WL_DevGetStationState fn_0238FB00
#define WMSP_WL_MlmePowerManagement fn_0239045C
#define WMSP_WL_MlmeScan fn_023903A0
#define WmspError fn_02390D9C

extern int WMSP_GetWork(void);
extern u16 *WMSP_GetBuffer4Callback2Wm9(void);
extern int WMSP_ReturnResult2Wm9(void *ptr);
extern u16 *WMSP_WL_DevGetStationState(void *);
extern int WmspError(int wlCommand, int wlResult);
extern int WMSP_SetAllParams(int, void *);
extern u16 *WMSP_WL_DevClass1(void *);
extern u16 *WMSP_WL_MlmePowerManagement(void *, int, int, int);
extern void MIi_CpuClear16(int, void *, int);
extern void MI_CpuFill8(void *, int, int);
extern u16 *WMSP_WL_MlmeScan(void *, int, void *, int, void *, int, void *, int);
extern void MI_CpuCopy8(void *, void *, u32);
extern int WMSP_GetRssi8(int);
extern int WMSP_GetLinkLevel(int);
extern void WMSP_CopyMacAddress(void *, void *);
extern void MIi_CpuCopy16(void *, void *, int);

void WMSP_StartScan(u16 *a1) {
    volatile u16 zffff;
    volatile u16 z0;
    volatile u16 z1;
    u16 hdr[3];
    u8 name[0x20];
    u8 id[0x10];
    u8 big[0x200];
    u8 *buf;
    int base;
    int *rec;
    u16 idx;
    u16 hw;
    u16 *p;
    u16 st;
    u16 *msg;

    buf = big;
    base = WMSP_GetWork() + 0x1000;
    rec = *(int **)(base + 0x610);
    *(int *)(*rec + 0x180) = *(int *)((char *)a1 + 4);
    idx = a1[1];
    {
        char *page = (char *)*rec + 0x100;
        *(u16 *)(page + 0x8C) = idx;
    }
    hw = *(u16 *)((char *)a1 + 8);
    hdr[0] = *(u16 *)((char *)a1 + 0xA);
    hdr[1] = *(u16 *)((char *)a1 + 0xC);
    hdr[2] = *(u16 *)((char *)a1 + 0xE);
    if (idx == 0) {
        p = WMSP_GetBuffer4Callback2Wm9();
        p[0] = 10;
        p[1] = 6;
        WMSP_ReturnResult2Wm9(p);
    }
    {
        unsigned mask = 1u << idx;
        char *page = (char *)*rec + 0x100;
        if ((mask & *(u16 *)(page + 0xF0)) == 0) {
            p = WMSP_GetBuffer4Callback2Wm9();
            p[0] = 10;
            p[1] = 6;
            WMSP_ReturnResult2Wm9(p);
            return;
        }
    }
    *(u16 *)(*rec + 0xE2) = 2;
    p = WMSP_WL_DevGetStationState(buf);
    st = p[2];
    if (st != 0) {
        WmspError(0x308, st);
        return;
    }
    if (p[3] == 0x10) {
        if (WMSP_SetAllParams(10, buf) == 0)
            return;
        p = WMSP_WL_DevClass1(buf);
        st = p[2];
        if (st != 0) {
            WmspError(0x303, st);
            return;
        }
        *(u16 *)*rec = 3;
        p = WMSP_WL_MlmePowerManagement(buf, 1, 0, 1);
        st = p[2];
        if (st != 0) {
            WmspError(1, st);
            return;
        }
    }
    *(u16 *)*rec = 5;
    zffff = (u16)0xFFFF;
    MIi_CpuClear16(zffff, name, 0x20);
    id[0] = (u8)idx;
    MI_CpuFill8(id + 1, 0, 0xF);
    p = WMSP_WL_MlmeScan(buf, 0x11C, hdr, 0, name, 1, id, hw);
    st = p[2];
    if (st != 0) {
        WmspError(2, st);
        return;
    }
    msg = WMSP_GetBuffer4Callback2Wm9();
    if (p[4] == 0) {
        msg[0] = 10;
        msg[1] = 0;
        msg[4] = 4;
        msg[8] = idx;
        msg[9] = 0;
    } else {
        z0 = 0;
        MIi_CpuClear16(z0, (char *)*(int *)(*rec + 0x180) + 0x40, 0x80);
        MI_CpuCopy8((char *)p + 0xA, *(void **)(*rec + 0x180), 0xC0);
        msg[0] = 10;
        msg[1] = 0;
        msg[4] = 5;
        msg[8] = *(u16 *)((char *)p + 0x40);
        msg[9] = (u16)WMSP_GetLinkLevel(WMSP_GetRssi8((u8)p[6]));
        msg[10] = *(u16 *)((char *)p + 0x14);
        WMSP_CopyMacAddress(msg + 5, (u16 *)((char *)p + 0xE));
        MIi_CpuCopy16((char *)p + 0x16, (char *)msg + 0x16, 0x20);
        *(u16 *)((char *)msg + 0x36) = *(u16 *)((char *)p + 0x46);
        if (*(u16 *)((char *)msg + 0x36) > 0x80) {
            msg[0] = 10;
            msg[1] = 0;
            msg[4] = 4;
            msg[8] = idx;
            msg[9] = 0;
        } else {
            z1 = 0;
            MIi_CpuClear16(z1, (char *)msg + 0x38, 0x80);
            MIi_CpuCopy16((char *)p + 0x4A, (char *)msg + 0x38,
                        (*(u16 *)((char *)msg + 0x36) + 1) & ~1);
        }
    }
    WMSP_ReturnResult2Wm9(msg);
}

int WmspError(int wlCommand, int wlResult)
{
    WMCallback *cb = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
    cb->apiid = 10;
    cb->errcode = 1;
    cb->wlCmdID = wlCommand;
    cb->wlResult = wlResult;
    return WMSP_ReturnResult2Wm9(cb);
}
