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
extern Lay0 data_ov006_021369b0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_021369bc;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov006_021369cc;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov006_021369dc;

Lay0 data_ov006_021369b0 = {
    &data_ov006_021369cc,
    &data_ov006_021369bc,
    &data_ov006_021369dc,
};
Lay1 data_ov006_021369bc = {{
    0x41f800f8,
    0x000011d4,
    0x81f040f8,
    0xffff2122,
}};
Lay2 data_ov006_021369cc = {{
    0x41f800f8,
    0x000011d4,
    0x81f040f8,
    0xffff0122,
}};
Lay3 data_ov006_021369dc = {{
    0x41f800f8,
    0x000011d4,
    0x81f040f8,
    0xffff1122,
}};

#pragma section sec_data_gap21 end
