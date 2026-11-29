#include "types.h"

#pragma define_section sec_data_gap31 ".data.gap31"                                                \
                                      ".data.gap31"                                                \
                                      ".data.gap31" far_data
#pragma section sec_data_gap31 begin

typedef struct {
    void *f000;
    void *f004;
} Lay0;
typedef struct {
    u32 w[2];
} Lay1;
typedef struct {
    void *f000;
    void *f004;
} Lay2;
typedef struct {
    u32 w[2];
} Lay3;
typedef struct {
    u32 w[2];
} Lay4;
typedef struct {
    void *f000;
    void *f004;
} Lay5;
typedef struct {
    u32 w[2];
} Lay6;
typedef struct {
    u32 w[2];
} Lay7;
typedef struct {
    u32 w[4];
} Lay8;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sSmartballWingSprites;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_0213767c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 sSmartballKinokoTurnSprites;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov006_0213766c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov006_02137664;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 sSmartballKinokoSprites;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 data_ov006_02137654;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay7 data_ov006_0213764c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay8 data_ov006_0213768c;

Lay0 sSmartballWingSprites = {
    &data_ov006_0213768c,
    &data_ov006_0213767c,
};
Lay1 data_ov006_0213767c = {{
    0x81fc00f0,
    0xffff115a,
}};
Lay2 sSmartballKinokoTurnSprites = {
    &data_ov006_0213766c,
    &data_ov006_02137664,
};
Lay3 data_ov006_0213766c = {{
    0x41f800f8,
    0xffff00c8,
}};
Lay4 data_ov006_02137664 = {{
    0x81f000f0,
    0xffff1192,
}};
Lay5 sSmartballKinokoSprites = {
    &data_ov006_02137654,
    &data_ov006_0213764c,
};
Lay6 data_ov006_02137654 = {{
    0x41f800f8,
    0xffff008a,
}};
Lay7 data_ov006_0213764c = {{
    0x81f000f0,
    0xffff1192,
}};
Lay8 data_ov006_0213768c = {{
    0x81fc00f0,
    0x00004180,
    0x01fc80f8,
    0xffff311c,
}};

#pragma section sec_data_gap31 end
