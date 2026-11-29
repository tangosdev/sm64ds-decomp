#include "types.h"

#pragma define_section sec_rodata_gap4 ".rodata.gap4"                                              \
                                       ".rodata.gap4"                                              \
                                       ".rodata.gap4" far_data
#pragma section sec_rodata_gap4 begin

typedef struct {
    u32 w[1];
} Lay0;
typedef struct {
    u32 w[1];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov007_020cccd4;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov007_020cccd8;

#pragma explicit_zero_data on
Lay0 data_ov007_020cccd4 = {0};
#pragma explicit_zero_data off
#pragma explicit_zero_data on
Lay1 data_ov007_020cccd8 = {0};
#pragma explicit_zero_data off

#pragma section sec_rodata_gap4 end
