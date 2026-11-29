/* req_SetDCFData.c: WMSP set-DCF-data request.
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
#define WMSP_CopyMacAddress fn_0238E57C
#define WMSP_GetBuffer4Callback2Wm9 fn_0238DE4C
#define WMSP_GetWork fn_0238E688
#define WMSP_ReturnResult2Wm9 fn_0238DEF4
#define WMSP_SetDCFData fn_02391D90
#define WMSP_WL_MaData fn_0238FF7C

extern int *WMSP_GetWork(void);
extern void MIi_CpuClear16(int val, void *dst, u32 n);
extern u16 *WMSP_CopyMacAddress(u16 *result, u16 *a2);
extern u16 *WMSP_WL_MaData(u16 *buf, void *frame);
extern u16 *WMSP_GetBuffer4Callback2Wm9(void);
extern int WMSP_ReturnResult2Wm9(u16 *msg);

struct Rec91D90 {
    u16 a;
    u8 skip0[4];
    u16 b;
    u8 skip1[6];
    u8 flag;
    u8 skip2[9];
    u16 c[3];
    u16 d[3];
    u16 pad[4];
    int word;
};

int WMSP_SetDCFData(int *a1) {
    volatile u16 head;
    struct Rec91D90 rec;
    u16 big[256];
    char *base;
    char *hi;
    int **pp;
    int *obj;
    u16 sel;
    u16 *slot;
    u16 *msg;

    base = (char *)WMSP_GetWork();
    hi = base + 0x1000;
    pp = *(int ***)(hi + 0x610);
    obj = *pp;
    *(u16 *)((char *)obj + 0x9E) = (u16)a1[1];
    *(u16 *)((char *)obj + 0xA0) = (u16)a1[2];
    *(u16 *)((char *)obj + 0xA2) = (u16)a1[3];
    *(int *)((char *)obj + 0xA4) = a1[4];
    *(u16 *)((char *)obj + 0xA8) = (u16)a1[5];
    *(int *)((char *)obj + 0x20) = 1;
    head = 0;
    MIi_CpuClear16(head, &rec, 0x30);
    rec.a = 0;
    rec.b = (u16)a1[5];
    sel = *(u16 *)((char *)obj + 0x1E8);
    rec.flag = (u8)(sel == 2 ? 0x14 : 0x0A);
    WMSP_CopyMacAddress(rec.c, (u16 *)(a1 + 1));
    WMSP_CopyMacAddress(rec.d, (u16 *)((char *)obj + 0xDC));
    rec.word = a1[4];
    slot = WMSP_WL_MaData(big, &rec);
    msg = WMSP_GetBuffer4Callback2Wm9();
    msg[0] = 0x12;
    msg[1] = (int)((slot[2] == 0) ? (char *)0 : (char *)1);
    if (slot[2] != 0) {
        msg[2] = 0x100;
        msg[3] = slot[2];
    }
    return WMSP_ReturnResult2Wm9(msg);
}
