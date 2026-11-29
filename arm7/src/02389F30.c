typedef unsigned short u16;
typedef unsigned int u32;

typedef struct RtcStatus1 {
    u16 reset: 1;
    u16 hour24: 1;
    u16 unused2: 2;
    u16 alarm1Flag: 1;
    u16 alarm2Flag: 1;
    u16 lowVoltage: 1;
    u16 powerLost: 1;
    u16 unused8: 8;
} RtcStatus1;

typedef struct RtcStatus2 {
    u16 alarm1Mode: 4;
    u16 unused4: 2;
    u16 alarm2Enable: 1;
    u16 testMode: 1;
    u16 unused8: 8;
} RtcStatus2;

typedef struct RtcWork {
    u32 queue[5];
    u32 messages[4];
    u32 thread[30];
    unsigned char stack[0x100];
    u32 busy;
} RtcWork;

extern int fn_02381050(unsigned short *a1);
extern int fn_0238AB54(void *a1);
extern int fn_0238AAFC(void *a1);
extern int fn_0238AAD0(const void *a1);
extern void fn_0238A4E0(int code, int flags);

extern unsigned short unk_380973C;
extern RtcWork unk_3809520;

void fn_02389F30(void) {
    RtcStatus1 status1;
    RtcStatus1 prevStatus1;
    RtcStatus2 status2;
    u32 flags;

    prevStatus1.alarm1Flag = 0;
    prevStatus1.alarm2Flag = 0;

    for (;;) {
        do {
            fn_02381050(&unk_380973C);
        } while (unk_3809520.busy != 0);

        fn_0238AB54(&status1);
        if ((status1.alarm1Flag - prevStatus1.alarm1Flag == 1) ||
            (status1.alarm2Flag - prevStatus1.alarm2Flag == 1)) {
            fn_0238AAFC(&status2);
            flags = 0;
            if (status1.alarm1Flag) {
                flags |= 1;
                status2.alarm1Mode = 0;
            }
            if (status1.alarm2Flag) {
                flags |= 2;
                status2.alarm2Enable = 0;
            }
            fn_0238AAD0(&status2);
            fn_0238A4E0(0x30, flags);
        }
        prevStatus1 = status1;
    }
}
