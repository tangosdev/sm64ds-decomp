#include "types.h"

#pragma define_section sec_rodata_gap20 ".rodata.gap20"                                            \
                                        ".rodata.gap20"                                            \
                                        ".rodata.gap20" far_data
#pragma section sec_rodata_gap20 begin

typedef struct {
    u32 w[6];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov007_020cdb1c;

Lay0 data_ov007_020cdb1c = {{
    0xfffffccd,
    0x00000000,
    0x000007f6,
    0xfffffec1,
    0xfffffacc,
    0x000000ab,
}};

#pragma section sec_rodata_gap20 end
