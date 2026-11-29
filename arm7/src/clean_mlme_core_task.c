/* Genuine-C reconstruction candidate for the SM64DS wl_mlme_task translation unit.
 * Semantics and module split follow HG wl_mlme_task.c, Marionea MLME.c, and the
 * 999 ARM7 symbol order; storage symbols remain fn_* until the rest of ARM7 is renamed.
 */
#pragma force_active on
#pragma dont_inline on

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef void (*OSAlarmHandler)(void *arg);

void MLME_ScanTimeOut(void);
void MLME_JoinTimeOut(void);
void MLME_AuthTimeOut(void);
void MLME_AssTimeOut(void);
void MLME_MeasChanTimeOut(void);

extern void fn_0238477C(int priority, unsigned int task);              /* AddTask */
extern void fn_0239554C(unsigned int ms, OSAlarmHandler handler);      /* SetupTimeOut */
extern int fn_02395334(const void *p);                                 /* WL_ReadByte */
extern int fn_023A43D8(void *out);                                     /* FLASH_VerifyCheckSum */
extern void fn_023969F4(unsigned int state);                           /* WSetStaState */
extern void fn_023970C8(unsigned int channel, int direct);            /* WSetChannel */
extern void fn_02395DA8(void);                                         /* WStart */
extern void fn_02395CB8(void);                                         /* WStop */
extern unsigned short *fn_0239EB98(const unsigned short *bssid);       /* MakeProbeReqFrame */
extern unsigned short *fn_0239E9C0(const unsigned short *mac, int test); /* MakeAuthFrame */
extern unsigned short *fn_0239EF88(const unsigned short *mac);                  /* MakeAssReqFrame */
extern void fn_0239F778(void *frame);                                  /* TxManCtrlFrame */
extern void fn_0239FA98(unsigned int pri);                             /* ResetTxqPri */
extern void fn_0239FB20(unsigned int pri);                             /* ClearQueuedPri */
extern void fn_0239F7F8(unsigned int pri, int confirm);                /* MessageDeleteTx */
extern void fn_0239B7E8(void);                                         /* IssueMlmeConfirm */
extern int fn_02395C74(unsigned int reg);                              /* BBP_Read */
extern void fn_02397738(unsigned int mode, unsigned int threshold);    /* WSetCCA_ED */
extern void fn_02396EE8(unsigned int state);                           /* WSetForcePowerState */
extern int fn_0238D7A0(int num, int den);                              /* u32 div veneer */
extern void fn_02395BE0(unsigned int reg, unsigned int value);         /* BBP_Write */


void MLME_ScanTask(void) {
    unsigned short *state;
    int fail;
    unsigned int note;

    state = (unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x3BC);
    fail = 0;
    switch (*state) {
    case 0x10:
        fn_023969F4(0x20);
        *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x300 + 0x14) = 2;
        *(unsigned short *)(*(unsigned char **)((char *)state + 0x1C) + 8) = (unsigned short)fail;
        *(unsigned short *)(*(unsigned char **)((char *)state + 0x1C) + 6) = (unsigned short)fail;
        state[3] = (unsigned short)fail;
        state[4] = (unsigned short)fail;
        {
            unsigned char *rec;

            rec = *(unsigned char **)((char *)state + 0x18);
            if (*(unsigned short *)(rec + 0x38) == 0) {
                state[6] = (unsigned short)((*(unsigned short *)(rec + 0x4A) + 3) / 4);
                if (state[6] < 10u)
                    state[6] = 10;
            } else {
                state[6] = *(unsigned short *)(rec + 0x4A);
            }
        }
        *(unsigned short *)(*(unsigned char **)((char *)state + 0x1C) + 4) = 0;
        /* fall through */
    case 0x11:
        note = fn_02395334((unsigned short *)(*(unsigned char **)((char *)state + 0x18) + 0x3A + state[3]));
        if (note == 0) {
            *state = 0x15;
            fail = 1;
            break;
        }
        {
            unsigned short *step;

            step = state + 3;
            *step = (unsigned short)(*step + 1);
        }
        state[5] = 0;
        if (fn_023A43D8(0) != 0) {
            *(unsigned short *)(*(unsigned char **)((char *)state + 0x1C) + 4) = 14;
            *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x300 + 0xBC) = 0x15;
            fail = 1;
            break;
        }
        if (*state == 0x10) {
            fn_023970C8(note, 0);
            fn_02395DA8();
        } else {
            fn_023970C8(note, 1);
        }
        *state = 0x12;
        /* fall through */
    case 0x12:
    case 0x13:
        *state = 0x13;
        {
            unsigned char *rec;

            rec = *(unsigned char **)((char *)state + 0x18);
            if (*(unsigned short *)(rec + 0x38) == 0) {
                unsigned short *created;

                created = fn_0239EB98((unsigned short *)(rec + 0x10));
                if (created == 0) {
                    *(unsigned short *)(*(unsigned char **)((char *)state + 0x1C) + 4) = 8;
                    *state = 0x15;
                    fail = 1;
                    break;
                }
                fn_0239F778(created);
            }
        }
        fn_0239554C(state[6], (OSAlarmHandler)MLME_ScanTimeOut);
        break;
    case 0x15:
        *state = (unsigned short)fail;
        fn_02395CB8();
        {
            unsigned char *base;

            base = *(unsigned char **)0x0380FFF4;
            *(unsigned short *)(base + 0x300 + 0x14) = *(unsigned short *)(base + 0x200 + 0xF2);
        }
        fn_0239B7E8();
        break;
    case 0x14:
    default:
        break;
    }
    if (fail != 0)
        fn_0238477C(2, 0);
}

