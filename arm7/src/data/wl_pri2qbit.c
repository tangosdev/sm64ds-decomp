/* storage 0x023A4B04 (runtime 0x027D6A7C): priority-to-queue-bit table,
 * consumer wl_tx_ctrl.c ResetTxqPri.  Trailing 2 padding bytes are the end of
 * the main region, emitted by the linker script's final . = ALIGN(4). */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed short s16;
typedef signed char s8;

static const u16 Pri2QBit[3] = { 1, 4, 8 };
