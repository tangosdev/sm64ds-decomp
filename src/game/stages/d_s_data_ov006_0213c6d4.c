#include "types.h"

#pragma define_section sec_data_gap51 ".data.gap51"                                                \
                                      ".data.gap51"                                                \
                                      ".data.gap51" far_data
#pragma section sec_data_gap51 begin

typedef struct {
    u32 w[2];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_0213c6d4;

Lay0 data_ov006_0213c6d4 = {{
    0x00600060,
    0x006000a0,
}};

#pragma section sec_data_gap51 end
