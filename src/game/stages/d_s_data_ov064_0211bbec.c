#include "types.h"

#pragma define_section sec_data_guraClps ".data.guraClps"                                          \
                                         ".data.guraClps"                                          \
                                         ".data.guraClps" far_data
#pragma section sec_data_guraClps begin

typedef struct {
    u32 w[5];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov064_0211bbec;

Lay0 data_ov064_0211bbec = {{
    0x53504c43,
    0x00010008,
    0x00004fc7,
    0x000000ff,
    0xffffffff,
}};

#pragma section sec_data_guraClps end
