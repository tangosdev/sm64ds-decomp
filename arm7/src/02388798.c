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

extern TpWork word_3809424;

extern int fn_02382AC4(void);
extern void fn_02382AD8(int irq);
extern int fn_023883E0(int module);
extern void fn_023883C8(int module);
extern void fn_02388384(int module);
extern void fn_023883FC(u16 command, u32 result);
extern void fn_02388CE8(u16 *result, int range, int count);
extern void fn_023827AC(u32 *alarm, int line, int shot, void (*handler)(void *), void *arg);
extern void fn_02382568(u32 tag);
extern void fn_02388720(void *arg);

void fn_02388798(u32 *request) {
    switch (request[1]) {
    case 16:
        if (word_3809424.state != 2) {
            break;
        }
    case 0: {
        int irq = fn_02382AC4();
        if (!fn_023883E0(0)) {
            fn_02382AD8(irq);
            fn_023883FC((u16)request[1], 4);
            break;
        }
        fn_023883C8(0);
        fn_02382AD8(irq);
        {
            u16 result[2];
            fn_02388CE8(result, word_3809424.range, word_3809424.count);
            *(volatile u16 *)0x027fffaa = result[0];
            *(volatile u16 *)0x027fffac = result[1];
        }
        if (request[1] == 0) {
            fn_023883FC((u16)request[1], 0);
        } else {
            fn_023883FC((u16)request[1], (u16)(request[2] & 0xff));
        }
        fn_02388384(0);
        break;
    }
    case 1:
        if (word_3809424.state == 1) {
            u32 i;
            for (i = 0; i < request[2]; i++) {
                u16 line = (u16)((request[3] + i * 263u / request[2]) % 263u);
                word_3809424.lines[i] = (s16)line;
                fn_023827AC(&word_3809424.alarms[i * 8], word_3809424.lines[i], 0,
                            fn_02388720, (void *)i);
            }
            fn_023883FC((u16)request[1], 0);
            word_3809424.state = 2;
        } else {
            fn_023883FC((u16)request[1], 3);
        }
        break;
    case 2:
        if (word_3809424.state == 3) {
            fn_02382568(0x54505641);
            fn_023883FC((u16)request[1], 0);
            word_3809424.state = 0;
        } else {
            fn_023883FC((u16)request[1], 3);
        }
        break;
    }
}
