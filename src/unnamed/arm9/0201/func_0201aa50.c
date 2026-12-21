#include "private/watchdog_alarm.h"

/* OS_SetAlarm, but only once the alarm system is up (OS_IsAlarmAvailable).
   The watchdog (WatchdogAlarmHandler, func_0201a96c) arms its alarm through it. */
void func_0201aa50(OSAlarm *alarm, long long tick, OSAlarmHandler handler, void *arg) {
    if (OS_IsAlarmAvailable() == 0)
        return;
    OS_SetAlarm(alarm, tick, handler, arg);
}
