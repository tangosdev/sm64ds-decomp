#include "types.h"

#pragma define_section sec_data_w10bb7c ".data.w10bb7c"                                            \
                                        ".data.w10bb7c"                                            \
                                        ".data.w10bb7c" far_data
#pragma section sec_data_w10bb7c begin

typedef struct {
    u32 w[8];
} Lay0;
typedef struct {
    u32 w[8];
} Lay1;
typedef struct {
    u32 w[16];
} Lay2;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZN3OAM8VS_GO_DEE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZN3OAM8VS_GO_ITE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 _ZN3OAM8VS_GO_FRE;

Lay0 _ZN3OAM8VS_GO_DEE = {{
    0x002440ec,
    0x00003012,
    0x802480f4,
    0x00003032,
    0xc1cc40f0,
    0x00003007,
    0x800400f0,
    0xffff300e,
}};
Lay1 _ZN3OAM8VS_GO_ITE = {{
    0x001a40ec,
    0x00003012,
    0x801a80f4,
    0x00003032,
    0xc1d640f0,
    0x00003009,
    0x401680f0,
    0xffff3011,
}};
Lay2 _ZN3OAM8VS_GO_FRE = {{
    0xc1b440f0,
    0x00003004,
    0xc1f440f0,
    0x0000300c,
    0x403400f0,
    0x0000308c,
    0x004480f0,
    0x0000308e,
    0x40340000,
    0x0000308f,
    0x00448000,
    0x00003091,
    0x003c4010,
    0x000030b2,
    0x003c40e8,
    0xffff3092,
}};

#pragma section sec_data_w10bb7c end
