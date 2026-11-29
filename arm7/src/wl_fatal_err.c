/* Wireless fatal-error reporting (wl_fatal_err.c). */

#define SetFatalErr fn_02394FC4
#define SendFatalErrMsgTask fn_02394F24
#define OS_DisableIrqMask fn_02380884
#define OS_EnableIrqMask fn_023808C0
#define AddTask fn_0239477C
#define AllocateHeapBuf fn_02394E7C
#define SendMessageToWmDirect fn_0239AE84

extern char *unk_380FFF4;
extern int OS_DisableIrqMask(int key);
extern void OS_EnableIrqMask(int token);
extern void AddTask(int priority, int task);
extern void *AllocateHeapBuf(void *list, int n);
extern void SendMessageToWmDirect(void *list, void *node);

void SendFatalErrMsgTask(void);

void SetFatalErr(int bit) {
    int token;
    unsigned short *flag;

    token = OS_DisableIrqMask(0x1000000);
    flag = (unsigned short *)(unk_380FFF4 + 0x3AC);
    *flag = (unsigned short)(*flag | bit);
    OS_EnableIrqMask(token);
    AddTask(2, 0x15);
}

#pragma scheduling off
#pragma opt_propagation off

void SendFatalErrMsgTask(void) {
    char *base = unk_380FFF4;
    void *node;
    int token;
    unsigned short flag;

    if (*(unsigned short *)(base + 0x300 + 0xAC) == 0)
        return;
    node = AllocateHeapBuf(base + 0x14C, 0x12);
    if (node == 0) {
        SetFatalErr(1);
        return;
    }
    ((unsigned short *)node)[6] = 0x186;
    ((unsigned short *)node)[7] = 1;
    token = OS_DisableIrqMask(0x1000000);
    {
        char **pp;
        int zero;

        pp = &unk_380FFF4;
        flag = *(unsigned short *)(*pp + 0x300 + 0xAC);
        ((unsigned short *)node)[8] = flag;
        zero = 0;
        *(unsigned short *)(*pp + 0x300 + 0xAC) = (unsigned short)zero;
    }
    OS_EnableIrqMask(token);
    SendMessageToWmDirect(unk_380FFF4 + 0x14C, node);
}
