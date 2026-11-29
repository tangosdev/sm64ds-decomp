#include "types.h"

#pragma define_section sec_data_gap31 ".data.gap31"                                                \
                                      ".data.gap31"                                                \
                                      ".data.gap31" far_data
#pragma section sec_data_gap31 begin

typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
} Lay0;
typedef struct {
    u32 w[6];
} Lay1;
typedef struct {
    u32 w[6];
} Lay2;
typedef struct {
    u32 w[6];
} Lay3;
typedef struct {
    u32 w[6];
} Lay4;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sSmartballLineSpritesItalian;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_02138218;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov006_02138200;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov006_02138230;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov006_02138248;

Lay0 sSmartballLineSpritesItalian = {
    &data_ov006_02138230,
    &data_ov006_02138218,
    &data_ov006_02138200,
    &data_ov006_02138248,
};
Lay1 data_ov006_02138218 = {{
    0x41d840fc,
    0x000061fc,
    0x500840fc,
    0x000061fc,
    0x01f840fc,
    0xffff61fd,
}};
Lay2 data_ov006_02138200 = {{
    0x81d800d8,
    0x00006084,
    0xb0080008,
    0x00006084,
    0x81f000f0,
    0xffff6084,
}};
Lay3 data_ov006_02138230 = {{
    0x41fd80d8,
    0x00006107,
    0x61fd8008,
    0x00006107,
    0x01fd80f8,
    0xffff6127,
}};
Lay4 data_ov006_02138248 = {{
    0x900800d8,
    0x00006084,
    0xa1d80008,
    0x00006084,
    0x91f000f0,
    0xffff6084,
}};

#pragma section sec_data_gap31 end
