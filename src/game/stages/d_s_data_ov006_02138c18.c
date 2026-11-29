#include "types.h"

#pragma define_section sec_data_gap32 ".data.gap32"                                                \
                                      ".data.gap32"                                                \
                                      ".data.gap32" far_data
#pragma section sec_data_gap32 begin

typedef struct {
    void *f000;
} Lay0;
typedef struct {
    u32 w[8];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_02138c18;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_02138c1c;

Lay0 data_ov006_02138c18 = {
    &data_ov006_02138c1c,
};
Lay1 data_ov006_02138c1c = {{
    0x81e800ec,
    0x00000000,
    0x900880ec,
    0x00000000,
    0x41e8400c,
    0x00000004,
    0x0008400c,
    0xffff0024,
}};

#pragma section sec_data_gap32 end
