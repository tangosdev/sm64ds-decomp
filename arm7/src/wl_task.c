/* ARM7 wireless driver task manager (TaskMan.c).
 *
 * Genuine-C reconstruction.  The task table lives in the WL work
 * struct: four priority deques (heads at +0x00, tails at +0x08), the priority
 * scan cursor +0x10, the currently-scanning priority +0x12, the running task
 * +0x14 and 22 eight-byte task entries at +0x90 (next id +0, queued flag +2,
 * function pointer +4).  The function table itself is the pTaskFunc array at
 * 0x027D6498, still extern here because its entries point all over the driver.
 */


/* Cross-TU destinations still enrolled under storage names. */
#define NewHeapBuf fn_02394D08

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef volatile unsigned short vu16;

extern int OS_ReceiveMessage(void *queue, void **msg, u32 block);
extern void OS_SendMessage(void *queue, void *msg, u32 block);
extern u32 OS_DisableIrqMask(u32 mask);
extern void OS_EnableIrqMask(u32 mask);
extern void NewHeapBuf(void *man, void *buf);
extern void DefragTask(void);
extern void DefragTimerTask(void);
extern void LowestIdleTask(void);
extern void MLME_AssTask(void);
extern void MLME_AuthTask(void);
extern void MLME_BeaconLostTask(void);
extern void MLME_JoinTask(void);
extern void MLME_MeasChannelTask(void);
extern void MLME_ReAssTask(void);
extern void MLME_ScanTask(void);
extern void RequestCmdTask(void);
extern void RxDataFrameTask(void);
extern void RxManCtrlTask(void);
extern void SendFatalErrMsgTask(void);
extern void SendMessageToWmTask(void);
extern void UpdateApListTask(void);
extern void fn_02399A44(void);
extern void fn_02399B30(void);
extern void fn_02399C24(void);
extern void fn_0239A00C(void);
extern void fn_0239A230(void);
extern void fn_0239A4FC(void);

void (*const pTaskFunc[22])(void) = {
    MLME_ScanTask,
    MLME_JoinTask,
    MLME_AuthTask,
    MLME_AssTask,
    MLME_ReAssTask,
    MLME_MeasChannelTask,
    RxDataFrameTask,
    RxManCtrlTask,
    fn_0239A230,
    DefragTask,
    fn_0239A4FC,
    RequestCmdTask,
    LowestIdleTask,
    MLME_BeaconLostTask,
    fn_0239A00C,
    fn_02399C24,
    fn_02399B30,
    DefragTimerTask,
    UpdateApListTask,
    SendMessageToWmTask,
    fn_02399A44,
    SendFatalErrMsgTask
};


#define TASK_NONE 0xFFFF
#define TASK_IRQ_MASK 0x1000010

typedef struct WlTaskEntry {
    vu16 next;
    vu16 queued;
    void (*func)(void);
} WlTaskEntry;

/* Only the head of the driver work struct the task manager owns.  The heap
 * request-command bucket is at +0x1C4 and the receive queue pointer at
 * +0x2CC, both past the task table. */
typedef struct WlTaskWork {
    vu16 head[4];
    vu16 tail[4];
    vu16 priority;
    vu16 selected;
    vu16 current;
    u16 pad_16;
    u8 pad_18[0x90 - 0x18];
    WlTaskEntry task[22];
    u8 pad_140[0x1C4 - 0x140];
    u8 requestCmd[0xC];
    u8 pad_1d0[0x2CC - 0x1D0];
    void *recvQueue;
} WlTaskWork;

#define wlWork (*(WlTaskWork **)0x0380FFF4)

void ExecuteMessage(void **pMsg);
void LowestIdleTask(void);
u16 DeleteTask(u32 priority);
void AddTask(int priority, u32 taskId);
void MainTaskRoutine(void *arg);
void InitializeTask(void);

void InitializeTask(void) {
    WlTaskWork *w = wlWork;
    u32 i;

    w->priority = 0;
    w->selected = 0;
    for (i = 0; i < 4; i++) {
        w->tail[i] = TASK_NONE;
        w->head[i] = w->tail[i];
    }
    for (i = 0; i < 22; i++) {
        w->task[i].next = TASK_NONE;
        w->task[i].queued = 0;
        w->task[i].func = pTaskFunc[i];
    }
    AddTask(3, 12);
}

void MainTaskRoutine(void *arg) {
    WlTaskWork *w = wlWork;
    void *msg;
    u32 mask = TASK_IRQ_MASK;
    u16 none = TASK_NONE;

    w->priority = 0;
    w->current = 0;
    while (1) {
        if (OS_ReceiveMessage(wlWork->recvQueue, &msg, 0))
            ExecuteMessage(&msg);
        {
            u32 irq = OS_DisableIrqMask(mask);
            w->selected = w->priority;
            if (w->head[w->selected] == none) {
                w->priority += 1;
                OS_EnableIrqMask(irq);
                continue;
            }
            OS_EnableIrqMask(irq);
        }
        w->current = DeleteTask(w->selected);
        w->task[w->current].func();
        w->current = none;
    }
}

void AddTask(int priority, u32 taskId) {
    WlTaskWork *w = wlWork;
    WlTaskEntry *task = w->task;
    u32 irq = OS_DisableIrqMask(TASK_IRQ_MASK);

    if (task[taskId].queued == 0) {
        u16 tail;
        task[taskId].queued = 1;
        task[taskId].next = TASK_NONE;
        tail = w->tail[priority];
        if (tail == TASK_NONE)
            w->head[priority] = (u16)taskId;
        else
            w->task[tail].next = (u16)taskId;
        w->tail[priority] = (u16)taskId;
        if (priority < w->priority)
            w->priority = (u16)priority;
    }
    OS_EnableIrqMask(irq);
    if (priority != 3 && w->selected == 3)
        OS_SendMessage(wlWork->recvQueue, 0, 0);
}

u16 DeleteTask(u32 priority) {
    WlTaskWork *w = wlWork;
    u32 irq;
    u16 taskId;

    WlTaskEntry *task;
    irq = OS_DisableIrqMask(TASK_IRQ_MASK);
    taskId = w->head[priority];
    if (taskId != TASK_NONE) {
        u16 next;
        task = w->task;
        task[taskId].queued = 0;
        next = task[taskId].next;
        if (next == TASK_NONE) {
            w->head[priority] = TASK_NONE;
            w->tail[priority] = TASK_NONE;
        } else {
            w->head[priority] = next;
            task[taskId].next = TASK_NONE;
        }
    }
    OS_EnableIrqMask(irq);
    return taskId;
}

void LowestIdleTask(void) {
    void *msg;

    OS_ReceiveMessage(wlWork->recvQueue, &msg, 1);
    ExecuteMessage(&msg);
    AddTask(3, 12);
}

void ExecuteMessage(void **pMsg) {
    if (*pMsg) {
        NewHeapBuf(wlWork->requestCmd, *pMsg);
        AddTask(2, 11);
    }
}
