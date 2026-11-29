typedef unsigned short u16;
typedef unsigned long u32;

typedef struct RtcStatus1 {
    u16 reset : 1;
    u16 hour24 : 1;
    u16 unk2 : 2;
    u16 alarm1Flag : 1;
    u16 alarm2Flag : 1;
    u16 lowVoltage : 1;
    u16 powerLost : 1;
    u16 : 8;
} RtcStatus1;

extern void fn_0238AB54(void *data);
extern void fn_0238AB28(const void *data);
extern void fn_0238A77C(u32 command, u32 reg, void *data, u32 size);
extern void fn_0238A8F8(void *alarm);
extern void fn_0238A7E0(void *alarm);

void fn_0238AE68(int format) {
    u32 alarm;
    RtcStatus1 status;

    format &= 1;
    if ((u16)format != 1) {
        return;
    }

    fn_0238AB54(&status);
    if (status.hour24 == (u16)format) {
        return;
    }

    status.hour24 = (u16)format;
    fn_0238AB28(&status);

    fn_0238A77C(0x86, 0x10, &alarm, 3);
    if ((u16)format == 0) {
        fn_0238A8F8(&alarm);
    } else {
        fn_0238A7E0(&alarm);
    }
    fn_0238A77C(6, 0x10, &alarm, 3);

    fn_0238A77C(0x86, 0x50, &alarm, 3);
    if ((u16)format == 0) {
        fn_0238A8F8(&alarm);
    } else {
        fn_0238A7E0(&alarm);
    }
    fn_0238A77C(6, 0x50, &alarm, 3);
}
