#include "types.h"

typedef struct {
    u32 w[7];
} Lay0;
typedef struct {
    u32 w[7];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sFlowerNcgPath;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 sFlowerNclPath;

Lay0 sFlowerNcgPath = {{
    0x2f474d2f,
    0x64325f64,
    0x5f676d5f,
    0x776f6c66,
    0x6e5f7265,
    0x622e6763,
    0x00006e69,
}};
Lay1 sFlowerNclPath = {{
    0x2f474d2f,
    0x64325f64,
    0x5f676d5f,
    0x776f6c66,
    0x6e5f7265,
    0x622e6c63,
    0x00006e69,
}};
