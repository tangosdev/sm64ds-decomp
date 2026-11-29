/* wl_timer.c -- periodic interval timer of a running BSS.
 * Production candidate consolidating the wl_timer_proto experiment (same bytes,
 * genuine C). Exported symbols keep the enrolled fn_ storage names because other
 * ARM7 sources extern them for cross-TU linking; the recovered names (heartgold
 * wl_timer.c) are given in the function comments. */

typedef unsigned short u16;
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
    unsigned char pad_0000[0x1C0];
    u16 rxBufCount;                     /* +0x1C0 buffered RX frames (heap bufMan[9].count) */
    unsigned char pad_01C2[0x300 - 0x1C2];
    struct {
        unsigned char pad_000[0xA4];
        u32 intervalCount;              /* bss +0xA4: intervals since the BSS started */
        unsigned char pad_0A8[4];
        u16 fatalErr;                   /* bss +0xAC: pending fatal error bits */
    } bss;
    unsigned char pad_03B0[0x5C0 - 0x3B0];
    OSAlarm periodicTimeOutAlarm;       /* +0x5C0 */
} WlWork;

#define wlWorkPlain (*(WlWork **)0x0380FFF4)

extern void fn_0238219C(OSAlarm *alarm);      /* OS_CancelAlarm */
extern void fn_0239477C(u32 priority, u32 task); /* AddTask */

/* ClearPeriodicTimeOut: stop the periodic interval timer. */
void fn_02395640(void) {
    fn_0238219C(&wlWorkPlain->periodicTimeOutAlarm);
}

/* WIntervalTimer: periodic timer of a running BSS; queues the periodic tasks.
 * wlWorkPlain is re-read after each AddTask call: the callee may move the work
 * pointer, so no caching in a local. */
void fn_023955A4(void) {
    wlWorkPlain->bss.intervalCount++;
    fn_0239477C(1, 10);
    fn_0239477C(2, 18);
    fn_0239477C(1, 17);
    if (wlWorkPlain->rxBufCount != 0)
        fn_0239477C(2, 19);
    if (wlWorkPlain->bss.fatalErr != 0)
        fn_0239477C(2, 21);
}
