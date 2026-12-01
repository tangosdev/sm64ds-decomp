/* ARM7 touch-panel command/init prototype.  Definitions are in reverse
 * storage order because mwccarm emits C functions in reverse source order. */

typedef unsigned int u32;
typedef unsigned short u16;
typedef short s16;

typedef struct TpWork {
    u16 command[16];
    u32 state;
    u32 count;
    u32 range;
    u32 alarms[32];
    s16 lines[4];
} TpWork;

typedef union TpSample {
    struct {
        u32 x:12;
        u32 y:12;
        u32 touch:1;
        u32 validity:2;
        u32 unk27:5;
    } bits;
    u16 halves[2];
    u32 word;
} TpSample;

typedef struct TpRequest {
    u32 module;
    u32 command;
    u32 count;
    u32 start;
} TpRequest;

static TpWork tpWork;
#define word_3809424 tpWork

extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int irq);
extern int fn_023883E0(int module);
extern void fn_023883C8(int module);
extern void fn_02388384(int module);
extern void fn_023883FC(int command, int result);
extern void fn_02388CE8(TpSample *sample, int range, int count);
extern void OS_SetPeriodicVAlarm(u32 *alarm, int line, int shot, void (*handler)(void *), void *arg);
extern void OS_CancelVAlarms(u32 tag);
extern void fn_02388720(void *arg);
extern int fn_023882B0(int, int, int, ...);
extern int fn_023886C0(unsigned short, unsigned short);
extern int OS_IsVAlarmAvailable(void);
extern void OS_InitVAlarm(void);
extern void OS_CreateVAlarm(u32 *);
extern int OS_SetVAlarmTag(u32 *, int);
extern void fn_02388CD8(int);

void fn_02388B80(void);
void fn_023889BC(u32 word);
void fn_02388798(TpRequest *request);

void fn_02388B80(void)
{
    int v2;
    int v4 = 0x54505641;
    word_3809424.state = 0;
    word_3809424.range = 30;
    word_3809424.count = 5;
    v2 = 0;
    do {
        word_3809424.command[v2] = 0;
        ++v2;
    } while (v2 < 16);
    if (OS_IsVAlarmAvailable() == 0)
        OS_InitVAlarm();
    v2 = 0;
    do {
        OS_CreateVAlarm(&word_3809424.alarms[8 * v2]);
        OS_SetVAlarmTag(&word_3809424.alarms[8 * v2], v4);
        ++v2;
    } while (v2 < 4);
    while (*(volatile unsigned short *)0x40001C0 & 0x80)
        fn_02388CD8(1);
    *(volatile unsigned short *)0x40001C0 = 0x8A01;
    *(volatile unsigned short *)0x40001C2 = 0x84;
    while (*(volatile unsigned short *)0x40001C0 & 0x80)
        fn_02388CD8(1);
    *(volatile unsigned short *)0x40001C2 = 0;
    while (*(volatile unsigned short *)0x40001C0 & 0x80)
        fn_02388CD8(1);
    *(volatile unsigned short *)0x40001C0 = 0x8201;
    *(volatile unsigned short *)0x40001C2 = 0;
    while (*(volatile unsigned short *)0x40001C0 & 0x80)
        fn_02388CD8(1);
}

void fn_023889BC(u32 a1)
{
    int v0;
    int v1;
    unsigned int v4;
    int v5;
    int v6;
    int v7;
    int v8;

    if (a1 & 0x2000000) {
        v1 = 0;
        do {
            word_3809424.command[v1] = 0;
            ++v1;
        } while (v1 < 16);
    }
    word_3809424.command[(unsigned int)(a1 & 0xF0000) >> 16] = (unsigned short)a1;
    if (a1 & 0x1000000) {
        v0 = word_3809424.command[0];
        v4 = (v0 & 0xFF00) << 8;
        v5 = v4 >> 16;
        switch (v5) {
        case 3:
            fn_023886C0(v0 & 0xFF, word_3809424.command[1]);
            break;
        case 0:
            v6 = fn_023882B0(0, v5, 0);
            if (v6 == 0)
                fn_023883FC(v5, 4);
            break;
        case 1:
            if (word_3809424.state != 0) {
                fn_023883FC(v5, 3);
            } else {
                unsigned short v10 = word_3809424.command[0] & 0xFF;
                if (v10 == 0 || v10 > 4) {
                    fn_023883FC(v5, 2);
                } else {
                    if (word_3809424.command[1] >= 0x107) {
                        fn_023883FC(v5, 2);
                    } else {
                        v7 = fn_023882B0(0, v5, 2, v10, word_3809424.command[1]);
                        if (v7 != 0)
                            word_3809424.state = 1;
                        else
                            fn_023883FC(v5, 4);
                    }
                }
            }
            break;
        case 2:
            if (word_3809424.state != 2) {
                fn_023883FC(v5, 3);
            } else {
                v8 = fn_023882B0(0, v5, 0);
                if (v8 != 0)
                    word_3809424.state = 3;
                else
                    fn_023883FC(v5, 4);
            }
            break;
        default:
            fn_023883FC(v5, 1);
            break;
        }
    }
}

void fn_02388798(TpRequest *request) {
    switch (request->command) {
    case 16:
        if (word_3809424.state != 2) {
            break;
        }
    case 0: {
        int irq = OS_DisableInterrupts();
        if (!fn_023883E0(0)) {
            OS_RestoreInterrupts(irq);
            fn_023883FC((u16)request->command, 4);
            break;
        }
        fn_023883C8(0);
        OS_RestoreInterrupts(irq);
        {
            TpSample result;
            fn_02388CE8(&result, word_3809424.range, word_3809424.count);
            *(volatile u16 *)0x027fffaa = result.halves[0];
            *(volatile u16 *)0x027fffac = result.halves[1];
        }
        if (request->command == 0) {
            fn_023883FC((u16)request->command, 0);
        } else {
            fn_023883FC((u16)request->command, (u16)(request->count & 0xff));
        }
        fn_02388384(0);
        break;
    }
    case 1:
        if (word_3809424.state == 1) {
            u32 i;
            for (i = 0; i < request->count; i++) {
                u16 line = (u16)((request->start + i * 263u / request->count) % 263u);
                word_3809424.lines[i] = (s16)line;
                OS_SetPeriodicVAlarm(&word_3809424.alarms[i * 8], word_3809424.lines[i], 0,
                            fn_02388720, (void *)i);
            }
            fn_023883FC((u16)request->command, 0);
            word_3809424.state = 2;
        } else {
            fn_023883FC((u16)request->command, 3);
        }
        break;
    case 2:
        if (word_3809424.state == 3) {
            OS_CancelVAlarms(0x54505641);
            fn_023883FC((u16)request->command, 0);
            word_3809424.state = 0;
        } else {
            fn_023883FC((u16)request->command, 3);
        }
        break;
    }
}
