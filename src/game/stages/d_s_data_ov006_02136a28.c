#include "types.h"

#pragma define_section sec_data_gap21 ".data.gap21"                                                \
                                      ".data.gap21"                                                \
                                      ".data.gap21" far_data
#pragma section sec_data_gap21 begin

typedef struct {
    u32 w[2];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_02136a28;

Lay0 data_ov006_02136a28 = {{
    0x91f000f0,
    0xffff0008,
}};

#pragma section sec_data_gap21 end
