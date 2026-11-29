#include "types.h"

#pragma define_section sec_data_w10bb7c ".data.w10bb7c"                                            \
                                        ".data.w10bb7c"                                            \
                                        ".data.w10bb7c" far_data
#pragma section sec_data_w10bb7c begin

typedef struct {
    u32 w[4];
} Lay0;
typedef struct {
    u32 w[8];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZN3OAM10VS_TIME_ESE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZN3OAM13VS_TIME_UP_ESE;

Lay0 _ZN3OAM10VS_TIME_ESE = {{
    0x41e840f8,
    0x0000f1ba,
    0x000840f8,
    0xfffff1be,
}};
Lay1 _ZN3OAM13VS_TIME_UP_ESE = {{
    0x81c840f8,
    0x0000c1d2,
    0x81e840f8,
    0x0000c1d6,
    0x800840f8,
    0x0000c1da,
    0x402800f8,
    0xffffc1de,
}};

#pragma section sec_data_w10bb7c end
