/* storage 0x023A489C: genuine WlibCmdTbl_MA[5]; genuine MA command table.
 * RELOCATION-BEARING; pCmdFunc is generalized to void * because the command
 * handler signatures differ by family. */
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

static const WLLIB_CMD_TBL WlibCmdTbl_MA[5] = {
    { 0x18, 0x02, (void *)fn_0239DDBC },
    { 0x04, 0x01, (void *)fn_0239DC24 },
    { 0x0A, 0x01, (void *)fn_0239D720 },
    { 0x0C, 0x01, (void *)fn_0239D6BC },
    { 0x01, 0x01, (void *)fn_0239D670 }
};
