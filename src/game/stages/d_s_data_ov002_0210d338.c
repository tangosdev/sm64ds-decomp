#include "types.h"

#pragma define_section sec_data_w10bb7c ".data.w10bb7c"                                            \
                                        ".data.w10bb7c"                                            \
                                        ".data.w10bb7c" far_data
#pragma section sec_data_w10bb7c begin

typedef struct {
    u32 w[4];
} Lay0;
typedef struct {
    u32 w[12];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZN3OAM10VS_TIME_FRE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZN3OAM13VS_TIME_UP_FRE;

Lay0 _ZN3OAM10VS_TIME_FRE = {{
    0x41e840f8,
    0x0000f1ba,
    0x000840f8,
    0xfffff1be,
}};
Lay1 _ZN3OAM13VS_TIME_UP_FRE = {{
    0x81b440f8,
    0x0000c1cd,
    0x81d440f8,
    0x0000c1d1,
    0x81f440f8,
    0x0000c1d5,
    0x801440f8,
    0x0000c1d9,
    0x403400f8,
    0x0000c1dd,
    0x004480f8,
    0xffffc1df,
}};

#pragma section sec_data_w10bb7c end
