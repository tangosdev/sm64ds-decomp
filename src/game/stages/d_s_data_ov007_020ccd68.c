#include "types.h"

#pragma define_section sec_rodata_gap9 ".rodata.gap9"                                              \
                                       ".rodata.gap9"                                              \
                                       ".rodata.gap9" far_data
#pragma section sec_rodata_gap9 begin

typedef struct {
    u32 w[1];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov007_020ccd68;

Lay0 data_ov007_020ccd68 = {{
    0xffc50000,
}};

#pragma section sec_rodata_gap9 end
