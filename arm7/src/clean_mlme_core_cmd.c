/* Genuine-C reconstruction candidate for the SM64DS wl_mlme_cmd translation unit.
 * This version has no reassociation/disassociation request handlers: the ROM's
 * command order and the empty task-4 slot both exclude them.  See the boundary
 * notes in the task candidate.
 */
#pragma force_active on
#pragma dont_inline on

void MLME_AuthTask(void);
void MLME_AssTask(void);
void MLME_MeasChannelTask(void);

extern void fn_02395CB8(void);                                         /* WStop */
extern int fn_02396914(void);                                          /* WInitCounter */
extern void fn_02386F44(unsigned int mode);                            /* WSetPowerMgtMode */
extern void fn_02386EE8(unsigned int state);                           /* WSetForcePowerState */
extern void fn_02386EFC(unsigned int state);                           /* WSetPowerState */
extern int fn_02395334(const void *p);                                 /* WL_ReadByte */
extern void fn_0239763C(const unsigned short *bssid);                  /* WSetBssid */
extern void fn_02397508(unsigned int len, const void *ssid);           /* WSetSsid */
extern void fn_0238477C(int priority, unsigned int task);              /* AddTask */
extern int fn_023A43D8(void *out);                                     /* FLASH_VerifyCheckSum */
extern void fn_023978A4(unsigned int type);                            /* WSetPreambleType */
extern void fn_023974A8(unsigned int period);                          /* WSetBeaconPeriod */
extern void fn_023970C8(unsigned int channel, int direct);            /* WSetChannel */
extern void fn_0239707C(const unsigned short *rates);                  /* WSetRateSet */
extern void fn_02397468(unsigned int period);                          /* WSetDTIMPeriod */
extern void fn_02396C74(unsigned int len, const void *data);           /* WInitGameInfo */
extern void fn_02395DA8(void);                                         /* WStart */
extern void fn_023969F4(unsigned int state);                           /* WSetStaState */
extern void fn_02396A98(void);                                         /* WClearAids */
extern void fn_023969D8(void *dst, const void *src);                   /* WSetMacAdrs1 */
extern void *fn_0239E91C(const void *mac, unsigned int reason);       /* MakeDeAuthFrame */
extern void fn_0239F948(const void *mac);                              /* DeleteTxFrameByAdrs */
extern void fn_0239F778(void *frame);                                  /* TxManCtrlFrame */


int MLME_ResetReqCmd(int a1, int a2) {
    *(unsigned short *)(a2 + 2) = 1;
    if (*(unsigned short *)(a1 + 16) > 1)
        return 5;
    fn_02395CB8();
    if (*(unsigned short *)(a1 + 16) == 1)
        fn_02396914();
    return 0;
}

int MLME_PwrMgtReqCmd(unsigned short *rec, unsigned short *out) {
    unsigned short flag;
    out[1] = 9;
    flag = rec[8];
    if (flag > 1)
        return 5;
    if (rec[9] > 1)
        return 5;
    if (rec[10] > 1)
        return 5;
    fn_02386F44(flag);
    if (rec[8] == 1) {
        unsigned short *reg;
        if (rec[9] == 1)
            fn_02386EE8(0x8001);
        else
            fn_02386EE8(0);
        reg = (unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x316);
        *reg = (*reg & ~8) | ((rec[10] & 1) << 3);
    } else {
        fn_02386EE8(0x8000);
        fn_02386EFC(2);
    }
    return 0;
}

int MLME_ScanReqCmd(unsigned short *a1, unsigned short *a2) {
    unsigned char *base;
    unsigned short v7;
    unsigned short v9;
    unsigned int v10;
    int v12;

    *(unsigned short *)(*(char **)0x0380FFF4 + 960) = (unsigned short)(a2[1] - 2);
    a2[1] = 3;
    base = *(unsigned char **)0x0380FFF4;
    v7 = *(unsigned short *)(base + 754);
    if (v7 != 1 && v7 != 3 && v7 != 2)
        return 11;
    if (*(unsigned short *)(base + 784) < 0x20)
        return 1;
    if (a1[11] > 0x20)
        return 5;
    if (a1[28] > 1)
        return 5;
    if (fn_02395334(a1 + 29) == 0)
        return 5;
    v9 = a1[37];
    if (v9 > 0x3E8)
        return 5;
    if (v9 < 0xA)
        return 5;
    if (a1[38] > 0x10)
        return 5;
    v10 = 0;
    while (v10 < 0x10) {
        v12 = fn_02395334((char *)(a1 + 29) + v10);
        if (v12 == 0)
            break;
        if ((v12 & 0xF0) != 0)
            return 5;
        if (((1 << v12) & *(unsigned short *)(*(char **)0x0380FFF4 + 752)) == 0)
            return 5;
        ++v10;
    }
    fn_0239763C(a1 + 8);
    fn_02397508(a1[11], a1 + 12);
    *(int *)(*(char **)0x0380FFF4 + 980) = (int)a1;
    *(int *)(*(char **)0x0380FFF4 + 984) = (int)a2;
    *(unsigned short *)(*(char **)0x0380FFF4 + 956) = 16;
    fn_0238477C(2, 0);
    return 128;
}

