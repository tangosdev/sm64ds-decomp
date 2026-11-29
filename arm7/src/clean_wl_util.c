/* wl_util.c -- statistics counters, SSID check and rate-set helpers of the wireless driver.
 * Production candidate consolidating the wl_util_proto experiment (same bytes,
 * genuine C). Exported symbols keep the enrolled fn_ storage names because other
 * ARM7 sources extern them for cross-TU linking; the recovered names (heartgold
 * wl_util.c) are given in the function comments. */

typedef unsigned short u16;
typedef unsigned int u32;
typedef volatile unsigned int vu32;

extern unsigned char *off_380FFF4;   /* driver work area pointer at 0x0380FFF4 */
extern int *unk_380FFF4;             /* the same pointer, word type */
extern u16 unk_27D663C[];            /* RateElement2Bit: bit of each rate, 0xFF none */

extern u32 fn_02395334(unsigned char *p);      /* WL_ReadByte */
extern int fn_023830B4(int value, void *dst, int len); /* MIi_CpuClear32 */

int fn_023965A8(void);

static inline int MI_CpuClear32(void *dst, int len) {
    vu32 zero = 0;
    return fn_023830B4(zero, dst, len);
}

/* WInitCounter: update the statistics counters once and clear them. */
int fn_02396914(void) {
    fn_023965A8();
    return MI_CpuClear32((char *)unk_380FFF4 + 0x4F4, 0xB4);
}

/* WUpdateCounter: add the hardware statistics counters (0x048081B0..,
 * one count per byte) to the driver's counters. */
int fn_023965A8(void) {
    int *counter = (int *)(*(int *)0x0380FFF4 + 0x4F4);
    u32 value;

    value = *(u16 *)0x48081B0;
    counter[20] += (u16)(value & 0xFF);
    value = *(u16 *)0x48081B2;
    counter[19] += (value << 8) >> 16;
    counter[23] += (u16)(value & 0xFF);
    value = *(u16 *)0x48081B4;
    counter[22] += (value << 8) >> 16;
    counter[21] += (u16)(value & 0xFF);
    value = *(u16 *)0x48081B6;
    counter[24] += (value << 8) >> 16;
    counter[14] += (u16)(value & 0xFF);
    value = *(u16 *)0x48081B8;
    value &= 0xFF;
    counter[18] += (u16)value;
    value = *(u16 *)0x48081BA;
    value &= 0xFF;
    counter[8] += (u16)value;
    value = *(u16 *)0x48081BC;
    counter[12] += (value << 8) >> 16;
    counter[17] += (u16)(value & 0xFF);
    value = *(u16 *)0x48081BE;
    counter[15] += (u16)(value & 0xFF);
    counter[16] += (value << 8) >> 16;
    value = *(u16 *)0x48081C0;
    value &= 0xFF;
    counter[3] += (u16)value;
    value = *(u16 *)0x48081D0;
    counter[30] += (value << 8) >> 16;
    value = *(u16 *)0x48081D2;
    counter[31] += (u16)(value & 0xFF);
    counter[32] += (value << 8) >> 16;
    value = *(u16 *)0x48081D4;
    counter[33] += (u16)(value & 0xFF);
    counter[34] += (value << 8) >> 16;
    value = *(u16 *)0x48081D6;
    counter[35] += (u16)(value & 0xFF);
    counter[36] += (value << 8) >> 16;
    value = *(u16 *)0x48081D8;
    counter[37] += (u16)(value & 0xFF);
    counter[38] += (value << 8) >> 16;
    value = *(u16 *)0x48081DA;
    counter[39] += (u16)(value & 0xFF);
    counter[40] += (value << 8) >> 16;
    value = *(u16 *)0x48081DC;
    counter[41] += (u16)(value & 0xFF);
    counter[42] += (value << 8) >> 16;
    value = *(u16 *)0x48081DE;
    counter[43] += (u16)(value & 0xFF);
    {
        int *slot = &counter[44];
        int r = *slot + ((value << 8) >> 16);
        *slot = r;
        return r;
    }
}

/* WCheckSSID: whether an SSID matches the own one under the SSID mask
 * (an empty own SSID matches any). */
u32 fn_023964FC(u32 length, unsigned char *ssid) {
    unsigned char *volatile *pp;
    unsigned char *base;
    u16 ownLength;
    unsigned char *own;
    unsigned char *mask;
    u32 i;

    if (length > 0x20)
        return 0;
    pp = &off_380FFF4;
    base = *pp;
    ownLength = *(u16 *)(base + 0x31A);
    if (ownLength == 0)
        return 1;
    if (length != ownLength)
        return 0;
    own = base + 796;
    mask = base + 828;
    for (i = 0; i < length; i++) {
        u32 maskByte = fn_02395334(mask);
        u32 byte;
        u32 ownByte;
        mask++;
        byte = fn_02395334(ssid);
        ssid++;
        ownByte = fn_02395334(own);
        own++;
        if ((byte | maskByte) != (ownByte | maskByte))
            return 0;
    }
    return 1;
}

/* WElement2RateSet: fold a supported-rates element into the basic/supported
 * bit masks (bit 15: a rate without a bit; bit 7 of the rate: basic). */
void fn_02396440(unsigned char *element, u16 *rateSet) {
    u32 i;
    u32 count;
    unsigned char *rates;
    u16 *table;

    rateSet[0] = 0;
    rateSet[1] = 0;
    count = fn_02395334(element + 1);
    i = 0;
    table = unk_27D663C;
    rates = element + 2;
    for (; i < count; i++) {
        u32 rate = fn_02395334(rates + i);
        u32 index = (rate & 0x7F) - 1;
        u32 bit;
        if (index < 0x78 && (bit = table[index]) != 0xFF) {
            *(rateSet + 1) |= 1u << bit;
            if (rate & 0x80)
                rateSet[0] |= 1u << bit;
        } else {
            *(rateSet + 1) |= 0x8000;
            if (rate & 0x80)
                rateSet[0] |= 0x8000;
        }
    }
}

/* WCalcManRate: rate of management frames, 10 (1 Mbit/s) or 20 (2 Mbit/s). */
int fn_023963F0(void) {
    int rate;
    int base = *(int *)0x0380FFF4;
    u16 *param;
    u16 *bss;

    param = (u16 *)(base + 0x200);
    rate = param[0x7A];
    switch (rate) {
    case 0:
        bss = (u16 *)(base + 0x300);
        if ((bss[0x2E] & 1) != 0)
            return 10;
        break;
    case 1:
        return 10;
    default:
        break;
    }
    return 20;
}
