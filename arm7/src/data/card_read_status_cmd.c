/* storage 0x0238DAF4 (runtime 0x0380598C): CARD SPI read-status command byte.
 * Consumer: CARDi_CommandCheckBusy / read-status path.
 * aligned(4): retail padding rounds each 1-byte command buffer up to 4. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed short s16;
typedef signed char s8;

const u8 card_read_status_command __attribute__((aligned(4))) = 0x05;
