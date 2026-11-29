#include "types.h"

typedef struct {
    u32 f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    void *f014;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTS13dScMgFlower_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI13dScMgFlower_c[];

Lay0 _ZTS13dScMgFlower_c = {
    0x53643331, 0x46674d63, 0x65776f6c, 0x00635f72, 0x00000000, &_ZTI13dScMgFlower_c[0],
};
