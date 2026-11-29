/* req_StartParent.c: WMSP start-parent request.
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

#define MIi_CpuClear16 fn_02382C80
#define WMSP_CopyParentParam fn_0238E448
#define WMSP_GetBuffer4Callback2Wm9 fn_0238DE4C
#define WMSP_GetWork fn_0238E688
#define WMSP_ReturnResult2Wm9 fn_0238DEF4
#define WMSP_SetAllParams fn_0238E2CC
#define WMSP_StartParent fn_023909F8
#define WMSP_WL_DevClass1 fn_0238FB70
#define WMSP_WL_MlmePowerManagement fn_0239045C
#define WMSP_WL_MlmeStart fn_023900C0
#define WmspError fn_023909B4

extern int WMSP_GetWork(void);
extern u16 *WMSP_GetBuffer4Callback2Wm9(void);
extern int WMSP_ReturnResult2Wm9(u16 *);
extern int WMSP_SetAllParams(int, void *);
extern u16 *WMSP_WL_DevClass1(void *);
extern u16 *WMSP_WL_MlmePowerManagement(void *, int, int, int);
extern int WmspError(int, int);
extern void MIi_CpuClear16(int, void *, int);
extern void WMSP_CopyParentParam(void *, void *);
extern u16 *WMSP_WL_MlmeStart(void *, int, void *, int, int, int, int, int, int, void *);

void WMSP_StartParent(void)
{
    volatile u16 a;
    volatile u16 b;
    u16 s[0x10];
    u8 big[0x200];
    u8 b84[0x80];
    volatile int *v6;
    u8 *v5 = big;
    u16 *v4;
    u16 *v3;
    u16 *p;
    int v1;
    int v0 = WMSP_GetWork() + 0x1000;
    v6 = *(int **)(v0 + 0x610);
    v3 = (u16 *)*v6;
    if (((int)(v3[0xF9] & ((1 << v3[0x8A]) >> 1))) == 0) {
        p = WMSP_GetBuffer4Callback2Wm9();
        p[0] = 8;
        p[1] = 6;
        WMSP_ReturnResult2Wm9(p);
        return;
    }
    v3[0x71] = 1;
    v1 = 0;
    ((u16 *)*v6)[0xC2] = v1;
    ((u16 *)*v6)[0xBF] = v1;
    ((u16 *)*v6)[0x43] = v1;
    if (WMSP_SetAllParams(8, v5) == 0) {
        return;
    }
    p = WMSP_WL_DevClass1(v5);
    v1 = p[2];
    if (v1 != 0) {
        WmspError(0x303, v1);
        return;
    }
    p = WMSP_WL_MlmePowerManagement(v5, 1, 0, 1);
    v1 = p[2];
    if (v1 != 0) {
        WmspError(1, v1);
        return;
    }
    v4 = (u16 *)(*v6 + 0xE4);
    a = 0;
    MIi_CpuClear16(a, b84, 0x80);
    WMSP_CopyParentParam(b84, v4);
    b = 0;
    MIi_CpuClear16(b, s, 0x20);
    s[0] = v4[3];
    s[1] = v4[4];
    s[2] = v4[5];
    s[3] = 0;
    p = WMSP_WL_MlmeStart(v5, 0x20, s, v4[0xB], 2, v4[0x18], 3, 3,
                    (u16)(v4[2] + 0x10), b84);
    v1 = p[2];
    if (v1 != 0) {
        WmspError(9, v1);
        return;
    }
    ((u16 *)*v6)[0xC7] = v4[0x19] + 4 + (v4[9] ? 0x2A : 0);
    ((u16 *)*v6)[0xC8] = v4[0x1A] + 2 + (v4[9] ? 6 : 0);
    p = WMSP_GetBuffer4Callback2Wm9();
    ((u16 *)*v6)[0] = 7;
    p[0] = 8;
    p[1] = 0;
    p[4] = 0;
    WMSP_ReturnResult2Wm9(p);
}

int WmspError(int a1, int a2)
{
    u16 *v4 = WMSP_GetBuffer4Callback2Wm9();
    v4[0] = 8;
    v4[1] = 1;
    v4[4] = 0;    v4[2] = a1;
    v4[3] = a2;
    return WMSP_ReturnResult2Wm9(v4);
}
