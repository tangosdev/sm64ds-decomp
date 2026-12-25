#ifndef PRIVATE_WATCHDOG_ALARM_H
#define PRIVATE_WATCHDOG_ALARM_H

/*
 * The game's watchdog: one file-scope object, gWatchdog, built around a
 * Nitro SDK alarm. __sinit_func_0201a96c.cpp constructs it and registers its
 * destructor; both are defined in src/WatchdogAlarm.cpp.
 *
 * WatchdogAlarmHandler, the alarm handler, re-arms the alarm for what is left of
 * limit since base, and once it is used up enters the fatal-error spin
 * (FatalSpin::Enter) unless input bit 0x2000 is held. WatchdogAlarm_Reset resets base
 * to the current tick; long jobs call it between steps. WatchdogAlarm_SetSuspended sets
 * suspended and answers the old value, cancelling the alarm while it is set
 * and re-arming it for limit when it is cleared; WatchdogAlarm_Suspend suspends.
 *
 * The alarm itself is an Alarm, a thin class over the SDK calls: its
 * constructor creates it (OS_CreateAlarm), its destructor cancels it
 * (OS_CancelAlarm), and Set arms it (OS_SetAlarm) once OS_IsAlarmAvailable
 * says the alarm system is up. The class name is coined; the cartridge has
 * no RTTI for it.
 *
 * The parameters are unnamed on purpose: a named parameter in a shared
 * declaration costs every including C++ file an @NNN number.
 */

#include "types.h"
#include "nitro/os/alarm.h"

typedef struct Alarm {
    OSAlarm alarm; /* 0x00 */

#ifdef __cplusplus
    Alarm();
    ~Alarm();
    void Create();
    void Cancel();
    void Set(long long, OSAlarmHandler, void *);
#endif
} Alarm;

typedef struct WatchdogAlarm {
    Alarm alarm;   /* 0x00 */
    int unread_2c; /* 0x2c -- zeroed by the constructor, never read */
    u64 limit;     /* 0x30 */
    u64 base;      /* 0x38 */
    u8 suspended;  /* 0x40 */

#ifdef __cplusplus
    WatchdogAlarm();
    ~WatchdogAlarm();
#endif
} WatchdogAlarm;

#ifdef __cplusplus
extern "C" {
#endif

extern WatchdogAlarm gWatchdog;

void WatchdogAlarmHandler(void *);
u8 WatchdogAlarm_SetSuspended(WatchdogAlarm *, int);
u8 WatchdogAlarm_Suspend(WatchdogAlarm *);
void WatchdogAlarm_Reset(WatchdogAlarm *);

#ifdef __cplusplus
}
#endif

#endif
