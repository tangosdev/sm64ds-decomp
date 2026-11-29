#include "types.h"

#pragma define_section sec_data_m11Rest ".data.m11Rest"                                            \
                                        ".data.m11Rest"                                            \
                                        ".data.m11Rest" far_data
#pragma section sec_data_m11Rest begin

typedef struct {
    u32 w[3];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov035_02112c4c;

#pragma explicit_zero_data on
Lay0 data_ov035_02112c4c = {0};
#pragma explicit_zero_data off

#pragma section sec_data_m11Rest end
