/* storage 0x0238DAF0 (runtime 0x03805988): CARD SPI write-enable command byte.
 * Address taken as a 1-byte command buffer by the CARD SPI code.
 * aligned(4): retail places it after the 19-byte attack_table with 1 padding byte. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed short s16;
typedef signed char s8;

const u8 card_write_enable_command __attribute__((aligned(4))) = 0x06;
