#include "types.h"

#pragma define_section sec_data_gap10b ".data.gap10b"                                              \
                                       ".data.gap10b"                                              \
                                       ".data.gap10b" far_data
#pragma section sec_data_gap10b begin

typedef struct {
    u32 w[18];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_02134274;

Lay0 data_ov006_02134274 = {{
    0x01f400f5,
    0x000011ee,
    0x01fa0000,
    0x000011ef,
    0x01fd00f7,
    0x000011ee,
    0x00010000,
    0x000011ee,
    0x01f100ff,
    0x000011ee,
    0x01f90005,
    0x000011ee,
    0x000200f9,
    0x000011ee,
    0x01f500fa,
    0x000011ef,
    0x01fa00f3,
    0xffff11ef,
}};

#pragma section sec_data_gap10b end
