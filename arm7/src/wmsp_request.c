/* storage 0x0238F9BC runtime 0x027C1934 size 0x80 main. Command dispatcher:
 * blocking read on the +0x15C queue, u16 id bounds check, dispatch through
 * the 0x27-entry table at 0x027D63FC. 0238FA28 is this function's post-call
 * loop tail, not a separate function. */

extern int *fn_0238E688(void);
extern int OS_ReceiveMessage(int *obj, int *out, int flags);
extern void WMSP_AutoDeAuth(void);
extern void WMSP_AutoDisconnect(void);
extern void WMSP_Disable(void);
extern void WMSP_PowerOff(void);
extern void WMSP_SetEntry(void);
extern void WMSP_SetGameInfo(void);
extern void WMSP_SetMPParameter(void);
extern void WMSP_SetWEPKey(void);
extern void fn_0238F9B8(void);
extern void fn_02390518(void);
extern void fn_02390604(void);
extern void fn_0239081C(void);
extern void fn_023908FC(void);
extern void fn_023909F8(void);
extern void fn_02390C64(void);
extern void fn_02390DD8(void);
extern void fn_0239112C(void);
extern void fn_02391200(void);
extern void fn_023919A8(void);
extern void fn_02391A00(void);
extern void fn_02391BB8(void);
extern void fn_02391C98(void);
extern void fn_02391D0C(void);
extern void fn_02391D90(void);
extern void fn_02391E94(void);
extern void fn_02392094(void);
extern void fn_02392134(void);
extern void fn_0239222C(void);
extern void fn_023922E4(void);
extern void fn_0239239C(void);
extern void fn_02392568(void);
extern void fn_023925F8(void);
extern void fn_02392C80(void);
extern void fn_02392CB4(void);
extern void fn_02392CF0(void);
extern void fn_02393F40(void);
extern void fn_0239425C(void);

static void (*const WMSP_RequestFuncTable[39])(unsigned int) = {
    (void (*)(unsigned int))fn_02390518,
    (void (*)(unsigned int))fn_02390604,
    (void (*)(unsigned int))fn_0239081C,
    (void (*)(unsigned int))fn_02393F40,
    (void (*)(unsigned int))WMSP_Disable,
    (void (*)(unsigned int))fn_0239425C,
    (void (*)(unsigned int))WMSP_PowerOff,
    (void (*)(unsigned int))fn_023908FC,
    (void (*)(unsigned int))fn_023909F8,
    (void (*)(unsigned int))fn_02390C64,
    (void (*)(unsigned int))fn_02390DD8,
    (void (*)(unsigned int))fn_0239112C,
    (void (*)(unsigned int))fn_02391200,
    (void (*)(unsigned int))fn_023919A8,
    (void (*)(unsigned int))fn_02391A00,
    (void (*)(unsigned int))fn_02391BB8,
    (void (*)(unsigned int))fn_02391C98,
    (void (*)(unsigned int))fn_02391D0C,
    (void (*)(unsigned int))fn_02391D90,
    (void (*)(unsigned int))fn_02391E94,
    (void (*)(unsigned int))WMSP_SetWEPKey,
    (void (*)(unsigned int))fn_0238F9B8,
    (void (*)(unsigned int))fn_0238F9B8,
    (void (*)(unsigned int))fn_0238F9B8,
    (void (*)(unsigned int))WMSP_SetGameInfo,
    (void (*)(unsigned int))fn_02392094,
    (void (*)(unsigned int))fn_02392134,
    (void (*)(unsigned int))fn_0239222C,
    (void (*)(unsigned int))fn_02392CF0,
    (void (*)(unsigned int))fn_023922E4,
    (void (*)(unsigned int))fn_0239239C,
    (void (*)(unsigned int))fn_02392568,
    (void (*)(unsigned int))fn_023925F8,
    (void (*)(unsigned int))WMSP_SetEntry,
    (void (*)(unsigned int))WMSP_AutoDeAuth,
    (void (*)(unsigned int))WMSP_SetMPParameter,
    (void (*)(unsigned int))WMSP_AutoDisconnect,
    (void (*)(unsigned int))fn_02392CB4,
    (void (*)(unsigned int))fn_02392C80
};


struct W { char pad0[0x15C]; int queue; char pad1[0x14B0]; unsigned char **reply; };

void fn_0238F9BC(void) {
    unsigned int msg;
    struct W *w;
    unsigned int id;
    unsigned char *v2;

    w = (struct W *)fn_0238E688();
    for (;;) {
        OS_ReceiveMessage(&w->queue, (int *)&msg, 1);
        id = *(unsigned short *)msg;
        if (id >= 0x27)
            continue;
        v2 = *w->reply;
        *(unsigned int *)(v2 + 4) = 1;
        v2 = *w->reply;
        *(unsigned short *)(v2 + 2) = (unsigned short)id;
        WMSP_RequestFuncTable[id](msg);
        v2 = *w->reply;
        *(unsigned int *)(v2 + 4) = 0;
    }
}
