#include "types.h"

typedef struct {
    u32 f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    void *f018;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov027_02113a74;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI10daPgDfdr_c[];

Lay0 data_ov027_02113a74 = {
    0x0000a000, 0xdd30dd30, 0x007d0000, 0x0000a000, 0x5d305d30, 0x00000000, &_ZTI10daPgDfdr_c[0],
};
