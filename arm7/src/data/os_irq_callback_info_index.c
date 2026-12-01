/* storage 0x0238DF48 (runtime 0x03805DE0): IRQ bit positions for the
 * DMA0-3, Timer0-3 and VBlank callbacks, genuine os_irqTable.c.
 * Mutable in the original (plain static u16 array). */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed short s16;
typedef signed char s8;

static u16 OSi_IrqCallbackInfoIndex[9] = {
    8, 9, 10, 11, 3, 4, 5, 6, 0
};
