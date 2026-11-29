/* wl_device.c -- device initialization and radio/baseband access of the wireless driver.
 * Production candidate consolidating the wl_device_proto experiment (same bytes,
 * genuine C). Exported symbols keep the enrolled fn_ storage names because other
 * ARM7 sources extern them for cross-TU linking; the recovered names (heartgold
 * wl_device.c) are given in the function comments. */

typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile unsigned short vu16;

typedef void (*OSAlarmHandler)(void *);

#define WL_REG(offset) (*(vu16 *)(0x04808000 + (offset)))
#define wlWorkPlain (*(WlWork **)0x0380FFF4)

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

/* RF settings read from the wireless flash (WConfigDevice). */
typedef struct WlRf {
    u16 type;            /* flash 0x40 */
    u16 bits;            /* flash 0x41: bits per register write */
    u16 initCount;       /* flash 0x42: registers to initialize */
    u16 rfChannelCount;  /* flash 0x43 */
    u16 bbpChannelCount; /* type 3: read from flash after the register data */
    u16 pad_0A;
    u32 unk_0c;          /* type 2: kept register value with the channel bits cleared */
} WlRf;

/* The driver work area, as far as this file uses it. */
typedef struct WlWork {
    unsigned char pad_0000[0x302];
    u16 errors;                   /* +0x302 param.errors: bit 6 - no alarm available */
    unsigned char pad_0304[0x316 - 0x304];
    u16 bssFlags;                 /* +0x316 bss: bit 2 - joined */
    unsigned char pad_0318[0x5B0 - 0x318];
    WlRf rf;                      /* +0x5B0 */
    OSAlarm periodicTimeOutAlarm; /* +0x5C0 */
    OSAlarm timeOutAlarm;         /* +0x5EC */
} WlWork;

/* Wireless register initialisation table entry: register offset and value. */
typedef struct WlRegInit {
    u16 offset;
    u16 value;
} WlRegInit;

extern const WlRegInit unk_27D65E4[];
extern const u16 unk_27D6574[];
#define macInitRegs unk_27D65E4
#define macTxRxRegAdrs unk_27D6574

extern void fn_02395640(void);                            /* ClearPeriodicTimeOut */
extern int fn_023969F4(u32 state);                        /* WSetStaState */
extern void fn_0239F664(void);                            /* StopBeaconFrame */
extern void fn_0239F890(void);                            /* DeleteAllTxFrames */
extern void fn_023949DC(void);                            /* ReleaseAllWlHeapBuf */
extern int fn_023A4340(u32 offset, u32 size, void *out);  /* FLASH_Read */
extern u16 fn_02395238(int data, int crc);                /* calc_NextCRC */
extern void fn_02382C80(u16 data, void *dest, u32 size);  /* MIi_CpuClear16 */
extern int fn_0238245C(void);                             /* OS_IsAlarmAvailable */
extern int fn_0238244C(OSAlarm *alarm);                   /* OS_CreateAlarm */
extern int fn_023822A8(OSAlarm *alarm, u64 tick, OSAlarmHandler handler, void *arg); /* OS_SetAlarm */
extern int fn_0238D594(int dividend, int divisor);        /* _s32_div_f runtime */

void fn_023957B8(void *arg);

/* WStop: stop the wireless hardware and release its frames and buffers. */
void fn_02395CB8(void) {
    fn_02395640();
    fn_023969F4(32);
    *(u16 *)((char *)wlWorkPlain + 0x3A0) = 0;
    *(u16 *)((char *)wlWorkPlain + 0x316) &= ~4;
    WL_REG(0x012) = 0;
    WL_REG(0x004) = 0;
    WL_REG(0x0EA) = 0;
    WL_REG(0x0E8) = 0;
    WL_REG(0x008) = 0;
    WL_REG(0x00A) = 0;
    switch (*(u16 *)((char *)wlWorkPlain + 0x314)) {
    case 1:
        fn_0239F664();
        break;
    case 0:
    case 2:
    case 3:
    case 4:
        break;
    }
    WL_REG(0x0AC) = 0xFFFF;
    WL_REG(0x0B4) = 0xFFFF;
    fn_0239F890();
    fn_023949DC();
}

