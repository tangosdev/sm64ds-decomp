/* storage 0x023A4484 (runtime 0x027D63FC): WMSP request dispatch table, 39
 * entries indexed by u16 command id in wmsp_request.c (id < 0x27).
 * RELOCATION-BEARING: entries are genuine function references, generalized to
 * void * here because the command signatures differ by request. */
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

static void *const WMSP_RequestFuncTable[39] = {
    (void *)fn_02390518,
    (void *)fn_02390604,
    (void *)fn_0239081C,
    (void *)fn_02393F40,
    (void *)WMSP_Disable,
    (void *)fn_0239425C,
    (void *)WMSP_PowerOff,
    (void *)fn_023908FC,
    (void *)fn_023909F8,
    (void *)fn_02390C64,
    (void *)fn_02390DD8,
    (void *)fn_0239112C,
    (void *)fn_02391200,
    (void *)fn_023919A8,
    (void *)fn_02391A00,
    (void *)fn_02391BB8,
    (void *)fn_02391C98,
    (void *)fn_02391D0C,
    (void *)fn_02391D90,
    (void *)fn_02391E94,
    (void *)WMSP_SetWEPKey,
    (void *)fn_0238F9B8,
    (void *)fn_0238F9B8,
    (void *)fn_0238F9B8,
    (void *)WMSP_SetGameInfo,
    (void *)fn_02392094,
    (void *)fn_02392134,
    (void *)fn_0239222C,
    (void *)fn_02392CF0,
    (void *)fn_023922E4,
    (void *)fn_0239239C,
    (void *)fn_02392568,
    (void *)fn_023925F8,
    (void *)WMSP_SetEntry,
    (void *)WMSP_AutoDeAuth,
    (void *)WMSP_SetMPParameter,
    (void *)WMSP_AutoDisconnect,
    (void *)fn_02392CB4,
    (void *)fn_02392C80
};
