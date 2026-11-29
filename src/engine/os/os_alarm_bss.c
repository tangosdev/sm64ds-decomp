/* Alarm subsystem flag and the alarm queue. */
#include "types.h"

typedef struct {
    void *head;
    void *tail;
} OSiAlarmQueue;

u16 OSi_UseAlarm;
struct OSiAlarmQueue OSi_AlarmQueue;

typedef char alarm_queue_extent[sizeof OSi_AlarmQueue == 8 ? 1 : -1];
