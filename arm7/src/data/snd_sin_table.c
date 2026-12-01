/* storage 0x0238D9A4 (runtime 0x0380583C): sine approximation table.
 * Consumer: 0238385C.c sinusoid helper.  Genuine SND utility table. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed short s16;
typedef signed char s8;

static const s8 SinTable[33] = {
    0, 6, 12, 19, 25, 31, 37, 43, 49, 54, 60, 65,
    71, 76, 81, 85, 90, 94, 98, 102, 106, 109, 112, 115,
    117, 120, 122, 123, 125, 126, 126, 127, 127
};
