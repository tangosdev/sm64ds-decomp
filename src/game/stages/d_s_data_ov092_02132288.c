#include "types.h"

#pragma define_section sec_data_gap_zts ".data.gap_zts"                                            \
                                        ".data.gap_zts"                                            \
                                        ".data.gap_zts" far_data
#pragma section sec_data_gap_zts begin

typedef struct {
    u32 w[3];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTS8daOnms_c;

Lay0 _ZTS8daOnms_c = {{
    0x4f616438,
    0x5f736d6e,
    0x00000063,
}};

#pragma section sec_data_gap_zts end