void MLME_ScanTimeOut(void) {
    unsigned short *state;
    unsigned short *elapsed;

    state = (unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x3BC);
    elapsed = state + 5;
    *elapsed = (unsigned short)(*elapsed + state[6]);
    if (state[5] >= *(unsigned short *)(*(unsigned char **)((char *)state + 0x18) + 0x4A)) {
        if (state[3] < 0x10)
            *state = 0x11;
        else
            *state = 0x15;
    }
    fn_0238477C(2, 0);
}



void MLME_JoinTask(void) {
    unsigned short *state;
    unsigned short status;

    state = (unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x3BC);
    status = *state;
    switch (status) {
    case 0x20:
        goto hit20;
    case 0x21:
        goto done;
    case 0x25:
        goto hit25;
    default:
        goto done;
    }
hit20:
    fn_02395DA8();
    state[2] = 0;
    state[3] = 0;
    *state = 0x21;
    fn_0239554C(*(unsigned short *)(*(unsigned char **)((char *)state + 0x18) + 0x10), (OSAlarmHandler)MLME_JoinTimeOut);
    goto done;
hit25:
    *(unsigned short *)(*(unsigned char **)((char *)state + 0x1C) + 4) = state[2];
    *(unsigned short *)(*(unsigned char **)((char *)state + 0x1C) + 6) = state[3];
    if (state[2] != 0)
        fn_02395CB8();
    *state = 0;
    fn_0239B7E8();
done:
    ;
}

void MLME_JoinTimeOut(void) {
    unsigned char *base = *(unsigned char **)0x0380FFF4;
    *(unsigned short *)(base + 0x3C0) = 7;
    *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x3BC) = 0x25;
    fn_0238477C(2, 1);
}

void MLME_AuthTask(void) {
    unsigned short *state;
    unsigned short status;

    state = (unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x3BC);
    status = *state;
    switch (status) {
    case 0x30:
        goto hit30;
    case 0x31:
        goto done;
    case 0x35:
        goto hit35;
    default:
        goto done;
    }
hit30: {
        unsigned short *node;

        node = fn_0239E9C0((unsigned short *)(*(unsigned char **)((char *)state + 0x18) + 0x10), 0);
        if (node == 0) {
            *(unsigned short *)(*(unsigned char **)((char *)state + 0x1C) + 4) = 8;
            *state = 0x35;
            fn_0238477C(2, 2);
        } else {
            node[22] = *(unsigned short *)(*(unsigned char **)((char *)state + 0x18) + 0x16);
            node[23] = 1;
            node[24] = 0;
            *state = 0x31;
            fn_0239F778(node);
            fn_0239554C(*(unsigned short *)(*(unsigned char **)((char *)state + 0x18) + 0x18), (OSAlarmHandler)MLME_AuthTimeOut);
        }
        goto done;
    }
hit35:
    fn_0239FA98(1);
    fn_0239FB20(1);
    fn_0239F7F8(1, 0);
    *state = 0;
    fn_0239B7E8();
done:
    ;
}

void MLME_AuthTimeOut(void) {
    unsigned char *base = *(unsigned char **)0x0380FFF4;
    *(unsigned short *)(*(int *)(base + 0x3D8) + 4) = 7;
    *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x3BC) = 0x35;
    fn_0238477C(2, 2);
}

void MLME_AssTask(void) {
    unsigned short *state;
    unsigned short status;

    state = (unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x3BC);
    status = *state;
    switch (status) {
    case 0x50:
        goto hit50;
    case 0x51:
        goto done;
    case 0x53:
        goto hit53;
    default:
        goto done;
    }
hit50: {
        unsigned short *node;

        node = fn_0239EF88((unsigned short *)(*(unsigned char **)((char *)state + 0x18) + 0x10));
        if (node == 0) {
            *(unsigned short *)(*(unsigned char **)((char *)state + 0x1C) + 4) = 8;
            *state = 0x53;
            fn_0238477C(2, 3);
        } else {
            *state = 0x51;
            fn_0239F778(node);
            fn_0239554C(*(unsigned short *)(*(unsigned char **)((char *)state + 0x18) + 0x18), (OSAlarmHandler)MLME_AssTimeOut);
        }
        goto done;
    }
hit53:
    fn_0239FA98(1);
    fn_0239FB20(1);
    fn_0239F7F8(1, 0);
    *state = 0;
    fn_0239B7E8();
done:
    ;
}

void MLME_AssTimeOut(void) {
    unsigned char *base = *(unsigned char **)0x0380FFF4;
    *(unsigned short *)(*(int *)(base + 0x3D8) + 4) = 7;
    *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x3BC) = 0x53;
    fn_0238477C(2, 3);
}

