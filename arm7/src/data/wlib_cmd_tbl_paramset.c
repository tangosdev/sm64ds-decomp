/* storage 0x023A4A4C: genuine WlibCmdTbl_PARAMSET[22]; real entries All, Mode, LifeTime, MaxConn, BcnSendRecvInd; rest reserved; retail omits the leak's trailing NullKey row.
 * RELOCATION-BEARING; pCmdFunc is generalized to void * because the command
 * handler signatures differ by family. */
typedef unsigned short u16;
typedef struct {
    u16 RequestMinLength;
    u16 ConfirmMinLength;
    void *pCmdFunc;
} WLLIB_CMD_TBL;

extern void CMD_ReservedReqCmd(void);
extern void PARAMSET_AllReqCmd(void);
extern void PARAMSET_BcnSendRecvIndReqCmd(void);
extern void PARAMSET_LifeTimeReqCmd(void);
extern void PARAMSET_MaxConnReqCmd(void);
extern void PARAMSET_ModeReqCmd(void);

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
