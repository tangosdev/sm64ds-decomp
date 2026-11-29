/* wl_timeout.c -- one-shot timeout alarms of the wireless driver.
 * Production candidate consolidating the wl_timeout_proto experiment (same bytes,
 * genuine C). Exported symbols keep the enrolled fn_ storage names because other
 * ARM7 sources extern them for cross-TU linking; the recovered names (heartgold
 * wl_timeout.c) are given in the function comments. */

typedef unsigned int u32;
typedef unsigned long long u64;

typedef void (*OSAlarmHandler)(void *);

/* NitroSDK alarm (0x2C bytes). */
typedef struct OSAlarm {
    OSAlarmHandler handler;
    void *arg;
    u32 tag;
    u64 fire;
    struct OSAlarm *prev;
    struct OSAlarm *next;
    u64 period;
    u64 start;
} OSAlarm;

/* The driver work area, as far as this file uses it. */
typedef struct WlWork {
    unsigned char pad_0000[0x5EC];
    OSAlarm timeOutAlarm;
} WlWork;

#define wlWorkPlain (*(WlWork **)0x0380FFF4)

extern void fn_023954C4(void);                                        /* ClearTimeOut */
extern int fn_023822A8(OSAlarm *alarm, u64 tick, OSAlarmHandler handler, void *arg); /* OS_SetAlarm */

/* SetupTimeOut: run `handler` once after `ms` milliseconds. */
void fn_0239554C(u32 ms, OSAlarmHandler handler) {
    fn_023954C4();
    fn_023822A8(&wlWorkPlain->timeOutAlarm, (ms * 33514) >> 6, handler, 0);
}

/* SetupUsTimeOut: run `handler` once after `us` microseconds. */
void fn_023954E8(u32 us, OSAlarmHandler handler) {
    u32 tick;

    fn_023954C4();
    tick = (us * 33514) >> 6;
    tick = tick / 1000;
    fn_023822A8(&wlWorkPlain->timeOutAlarm, tick, handler, 0);
}
