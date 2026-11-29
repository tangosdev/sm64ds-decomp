#pragma force_active on
#pragma dont_inline on

#include "src/clean_paramcmd_internal.h"

/* Cross-TU wireless entry points; the fn_* names are the currently enrolled
 * link symbols for the WlNic rows. */
#define WSetMacAdrs1 fn_023969D8
extern void WSetMacAdrs1(u16 *dst, const u16 *src);

/* Source order follows wl_paramget_cmd.c; mwccarm emits the remaining live
 * functions in reverse order in this build. */
int PARAMGET_MacAdrsReqCmd(WlParamReq *req, WlParamCfm *cfm) {
    cfm->header.length = 4;
    WSetMacAdrs1(cfm->param, wlWork->param.macAddress);
    return 0;
}

int PARAMGET_EnableChannelReqCmd(WlParamReq *req, WlParamCfm *cfm) {
    cfm->header.length = 3;
    cfm->param[0] = wlWork->param.enableChannel;
    cfm->param[1] = wlWork->bss.channel;
    return 0;
}

int PARAMGET_ModeReqCmd(WlParamReq *req, WlParamCfm *cfm) {
    cfm->header.length = 2;
    cfm->param[0] = wlWork->param.mode;
    return 0;
}

int PARAMGET_WepModeReqCmd(WlParamReq *req, WlParamCfm *cfm) {
    cfm->header.length = 2;
    cfm->param[0] = wlWork->param.wepMode;
    return 0;
}

#pragma dont_inline reset
