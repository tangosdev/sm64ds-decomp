/* storage 0x023A4520 (runtime 0x027D6498): genuine pTaskFunc[22], TaskMan task
 * function table in registration order through SendFatalErrMsgTask; the newer
 * leak's final TerminateWlTask/ReleaseWlTask are absent in this vintage.
 * Consumer: wl_task.c.  RELOCATION-BEARING. */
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
