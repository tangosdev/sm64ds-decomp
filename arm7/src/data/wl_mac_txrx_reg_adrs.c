/* storage 0x023A45FC (runtime 0x027D6574): MAC Tx/Rx register address table.
 * Note: retail entries 8/9 are 0x0130/0x0132, differing from some leak forms. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed short s16;
typedef signed char s8;

static const u16 macTxRxRegAdrs[16] = {
    0x0146, 0x0148, 0x014A, 0x014C, 0x0120, 0x0122, 0x0154, 0x0144,
    0x0130, 0x0132, 0x0140, 0x0142, 0x0038, 0x0124, 0x0128, 0x0150
};
