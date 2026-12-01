/* storage 0x023A4944: genuine WlibCmdTbl_MLME[11]; exact small-build 11-entry table; ReAss/DisAss reserved.
 * RELOCATION-BEARING; pCmdFunc is generalized to void * because the command
 * handler signatures differ by family. */
typedef unsigned short u16;
typedef struct {
    u16 RequestMinLength;
    u16 ConfirmMinLength;
    void *pCmdFunc;
} WLLIB_CMD_TBL;

extern void CMD_ReservedReqCmd(void);
extern void MLME_AssReqCmd(void);
extern void MLME_AuthReqCmd(void);
extern void MLME_DeAuthReqCmd(void);
extern void MLME_JoinReqCmd(void);
extern void MLME_MeasChanReqCmd(void);
extern void MLME_PwrMgtReqCmd(void);
extern void MLME_ResetReqCmd(void);
extern void MLME_ScanReqCmd(void);
extern void MLME_StartReqCmd(void);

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
