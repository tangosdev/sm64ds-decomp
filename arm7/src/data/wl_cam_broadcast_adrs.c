/* storage 0x023A4894 (runtime 0x027D680C): second broadcast-address-shaped
 * u16[3], passed by CAM init as CAM_InitElement(0, BC_ADRS).  Distinct retail
 * copy from 027D64F4; exact original declaration unresolved. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed short s16;
typedef signed char s8;

static const u16 cam_broadcast_adrs[3] __attribute__((aligned(4))) = { 0xFFFF, 0xFFFF, 0xFFFF };
