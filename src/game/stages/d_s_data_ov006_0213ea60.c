#include "types.h"

typedef struct {
    u32 f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
    u32 f01c;
    u32 f020;
    u32 f024;
    u32 f028;
    u32 f02c;
    u32 f030;
    u32 f034;
    u32 f038;
    u32 f03c;
    u32 f040;
    void *f044;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_0213ea60;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI12dScMgSlot3_c[];

Lay0 data_ov006_0213ea60 = {
    0x81e840e8, 0x000000c0, 0x400800e8, 0x000000c4, 0x41e840f8, 0x00000100,
    0x000840f8, 0x00000104, 0x81e84000, 0x000000c6, 0x40080000, 0x000000ca,
    0x41e84010, 0x00000106, 0x00084010, 0xffff010a, 0x00000000, &_ZTI12dScMgSlot3_c[0],
};
