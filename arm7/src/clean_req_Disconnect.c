/* req_Disconnect.c: WMSP disconnect request.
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

#define WMSP_CopyMacAddress fn_0238E57C
#define WMSP_Disconnect fn_023919A8
#define WMSP_DisconnectCore fn_02391698
#define WMSP_GetBuffer4Callback2Wm9 fn_0238DE4C
#define WMSP_GetWork fn_0238E688
#define WMSP_ReturnResult2Wm9 fn_0238DEF4
#define WMSP_WL_DevIdle fn_0238FB88
#define WMSP_WL_MlmeDeAuthenticate fn_02390214
#define WMSP_WL_MlmeReset fn_023904C0
#define WmspError fn_0239165C

extern void *WMSP_GetWork(void);
extern u16 *WMSP_CopyMacAddress(u16 *dst, u16 *src);
extern u16 *WMSP_WL_MlmeDeAuthenticate(u16 *buf, u16 *src, int n);
extern int WmspError(int wlCommand, int wlResult);
extern u16 *WMSP_WL_MlmeReset(u16 *buf, int n);
extern u16 *WMSP_WL_DevIdle(u16 *buf);
extern u16 *WMSP_GetBuffer4Callback2Wm9(void);
extern int WMSP_ReturnResult2Wm9(void *ptr);
extern int WMSP_DisconnectCore();

void WMSP_Disconnect(int a1) {
    if (WMSP_DisconnectCore(a1, 0) == 1) {
        u16 *p = WMSP_GetBuffer4Callback2Wm9();
        p[0] = 13;
        p[1] = 0;
        WMSP_ReturnResult2Wm9(p);
    } else {
        u16 *p = WMSP_GetBuffer4Callback2Wm9();
        p[0] = 13;
        p[1] = 1;
        WMSP_ReturnResult2Wm9(p);
    }
}

int WMSP_DisconnectCore(int *a1, int a2) {
    u16 tmpA[3];
    u16 tmpB[3];
    u16 buf[0x100];
    u16 **pp;
    u16 *obj;
    u16 mask16;
    int state;
    int eight;
    int zero;
    int c3;
    int c9;
    int c24;
    int one;
    int i;
    int idx;

    pp = *(u16 ***)((char *)WMSP_GetWork() + 0x1610);
    mask16 = (u16)a1[1];
    obj = *pp;
    state = obj[0];
    if (state != 9 && state != 7) {
        if (state == 10 || state == 8) {
            if (state == 10) {
                *(int *)((char *)obj + 0x10) = 0;
                *(int *)((char *)*pp + 0x18) = 0;
                *(int *)((char *)*pp + 0x24) = 0;
            }
        } else {
            return 0;
        }
    }

    obj = *pp;
    state = obj[0];
    if (state == 10 || state == 8) {
        u16 *slot;

        WMSP_CopyMacAddress(tmpA, (u16 *)((char *)obj + 0x186));
        slot = WMSP_WL_MlmeDeAuthenticate(buf, tmpA, 3);
        if (slot[2] != 0) {
            WmspError(5, slot[2]);
            return 0;
        }
        slot = WMSP_WL_MlmeReset(buf, 1);
        if (slot[2] != 0) {
            WmspError(0, slot[2]);
            return 0;
        }
        (*pp)[0] = 3;
        slot = WMSP_WL_DevIdle(buf);
        if (slot[2] != 0) {
            WmspError(0x302, slot[2]);
            return 0;
        }
        (*pp)[0] = 2;
        *(int *)((char *)*pp + 0x10) = 0;
        *(int *)((char *)*pp + 0x18) = 0;
        *(int *)((char *)*pp + 0x14) = 0;
        if (a2 == 1) {
            u16 *pkt = WMSP_GetBuffer4Callback2Wm9();
            pkt[0] = 12;
            pkt[1] = 0;
            pkt[4] = 9;
            pkt[6] = 0x24;
            pkt[5] = *(u16 *)((char *)*pp + 0x184);
            *(u16 *)((char *)*pp + 0x18E) = 0;
            *(u16 *)((char *)*pp + 0x190) = 0;
            WMSP_ReturnResult2Wm9(pkt);
        }
    } else {
        eight = 8;
        zero = 0;
        c3 = 3;
        c9 = 9;
        c24 = 0x24;
        one = 1;
        for (i = 1; i < 16; i++) {
            obj = *pp;
            int bit = one << i;
            if ((bit & (*(u16 *)((char *)obj + 0x17E) & mask16)) != 0) {
                u16 *slot;
                u16 *pkt;
                u16 *hp;

                idx = (u16)i;
                WMSP_CopyMacAddress(tmpB, (u16 *)((char *)obj + 0x124 + (i - 1) * 6));
                slot = WMSP_WL_MlmeDeAuthenticate(buf, tmpB, c3);
                if (slot[2] != 0) {
                    WmspError(5, slot[2]);
                    return 0;
                }
                hp = (u16 *)((char *)*pp + 0x17E);
                *hp &= ~bit;
                *(u16 *)((char *)*pp + 0x86) &= ~bit;
                *(u16 *)((char *)*pp + i * 6 + 0x11E) = (u16)zero;
                *(u16 *)((char *)*pp + i * 6 + 0x120) = (u16)zero;
                *(u16 *)((char *)*pp + i * 6 + 0x122) = (u16)zero;
                if (a2 == 1) {
                    pkt = WMSP_GetBuffer4Callback2Wm9();
                    pkt[0] = (u16)eight;
                    pkt[1] = (u16)zero;
                    pkt[4] = (u16)c9;
                    pkt[9] = (u16)c24;
                    pkt[8] = idx;
                    WMSP_CopyMacAddress(pkt + 5, tmpB);
                    WMSP_ReturnResult2Wm9(pkt);
                }
            }
        }
    }
    return 1;
}

int WmspError(int wlCommand, int wlResult)
{
    WMCallback *cb = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
    cb->apiid = 13;
    cb->errcode = 1;
    cb->wlCmdID = wlCommand;
    cb->wlResult = wlResult;
    return WMSP_ReturnResult2Wm9(cb);
}
