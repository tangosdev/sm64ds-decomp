/* Wireless command interface: request dispatch and WMSP message return path. */
#pragma exceptions off
#pragma dont_inline on

void RequestCmdTask(void);
int CMD_ReservedReqCmd(void);
void SendMessageToWmDirect(int, int);
void SendMessageToWmTask(void);
void InitializeCmdIf(void);
extern int OS_SendMessage(int, int, int);
extern void fn_02394B88();
extern void fn_02394D84();
extern void fn_0239477C(unsigned int, unsigned int);


/* 0x0239AF1C */
typedef unsigned short u16;

typedef struct {
    u16 RequestMinLength;
    u16 ConfirmMinLength;
    void *pCmdFunc;
} WLLIB_CMD_TBL;

extern void fn_0239D670(void);
extern void fn_0239D6BC(void);
extern void fn_0239D720(void);
extern void fn_0239DC24(void);
extern void fn_0239DDBC(void);
extern void PARAMSET_GameInfoReqCmd(void);
extern void DEV_Class1ReqCmd(void);
extern void DEV_ClearWlInfoReqCmd(void);
extern void DEV_GetStateReqCmd(void);
extern void DEV_GetVerInfoReqCmd(void);
extern void DEV_GetWlInfoReqCmd(void);
extern void DEV_IdleReqCmd(void);
extern void DEV_RebootReqCmd(void);
extern void DEV_ShutdownReqCmd(void);
extern void DEV_TestSignalReqCmd(void);
extern void MLME_AssReqCmd(void);
extern void MLME_AuthReqCmd(void);
extern void MLME_DeAuthReqCmd(void);
extern void MLME_JoinReqCmd(void);
extern void MLME_MeasChanReqCmd(void);
extern void MLME_PwrMgtReqCmd(void);
extern void MLME_ResetReqCmd(void);
extern void MLME_ScanReqCmd(void);
extern void MLME_StartReqCmd(void);
extern void PARAMGET_EnableChannelReqCmd(void);
extern void PARAMGET_MacAdrsReqCmd(void);
extern void PARAMGET_ModeReqCmd(void);
extern void PARAMGET_WepModeReqCmd(void);
extern void PARAMSET_AllReqCmd(void);
extern void PARAMSET_BcnSendRecvIndReqCmd(void);
extern void PARAMSET_LifeTimeReqCmd(void);
extern void PARAMSET_MaxConnReqCmd(void);
extern void PARAMSET_ModeReqCmd(void);

static const WLLIB_CMD_TBL WlibCmdTbl_MLME[11] = {
    { 0x01, 0x01, (void *)MLME_ResetReqCmd },
    { 0x03, 0x01, (void *)MLME_PwrMgtReqCmd },
    { 0x1F, 0x23, (void *)MLME_ScanReqCmd },
    { 0x22, 0x05, (void *)MLME_JoinReqCmd },
    { 0x05, 0x06, (void *)MLME_AuthReqCmd },
    { 0x04, 0x04, (void *)MLME_DeAuthReqCmd },
    { 0x05, 0x03, (void *)MLME_AssReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x17, 0x01, (void *)MLME_StartReqCmd },
    { 0x0C, 0x12, (void *)MLME_MeasChanReqCmd }
};

static const WLLIB_CMD_TBL WlibCmdTbl_MA[5] = {
    { 0x18, 0x02, (void *)fn_0239DDBC },
    { 0x04, 0x01, (void *)fn_0239DC24 },
    { 0x0A, 0x01, (void *)fn_0239D720 },
    { 0x0C, 0x01, (void *)fn_0239D6BC },
    { 0x01, 0x01, (void *)fn_0239D670 }
};

static const WLLIB_CMD_TBL WlibCmdTbl_PARAMSET[22] = {
    { 0x48, 0x01, (void *)PARAMSET_AllReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x01, 0x01, (void *)PARAMSET_ModeReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x03, 0x01, (void *)PARAMSET_LifeTimeReqCmd },
    { 0x01, 0x01, (void *)PARAMSET_MaxConnReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x01, 0x01, (void *)PARAMSET_BcnSendRecvIndReqCmd }
};

static const WLLIB_CMD_TBL WlibCmdTbl_PARAMSET2[6] = {
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)PARAMSET_GameInfoReqCmd }
};

static const WLLIB_CMD_TBL WlibCmdTbl_PARAMGET[22] = {
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x04, (void *)PARAMGET_MacAdrsReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x03, (void *)PARAMGET_EnableChannelReqCmd },
    { 0x00, 0x02, (void *)PARAMGET_ModeReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x02, (void *)PARAMGET_WepModeReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd }
};

static const WLLIB_CMD_TBL WlibCmdTbl_DEV[10] = {
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)DEV_ShutdownReqCmd },
    { 0x00, 0x01, (void *)DEV_IdleReqCmd },
    { 0x00, 0x01, (void *)DEV_Class1ReqCmd },
    { 0x00, 0x01, (void *)DEV_RebootReqCmd },
    { 0x00, 0x01, (void *)DEV_ClearWlInfoReqCmd },
    { 0x00, 0x09, (void *)DEV_GetVerInfoReqCmd },
    { 0x00, 0x5C, (void *)DEV_GetWlInfoReqCmd },
    { 0x00, 0x02, (void *)DEV_GetStateReqCmd },
    { 0x04, 0x01, (void *)DEV_TestSignalReqCmd }
};

