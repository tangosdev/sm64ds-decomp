/* MSL default locale and the noconv codec, 0x0209a418..0x0209a5e4.
 * data_0209a414 (the empty string the locale's last slot points at) and
 * the two zero words at 0x0209a5e4 are all zero, so they stay in the gap:
 * a zero initializer would be .bss. Definition order is the size-sort
 * permutation that links in address order. */
#include "types.h"

extern int __mbtowc_noconv(unsigned short *dst, unsigned char *src, int flag);
extern int __wctomb_noconv(unsigned char *p, unsigned char v);
extern char data_0209a414[];
extern char data_0209a418[];
extern char data_0209a41c[];
extern void *data_0209a424[];
extern char data_0209a42c[];
extern char data_0209a444[];
extern char data_0209a450[];
extern unsigned short data_0209a4e8[];
extern char data_0209a490[];
extern char data_0209a55c[];

/* The noconv codec record: three words, then the class map. */
typedef struct {
    unsigned int word0;
    unsigned int word1;
    unsigned int word2;
    unsigned short *map;
} CodecMap;

char data_0209a444[12] = "%I:%M:%S %p";
char data_0209a418[4] = "%T";
char data_0209a41c[8] = "AM|PM";
char *data_0209a470[8] = {
    data_0209a41c, data_0209a450, data_0209a444, data_0209a42c,
    data_0209a418, data_0209a490, data_0209a55c, data_0209a414,
};
struct CodecMap data_0209a460 = {0x41, 0x3a, 0, data_0209a4e8};
char data_0209a450[16] = "%a %b %e %T %Y";
char data_0209a490[0x58] =
    "Sun|Sunday|Mon|Monday|Tue|Tuesday|Wed|Wednesday|Thu|Thursday|Fri|Friday|Sat|Saturday";
void *data_0209a438[3] = {data_0209a470, &data_0209a460, data_0209a424};
char data_0209a55c[0x88] =
    "Jan|January|Feb|February|Mar|March|Apr|April|May|May|Jun|June|Jul|July|Aug|August|Sep|September|Oct|October|Nov|November|Dec|December";
char data_0209a42c[12] = "%m/%d/%y";
unsigned short data_0209a4e8[58] = {
    0x2,  0x4,  0x6,  0x8,  0xa,  0xc,  0xe,  0x10, 0x12, 0x14, 0x16, 0x18, 0x1a, 0x1c, 0x1e,
    0x20, 0x22, 0x24, 0x26, 0x28, 0x2a, 0x2c, 0x2e, 0x30, 0x32, 0x34, 0x0,  0x0,  0x0,  0x0,
    0x0,  0x0,  0x1,  0x3,  0x5,  0x7,  0x9,  0xb,  0xd,  0xf,  0x11, 0x13, 0x15, 0x17, 0x19,
    0x1b, 0x1d, 0x1f, 0x21, 0x23, 0x25, 0x27, 0x29, 0x2b, 0x2d, 0x2f, 0x31, 0x33,
};
void *data_0209a424[2] = {
    (void *)__mbtowc_noconv,
    (void *)__wctomb_noconv,
};
