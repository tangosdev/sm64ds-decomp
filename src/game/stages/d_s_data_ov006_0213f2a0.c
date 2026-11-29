#include "types.h"

typedef struct {
    u32 w[7];
} Lay0;
typedef struct {
    u32 w[12];
} Lay1;
typedef struct {
    u32 w[12];
} Lay2;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sSmartballResultNclPath;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 sSmartballLay0Bg1FrameNcgPath;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 sSmartballLay0Bg2FrameNcgPath;

Lay0 sSmartballResultNclPath = {{
    0x2f474d2f,
    0x64325f64,
    0x5f676d5f,
    0x75736572,
    0x6e5f746c,
    0x622e6c63,
    0x00006e69,
}};
Lay1 sSmartballLay0Bg1FrameNcgPath = {{
    0x2f474d2f,
    0x64325f64,
    0x5f676d5f,
    0x735f6762,
    0x7472616d,
    0x6c61625f,
    0x616c5f6c,
    0x5f303079,
    0x72665f31,
    0x5f656d61,
    0x2e67636e,
    0x006e6962,
}};
Lay2 sSmartballLay0Bg2FrameNcgPath = {{
    0x2f474d2f,
    0x64325f64,
    0x5f676d5f,
    0x735f6762,
    0x7472616d,
    0x6c61625f,
    0x616c5f6c,
    0x5f303079,
    0x72665f32,
    0x5f656d61,
    0x2e67636e,
    0x006e6962,
}};
