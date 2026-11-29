#include "types.h"

#pragma define_section sec_data_w10bb7c ".data.w10bb7c"                                            \
                                        ".data.w10bb7c"                                            \
                                        ".data.w10bb7c" far_data
#pragma section sec_data_w10bb7c begin

typedef struct {
    u32 w[16];
} Lay0;
typedef struct {
    u32 w[18];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZN3OAM23VS_NEW_STAR_APPEARED_FRE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZN3OAM18VS_GET_THE_STAR_FRE;

Lay0 _ZN3OAM23VS_NEW_STAR_APPEARED_FRE = {{
    0x818b40f8,
    0x0000b180,
    0x81c340f8,
    0x0000b187,
    0x81f300ed,
    0x00009117,
    0x81a340f8,
    0x0000b183,
    0x41e300f8,
    0x0000b18b,
    0x801540f8,
    0x0000b18d,
    0x803540f8,
    0x0000b191,
    0x805540f8,
    0xffffb195,
}};
Lay1 _ZN3OAM18VS_GET_THE_STAR_FRE = {{
    0x804300e8,
    0x0000911b,
    0x406380e8,
    0x0000911f,
    0x40434008,
    0x0000919b,
    0x00630008,
    0x0000919f,
    0xc18940f0,
    0x0000a100,
    0xc1c940f0,
    0x0000a108,
    0x406a00f0,
    0x0000a1c5,
    0x406a0000,
    0x0000a1c7,
    0xc00140f0,
    0xffffa10f,
}};

#pragma section sec_data_w10bb7c end
