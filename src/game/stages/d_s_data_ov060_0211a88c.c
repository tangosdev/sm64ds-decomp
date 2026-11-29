#include "types.h"

typedef struct {
    void *f000;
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
extern Lay0 g_profile_KOOPA2BG;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z20daKpa2Bg_c_classInitv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI10daKpa2Bg_c[];

Lay0 g_profile_KOOPA2BG = {
    &_Z20daKpa2Bg_c_classInitv[0],
    0x009100a6,
    0x00000000,
    0x00000000,
    0x01388000,
    0x01388000,
    0x01388000,
    0x00000000,
    &_ZTI10daKpa2Bg_c[0],
};
