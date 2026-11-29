#include "types.h"

#pragma define_section sec_data_guraClps ".data.guraClps"                                          \
                                         ".data.guraClps"                                          \
                                         ".data.guraClps" far_data
#pragma section sec_data_guraClps begin

typedef struct {
    u32 w[8];
} Lay0;
typedef struct {
    u32 w[8];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov064_0211bbac;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov064_0211bbcc;

Lay0 data_ov064_0211bbac = {{
    0x53504c43,
    0x00020008,
    0x00000fc4,
    0x000000ff,
    0x00000fc0,
    0x000000ff,
    0xffffffff,
    0xffffffff,
}};
Lay1 data_ov064_0211bbcc = {{
    0x53504c43,
    0x00020008,
    0x00001fc0,
    0x000000ff,
    0x00001fc5,
    0x000000ff,
    0xffffffff,
    0xffffffff,
}};

#pragma section sec_data_guraClps end
