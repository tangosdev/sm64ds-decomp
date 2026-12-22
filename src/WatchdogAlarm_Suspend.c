#include "private/watchdog_alarm.h"

/* Suspend the watchdog (WatchdogAlarm_SetSuspended) and answer whether it already was. */
u8 WatchdogAlarm_Suspend(WatchdogAlarm *w) {
    return WatchdogAlarm_SetSuspended(w, 1);
}
