#include "types.h"

typedef struct {
    u32 w[8];
} Lay0;
typedef struct {
    u32 w[8];
} Lay1;
typedef struct {
    u32 w[8];
} Lay2;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sSnowballNcgPath;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 sSnowballBgNclPath;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 sSnowballNclPath;

Lay0 sSnowballNcgPath = {{
    0x2f474d2f,
    0x64325f64,
    0x5f676d5f,
    0x696b7579,
    0x616d6164,
    0x67636e5f,
    0x6e69622e,
    0x00000000,
}};
Lay1 sSnowballBgNclPath = {{
    0x2f474d2f,
    0x64325f64,
    0x5f676d5f,
    0x795f6762,
    0x64696b75,
    0x5f616d61,
    0x2e6c636e,
    0x006e6962,
}};
Lay2 sSnowballNclPath = {{
    0x2f474d2f,
    0x64325f64,
    0x5f676d5f,
    0x696b7579,
    0x616d6164,
    0x6c636e5f,
    0x6e69622e,
    0x00000000,
}};
