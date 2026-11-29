/* MLME confirm/indication issuer translation unit (wl_mlme_ind.c). */
#pragma force_active on
#pragma dont_inline on

typedef volatile unsigned short vu16;

extern int SendMessageToWmDirect();
extern void fn_0239477C(int a1, int a2);
extern int *fn_02394E7C(int a1, int a2);
extern void fn_02394FC4(int a1);
extern void fn_023969D8(void *dst, void *src);
extern int fn_02395334(unsigned char *p);
extern void fn_02395354(unsigned char *p, int v);
extern int fn_0238D594(int a1, int a2);
extern void fn_02382C98(int a1, int a2, int a3);
extern int fn_02382C80(int value, char *dst, int len);
int MLME_IssueBeaconLostIndication(void *src);

#define AllocateHeapBuf fn_02394E7C
#define SetFatalErr fn_02394FC4
#define AddTask fn_0239477C
#define WSetMacAdrs1 fn_023969D8
#define WL_ReadByte fn_02395334
#define WL_WriteByte fn_02395354
#define MI_CpuCopy16 fn_02382C98

static inline int MI_CpuClear16(char *dst, int len) {
    vu16 zero = 0;
    return fn_02382C80(zero, dst, len);
}

/* storage 0x0239B84C */
void MLME_BeaconLostTask(void) {
    MLME_IssueBeaconLostIndication((void *)(*(char **)0x0380FFF4 + 0x37E));
}

/* storage 0x0239B7E8 */
void IssueMlmeConfirm(void)
{
    int **v0 = (int **)0x380FFF4;
    *(unsigned short *)((char *)*v0 + 0x3E0) &= ~1;
    SendMessageToWmDirect((char *)*v0 + 0x1C4, *(int *)((char *)*v0 + 0x3DC));
    if (*(unsigned short *)((char *)*v0 + 0x1CC) != 0)
        AddTask(2, 11);
}

/* storage 0x0239B76C */
int MLME_IssueAuthIndication(void *src, unsigned short val) {
    int *base;
    int *obj;
    base = *(int *volatile *)0x0380FFF4;
    obj = AllocateHeapBuf((int)((char *)base + 0x14C), 0x18);
    if (obj == 0) {
        SetFatalErr(1);
        return 0;
    }
    *(unsigned short *)((char *)obj + 0xC) = 0x84;
    *(unsigned short *)((char *)obj + 0xE) = 4;
    WSetMacAdrs1((char *)obj + 0x10, src);
    *(unsigned short *)((char *)obj + 0x16) = val;
    base = *(int *volatile *)0x0380FFF4;
    SendMessageToWmDirect((int)((char *)base + 0x14C), obj);
    return 1;
}

/* storage 0x0239B6F0 */
int MLME_IssueDeAuthIndication(void *src, unsigned short val) {
    int *base;
    int *obj;
    base = *(int *volatile *)0x0380FFF4;
    obj = AllocateHeapBuf((int)((char *)base + 0x14C), 0x18);
    if (obj == 0) {
        SetFatalErr(1);
        return 0;
    }
    *(unsigned short *)((char *)obj + 0xC) = 0x85;
    *(unsigned short *)((char *)obj + 0xE) = 4;
    WSetMacAdrs1((char *)obj + 0x10, src);
    *(unsigned short *)((char *)obj + 0x16) = val;
    base = *(int *volatile *)0x0380FFF4;
    SendMessageToWmDirect((int)((char *)base + 0x14C), obj);
    return 1;
}

/* storage 0x0239B5F4 */
int MLME_IssueAssIndication(void *src, unsigned int val, unsigned char *bytes) {
    int *base;
    int *obj;
    unsigned int i;
    unsigned char *srcb;
    unsigned char *dst;
    base = *(int *volatile *)0x0380FFF4;
    obj = AllocateHeapBuf((int)((char *)base + 0x14C), 0x3A);
    if (obj == 0) {
        SetFatalErr(1);
        return 0;
    }
    *(unsigned short *)((char *)obj + 0xC) = 0x86;
    *(unsigned short *)((char *)obj + 0xE) = 0x15;
    WSetMacAdrs1((char *)obj + 0x10, src);
    *(unsigned short *)((char *)obj + 0x16) = (unsigned short)(val & 0xFFF);
    *(unsigned short *)((char *)obj + 0x18) = (unsigned short)WL_ReadByte(bytes + 1);
    i = 0;
    srcb = bytes + 2;
    dst = (unsigned char *)obj + 0x1A;
    while (i < *(unsigned short *)((char *)obj + 0x18)) {
        if (i >= 0x20)
            break;
        WL_WriteByte(dst + i, WL_ReadByte(srcb + i));
        i++;
    }
    while (i < 0x20) {
        WL_WriteByte((unsigned char *)obj + 0x1A + i, 0);
        i++;
    }
    base = *(int *volatile *)0x0380FFF4;
    SendMessageToWmDirect((int)((char *)base + 0x14C), obj);
    return 1;
}

