#include "types.h"

#pragma define_section sec_data_gap31 ".data.gap31"                                                \
                                      ".data.gap31"                                                \
                                      ".data.gap31" far_data
#pragma section sec_data_gap31 begin

typedef struct {
    void *f000;
} Lay0;
typedef struct {
    u32 w[2];
} Lay1;
typedef struct {
    u32 w[2];
} Lay2;
typedef struct {
    u32 w[2];
} Lay3;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay4;
typedef struct {
    u32 w[4];
} Lay5;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sPachinkoBobOmbSprites;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_02137628;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov006_02137620;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov006_02137618;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 sSmartballPakkunSprites;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 data_ov006_0213763c;

Lay0 sPachinkoBobOmbSprites = {
    &data_ov006_02137618,
};
Lay1 data_ov006_02137628 = {{
    0x81f000f0,
    0xffff6188,
}};
Lay2 data_ov006_02137620 = {{
    0x81f000f0,
    0xffff6184,
}};
Lay3 data_ov006_02137618 = {{
    0x41f800f8,
    0xffff1114,
}};
Lay4 sSmartballPakkunSprites = {
    &data_ov006_02137620,
    &data_ov006_02137628,
    &data_ov006_0213763c,
};
Lay5 data_ov006_0213763c = {{
    0x81e800f0,
    0x0000118c,
    0x800880f0,
    0xffff1190,
}};

#pragma section sec_data_gap31 end
