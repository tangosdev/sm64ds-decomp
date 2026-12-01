/* storage 0x023A459C (runtime 0x027D6514): genuine rate-bit-to-element table,
 * consumer wl_tx_ctrl.c.  aligned(4): follows the 6-byte MP_ADRS. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed short s16;
typedef signed char s8;

const u16 RateBit2Element[16] __attribute__((aligned(4))) = {
    0x0002, 0x0004, 0x000B, 0x000C, 0x0012, 0x0016, 0x0018, 0x0024,
    0x0030, 0x0048, 0x0060, 0x006C, 0x0000, 0x0000, 0x0000, 0x0000
};
