#include "types.h"

#pragma define_section sec_data_w10bb7c ".data.w10bb7c"                                            \
                                        ".data.w10bb7c"                                            \
                                        ".data.w10bb7c" far_data
#pragma section sec_data_w10bb7c begin

typedef struct {
    u32 w[2];
} Lay0;
typedef struct {
    u32 w[12];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZN3OAM10VS_TIME_DEE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZN3OAM13VS_TIME_UP_DEE;

Lay0 _ZN3OAM10VS_TIME_DEE = {{
    0x41f040f8,
    0xfffff1bc,
}};
Lay1 _ZN3OAM13VS_TIME_UP_DEE = {{
    0x81ac40f8,
    0x0000c1cb,
    0x81cc40f8,
    0x0000c1cf,
    0x81ec40f8,
    0x0000c1d3,
    0x800c40f8,
    0x0000c1d7,
    0x802c40f8,
    0x0000c1db,
    0x004c80f8,
    0xffffc1df,
}};

#pragma section sec_data_w10bb7c end
