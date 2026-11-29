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
    void *f028;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sSmartballCellStartOrder;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI16dScMgSmartball_c[];

Lay0 sSmartballCellStartOrder = {
    0x00000003,
    0x00000008,
    0x00000006,
    0x00000001,
    0x00000004,
    0x00000009,
    0x00000002,
    0x00000007,
    0x00000005,
    0x00000000,
    &_ZTI16dScMgSmartball_c[0],
};
