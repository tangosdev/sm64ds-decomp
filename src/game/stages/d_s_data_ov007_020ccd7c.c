#include "types.h"

#pragma define_section sec_rodata_gap10 ".rodata.gap10"                                            \
                                        ".rodata.gap10"                                            \
                                        ".rodata.gap10" far_data
#pragma section sec_rodata_gap10 begin

typedef struct {
    u32 w[1];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov007_020ccd7c;

Lay0 data_ov007_020ccd7c = {{
    0xffc50000,
}};

#pragma section sec_rodata_gap10 end
