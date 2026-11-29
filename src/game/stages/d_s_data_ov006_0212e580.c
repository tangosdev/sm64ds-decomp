#include "types.h"

#pragma define_section sec_rodata_gap1 ".rodata.gap1"                                              \
                                       ".rodata.gap1"                                              \
                                       ".rodata.gap1" far_data
#pragma section sec_rodata_gap1 begin

typedef struct {
    u32 w[1];
} Lay0;
typedef struct {
    u32 w[1];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_0212e580;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_0212e584;

#pragma explicit_zero_data on
Lay0 data_ov006_0212e580 = {0};
#pragma explicit_zero_data off
Lay1 data_ov006_0212e584 = {{
    0x00001000,
}};

#pragma section sec_rodata_gap1 end
