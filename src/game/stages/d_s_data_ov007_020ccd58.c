#include "types.h"

#pragma define_section sec_rodata_gap8 ".rodata.gap8"                                              \
                                       ".rodata.gap8"                                              \
                                       ".rodata.gap8" far_data
#pragma section sec_rodata_gap8 begin

typedef struct {
    u32 w[1];
} Lay0;
typedef struct {
    u32 w[1];
} Lay1;
typedef struct {
    u32 w[1];
} Lay2;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov007_020ccd5c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov007_020ccd58;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov007_020ccd60;

Lay0 data_ov007_020ccd5c = {{
    0x00001000,
}};
Lay1 data_ov007_020ccd58 = {{
    0x00001000,
}};
Lay2 data_ov007_020ccd60 = {{
    0x00001000,
}};

#pragma section sec_rodata_gap8 end
