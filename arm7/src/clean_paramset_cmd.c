#pragma force_active on
#pragma dont_inline on

#include "src/clean_paramcmd_internal.h"

/* Cross-TU wireless entry points; the fn_* names are the currently enrolled
 * link symbols for the WlNic rows and compiler runtime. */
#define _S32DivF fn_0238D594
#define WSetFrameLifeTime fn_02396D44
#define WSetGameInfo fn_02396BAC
#define WSetBeaconSendRecvIndicate fn_023976A4
#define WSetMode fn_02397CCC
#define WSetRate fn_02397C90
#define WSetWepMode fn_02397BB0
#define WSetWepKeyId fn_02397B8C
#define WSetWepKey fn_02397B28
#define WSetBeaconType fn_02397AEC
#define WSetBcSsidResponse fn_02397AB0
#define WSetBeaconLostThreshold fn_02397A78
#define WSetActiveZoneTime fn_023979B0
#define WSetSsidMask fn_02397980
#define WSetPreambleType fn_023978A4
#define WSetAuthAlgo fn_02397880
#define WSetEnableChannel fn_02397D60
#define WSetRetryLimit fn_02397DA4
#define WSetMacAdrs fn_02397DD8

extern int _S32DivF(int dividend, int divisor);
extern int WSetFrameLifeTime(u32 lifeTimePerBeacon);
extern int WSetGameInfo(u32 length, const u8 *data);
extern int WSetBeaconSendRecvIndicate(u32 enable);
extern int WSetMode(u16 mode);
extern int WSetRate(u32 rate);
extern int WSetWepMode(u32 mode);
extern int WSetWepKeyId(u32 id);
extern int WSetWepKey(const u8 *keys);
extern int WSetBeaconType(u32 type);
extern int WSetBcSsidResponse(u32 enable);
extern int WSetBeaconLostThreshold(u32 threshold);
extern int WSetActiveZoneTime(u16 time, u32 write);
extern int WSetSsidMask(const u16 *mask);
extern int WSetPreambleType(u32 type);
extern int WSetAuthAlgo(u32 algo);
extern int WSetEnableChannel(u32 channels);
extern int WSetRetryLimit(u16 limit);
extern int WSetMacAdrs(const u16 *addr);

/* Source order follows wl_paramset_cmd.c; mwccarm emits the remaining live
 * functions in reverse order in this build. */
int PARAMSET_AllReqCmd(WlParamSetAllReq *req, WlCmdCfm *cfm) {
    int result = 1;

    cfm->length = 1;
    if (wlWork->bss.state == STA_IDLE) {
        int v = WSetMacAdrs(req->macAdrs);
        v |= WSetRetryLimit(req->retryLimit);
        v |= WSetEnableChannel(req->enableChannel);
        v |= WSetMode(req->mode);
        v |= WSetRate(req->rate);
        v |= WSetWepMode(req->wepMode);
        v |= WSetWepKeyId(req->wepKeyId);
        v |= WSetWepKey(req->wepKey);
        v |= WSetBeaconType(req->beaconType);
        v |= WSetBcSsidResponse(req->bcSsidResponse);
        v |= WSetBeaconLostThreshold(req->beaconLostThreshold);
        v |= WSetActiveZoneTime(req->activeZoneTime, 0);
        v |= WSetSsidMask(req->ssidMask);
        v |= WSetPreambleType(req->preambleType);
        return v | WSetAuthAlgo(req->authAlgo);
    }
    return result;
}

u32 PARAMSET_ModeReqCmd(WlParamReq *req, WlCmdCfm *cfm) {
    u32 state;

    cfm->length = 1;
    state = wlWorkPlain->bss.state;
    if (state > STA_CLASS1)
        return 1;
    if (state == STA_CLASS1) {
        u16 flags = wlWorkPlain->bss.flags.raw;
        if (((u32)(flags << 29)) >> 31)
            return 1;
    }
    return WSetMode(req->param[0]);
}

u32 PARAMSET_LifeTimeReqCmd(WlParamReq *req, WlCmdCfm *cfm) {
    WlStation *table = wlWork->param.camTable;
    u32 i;
    u32 index;

    cfm->length = 1;
    index = req->param[0];
    if (index >= wlWork->param.maxSta && index != 0xFFFF)
        return PARAM_RANGE;
    if (req->param[2] > 0x3F && req->param[2] != 0xFFFF)
        return PARAM_RANGE;
    if (index == 0xFFFF) {
        for (i = 1; i < wlWork->param.maxSta; i++) {
            WlStation *sta = &table[i];
            sta->lifeTime = req->param[1];
            if (sta->timer)
                sta->timer = req->param[1];
        }
    } else if (index != 0) {
        u16 *timers = &table->timer;
        table[index].lifeTime = req->param[1];
        if (*(u16 *)((u8 *)timers + req->param[0] * sizeof(WlStation)))
            *(u16 *)((u8 *)timers + req->param[0] * sizeof(WlStation)) = req->param[1];
    }
    if (req->param[2])
        WSetFrameLifeTime(req->param[2]);
    return 0;
}

u32 PARAMSET_MaxConnReqCmd(WlParamReq *req, WlCmdCfm *cfm) {
    WlWork *w;

    cfm->length = 1;
    w = wlWork;
    if (w->bss.state > STA_CLASS1)
        return 1;
    req->param[0]++;
    w = wlWork;
    if (req->param[0] > w->param.camTableSize)
        return PARAM_RANGE;
    w->param.maxSta = req->param[0];
    return 0;
}

u32 PARAMSET_BcnSendRecvIndReqCmd(WlParamReq *req, WlCmdCfm *cfm) {
    u32 result = 1;
    u16 state;

    cfm->length = 1;
    state = wlWork->bss.state;
    if (state >= STA_IDLE)
        result = WSetBeaconSendRecvIndicate(req->param[0]);
    return result;
}

int PARAMSET_GameInfoReqCmd(WlParamReq *req, WlCmdCfm *cfm) {
    int length;

    cfm->length = 1;
    if (wlWork->param.mode != 1)
        return PARAM_WRONG_MODE;
    length = req->param[0];
    if (req->header.length < _S32DivF(length + 1, 2) + 1)
        return 4;
    return WSetGameInfo(length, (const u8 *)(req->param + 1));
}

#pragma dont_inline reset
