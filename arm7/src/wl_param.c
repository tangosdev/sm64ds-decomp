/* Wireless parameter setters (the wl_param translation unit).
 * The SM64DS row order is the reverse of the source order below.  Compared with
 * the 999 symbol table this build has no WSetListenInterval or WSetNullKeyMode
 * row; the bit-6 row is WSetBeaconSendRecvIndicate and the halfword/register
 * evidence identifies the beacon-period and DTIM-period setters. */
typedef unsigned short u16;
typedef unsigned int u32;
typedef volatile unsigned short vu16;
#define PARAM_OK 0
#define PARAM_RANGE 5
#define WL_REG(offset) (*(vu16 *)(0x04808000 + (offset)))
typedef union WlParamFlags {
    u16 raw;
    struct {
        u16 beaconType : 1;
        u16 bcSsidResponse : 1;
        u16 preambleType : 1;
        u16 mainAntenna : 1;
        u16 diversity : 1;
        u16 otherAntenna : 1;
        u16 beaconIndicate : 1;
        u16 nullKeyMode : 1;
        u16 unused : 8;
    } bits;
} WlParamFlags;
typedef struct WlParam {
    void *camTable;
    u16 camTableSize;
    u16 maxSta;
    u16 macAddress[3];
    u16 retryLimit;
    u16 enableChannel;
    u16 mode;
    u16 rate;
    u16 authAlgo;
    u16 wepMode;
    u16 wepKeyId;
    u16 frameLifeTime;
    WlParamFlags flags;
    u16 activeZoneTime;
    u16 errors;
    u32 setMask;
} WlParam;

typedef struct WlWork {
    unsigned char padding_before_param[0x2E0];
    WlParam param;
} WlWork;
#define wlWork (*(WlWork *volatile *)0x0380FFF4)
extern int word_380FFF4;
extern void fn_02382C80(int arg, void *dst, int len);
extern void fn_02385400(void *dst, const void *src, u32 len);
extern void fn_02386F44(int arg);
extern void fn_02386FE8(void);
extern void fn_023952FC(unsigned int first, unsigned int second);
extern unsigned int fn_02395334(unsigned int addr);
extern void fn_02395354(unsigned int addr, unsigned int val);
extern int fn_02395BE0(int a1, int a2);
extern u16 *fn_023969D8(u16 *result, const u16 *addr);
extern int fn_02396D44(unsigned int arg);
extern void fn_02396FE8(void);
extern int fn_0239707C(unsigned short *arg);
extern int fn_023970C8(unsigned int arg1, unsigned int arg2);
extern void fn_023A4340(int a1, int a2, void *out);
void InitializeParam(void *camTable, u32 camTableSize);
u32 WSetMacAdrs(const u16 *addr);
u32 WSetRetryLimit(u16 limit);
u32 WSetEnableChannel(u32 channels);
u32 WSetMode(u16 mode);
u32 WSetRate(u32 rate);
u32 WSetWepMode(u32 mode);
u32 WSetWepKeyId(u32 id);
u32 WSetWepKey(const unsigned char *keys);
u32 WSetBeaconType(u32 type);
u32 WSetBcSsidResponse(u32 enable);
u32 WSetBeaconLostThreshold(u32 threshold);
u32 WSetActiveZoneTime(u16 time, u32 write);
u32 WSetSsidMask(const u16 *mask);
u32 WSetPreambleType(u32 type);
u32 WSetAuthAlgo(u32 algo);
u32 WSetCCA_ED(u32 mode, u32 threshold);
u32 WSetMainAntenna(u32 antenna);
u32 WSetDiversity(u32 enable, u32 otherAntenna);
u32 WSetBeaconSendRecvIndicate(u32 enable);
u32 WSetBssid(const u16 *bssid);
u32 WSetSsid(u32 length, u32 ssid);
u32 WSetBeaconPeriod(u16 period);
u32 WSetDTIMPeriod(u16 period);
void WSetDefaultParameters(void);


void InitializeParam(void *camTable, u32 camTableSize) {
    unsigned char *base = *(unsigned char **)0x0380FFF4;
    int saved = *(int *)(base + 0x398);
    {
        volatile unsigned short zero = 0;
        fn_02382C80(zero, base + 0x2E0, 0x28);
    }
    {
        volatile unsigned short zero = 0;
        fn_02382C80(zero, *(unsigned char **)0x0380FFF4 + 0x308, 0xB4);
    }
    *(void **)(*(unsigned char **)0x0380FFF4 + 0x2E0) = camTable;
    {
        unsigned short half = camTableSize;
        *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x2E4) = half;
        *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x2E6) = half;
    }
    base = *(unsigned char **)0x0380FFF4;
    *(int *)(base + 0x398) = saved;
}