int MLME_JoinReqCmd(unsigned short *a1, int a2) {
    unsigned char *base;
    unsigned short v4;
    unsigned short v6;
    unsigned short v7;
    unsigned short v8;
    unsigned short v9;

    *(unsigned short *)(a2 + 2) = 5;
    base = *(unsigned char **)0x0380FFF4;
    v4 = *(unsigned short *)(base + 754);
    if (v4 != 3 && v4 != 2)
        return 11;
    if (*(unsigned short *)(base + 784) < 0x20)
        return 1;
    fn_023969F4(32);
    if ((a1[12] & 1) != 0)
        return 5;
    if (a1[15] == 0)
        return 5;
    if (a1[15] > 0x20)
        return 5;
    v6 = a1[35];
    if (v6 < 0xA)
        return 5;
    if (v6 > 0x3E8)
        return 5;
    if (a1[36] > 0xFF)
        return 5;
    v7 = a1[37];
    if ((v7 & 0xFFF0) != 0)
        return 5;
    if (((1 << v7) & *(unsigned short *)(*(char **)0x0380FFF4 + 752)) == 0)
        return 5;
    v8 = a1[33];
    if ((v8 & ~0xFFF) != 0)
        return 5;
    v9 = a1[34];
    if ((v9 & ~0xFFF) != 0)
        return 5;
    if (v8 == 0)
        return 5;
    if ((v9 | v8) == 0)
        return 5;
    if (a1[8] > 0x7D0)
        return 5;
    if (fn_023A43D8(0) != 0)
        return 14;
    if ((a1[32] & 0x20) == 0)
        fn_023978A4(0);
    fn_0239763C(a1 + 12);
    fn_02397508(a1[15], a1 + 16);
    fn_023974A8(a1[35]);
    fn_023970C8(a1[37], 0);
    fn_0239707C(a1 + 33);
    *(int *)(*(char **)0x0380FFF4 + 980) = (int)a1;
    *(int *)(*(char **)0x0380FFF4 + 984) = a2;
    *(unsigned short *)(*(char **)0x0380FFF4 + 956) = 32;
    fn_0238477C(2, 1);
    return 128;
}

int MLME_AuthReqCmd(unsigned short *a1, unsigned short *a2) {
    unsigned char *base;
    unsigned short v4;
    unsigned short v;

    a2[1] = 6;
    base = *(unsigned char **)0x0380FFF4;
    v4 = *(unsigned short *)(base + 754);
    if (v4 != 3 && v4 != 2)
        return 11;
    if (*(unsigned short *)(base + 784) < 0x20)
        return 1;
    if ((a1[8] & 1) != 0)
        return 5;
    if (a1[11] > 1)
        return 5;
    v = a1[12];
    if (v > 0x7D0)
        return 5;
    if (v < 0xA)
        return 5;
    fn_023969F4(32);
    *(int *)(*(char **)0x0380FFF4 + 980) = (int)a1;
    *(int *)(*(char **)0x0380FFF4 + 984) = (int)a2;
    *(unsigned short *)(*(char **)0x0380FFF4 + 956) = 48;
    a2[7] = *(unsigned short *)(*(int *)(*(char **)0x0380FFF4 + 980) + 22);
    fn_023969D8(a2 + 4, (void *)(*(int *)(*(char **)0x0380FFF4 + 980) + 16));
    MLME_AuthTask();
    return 128;
}

int MLME_DeAuthReqCmd(int a1, int a2) {
    unsigned char *base;
    unsigned short v4;
    void *v6;

    *(unsigned short *)(a2 + 2) = 4;
    base = *(unsigned char **)0x0380FFF4;
    v4 = *(unsigned short *)(base + 754);
    if (v4 != 3 && v4 != 2 && v4 != 1)
        return 11;
    if (*(unsigned short *)(base + 784) < 0x30)
        return 1;
    if ((unsigned short)(v4 + 0xFFFE) <= 1 && (*(unsigned short *)(a1 + 16) & 1) != 0)
        return 5;
    fn_023969D8((void *)(a2 + 6), (void *)(a1 + 16));
    v6 = fn_0239E91C((void *)(a2 + 6), *(unsigned short *)(a1 + 22));
    if (v6 == 0)
        return 8;
    fn_0239F948((void *)(a1 + 16));
    *(int *)(*(char **)0x0380FFF4 + 980) = a1;
    *(int *)(*(char **)0x0380FFF4 + 984) = a2;
    *(unsigned short *)(*(char **)0x0380FFF4 + 956) = 65;
    fn_0239F778(v6);
    return 128;
}

