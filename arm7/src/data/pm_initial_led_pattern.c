/* storage 0x0238DFEC (runtime 0x03805E84): initial LED pattern/state value,
 * consumers SPI_pm.c / SPI_pm_util.c.  Mutable initialized data. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed short s16;
typedef signed char s8;

u32 pm_initial_led_pattern = 1;
