#include "types.h"

#pragma define_section sec_data_gap54 ".data.gap54"                                                \
                                      ".data.gap54"                                                \
                                      ".data.gap54" far_data
#pragma section sec_data_gap54 begin

typedef struct {
    u32 w[5];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_0213c804;

Lay0 data_ov006_0213c804 = {{
    0x00400040,
    0x00400080,
    0x004000c0,
    0x00800060,
    0x008000a0,
}};

#pragma section sec_data_gap54 end
