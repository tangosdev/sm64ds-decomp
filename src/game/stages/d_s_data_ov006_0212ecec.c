#include "types.h"

#pragma define_section sec_rodata_gap9 ".rodata.gap9"                                              \
                                       ".rodata.gap9"                                              \
                                       ".rodata.gap9" far_data
#pragma section sec_rodata_gap9 begin

typedef struct {
    u32 w[5];
} Lay0;
typedef struct {
    u32 w[5];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sPanelShakeOffsets;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_0212ed00;

Lay0 sPanelShakeOffsets = {{
    0x00000002,
    0xfffffffe,
    0x00000002,
    0xfffffffe,
    0x00000002,
}};
Lay1 data_ov006_0212ed00 = {{
    0x00000001,
    0xffffffff,
    0x00000001,
    0xffffffff,
    0x00000001,
}};

#pragma section sec_rodata_gap9 end
