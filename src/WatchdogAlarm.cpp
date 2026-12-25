//cpp
/* The watchdog's structors and the Alarm class under it
 * (private/watchdog_alarm.h), arm9 0x0201aa18..0x0201ab04.
 *
 * mwccarm emits .text in reverse source order, so the file runs from the
 * highest address down: ~WatchdogAlarm at 0x0201aaec first, WatchdogAlarm()
 * at 0x0201aa18 last. Each out-of-line structor also emits its base-object
 * twin (C2, D2); the cartridge kept only the complete-object ones, which are
 * what the members and __sinit_func_0201a96c.cpp call. */
#include "private/watchdog_alarm.h"

/* The alarm member's destructor cancels it. */
WatchdogAlarm::~WatchdogAlarm() {}

Alarm::Alarm() {
    Create();
}

void Alarm::Create() {
    OS_CreateAlarm(&alarm);
}

Alarm::~Alarm() {
    Cancel();
}

void Alarm::Cancel() {
    OS_CancelAlarm(&alarm);
}

/* OS_SetAlarm, but only once the alarm system is up. The watchdog
   (WatchdogAlarmHandler, WatchdogAlarm_SetSuspended) arms its alarm through it. */
void Alarm::Set(long long tick, OSAlarmHandler handler, void *arg) {
    if (OS_IsAlarmAvailable() == 0)
        return;
    OS_SetAlarm(&alarm, tick, handler, arg);
}

/* Construct the alarm, start suspended with no limit. */
WatchdogAlarm::WatchdogAlarm() {
    limit = 0;
    suspended = 1;
    unread_2c = 0;
    base = 0;
}