u32 WSetMacAdrs(const u16 *src) {
    if (*src & 1)
        return 5;
    fn_023869D8(*(unsigned char **)0x0380FFF4 + 0x2E8, src);
    fn_023869D8((void *)0x04808018, src);
    *(unsigned int *)(*(unsigned char **)0x0380FFF4 + 0x304) |= 2;
    return 0;
}

u32 WSetRetryLimit(u16 value) {
    if (value > 0xFF)
        return 5;
    *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x2EE) = value;
    *(unsigned short *)0x0480802C = value;
    return 0;
}

u32 WSetEnableChannel(u32 value) {
    if ((value & 0x7FFE) == 0)
        return 5;
    *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x2F0) = value;
    *(unsigned int *)(*(unsigned char **)0x0380FFF4 + 0x304) |= 4;
    return 0;
}


u32 WSetMode(u16 value) {
    unsigned short bit;
    int shifted;
    if (value > 3)
        return 5;
    *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x2F2) = value;
    *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x314) = value;
    *(unsigned short *)0x04808006 = (*(unsigned short *)0x04808006 & 0xFFF8) | value;
    bit = *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x316);
    shifted = bit << 31;
    fn_02386F44((unsigned int)shifted >> 31);
    *(unsigned int *)(*(unsigned char **)0x0380FFF4 + 0x304) |= 8;
    return 0;
}


u32 WSetRate(u32 value) {
    if (value > 2)
        return 5;
    *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x2F4) = value;
    fn_02386FE8();
    return 0;
}

u32 WSetWepMode(u32 value) {
    unsigned char *base;
    unsigned short *reg;
    if (value > 3)
        return 5;
    *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x2F8) = value;
    if (value == 0) {
        reg = (unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x378);
        *reg &= ~0x10;
        reg = (unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x386);
        *reg &= ~0x4000;
    } else {
        reg = (unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x378);
        *reg |= 0x10;
        reg = (unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x386);
        *reg |= 0x4000;
    }
    base = *(unsigned char **)0x0380FFF4;
    if (*(unsigned short *)(base + 0x310) == 64 && *(unsigned short *)(base + 0x2F2) == 1) {
        unsigned short mirrored = *(unsigned short *)(base + 0x378);
        *(unsigned short *)(*(unsigned int *)(base + 0x464) + 0x2E) = mirrored;
    }
    if (value == 0)
        value = 1;
    *(unsigned short *)0x04808006 =
        (*(unsigned short *)0x04808006 & 0xFFC7) | (value << 3);
    return 0;
}

u32 WSetWepKeyId(u32 value) {
    if (value > 3)
        return 5;
    *(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x2FA) = value;
    return 0;
}


u32 WSetWepKey(const unsigned char *src) {
    fn_02385400((void *)0x04805F80, src, 20);
    fn_02385400((void *)0x04805FA0, src + 20, 20);
    fn_02385400((void *)0x04805FC0, src + 40, 20);
    fn_02385400((void *)0x04805FE0, src + 60, 20);
    return 0;
}

u32 WSetBeaconType(u32 value) {
    unsigned char *base;
    unsigned short *reg;
    if (value > 1)
        return 5;
    base = *(unsigned char **)0x0380FFF4;
    reg = (unsigned short *)(base + 0x2FE);
    *reg = (*reg & ~1) | (value & 1);
    return 0;
}

u32 WSetBcSsidResponse(u32 value) {
    unsigned char *base;
    unsigned short *reg;
    if (value > 1)
        return 5;
    base = *(unsigned char **)0x0380FFF4;
    reg = (unsigned short *)(base + 0x2FE);
    *reg = (*reg & ~2) | ((value & 1) << 1);
    return 0;
}

u32 WSetBeaconLostThreshold(u32 a1) {
    if (a1 > 0xFF)
        return 5;
    *(unsigned short *)(*(unsigned char *volatile *)0x0380FFF4 + 0x300 + 0x7C) = 0;
    *(unsigned short *)(*(unsigned char *volatile *)0x0380FFF4 + 0x300 + 0x7A) = (unsigned short)a1;
    return 0;
}


