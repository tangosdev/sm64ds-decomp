/* storage 0x0238DBCC (runtime 0x03805A64): microphone sample bit-reordering
 * table, {mask, shift} pairs indexed indirectly by SPI_mic_interrupt.c.
 * No genuine SDK name recovered; grade: inferred constants. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed short s16;
typedef signed char s8;

static const struct {
    u32 mask;
    u32 shift;
} mic_bit_table[22] = {
    { 0x00000040, 6 },
    { 0x01000000, 24 },
    { 0x00080000, 19 },
    { 0x00100000, 20 },
    { 0x00040000, 18 },
    { 0x00000008, 3 },
    { 0x00000010, 4 },
    { 0x00000020, 5 },
    { 0x00000100, 8 },
    { 0x00000200, 9 },
    { 0x00000400, 10 },
    { 0x00000800, 11 },
    { 0x00001000, 12 },
    { 0x00002000, 13 },
    { 0x00000002, 1 },
    { 0x00000004, 2 },
    { 0x00000001, 0 },
    { 0x00010000, 16 },
    { 0x00400000, 22 },
    { 0x00000080, 7 },
    { 0x00020000, 17 },
    { 0x00800000, 23 }
};
