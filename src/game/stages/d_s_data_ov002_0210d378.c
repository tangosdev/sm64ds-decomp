#include "types.h"

#pragma define_section sec_data_w10bb7c ".data.w10bb7c"                                            \
                                        ".data.w10bb7c"                                            \
                                        ".data.w10bb7c" far_data
#pragma section sec_data_w10bb7c begin

typedef struct {
    u32 w[10];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZN3OAM8VS_GO_ESE;

Lay0 _ZN3OAM8VS_GO_ESE = {{
    0x001940ec,
    0x00003012,
    0x801980f4,
    0x00003032,
    0xc1e140f0,
    0x00003008,
    0x81d880ec,
    0x00003010,
    0x01d8400c,
    0xffff3090,
}};

#pragma section sec_data_w10bb7c end
