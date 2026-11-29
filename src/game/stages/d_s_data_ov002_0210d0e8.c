#include "types.h"

#pragma define_section sec_data_w10bb7c ".data.w10bb7c"                                            \
                                        ".data.w10bb7c"                                            \
                                        ".data.w10bb7c" far_data
#pragma section sec_data_w10bb7c begin

typedef struct {
    u32 w[18];
} Lay0;
typedef struct {
    u32 w[22];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZN3OAM23VS_NEW_STAR_APPEARED_DEE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZN3OAM18VS_GET_THE_STAR_DEE;

Lay0 _ZN3OAM23VS_NEW_STAR_APPEARED_DEE = {{
    0x818840f8,
    0x0000b180,
    0x81d900ed,
    0x00009117,
    0x81a040f8,
    0x0000b183,
    0x41c000f8,
    0x0000b187,
    0x01d080f8,
    0x0000b189,
    0x81fb40f8,
    0x0000b18a,
    0x801b40f8,
    0x0000b18e,
    0x803b40f8,
    0x0000b192,
    0x805b40f8,
    0xffffb196,
}};
Lay1 _ZN3OAM18VS_GET_THE_STAR_DEE = {{
    0x804000e8, 0x0000911b, 0x406080e8, 0x0000911f, 0x40404008, 0x0000919b, 0x00600008, 0x0000919f,
    0xc18c40f0, 0x0000a100, 0xc1cc40f0, 0x0000a108, 0x800c00f0, 0x0000a110, 0x802c80f0, 0x0000a114,
    0x406a80f0, 0x0000a116, 0x007280f0, 0x0000a1c5, 0x00728000, 0xffffa1c6,
}};

#pragma section sec_data_w10bb7c end
