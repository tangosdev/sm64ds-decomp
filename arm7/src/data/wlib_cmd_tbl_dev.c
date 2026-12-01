/* storage 0x023A48F4: genuine WlibCmdTbl_DEV[10]; retail small-build form; the newer leak's final DEV_TestRxReqCmd entry is absent.
 * RELOCATION-BEARING; pCmdFunc is generalized to void * because the command
 * handler signatures differ by family. */
typedef unsigned short u16;
typedef struct {
    u16 RequestMinLength;
    u16 ConfirmMinLength;
    void *pCmdFunc;
} WLLIB_CMD_TBL;

extern void CMD_ReservedReqCmd(void);
extern void DEV_Class1ReqCmd(void);
extern void DEV_ClearWlInfoReqCmd(void);
extern void DEV_GetStateReqCmd(void);
extern void DEV_GetVerInfoReqCmd(void);
extern void DEV_GetWlInfoReqCmd(void);
extern void DEV_IdleReqCmd(void);
extern void DEV_RebootReqCmd(void);
extern void DEV_ShutdownReqCmd(void);
extern void DEV_TestSignalReqCmd(void);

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
