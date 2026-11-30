/* RTC low-level register access and GPIO transfer control (ARM7). */

typedef unsigned short u16;
typedef unsigned long u32;

typedef struct RtcStatus1 {
    u16 reset:1;
    u16 hour24:1;
    u16 unused2:2;
    u16 alarm1Flag:1;
    u16 alarm2Flag:1;
    u16 lowVoltage:1;
    u16 powerLost:1;
    u16 unused8:8;
} RtcStatus1;

struct ChWord {
    unsigned int lo:8;
    unsigned int mode:6;
    unsigned int en:1;
    unsigned int hi:17;
};

struct Nib {
    u16 lo:4;
    short hi:12;
};

extern void EXIi_SelectRcnt(unsigned int);

void RtcGpioTransfer(u32 command, u32 reg, void *data, u32 size);
void fn_0238A7E0(int *alarm);
void fn_0238A8F8(int *alarm);
void RTC_WriteFree(const void *data);
void RTC_ReadFree(void *data);
void RTC_WriteAdjust(const void *data);
void RTC_ReadAdjust(void *data);
void RTC_WriteStatus2(const void *data);
void RTC_ReadStatus2(void *data);
void RTC_WriteStatus1(const void *data);
void RTC_ReadStatus1(void *data);
int RTC_WriteAlarm2(const void *data);
int RTC_ReadAlarm2(void *data);
int RTC_WriteAlarm1(const void *data);
int RTC_ReadAlarm1(void *data);
int RTC_WritePulse(const void *data);
int RTC_ReadPulse(void *data);
void RTC_WriteTime(const void *data);
void RTC_ReadTime(void *data);
void fn_0238ADB8(const void *data);
void RTC_ReadDate(void *data);
void RTC_WriteDateTime(const void *data);
void RTC_ReadDateTime(void *data);
void RTC_SetHourFormat(int format);
void RTC_Reset(void);
void fn_0238AFA8(void);
void fn_0238AFE8(void);
void fn_0238B01C(u32 command, u32 reg);
void fn_0238B08C(const void *data, u32 size);
void fn_0238B11C(void *data, u32 size);

/* 0x0238AF68 */
void RTC_Reset(void) {
    unsigned short value;

    EXIi_SelectRcnt(0x8000);
    value = (unsigned short)((value & ~1) | 1);
    RtcGpioTransfer(6, 0, &value, 1);
}

/* 0x0238AE68 */
void RTC_SetHourFormat(int format) {
    u32 alarm;
    RtcStatus1 status;

    format &= 1;
    if ((u16)format != 1) {
        return;
    }

    RTC_ReadStatus1(&status);
    if (status.hour24 == (u16)format) {
        return;
    }

    status.hour24 = (u16)format;
    RTC_WriteStatus1(&status);

    RtcGpioTransfer(0x86, 0x10, &alarm, 3);
    if ((u16)format == 0) {
        fn_0238A8F8((int *)&alarm);
    } else {
        fn_0238A7E0((int *)&alarm);
    }
    RtcGpioTransfer(6, 0x10, &alarm, 3);

    RtcGpioTransfer(0x86, 0x50, &alarm, 3);
    if ((u16)format == 0) {
        fn_0238A8F8((int *)&alarm);
    } else {
        fn_0238A7E0((int *)&alarm);
    }
    RtcGpioTransfer(6, 0x50, &alarm, 3);
}

/* 0x0238AE3C */
void RTC_ReadDateTime(void *data) {
    EXIi_SelectRcnt(0x8000);
    RtcGpioTransfer(0x86, 0x20, data, 7);
}

/* 0x0238AE10 */
void RTC_WriteDateTime(const void *data) {
    EXIi_SelectRcnt(0x8000);
    RtcGpioTransfer(6, 0x20, (void *)data, 7);
}

/* 0x0238ADE4 */
void RTC_ReadDate(void *data) {
    EXIi_SelectRcnt(0x8000);
    RtcGpioTransfer(0x86, 0x20, data, 4);
}

/* 0x0238ADB8 */
void fn_0238ADB8(const void *data) {
    EXIi_SelectRcnt(0x8000);
    RtcGpioTransfer(6, 0x20, (void *)data, 4);
}

/* 0x0238AD8C */
void RTC_ReadTime(void *data) {
    EXIi_SelectRcnt(0x8000);
    RtcGpioTransfer(0x86, 0x60, data, 3);
}

/* 0x0238AD60 */
void RTC_WriteTime(const void *data) {
    EXIi_SelectRcnt(0x8000);
    RtcGpioTransfer(6, 0x60, (void *)data, 3);
}

/* 0x0238AD0C */
int RTC_ReadPulse(void *data) {
    unsigned short buf[4];
    int v;

    RTC_ReadStatus2(buf);
    v = ((struct Nib *)buf)->lo & 0xB;
    if (v != 1)
        return 0;
    RtcGpioTransfer(134, 16, data, 1);
    return 1;
}

/* 0x0238ACB8 */
int RTC_WritePulse(const void *data) {
    unsigned short buf[4];
    int v;

    RTC_ReadStatus2(buf);
    v = ((struct Nib *)buf)->lo & 0xB;
    if (v != 1)
        return 0;
    RtcGpioTransfer(6, 16, (void *)data, 1);
    return 1;
}

