/* storage 0x02380194 runtime 0x037F802C size 0x7C + 1 pool word, wram ARM.
 * Nibble CRC. The table is crc16_table (0x0380581C). Incoming a4 is ignored
 * until the first nibble, which reloads it from *a2 (the caller leaves r3
 * garbage). The shift is written as a narrowed >> 4: that spelling is the
 * same 16-bit extract as (x << 12) >> 16, and it is what puts zero in r4,
 * the table in r5, and the shift temp in lr. */

typedef unsigned short u16;

static const u16 crc16_table[16] = {
    0x0000, 0xCC01, 0xD801, 0x1400, 0xF001, 0x3C00, 0x2800, 0xE401,
    0xA001, 0x6C00, 0x7800, 0xB401, 0x5000, 0x9C01, 0x8801, 0x4400
};



unsigned int fn_02380194(unsigned int result, unsigned short *a2, int a3, int a4) {
    unsigned short *end = (unsigned short *)((char *)a2 + (a3 & ~1));
    unsigned int v5 = 0;
    int zero = 0;
    while (a2 < end) {
        if (v5 == 0)
            a4 = *a2;
        result = (unsigned short)(crc16_table[result & 0xF] ^ (unsigned short)((unsigned int)result >> 4) ^ crc16_table[((a4 >> v5) & 0xF)]);
        v5 += 4;
        if (v5 >= 16) {
            v5 = zero;
            a2++;
        }
    }
    return result;
}