#pragma opt_common_subs off
void RequestCmdTask(void) {
    char *base;
    int node;
    unsigned short *slot;
    unsigned int lim;
    const WLLIB_CMD_TBL *tbl;
    unsigned short type;
    unsigned short idx;
    unsigned int err;
    unsigned int mask;

    err = 0;
    mask = err;
    base = *(char **)0x0380FFF4;
    if (*(unsigned short *)(base + 0x3E0) != 0)
        return;
    node = *(int *)(base + 0x1C4);
    *(int *)(base + 0x3DC) = node;
    base = *(char **)0x0380FFF4;
    node = *(int *)(base + 0x3DC);
    if (node == -1)
        return;
    slot = (unsigned short *)(node + *(unsigned short *)(node + 0xE) * 2 + 0x10);
    if (*(unsigned short *)(base + 0x302) != 0) {
        slot[1] = 1;
        slot[2] = 6;
        goto clear;
    }
    type = *(unsigned short *)(node + 0xC);
    if (type != slot[0]) {
        slot[2] = 0xD;
        goto clear;
    }
    switch (type & 0xFF00) {
    case 0x000:
        mask = 1;
        tbl = WlibCmdTbl_MLME;
        idx = type & 0xFF;
        lim = 0xB;
        if (*(unsigned short *)(base + 0x3E0) & 1) {
            err = 2;
        } else if (*(unsigned short *)(base + 0x310) < 0x20) {
            err = mask;
        }
        break;
    case 0x100:
        mask = 2;
        tbl = WlibCmdTbl_MA;
        idx = type & 0xFF;
        lim = 5;
        if (*(unsigned short *)(base + 0x310) != 0x40)
            err = 1;
        break;
    case 0x200:
        idx = type & 0xFF;
        if (idx < 0x40) {
            if (*(unsigned short *)(base + 0x310) < 0x10)
                err = 1;
            mask = 4;
            tbl = WlibCmdTbl_PARAMSET;
            lim = 0x16;
        } else if (idx < 0x80) {
            if (*(unsigned short *)(base + 0x310) != 0x40)
                err = 1;
            mask = 8;
            tbl = WlibCmdTbl_PARAMSET2;
            idx -= 0x40;
            lim = 6;
        } else if (idx < 0xC0) {
            if (*(unsigned short *)(base + 0x310) < 0x10)
                err = 1;
            mask = 0x10;
            tbl = WlibCmdTbl_PARAMGET;
            idx -= 0x80;
            lim = 0x16;
        } else {
            idx = 1;
            lim = err;
        }
        break;
    case 0x300:
        mask = 0x40;
        tbl = WlibCmdTbl_DEV;
        idx = type & 0xFF;
        lim = 0xA;
        break;
    default:
        idx = 1;
        lim = 0;
        break;
    }
    if (idx > lim) {
        err = 3;
    } else if (*(unsigned short *)(node + 0xE) < tbl[idx].RequestMinLength || slot[1] < tbl[idx].ConfirmMinLength) {
        err = 4;
    }
    if (err != 0) {
        slot[1] = 1;
        slot[2] = err;
        goto clear;
    }
    *(unsigned short *)(base + 0x3E0) |= mask;
    slot[2] = ((int (*)(int, unsigned short *))tbl[idx].pCmdFunc)(node, slot);
    if (slot[2] == 0x80)
        return;
    if (slot[2] != 0x81)
        goto clear;
    *(unsigned short *)(*(char **)0x0380FFF4 + 0x3E0) &= ~mask;
    goto tail;
clear:
    *(unsigned short *)(*(char **)0x0380FFF4 + 0x3E0) &= ~mask;
    SendMessageToWmDirect((int)(*(char **)0x0380FFF4 + 0x1C4),
                *(int *)(*(char **)0x0380FFF4 + 0x3DC));
tail:
    if (*(unsigned short *)(*(char **)0x0380FFF4 + 0x1CC) != 0)
        fn_0239477C(2, 0xB);
}

/* 0x0239AF14 */
int CMD_ReservedReqCmd(void) {
    return 3;
}

/* 0x0239AE84 */
void SendMessageToWmDirect(int arg1, int arg2) {
    char *base;

    base = *(char **)0x0380FFF4;
    if (*(unsigned short *)(base + 0x100 + 0xC0) != 0) {
        fn_02394D84(arg1, base + 0x1B8, arg2);
        fn_0239477C(2, 0x13);
    } else if (OS_SendMessage(*(int *)(base + 0x2C8), arg2, 0) != 0) {
        fn_02394B88(arg1, arg2);
    } else {
        fn_02394D84(arg1, *(char **)0x0380FFF4 + 0x1B8, arg2);
    }
}

/* 0x0239AE1C */
void SendMessageToWmTask(void) {
    char **pp;
    char *base;
    int slot;

    pp = (char **)0x0380FFF4;
    base = *pp;
    slot = *(int *)(base + 0x1B8);
    while (slot != -1) {
        if (OS_SendMessage(*(int *)(base + 0x2C8), slot, 0) == 0)
            break;
        fn_02394B88(*pp + 0x1B8, slot);
        base = *pp;
        slot = *(int *)(base + 0x1B8);
    }
}

/* 0x0239AE00 */
void InitializeCmdIf(void) {
    *(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0xE0) = 0;
}


#pragma dont_inline reset
