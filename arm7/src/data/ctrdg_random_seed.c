/* storage 0x0238DFC4 (runtime 0x03805E5C): linear congruential random seed,
 * initialized to 0x12345678.  Consumer: 02383828.c multiplies by 0x19660D
 * and adds 0x3C6EF35F per draw.  Mutable initialized data. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed short s16;
typedef signed char s8;

u32 ctrdg_random_seed = 0x12345678;
