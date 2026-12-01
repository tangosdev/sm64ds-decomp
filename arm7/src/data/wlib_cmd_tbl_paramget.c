/* storage 0x023A499C: genuine WlibCmdTbl_PARAMGET[22]; real entries MacAdrs, EnableChannel, Mode, WepMode; most others reserved; retail omits the leak's trailing NullKey row.
 * RELOCATION-BEARING; pCmdFunc is generalized to void * because the command
 * handler signatures differ by family. */
typedef unsigned short u16;
typedef struct {
    u16 RequestMinLength;
    u16 ConfirmMinLength;
    void *pCmdFunc;
} WLLIB_CMD_TBL;

extern void CMD_ReservedReqCmd(void);
extern void PARAMGET_EnableChannelReqCmd(void);
extern void PARAMGET_MacAdrsReqCmd(void);
extern void PARAMGET_ModeReqCmd(void);
extern void PARAMGET_WepModeReqCmd(void);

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
