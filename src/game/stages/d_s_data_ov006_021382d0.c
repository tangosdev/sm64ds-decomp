#include "types.h"

#pragma define_section sec_data_gap31 ".data.gap31"                                                \
                                      ".data.gap31"                                                \
                                      ".data.gap31" far_data
#pragma section sec_data_gap31 begin

typedef struct {
    u32 w[2];
} Lay0;
typedef struct {
    u32 w[2];
} Lay1;
typedef struct {
    u32 w[2];
} Lay2;
typedef struct {
    void *f000;
    void *f004;
} Lay3;
typedef struct {
    u32 w[2];
} Lay4;
typedef struct {
    u32 w[2];
} Lay5;
typedef struct {
    void *f000;
    void *f004;
} Lay6;
typedef struct {
    u32 w[2];
} Lay7;
typedef struct {
    u32 w[2];
} Lay8;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay9;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_02138310;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_02138308;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov006_02138300;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 sSmartballBallSpritesAlt;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov006_021382f0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 data_ov006_021382e8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 sSmartballBallSprites;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay7 data_ov006_021382d8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay8 data_ov006_021382d0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay9 sSmartballAnaSprites;

Lay0 data_ov006_02138310 = {{
    0x81f000f0,
    0xffff3004,
}};
Lay1 data_ov006_02138308 = {{
    0x81f000f0,
    0xffff3084,
}};
Lay2 data_ov006_02138300 = {{
    0x81f000f0,
    0xffff3000,
}};
Lay3 sSmartballBallSpritesAlt = {
    &data_ov006_021382f0,
    &data_ov006_021382e8,
};
Lay4 data_ov006_021382f0 = {{
    0x41f800f8,
    0xffff4088,
}};
Lay5 data_ov006_021382e8 = {{
    0x41f800f8,
    0xffff111a,
}};
Lay6 sSmartballBallSprites = {
    &data_ov006_021382d8,
    &data_ov006_021382d0,
};
Lay7 data_ov006_021382d8 = {{
    0x41f800f8,
    0xffff4088,
}};
Lay8 data_ov006_021382d0 = {{
    0x41f800f8,
    0xffff111a,
}};
Lay9 sSmartballAnaSprites = {
    &data_ov006_02138310,
    &data_ov006_02138308,
    &data_ov006_02138300,
};

#pragma section sec_data_gap31 end