int MLME_AssReqCmd(unsigned short *a1, int a2) {
    unsigned char *base;
    unsigned short v4;
    unsigned short v;

    *(unsigned short *)(a2 + 2) = 3;
    base = *(unsigned char **)0x0380FFF4;
    v4 = *(unsigned short *)(base + 754);
    if (v4 != 3 && v4 != 2)
        return 11;
    if (*(unsigned short *)(base + 784) < 0x30)
        return 1;
    if ((a1[8] & 1) != 0)
        return 5;
    v = a1[11];
    if (v == 0)
        return 5;
    if (v > 0xFF)
        return 5;
    v = a1[12];
    if (v > 0x7D0)
        return 5;
    if (v < 0xA)
        return 5;
    fn_023969F4(48);
    fn_02396A98();
    *(unsigned short *)(*(char **)0x0380FFF4 + 876) = a1[11];
    *(unsigned short *)(*(char **)0x0380FFF4 + 878) = a1[11];
    *(int *)(*(char **)0x0380FFF4 + 980) = (int)a1;
    *(int *)(*(char **)0x0380FFF4 + 984) = a2;
    *(unsigned short *)(*(char **)0x0380FFF4 + 956) = 80;
    MLME_AssTask();
    return 128;
}

int MLME_StartReqCmd(unsigned short *in, unsigned short *out) {
    char *base;
    unsigned int v;

    out[1] = 1;
    base = *(char **)0x0380FFF4;
    v = *(unsigned short *)(base + 0x2F2);
    if (v != 1 && v != 0)
        return 11;
    if (*(unsigned short *)(base + 0x310) != 0x20)
        return 1;
    v = in[8];
    if (v > 0x20u)
        return 5;
    if (v == 0)
        return 5;
    v = in[25];
    if (v < 10u)
        return 5;
    if (v > 0x3E8u)
        return 5;
    v = in[26];
    if (v == 0)
        return 5;
    if (v > 0xFFu)
        return 5;
    v = in[27];
    if ((v & 0xFFF0u) != 0)
        return 5;
    if (((1u << v) & *(unsigned short *)(base + 0x2F0)) == 0)
        return 5;
    {
        unsigned int hi;
        unsigned int field;

        hi = 0xFFFFF000u;
        field = in[28];
        if (field == 0)
            return 5;
        if ((field & hi) != 0)
            return 5;
        field = in[29];
        if (field == 0)
            return 5;
        if ((field & hi) != 0)
            return 5;
    }
    if (in[30] > 0x80u)
        return 5;
    if (fn_023A43D8(0) != 0)
        return 14;
    base = *(char **)0x0380FFF4;
    if (*(unsigned short *)(base + 0x2F2) == 0)
        fn_0239763C((unsigned short *)0x027D64F4);
    else
        fn_0239763C((unsigned short *)(base + 0x2E8));
    fn_02397508(in[8], in + 9);
    fn_023974A8(in[25]);
    fn_02397468(in[26]);
    fn_023970C8(in[27], 0);
    fn_0239707C(in + 28);
    fn_02396C74(in[30], in + 31);
    *(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0xA0) = 0;
    fn_02395DA8();
    return 0;
}

int MLME_MeasChanReqCmd(unsigned short *a1, unsigned short *a2)
{
    int **v4 = (int **)0x380FFF4;
    unsigned int i;
    int v8;

    a2[1] = 0x12;
    if (*(unsigned short *)((char *)*v4 + 0x310) != 0x20)
        return 1;
    if (a1[9] > 3u)
        return 5;
    if (a1[10] > 0x3Fu)
        return 5;
    if (a1[11] == 0)
        return 5;
    if (a1[11] > 0x3E8u)
        return 5;
    for (i = 0; i < 0x10; ++i) {
        v8 = fn_02395334((char *)a1 + 0x18 + i);
        if (v8 == 0)
            break;
        if ((v8 & 0xF0) != 0)
            return 5;
        if (((1 << v8) & *(unsigned short *)((char *)*v4 + 0x2F0)) == 0)
            return 5;
    }
    if (i == 0)
        return 5;
    {
        int **v9 = (int **)0x380FFF4;
        *(unsigned short **)((char *)*v9 + 0x3D4) = a1;
        *(unsigned short **)((char *)*v9 + 0x3D8) = a2;
        a2[2] = 0x80;
        *(unsigned short *)((char *)*v9 + 0x3BC) = 0x80;
    }
    MLME_MeasChannelTask();
    return 0x80;
}

#pragma dont_inline reset
