#include "types.h"

#pragma define_section sec_data_gap58 ".data.gap58"                                                \
                                      ".data.gap58"                                                \
                                      ".data.gap58" far_data
#pragma section sec_data_gap58 begin

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay1;
typedef struct {
    u32 w[3];
} Lay2;
typedef struct {
    u32 w[5];
} Lay3;
typedef struct {
    u32 w[5];
} Lay4;
typedef struct {
    u32 w[16];
} Lay5;
typedef struct {
    u32 w[18];
} Lay6;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI14dScMgMemory2_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 sMemory2CardPositionsPerDifficulty;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 sMemory2FlipFrameTimes;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 sMemory2CardNcgByLanguage;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 _ZTS14dScMgMemory2_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 data_ov006_0213d384;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 data_ov006_0213d3c4;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI19dScMgSingle3DBase_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0213d40c[];

Lay0 _ZTI14dScMgMemory2_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS14dScMgMemory2_c,
    &_ZTI19dScMgSingle3DBase_c[0],
};
Lay1 sMemory2CardPositionsPerDifficulty = {
    &data_ov006_0213d384,
    &data_ov006_0213d3c4,
    &data_ov006_0213d40c[0],
};
Lay2 sMemory2FlipFrameTimes = {{
    0x00060008,
    0x00060004,
    0x00180018,
}};
Lay3 sMemory2CardNcgByLanguage = {{
    0x000000ba,
    0x000000bc,
    0x000000b7,
    0x000000b8,
    0x000000b9,
}};
Lay4 _ZTS14dScMgMemory2_c = {{
    0x53643431,
    0x4d674d63,
    0x726f6d65,
    0x635f3279,
    0x00000000,
}};
Lay5 data_ov006_0213d384 = {{
    0x00a80050,
    0x00a80070,
    0x00a80090,
    0x00a800b0,
    0x00780050,
    0x00780070,
    0x00780090,
    0x007800b0,
    0x00480050,
    0x00480070,
    0x00480090,
    0x004800b0,
    0x00180050,
    0x00180070,
    0x00180090,
    0x001800b0,
}};
Lay6 data_ov006_0213d3c4 = {{
    0x00900030,
    0x00900050,
    0x00900070,
    0x00900090,
    0x009000b0,
    0x009000d0,
    0x00600030,
    0x00600050,
    0x00600070,
    0x00600090,
    0x006000b0,
    0x006000d0,
    0x00300030,
    0x00300050,
    0x00300070,
    0x00300090,
    0x003000b0,
    0x003000d0,
}};

#pragma section sec_data_gap58 end
