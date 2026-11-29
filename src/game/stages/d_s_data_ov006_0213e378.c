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
    void *f020;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_0213e378;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI15dScMgRoulette_c[];

Lay0 data_ov006_0213e378 = {
    0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000200,
    0x00000000, 0x00000000, &_ZTI15dScMgRoulette_c[0],
};
