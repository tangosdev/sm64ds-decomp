#include "types.h"

#pragma define_section sec_data_gap21 ".data.gap21"                                                \
                                      ".data.gap21"                                                \
                                      ".data.gap21" far_data
#pragma section sec_data_gap21 begin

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
extern Lay0 data_ov006_02136974;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_02136980;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov006_02136990;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov006_021369a0;

Lay0 data_ov006_02136974 = {
    &data_ov006_02136990,
    &data_ov006_02136980,
    &data_ov006_021369a0,
};
Lay1 data_ov006_02136980 = {{
    0x41f800f8,
    0x000010c0,
    0x81f040f8,
    0xffff2122,
}};
Lay2 data_ov006_02136990 = {{
    0x41f800f8,
    0x000010c0,
    0x81f040f8,
    0xffff0122,
}};
Lay3 data_ov006_021369a0 = {{
    0x41f800f8,
    0x000010c0,
    0x81f040f8,
    0xffff1122,
}};

#pragma section sec_data_gap21 end
