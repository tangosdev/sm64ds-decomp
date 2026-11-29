#include "types.h"

#pragma define_section sec_data_w10bb7c ".data.w10bb7c"                                            \
                                        ".data.w10bb7c"                                            \
                                        ".data.w10bb7c" far_data
#pragma section sec_data_w10bb7c begin

typedef struct {
    u32 w[6];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZN3OAM5VS_GOE;

Lay0 _ZN3OAM5VS_GOE = {{
    0xc1d840f0,
    0x0000300a,
    0x001840ec,
    0x00003012,
    0x801880f4,
    0xffff3032,
}};

#pragma section sec_data_w10bb7c end