u32 WSetActiveZoneTime(u16 a1, u32 a2) {
    int *base;
    int inner;
    int mid;
    unsigned short idx;
    int slot;
    unsigned short flag;
    unsigned int bit;

    if (a1 < 0xA)
        return 5;
    base = *(int **)0x0380FFF4;
    *(unsigned short *)((char *)base + 0x300) = a1;
    if (a2 != 0)
        *(unsigned short *)0x04808134 = a1;
    base = *(int **)0x0380FFF4;
    if (*(unsigned short *)((char *)base + 0x45C) != 0) {
        inner = *(int *)((char *)base + 0x464);
        mid = inner + 0x24;
        idx = *(unsigned short *)((char *)base + 0x392);
        slot = mid + idx + 6;
        flag = *(unsigned short *)((char *)base + 0x316);
        bit = (unsigned int)((int)flag << 31) >> 31;
        if (bit == 1) {
            fn_02395354(slot, a1 & 0xFF);
            fn_02395354(slot + 1, ((int)a1 >> 8) & 0xFF);
        } else {
            fn_02395354(slot, 0xFF);
            fn_02395354(slot + 1, 0xFF);
        }
    }
    return 0;
}


u32 WSetSsidMask(const u16 *src) {
    unsigned int i;
    unsigned short *dst = (unsigned short *)(word_380FFF4 + 828);
    for (i = 0; i < 16; i++)
        *dst++ = *src++;
    return 0;
}


u32 WSetPreambleType(u32 a1) {
    int *base;
    unsigned short *slot;
    unsigned int cur;
    unsigned char *blk;

    if (a1 > 1)
        return 5;
    base = *(int **)0x0380FFF4;
    slot = (unsigned short *)((char *)base + 0x2FE);
    cur = *slot;
    cur &= ~4u;
    *slot = cur | ((a1 & 1) << 2);
    if (a1 == 0) {
        slot = (unsigned short *)((char *)*(int **)0x0380FFF4 + 0x378);
        *slot &= ~0x20u;
    } else {
        slot = (unsigned short *)((char *)*(int **)0x0380FFF4 + 0x378);
        *slot |= 0x20;
    }
    base = *(int **)0x0380FFF4;
    blk = (unsigned char *)base + 0x300;
    if (*(unsigned short *)(blk + 0x10) == 0x40 &&
        *(unsigned short *)((char *)base + 0x2F2) == 1) {
        *(unsigned short *)(*(int *)((char *)base + 0x464) + 0x2E) =
            *(unsigned short *)(blk + 0x78);
    }
    if (a1 == 0)
        *(unsigned short *)0x048080BC &= ~6u;
    else
        *(unsigned short *)0x048080BC |= 6;
    fn_02396FE8();
    return 0;
}

u32 WSetAuthAlgo(u32 a1) {
    int *base;
    int result;
    if (a1 > 1) {
        result = 5;
    } else {
        base = *(int **)0x0380FFF4;
        *(unsigned short *)((char *)base + 0x200 + 0xF6) = (unsigned short)a1;
        result = 0;
    }
    return result;
}


u32 WSetCCA_ED(u32 a1, u32 a2) {
    if (a1 > 3)
        return 5;
    if (a2 > 0x3F)
        return 5;
    fn_02395BE0(0x13, (int)a1);
    fn_02395BE0(0x35, (int)a2);
    return 0;
}

u32 WSetMainAntenna(u32 antenna) {
    if (antenna > 1) {
        return PARAM_RANGE;
    }
    {
        WlWork *w = wlWork;
        w->param.flags.bits.mainAntenna = (u16)antenna;
    }
    {
        WlWork *w = wlWork;
        WL_REG(0x290) = w->param.flags.bits.otherAntenna ^ w->param.flags.bits.mainAntenna;
    }
    return PARAM_OK;
}

u32 WSetDiversity(u32 enable, u32 otherAntenna) {
    if (enable > 1 || otherAntenna > 1) {
        return PARAM_RANGE;
    }
    switch (enable) {
    case 0: {
        WlWork *w = wlWork;
        w->param.flags.bits.otherAntenna = (u16)otherAntenna;
    } break;
    case 1: {
        WlWork *w = wlWork;
        if (w->param.mode != 1) {
            return 11;
        }
        w->param.flags.bits.otherAntenna = 0;
    } break;
    }
    {
        WlWork *w = wlWork;
        w->param.flags.bits.diversity = (u16)enable;
    }
    {
        WlWork *w = wlWork;
        WL_REG(0x290) = w->param.flags.bits.otherAntenna ^ w->param.flags.bits.mainAntenna;
    }
    return PARAM_OK;
}

u32 WSetBeaconSendRecvIndicate(u32 a1) {
    int *base;
    unsigned short *hp;
    unsigned int bit;
    unsigned int w;
    if (a1 > 1)
        return 5;
    base = *(int **)0x0380FFF4;
    hp = (unsigned short *)((char *)base + 0x2FE);
    w = *hp;
    w &= ~0x40u;
    bit = (unsigned short)a1;
    bit &= 1;
    *hp = w | (bit << 6);
    return 0;
}


