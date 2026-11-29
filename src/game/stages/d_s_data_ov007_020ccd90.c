#include "types.h"

#pragma define_section sec_rodata_gap11 ".rodata.gap11"                                            \
                                        ".rodata.gap11"                                            \
                                        ".rodata.gap11" far_data
#pragma section sec_rodata_gap11 begin

typedef struct {
    u32 w[1];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov007_020ccd90;

Lay0 data_ov007_020ccd90 = {{
    0x00001000,
}};

#pragma section sec_rodata_gap11 end
