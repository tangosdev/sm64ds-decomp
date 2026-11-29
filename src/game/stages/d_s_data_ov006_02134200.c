#include "types.h"

#pragma define_section sec_data_gap9b ".data.gap9b"                                                \
                                      ".data.gap9b"                                                \
                                      ".data.gap9b" far_data
#pragma section sec_data_gap9b begin

typedef struct {
    u32 w[4];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_02134200;

Lay0 data_ov006_02134200 = {{
    0x01f800f8,
    0x000011ef,
    0x01fd0000,
    0xffff11ef,
}};

#pragma section sec_data_gap9b end