/* storage 0x0239B504 */
int MLME_IssueReAssIndication(void *src, unsigned short val, unsigned char *bytes) {
    int *base;
    int *obj;
    unsigned int i;
    unsigned char *srcb;
    unsigned char *dst;
    base = *(int *volatile *)0x0380FFF4;
    obj = AllocateHeapBuf((int)((char *)base + 0x14C), 0x3A);
    if (obj == 0) {
        SetFatalErr(1);
        return 0;
    }
    *(unsigned short *)((char *)obj + 0xC) = 0x87;
    *(unsigned short *)((char *)obj + 0xE) = 0x15;
    WSetMacAdrs1((char *)obj + 0x10, src);
    *(unsigned short *)((char *)obj + 0x16) = val;
    *(unsigned short *)((char *)obj + 0x18) = (unsigned short)WL_ReadByte(bytes + 1);
    i = 0;
    srcb = bytes + 2;
    dst = (unsigned char *)obj + 0x1A;
    while (i < *(unsigned short *)((char *)obj + 0x18)) {
        if (i >= 0x20)
            break;
        WL_WriteByte(dst + i, WL_ReadByte(srcb + i));
        i++;
    }
    while (i < 0x20) {
        WL_WriteByte((unsigned char *)obj + 0x1A + i, 0);
        i++;
    }
    base = *(int *volatile *)0x0380FFF4;
    SendMessageToWmDirect((int)((char *)base + 0x14C), obj);
    return 1;
}

/* storage 0x0239B488 */
int MLME_IssueDisAssIndication(void *src, unsigned short val) {
    int *base;
    int *obj;
    base = *(int *volatile *)0x0380FFF4;
    obj = AllocateHeapBuf((int)((char *)base + 0x14C), 0x18);
    if (obj == 0) {
        SetFatalErr(1);
        return 0;
    }
    *(unsigned short *)((char *)obj + 0xC) = 0x88;
    *(unsigned short *)((char *)obj + 0xE) = 4;
    WSetMacAdrs1((char *)obj + 0x10, src);
    *(unsigned short *)((char *)obj + 0x16) = val;
    base = *(int *volatile *)0x0380FFF4;
    SendMessageToWmDirect((int)((char *)base + 0x14C), obj);
    return 1;
}

/* storage 0x0239B40C */
int MLME_IssueBeaconLostIndication(void *src) {
    int *base;
    int *obj;
    base = *(int *volatile *)0x0380FFF4;
    obj = AllocateHeapBuf((int)((char *)base + 0x14C), 0x16);
    if (obj == 0) {
        SetFatalErr(1);
        return 0;
    }
    *(unsigned short *)((char *)obj + 0xC) = 0x8B;
    *(unsigned short *)((char *)obj + 0xE) = 3;
    WSetMacAdrs1((char *)obj + 0x10, src);
    base = *(int *volatile *)0x0380FFF4;
    SendMessageToWmDirect((int)((char *)base + 0x14C), obj);
    return 1;
}

/* storage 0x0239B3A4 */
int MLME_IssueBeaconSendIndication(void) {
    int *base;
    int *obj;
    base = *(int *volatile *)0x0380FFF4;
    obj = AllocateHeapBuf((int)((char *)base + 0x14C), 0x10);
    if (obj == 0) {
        SetFatalErr(1);
        return 0;
    }
    *(unsigned short *)((char *)obj + 0xC) = 0x8C;
    *(unsigned short *)((char *)obj + 0xE) = 0;
    base = *(int *volatile *)0x0380FFF4;
    SendMessageToWmDirect((int)((char *)base + 0x14C), obj);
    return 1;
}

/* storage 0x0239B25C */
int MLME_IssueBeaconRecvIndication(unsigned short *src) {
    int *base;
    int *obj;
    unsigned int n;
    unsigned int i;
    unsigned char *p;
    unsigned char *dst;
    base = *(int **)0x0380FFF4;
    obj = AllocateHeapBuf((int)((char *)base + 0x14C),
                      *(unsigned short *)((char *)base + 0x300 + 0x9C) + 0x3E);
    if (obj == 0) {
        SetFatalErr(1);
        return 0;
    }
    *(unsigned short *)((char *)obj + 0xC) = 0x8D;
    base = *(int **)0x0380FFF4;
    *(unsigned short *)((char *)obj + 0xE) = (unsigned short)(
        fn_0238D594(*(unsigned short *)((char *)base + 0x300 + 0x9C) + 1, 2) + 0x16);
    WL_WriteByte((unsigned char *)obj + 0x1F, *(unsigned short *)((char *)src + 0x12) & 0xFF);
    WL_WriteByte((unsigned char *)obj + 0x1E, *(unsigned short *)((char *)src + 0xE) & 0xFF);
    WSetMacAdrs1((char *)obj + 0x2E, (char *)src + 0x1E);
    base = *(int **)0x0380FFF4;
    *(volatile unsigned short *)((char *)obj + 0x16) =
        *(unsigned short *)((char *)base + 0x300 + 0x9C);
    n = *(volatile unsigned short *)((char *)obj + 0x16);
    if (n != 0) {
        base = *(int **)0x0380FFF4;
        if ((*(unsigned short *)((char *)base + 0x300 + 0x9E) & 1) != 0) {
            p = (unsigned char *)(*(int *)((char *)base + 0x398) + 1);
            dst = (unsigned char *)obj + 0x3C;
            i = 0;
            while (i < *(volatile unsigned short *)((char *)obj + 0x16)) {
                WL_WriteByte(dst, WL_ReadByte(p));
                p++;
                dst++;
                i++;
            }
        } else {
            MI_CpuCopy16(*(int *)((char *)base + 0x398), (int)((char *)obj + 0x3C), (int)(n + 1));
        }
    }
    base = *(int *volatile *)0x0380FFF4;
    SendMessageToWmDirect((int)((char *)base + 0x14C), obj);
    return 1;
}

/* storage 0x0239B224 */
int InitializeMLME(void) {
    return MI_CpuClear16(*(char **)0x0380FFF4 + 0x3BC, 0x20);
}

#pragma dont_inline reset
