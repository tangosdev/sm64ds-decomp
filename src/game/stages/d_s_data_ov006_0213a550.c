#include "types.h"

#pragma define_section sec_data_gap38 ".data.gap38"                                                \
                                      ".data.gap38"                                                \
                                      ".data.gap38" far_data
#pragma section sec_data_gap38 begin

typedef struct {
    u32 w[2];
} Lay0;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
} Lay1;
typedef struct {
    u32 w[4];
} Lay2;
typedef struct {
    u32 w[8];
} Lay3;
typedef struct {
    u32 w[8];
} Lay4;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_0213a550;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 sAmidaLaneWantSprites;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov006_0213a558;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov006_0213a578;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov006_0213a598;

Lay0 data_ov006_0213a550 = {{
    0x81f000f0,
    0xffff2026,
}};
Lay1 sAmidaLaneWantSprites = {
    &data_ov006_0213a598,
    &data_ov006_0213a550,
    &data_ov006_0213a578,
    &data_ov006_0213a558,
};
Lay2 data_ov006_0213a558 = {{
    0x81f000e8,
    0x00004013,
    0x41f04008,
    0xffff4093,
}};
Lay3 data_ov006_0213a578 = {{
    0x81e800e8,
    0x0000300b,
    0x800880e8,
    0x0000300f,
    0x41e84008,
    0x0000308b,
    0x00084008,
    0xffff308f,
}};
Lay4 data_ov006_0213a598 = {{
    0x81e800e8,
    0x00001000,
    0x800880e8,
    0x00001004,
    0x41e84008,
    0x00001080,
    0x00084008,
    0xffff1084,
}};

#pragma section sec_data_gap38 end