/* 0x0238AC68 */
int RTC_ReadAlarm1(void *data) {
    unsigned short buf[4];
    unsigned int w;
    RTC_ReadStatus2(buf);
    w = (unsigned int)buf[0] << 28;
    w = w >> 28;
    if (w != 4)
        return 0;
    RtcGpioTransfer(0x86, 0x10, data, 3);
    return 1;
}

/* 0x0238AC18 */
int RTC_WriteAlarm1(const void *data) {
    unsigned short buf[4];
    unsigned int w;
    RTC_ReadStatus2(buf);
    w = (unsigned int)buf[0] << 28;
    w = w >> 28;
    if (w != 4)
        return 0;
    RtcGpioTransfer(6, 0x10, (void *)data, 3);
    return 1;
}

/* 0x0238ABCC */
int RTC_ReadAlarm2(void *data) {
    unsigned short buf[4];
    unsigned int w;
    RTC_ReadStatus2(buf);
    w = buf[0];
    w <<= 25;
    w >>= 31;
    if (w == 0)
        return 0;
    RtcGpioTransfer(0x86, 0x50, data, 3);
    return 1;
}

/* 0x0238AB80 */
int RTC_WriteAlarm2(const void *data) {
    unsigned short buf[4];
    unsigned int w;
    RTC_ReadStatus2(buf);
    w = buf[0];
    w <<= 25;
    w >>= 31;
    if (w == 0)
        return 0;
    RtcGpioTransfer(6, 0x50, (void *)data, 3);
    return 1;
}

/* 0x0238AB54 */
void RTC_ReadStatus1(void *data) {
    EXIi_SelectRcnt(0x8000);
    RtcGpioTransfer(0x86, 0, data, 1);
}

/* 0x0238AB28 */
void RTC_WriteStatus1(const void *data) {
    EXIi_SelectRcnt(0x8000);
    RtcGpioTransfer(6, 0, (void *)data, 1);
}

/* 0x0238AAFC */
void RTC_ReadStatus2(void *data) {
    EXIi_SelectRcnt(0x8000);
    RtcGpioTransfer(0x86, 0x40, data, 1);
}

/* 0x0238AAD0 */
void RTC_WriteStatus2(const void *data) {
    EXIi_SelectRcnt(0x8000);
    RtcGpioTransfer(6, 0x40, (void *)data, 1);
}

/* 0x0238AAA4 */
void RTC_ReadAdjust(void *data) {
    EXIi_SelectRcnt(0x8000);
    RtcGpioTransfer(0x86, 0x30, data, 1);
}

/* 0x0238AA78 */
void RTC_WriteAdjust(const void *data) {
    EXIi_SelectRcnt(0x8000);
    RtcGpioTransfer(6, 0x30, (void *)data, 1);
}

/* 0x0238AA4C */
void RTC_ReadFree(void *data) {
    EXIi_SelectRcnt(0x8000);
    RtcGpioTransfer(0x86, 0x70, data, 1);
}

/* 0x0238AA20 */
void RTC_WriteFree(const void *data) {
    EXIi_SelectRcnt(0x8000);
    RtcGpioTransfer(6, 0x70, (void *)data, 1);
}

/* 0x0238A8F8 */
void fn_0238A8F8(int *p) {
    struct ChWord *c = (struct ChWord *)p;
    unsigned int mode = c->mode;
    unsigned int w;

    switch (mode) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 16:
    case 17:
        w = *(unsigned int *)c;
        w &= ~0x4000u;
        *(unsigned int *)c = w;
        break;
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 34:
    case 35:
        w = *(unsigned int *)c;
        w |= 0x4000u;
        *(unsigned int *)c = w;
        w = *(unsigned int *)c;
        *(unsigned int *)c = (w & ~0x3F00u) | ((((w << 18) >> 26) - 0x12) & 0x3F) << 8;
        break;
    case 32:
    case 33:
        w = *(unsigned int *)c;
        w |= 0x4000u;
        *(unsigned int *)c = w;
        w = *(unsigned int *)c;
        *(unsigned int *)c = (w & ~0x3F00u) | ((((w << 18) >> 26) - 0x18) & 0x3F) << 8;
        break;
    default:
        w = *(volatile unsigned int *)p;
        w &= ~0x4000u;
        *p = w;
        w = *(volatile unsigned int *)p;
        w &= ~0x3F00u;
        *p = w;
        break;
    }
}

/* 0x0238A7E0 */
void fn_0238A7E0(int *result) {
    unsigned int v1 = (unsigned int)*result;
    unsigned int v2 = (v1 << 18) >> 26;
    switch (v2) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 16:
    case 17:
        if (((v1 << 17) >> 31) == 0)
            return;
        *result = (int)(v1 & ~0x3F00u) | (int)(((v2 + 18) & 0x3F) << 8);
        return;
    case 8:
    case 9:
        if (((v1 << 17) >> 31) == 0)
            return;
        *result = (int)(v1 & ~0x3F00u) | (int)(((v2 + 24) & 0x3F) << 8);
        return;
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 32:
    case 33:
    case 34:
    case 35:
        *result = (int)(v1 | 0x4000u);
        return;
    default:
        *result &= ~0x4000;
        *result &= ~0x3F00;
        break;
    }
}

/* 0x0238A77C */
void RtcGpioTransfer(u32 command, u32 reg, void *data, u32 size) {
    fn_0238AFA8();
    fn_0238B01C(command, reg);
    if (command != 6) {
        if (command == 134) {
            fn_0238B11C(data, size);
        }
    } else {
        fn_0238B08C(data, size);
    }
    fn_0238AFE8();
}
