#include "types.h"

#pragma define_section sec_rodata_gap14 ".rodata.gap14"                                            \
                                        ".rodata.gap14"                                            \
                                        ".rodata.gap14" far_data
#pragma section sec_rodata_gap14 begin

typedef struct {
    u32 w[2];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov007_020cd03c;

Lay0 data_ov007_020cd03c = {{
    0x00000fc3,
    0x00001000,
}};

#pragma section sec_rodata_gap14 end