/* BBP_Read: read baseband register `reg`. */
u32 fn_02395C74(u32 reg) {
    while (WL_REG(0x15E) & 1) {
    }
    WL_REG(0x158) = reg | 0x6000;
    while (WL_REG(0x15E) & 1) {
    }
    return WL_REG(0x15C);
}

/* BBP_Write: write `value` to baseband register `reg`; -1 when the BBP did not become ready. */
int fn_02395BE0(u32 reg, u32 value) {
    u32 timeout;

    timeout = 0;
    while (WL_REG(0x15E) & 1) {
        if (timeout++ > 0x2710)
            return -1;
    }
    WL_REG(0x15A) = value;
    WL_REG(0x158) = reg | 0x5000;
    timeout = 0;
    while (WL_REG(0x15E) & 1) {
        if (timeout++ > 0x2710)
            return -1;
    }
    return 0;
}

/* RF_Write: write the 24-bit `value` to the RF chip. */
int fn_02395B9C(u32 value) {
    int ready;

    while (WL_REG(0x180) & 1) {
    }
    WL_REG(0x17E) = value;
    WL_REG(0x17C) = value >> 16;
    do {
        ready = WL_REG(0x180) & 1;
    } while (ready != 0);
    return ready;
}

/* CalcBbpCRC: CRC over the 105 BBP register values in the flash (from 0x64;
 * only bit 7 of the second one counts). */
u32 fn_02395B2C(void) {
    int value;
    int address;
    u32 ordinal;
    int crc;
    int result;

    address = 0x64;
    crc = 0;
    value = 0;
    for (ordinal = 0; ordinal < 0x69; ++ordinal) {
        fn_023A4340(address, 1, &value);
        if (ordinal == 1)
            value &= 0x80;
        result = fn_02395238(value & 0xFF, crc);
        crc = result;
        ++address;
    }
    return result;
}

/* WConfigDevice: clear the RF settings and reload them from the flash. */
void fn_02395A7C(void) {
    vu16 zero;

    zero = 0;
    fn_02382C80(zero, &wlWorkPlain->rf, sizeof(WlRf));
    fn_023A4340(0x40, 1, &wlWorkPlain->rf.type);
    fn_023A4340(0x41, 1, &wlWorkPlain->rf.bits);
    fn_023A4340(0x42, 1, &wlWorkPlain->rf.initCount);
    fn_023A4340(0x43, 1, &wlWorkPlain->rf.rfChannelCount);
}

/* InitMac: write the initial values of the wireless registers
 * (the table reads are volatile: the two halfwords must load in order). */
int fn_02395A44(void) {
    u32 i;
    int addr;

    i = 0;
    do {
        const WlRegInit *entry = (const WlRegInit *)&macInitRegs[i];
        u16 value = *(vu16 *)((volatile char *)entry + 2);
        int byteOffset = (int)(i * 4);
        u16 offset = *(vu16 *)((volatile char *)macInitRegs + byteOffset);
        addr = offset + 0x4800000;
        addr += 0x8000;
        *(u16 *)addr = value;
        i++;
    } while (i < 22);
    return addr;
}

/* InitBaseBand: load the 105 BBP registers from the flash. */
int fn_023959E0(void) {
    u32 value;
    u32 i;
    u32 address;
    int result;

    WL_REG(0x160) = 0x100;
    address = 100;
    i = 0;
    value = 0;
    do {
        fn_023A4340(address, 1, &value);
        result = fn_02395BE0(i, value);
        address++;
        i++;
    } while (i < 105);
    return result;
}

