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
    void *f008;
} Lay3;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_02137a58;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_02137a50;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov006_02137a48;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov006_02137a60;

Lay0 data_ov006_02137a58 = {{
    0x81f000f0,
    0xffff7008,
}};
Lay1 data_ov006_02137a50 = {{
    0x41f800f8,
    0xffff70c2,
}};
Lay2 data_ov006_02137a48 = {{
    0x41f800f8,
    0xffff7118,
}};
Lay3 data_ov006_02137a60 = {
    &data_ov006_02137a58,
    &data_ov006_02137a50,
    &data_ov006_02137a48,
};

#pragma section sec_data_gap31 end
