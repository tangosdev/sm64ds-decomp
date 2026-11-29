#include "types.h"

#pragma define_section sec_rodata_gap13 ".rodata.gap13"                                            \
                                        ".rodata.gap13"                                            \
                                        ".rodata.gap13" far_data
#pragma section sec_rodata_gap13 begin

typedef struct {
    u32 w[1];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov007_020ccdb8;

#pragma explicit_zero_data on
Lay0 data_ov007_020ccdb8 = {0};
#pragma explicit_zero_data off

#pragma section sec_rodata_gap13 end