void MLME_ReAssTask(void) {
}

void MLME_MeasChannelTask(void) {
    unsigned short *st;
    int *g;
    int ret;
    unsigned short idx;
    int *obj;
    unsigned int n;
    unsigned int d;
    unsigned int q;
    unsigned int i;

    st = (unsigned short *)((char *)*(int **)0x0380FFF4 + 0x3BC);
    switch (*st) {
    case 0x80:
        *(unsigned short *)((char *)st + 0x14) = 0;
        *(unsigned short *)((char *)st + 0xE) = (unsigned short)fn_02395C74(0x13);
        *(unsigned short *)((char *)st + 0x10) = (unsigned short)fn_02395C74(0x35);
        obj = *(int **)((char *)st + 0x18);
        fn_02397738(*(unsigned short *)((char *)obj + 0x12),
                    *(unsigned short *)((char *)obj + 0x14));
        g = *(int **)0x0380FFF4;
        *(unsigned short *)((char *)g + 0x314) = 4;
        *(unsigned short *)((char *)st + 0x16) = 0;
    case 0x81:
        {
            int **pp = (int **)0x0380FFF4;
            *(int *)((char *)*pp + 0x3C0) = 0;
            *(int *)((char *)*pp + 0x3C4) = 0;
        }
        obj = *(int **)((char *)st + 0x18);
        ret = fn_02395334((char *)obj + 0x18 + *(unsigned short *)((char *)st + 0x14));
        if (ret == 0)
            goto fail84;
        idx = *(unsigned short *)((char *)st + 0x14);
        if (idx >= 0x10) {
        fail84:
            *st = 0x84;
            break;
        }
        if (fn_023A43D8(0) != 0) {
            *(unsigned short *)((char *)st + 0x16) = 0xE;
            g = *(int **)0x0380FFF4;
            *(unsigned short *)((char *)g + 0x3BC) = 0x84;
            break;
        }
        if (*st == 0x80) {
            fn_023970C8((unsigned short)ret, 0);
            fn_02395DA8();
            *(unsigned short *)((char *)st + 0xC) = *(unsigned short *)0x04808040;
            fn_02396EE8(0x8000);
        } else {
            fn_023970C8((unsigned short)ret, 0);
        }
        *st = 0x82;
        obj = *(int **)((char *)st + 0x18);
        fn_0239554C(*(unsigned short *)((char *)obj + 0x16), (OSAlarmHandler)MLME_MeasChanTimeOut);
    case 0x82:
        {
            int *counter = (int *)((char *)st + 4);
            *counter += 1;
        }
        if (*(unsigned short *)0x0480819C & 1) {
            int *step = (int *)((char *)st + 8);
            *step += 100;
        }
        break;
    case 0x83:
        obj = *(int **)((char *)st + 0x18);
        ret = fn_02395334((char *)obj + 0x18 + *(unsigned short *)((char *)st + 0x14));
        n = *(unsigned int *)((char *)st + 4);
        if (n != 0) {
            d = *(unsigned int *)((char *)st + 8);
            if (d != 0) {
                q = (unsigned int)fn_0238D7A0((int)d, (int)n) + 1;
                if (q > 100)
                    q = 100;
            } else {
                q = 0;
            }
            obj = *(int **)((char *)st + 0x1C);
            idx = *(unsigned short *)((char *)st + 0x14);
            *(unsigned short *)((char *)obj + idx * 2 + 8) =
                (unsigned short)(ret | (q << 8));
        } else {
            obj = *(int **)((char *)st + 0x1C);
            idx = *(unsigned short *)((char *)st + 0x14);
            *(unsigned short *)((char *)obj + idx * 2 + 8) = (unsigned short)ret;
        }
        {
            unsigned short *hp = (unsigned short *)((char *)st + 0x14);
            *hp = (unsigned short)(*hp + 1);
        }
        *st = 0x81;
        break;
    case 0x84:
        fn_02395CB8();
        g = *(int **)0x0380FFF4;
        *(unsigned short *)((char *)g + 0x314) =
            *(unsigned short *)((char *)g + 0x2F2);
        fn_02395BE0(0x13, *(unsigned short *)((char *)st + 0xE));
        fn_02395BE0(0x35, *(unsigned short *)((char *)st + 0x10));
        fn_02396EE8(*(unsigned short *)((char *)st + 0xC));
        obj = *(int **)((char *)st + 0x1C);
        *(unsigned short *)((char *)obj + 4) = *(unsigned short *)((char *)st + 0x16);
        *st = 0;
        for (i = *(unsigned short *)((char *)st + 0x14); i < 0x10; i++) {
            obj = *(int **)((char *)st + 0x1C);
            *(unsigned short *)((char *)obj + i * 2 + 8) = 0;
        }
        fn_0239B7E8();
        break;
    default:
        break;
    }
    if (*st != 0)
        fn_0238477C(2, 5);
}

void MLME_MeasChanTimeOut(void) {
    *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x3BC) = 0x83;
    fn_0238477C(2, 5);
}

#pragma dont_inline reset
