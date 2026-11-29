#include "types.h"

typedef struct {
    u32 w[8];
} Lay0;
typedef struct {
    u32 w[8];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sSmartballResultBgNcgPath;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 sSmartballResultBgNscPath;

Lay0 sSmartballResultBgNcgPath = {{
    0x2f474d2f,
    0x64325f64,
    0x5f676d5f,
    0x725f6762,
    0x6c757365,
    0x636e5f74,
    0x69622e67,
    0x0000006e,
}};
Lay1 sSmartballResultBgNscPath = {{
    0x2f474d2f,
    0x64325f64,
    0x5f676d5f,
    0x725f6762,
    0x6c757365,
    0x736e5f74,
    0x69622e63,
    0x0000006e,
}};
