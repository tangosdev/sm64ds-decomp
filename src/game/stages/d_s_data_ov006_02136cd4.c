#include "types.h"

#pragma define_section sec_data_gap22 ".data.gap22"                                                \
                                      ".data.gap22"                                                \
                                      ".data.gap22" far_data
#pragma section sec_data_gap22 begin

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
extern Lay0 sPachinkoBallSprites;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_02136ce8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov006_02136ce0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov006_02136cd8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov006_02136cf0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 data_ov006_02136cfc;

Lay0 sPachinkoBallSprites = {
    &data_ov006_02136cd8,
};
Lay1 data_ov006_02136ce8 = {{
    0x81f000f0,
    0xffff1000,
}};
Lay2 data_ov006_02136ce0 = {{
    0x41fc80f0,
    0xffff1006,
}};
Lay3 data_ov006_02136cd8 = {{
    0x81f000f8,
    0xffff1010,
}};
Lay4 data_ov006_02136cf0 = {
    &data_ov006_02136ce8,
    &data_ov006_02136cfc,
    &data_ov006_02136ce0,
};
Lay5 data_ov006_02136cfc = {{
    0x81f880f0,
    0x00001004,
    0x400580f0,
    0xffff1006,
}};

#pragma section sec_data_gap22 end
