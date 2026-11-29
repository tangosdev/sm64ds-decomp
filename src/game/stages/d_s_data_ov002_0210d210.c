#include "types.h"

#pragma define_section sec_data_w10bb7c ".data.w10bb7c"                                            \
                                        ".data.w10bb7c"                                            \
                                        ".data.w10bb7c" far_data
#pragma section sec_data_w10bb7c begin

typedef struct {
    u32 w[16];
} Lay0;
typedef struct {
    u32 w[16];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZN3OAM15VS_GET_THE_STARE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZN3OAM20VS_NEW_STAR_APPEAREDE;

Lay0 _ZN3OAM15VS_GET_THE_STARE = {{
    0x803300e7,
    0x0000911b,
    0x405380e7,
    0x0000911f,
    0x40334007,
    0x0000919b,
    0x00530007,
    0x0000919f,
    0xc19340f0,
    0x0000a100,
    0xc1d340f0,
    0x0000a108,
    0x801300f0,
    0x0000a110,
    0x805f80f0,
    0xffffa114,
}};
Lay1 _ZN3OAM20VS_NEW_STAR_APPEAREDE = {{
    0x818b40f8,
    0x0000b180,
    0x81e940f8,
    0x0000b187,
    0x81c600ed,
    0x00009117,
    0x81a340f8,
    0x0000b183,
    0x800940f8,
    0x0000b18b,
    0x802940f8,
    0x0000b18f,
    0x804940f8,
    0x0000b193,
    0x406900f8,
    0xffffb197,
}};

#pragma section sec_data_w10bb7c end