u32 WSetBssid(const u16 *arg) {
    int *base;
    unsigned int v;
    base = *(int **)0x0380FFF4;
    fn_023969D8((unsigned short *)((char *)base + 0x360), (unsigned short *)arg);
    fn_023969D8((unsigned short *)0x04808020, (unsigned short *)arg);
    if ((*arg & 1) != 0) {
        v = *(volatile unsigned short *)0x048080D0;
        v &= ~0x400u;
        *(volatile unsigned short *)0x048080D0 = v;
    } else {
        v = *(volatile unsigned short *)0x048080D0;
        v |= 0x400u;
        *(volatile unsigned short *)0x048080D0 = v;
    }
    return 0;
}


u32 WSetSsid(u32 a1, u32 src) {
    int flag;
    int *base;
    unsigned int i;
    int *pp;
    unsigned int zero;
    unsigned int dest;
    unsigned int n;

    flag = 0;
    if (a1 > 0x20)
        return 5;
    base = *(int **)0x0380FFF4;
    if (*(unsigned short *)((char *)base + 0x310) == 0x40 &&
        *(unsigned short *)((char *)base + 0x2F2) == 1) {
        if (*(unsigned short *)((char *)base + 0x31A) != a1)
            return 6;
        if (*(unsigned short *)((char *)base + 0x38E) != 0)
            flag = 1;
    }
    i = 0;
    while (i < a1) {
        fn_02395354(*(int *)0x0380FFF4 + 0x31C + i, fn_02395334(src));
        src += 1;
        i++;
    }
    zero = 0;
    while (i < 0x20) {
        fn_02395354(*(int *)0x0380FFF4 + 0x31C + i, zero);
        i++;
    }
    pp = (int *)0x0380FFF4;
    *(unsigned short *)((char *)*pp + 0x300 + 0x1A) = a1;
    if (flag != 0) {
        base = (int *)*pp;
        dest = *(unsigned int *)((char *)base + 0x464) + 0x26 +
               *(unsigned short *)((char *)base + 0x38E);
        n = 0;
        while (n < a1) {
            fn_02395354(dest + n, fn_02395334(*pp + 0x31C + n));
            n++;
        }
    }
    return 0;
}


u32 WSetBeaconPeriod(u16 a1) {
    int *base;
    if (a1 < 0xA || a1 > 0x3E8)
        return 5;
    base = *(int *volatile *)0x0380FFF4;
    *(unsigned short *)((char *)base + 0x300 + 0x6A) = a1;
    *(volatile unsigned short *)0x0480808C = a1;
    base = *(int *volatile *)0x0380FFF4;
    fn_02396D44(*(unsigned short *)((char *)base + 0x200 + 0xFC));
    return 0;
}

u32 WSetDTIMPeriod(u16 a1) {
    int *base;
    if (a1 < 1 || a1 > 0xFF)
        return 5;
    base = *(int **)0x0380FFF4;
    *(unsigned short *)((char *)base + 0x300 + 0x70) = a1;
    *(volatile unsigned short *)0x0480808E = a1;
    return 0;
}


void WSetDefaultParameters(void) {
    unsigned short buf[6];
    unsigned int masked;
    volatile unsigned short *reg;
    int *base;
    unsigned short *hp;
    int zero;
    fn_023A4340(0x36, 6, &buf[1]);
    fn_023A4340(0x3C, 2, &buf[0]);
    WSetMacAdrs(&buf[1]);
    WSetRetryLimit(7);
    masked = buf[0] & 0x7FFE;
    masked = (unsigned short)masked;
    WSetEnableChannel((int)masked);
    WSetMode(2);
    WSetRate(0);
    WSetWepMode(0);
    WSetWepKeyId(0);
    WSetWepKey((unsigned char *)0x027D6594);
    WSetBeaconPeriod(0x1F4);
    WSetBeaconType(0);
    WSetBcSsidResponse(0);
    WSetBeaconLostThreshold(0x10);
    WSetActiveZoneTime(0xFFFF, 0);
    WSetSsidMask((unsigned short *)0x027D6534);
    WSetPreambleType(1);
    WSetAuthAlgo(0);
    fn_023970C8(0xA, 0);
    fn_0239707C((unsigned short *)0x027D64F0);
    WSetCCA_ED(0, 0x1F);
    fn_02396D44(5);
    zero = 0;
    WSetDiversity(zero, zero);
    WSetMainAntenna(0);
    WSetBeaconSendRecvIndicate(0);
    reg = (volatile unsigned short *)0x04808044;
    fn_023952FC((int)(*reg + (*reg << 8)), *reg);
    base = *(int **)0x0380FFF4;
    hp = (unsigned short *)((char *)base + 0x316);
    *hp = (unsigned short)(*hp | 8);
}
