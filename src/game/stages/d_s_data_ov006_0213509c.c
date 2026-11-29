#include "types.h"

#pragma define_section sec_data_gap18 ".data.gap18"                                                \
                                      ".data.gap18"                                                \
                                      ".data.gap18" far_data
#pragma section sec_data_gap18 begin

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;
typedef struct {
    u32 w[4];
} Lay1;
typedef struct {
    u32 w[4];
} Lay2;
typedef struct {
    u32 w[4];
} Lay3;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_0213509c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_021350a8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov006_021350b8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov006_021350c8;

Lay0 data_ov006_0213509c = {
    &data_ov006_021350b8,
    &data_ov006_021350a8,
    &data_ov006_021350c8,
};
Lay1 data_ov006_021350a8 = {{
    0x41f800f8,
    0x000010c4,
    0x81f040f8,
    0xffff2122,
}};
Lay2 data_ov006_021350b8 = {{
    0x41f800f8,
    0x000010c4,
    0x81f040f8,
    0xffff0122,
}};
Lay3 data_ov006_021350c8 = {{
    0x41f800f8,
    0x000010c4,
    0x81f040f8,
    0xffff1122,
}};

#pragma section sec_data_gap18 end
