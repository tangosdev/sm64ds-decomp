/* storage 0x023A4584: MPKEY_ADRS (multiparent-key MAC address), genuine Marionea form u16[3].
 * aligned(4): retail rounds each 6-byte address up with 2 padding bytes. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed short s16;
typedef signed char s8;

const u16 MPKEY_ADRS[3] __attribute__((aligned(4))) = { 0x0903, 0x00BF, 0x1000 };
