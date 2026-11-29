#include "types.h"

typedef struct {
    u32 w[3];
} Lay0;
typedef struct {
    u32 w[4];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern const Lay0 sMascotWalkerOffset;
/* local extern: symbols.txt spelling, header decl not usable here */
extern const Lay1 sDealerLampTimes;

const Lay0 sMascotWalkerOffset = {{
    0x00000000,
    0x00008000,
    0x00100000,
}};
const Lay1 sDealerLampTimes = {{
    0x001e0078,
    0x0078001e,
    0x001e001e,
    0x007800b4,
}};
