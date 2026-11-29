#include "types.h"

#pragma define_section sec_data_w10bb7c ".data.w10bb7c"                                            \
                                        ".data.w10bb7c"                                            \
                                        ".data.w10bb7c" far_data
#pragma section sec_data_w10bb7c begin

typedef struct {
    u32 w[2];
} Lay0;
typedef struct {
    u32 w[6];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZN3OAM7VS_TIMEE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZN3OAM10VS_TIME_UPE;

Lay0 _ZN3OAM7VS_TIMEE = {{
    0x41f040f8,
    0xfffff1bc,
}};
Lay1 _ZN3OAM10VS_TIME_UPE = {{
    0x81d040f8,
    0x0000c1d4,
    0x81f040f8,
    0x0000c1d8,
    0x801040f8,
    0xffffc1dc,
}};

#pragma section sec_data_w10bb7c end
