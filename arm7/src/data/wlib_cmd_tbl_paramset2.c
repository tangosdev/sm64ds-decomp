/* storage 0x023A48C4: genuine WlibCmdTbl_PARAMSET2[6]; indices 0..4 reserved, index 5 PARAMSET_GameInfoReqCmd.
 * RELOCATION-BEARING; pCmdFunc is generalized to void * because the command
 * handler signatures differ by family. */
typedef unsigned short u16;
typedef struct {
    u16 RequestMinLength;
    u16 ConfirmMinLength;
    void *pCmdFunc;
} WLLIB_CMD_TBL;

extern void CMD_ReservedReqCmd(void);
extern void PARAMSET_GameInfoReqCmd(void);

static const WLLIB_CMD_TBL WlibCmdTbl_PARAMSET2[6] = {
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)CMD_ReservedReqCmd },
    { 0x00, 0x01, (void *)PARAMSET_GameInfoReqCmd }
};
