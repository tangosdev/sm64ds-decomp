#include "types.h"

#pragma define_section sec_data_gap31 ".data.gap31"                                                \
                                      ".data.gap31"                                                \
                                      ".data.gap31" far_data
#pragma section sec_data_gap31 begin

typedef struct {
    u32 w[2];
} Lay0;
typedef struct {
    u32 w[10];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_021379ac;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_021379b4;

Lay0 data_ov006_021379ac = {{
    0x41f400f8,
    0x0000410d,
}};
Lay1 data_ov006_021379b4 = {{
    0x000480f8,
    0x0000410f,
    0x000c00f8,
    0x00004110,
    0x000c0000,
    0x00003130,
    0x01ec00f8,
    0x0000410c,
    0x01ec0000,
    0xffff312c,
}};

#pragma section sec_data_gap31 end