/* InitRF: copy the 16 calibration halfwords from flash into the wireless
 * registers, fold the radio id word, then either burst-load the channel table
 * (type 3) or write `bits` bits per register until the count runs out.
 * The flash value halfword is read once per use: the stores through the
 * wireless registers may alias it, so nothing is cached across them. */
int fn_02395830(void) {
    u32 value;
    int data;
    const u16 *table;
    u32 i;
    int two;
    int addr;
    unsigned char *base;
    int bytes;
    u32 count;
    int type;
    int result;

    i = 0;
    data = 0;
    two = 2;
    do {
        table = macTxRxRegAdrs;
        fn_023A4340((int)(i * 2 + 68), two, &data);
        {
            u32 regAddr = (u32)table[i] + 0x4800000;
            *(u16 *)(regAddr + 0x8000) = (u16)data;
        }
        i++;
    } while (i < 0x10);
    {
        unsigned char **pp = (unsigned char **)&wlWorkPlain;
        u32 hi = ((u32)*(u16 *)(*pp + 0x5B2) >> 7);
        value = hi << 8;
        {
            u32 lo = *(u16 *)(*pp + 0x5B2) & 0x7F;
            value = lo | (hi << 8);
        }
        WL_REG(0x184) = value;
        addr = 206;
        base = *pp;
        bytes = fn_0238D594((int)((*(u16 *)(base + 0x5B2) & 0x7F) + 7), 8);
        {
            unsigned char *pflash = base + 0x500;
            count = *(u16 *)(pflash + 0xB4);
            type = *(u16 *)(pflash + 0xB0);
        }
    }
    if (type == 3) {
        result = fn_023A4340((int)(count + 206), 1, base + 0x5B8);
        {
            u32 j = 0;
            int zero = 0;
            int one = 1;
            for (; j < count;) {
                value = (u32)zero;
                fn_023A4340(addr, one, &value);
                value |= (j << 8) + 0x50000;
                result = fn_02395B9C((int)value);
                j++;
                addr++;
            }
        }
    } else {
        u32 *pvalue;
        unsigned char **pp2;

        result = 0;
        value = 0;
        pvalue = &value;
        pp2 = (unsigned char **)&wlWorkPlain;
        while (count != 0) {
            fn_023A4340(addr, bytes, pvalue);
            fn_02395B9C((int)value);
            {
                unsigned char *b = *pp2;
                result = *(u16 *)(b + 0x5B0);
                if (result == 2) {
                    result = (int)(value >> 18);
                    if (result == 9) {
                        result = (int)(value & ~0x7C00);
                        *(int *)(b + 0x5BC) = result;
                    }
                }
            }
            count--;
            addr += bytes;
        }
    }
    return result;
}

/* InitializeAlarm: create the timeout alarms; bit 6 of the error flags when
 * the alarm system is not available. */
int fn_023957C4(void) {
    int result;

    if (fn_0238245C() != 0) {
        fn_0238244C((OSAlarm *)((char *)wlWorkPlain + 0x5C0));
        result = fn_0238244C((OSAlarm *)((char *)wlWorkPlain + 0x5EC));
    } else {
        u16 *errors = (u16 *)((char *)wlWorkPlain + 0x302);
        result = *errors | 0x40;
        *errors = (u16)result;
    }
    return result;
}

/* TimeoutDummy: alarm handler of WWaitus; clears the waiting flag. */
void fn_023957B8(void *arg) {
    *(volatile int *)arg = 0;
}

/* WWaitus: busy-wait `us` microseconds; TimeoutDummy clears the flag. */
int fn_02395744(u32 us) {
    volatile int waiting;
    int tick;
    int r;

    waiting = 1;
    tick = fn_0238D594((int)us * 0x82EA, 0x40);
    fn_023822A8(&wlWorkPlain->timeOutAlarm, (u64)tick, fn_023957B8, (void *)&waiting);
    do {
        r = waiting;
    } while (r != 0);
    return r;
}
