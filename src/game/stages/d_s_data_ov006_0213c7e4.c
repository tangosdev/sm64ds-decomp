#include "types.h"

#pragma define_section sec_data_gap54 ".data.gap54"                                                \
                                      ".data.gap54"                                                \
                                      ".data.gap54" far_data
#pragma section sec_data_gap54 begin

typedef struct {
    u32 w[4];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_0213c7e4;

Lay0 data_ov006_0213c7e4 = {{
    0x00400060,
    0x004000a0,
    0x00800060,
    0x008000a0,
}};

#pragma section sec_data_gap54 end
