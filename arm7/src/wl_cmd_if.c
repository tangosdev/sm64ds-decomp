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
struct DEnt_AF1C {
    unsigned short lo;
    unsigned short hi;
    int (*fn)(int node, unsigned short *slot);
};

#pragma opt_common_subs off
void RequestCmdTask(void) {
    char *base;
    int node;
    unsigned short *slot;
    unsigned int lim;
    struct DEnt_AF1C *tbl;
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
        tbl = (struct DEnt_AF1C *)0x027D68BC;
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
        tbl = (struct DEnt_AF1C *)0x027D6814;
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
            tbl = (struct DEnt_AF1C *)0x027D69C4;
            lim = 0x16;
        } else if (idx < 0x80) {
            if (*(unsigned short *)(base + 0x310) != 0x40)
                err = 1;
            mask = 8;
            tbl = (struct DEnt_AF1C *)0x027D683C;
            idx -= 0x40;
            lim = 6;
        } else if (idx < 0xC0) {
            if (*(unsigned short *)(base + 0x310) < 0x10)
                err = 1;
            mask = 0x10;
            tbl = (struct DEnt_AF1C *)0x027D6914;
            idx -= 0x80;
            lim = 0x16;
        } else {
            idx = 1;
            lim = err;
        }
        break;
    case 0x300:
        mask = 0x40;
        tbl = (struct DEnt_AF1C *)0x027D686C;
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
    } else if (*(unsigned short *)(node + 0xE) < tbl[idx].lo || slot[1] < tbl[idx].hi) {
        err = 4;
    }
    if (err != 0) {
        slot[1] = 1;
        slot[2] = err;
        goto clear;
    }
    *(unsigned short *)(base + 0x3E0) |= mask;
    slot[2] = tbl[idx].fn(node, slot);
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
