#include "types.h"

typedef struct {
    u32 w[10];
} Lay0;
typedef struct {
    u32 w[12];
} Lay1;
typedef struct {
    u32 w[12];
} Lay2;
typedef struct {
    u32 w[12];
} Lay3;
typedef struct {
    u32 w[12];
} Lay4;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sSmartballLayoutNcgFmt;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 sSmartballBg2NscFmt;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 sSmartballBg1NscFmt;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 sSmartballLay0Bg1FrameNscPath;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 sSmartballLay0Bg2FrameNscPath;

Lay0 sSmartballLayoutNcgFmt = {{
    0x2f474d2f,
    0x64325f64,
    0x5f676d5f,
    0x72616d73,
    0x61625f74,
    0x6c5f6c6c,
    0x25307961,
    0x6e5f6431,
    0x622e6763,
    0x00006e69,
}};
Lay1 sSmartballBg2NscFmt = {{
    0x2f474d2f,
    0x64325f64,
    0x5f676d5f,
    0x735f6762,
    0x7472616d,
    0x6c61625f,
    0x616c5f6c,
    0x31253079,
    0x5f325f64,
    0x6e5f3030,
    0x622e6373,
    0x00006e69,
}};
Lay2 sSmartballBg1NscFmt = {{
    0x2f474d2f,
    0x64325f64,
    0x5f676d5f,
    0x735f6762,
    0x7472616d,
    0x6c61625f,
    0x616c5f6c,
    0x31253079,
    0x5f315f64,
    0x6e5f3030,
    0x622e6373,
    0x00006e69,
}};
Lay3 sSmartballLay0Bg1FrameNscPath = {{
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
    0x2e63736e,
    0x006e6962,
}};
Lay4 sSmartballLay0Bg2FrameNscPath = {{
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
    0x2e63736e,
    0x006e6962,
}};
