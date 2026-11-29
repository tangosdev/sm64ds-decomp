#include "types.h"

#pragma define_section sec_data_gap2 ".data.gap2"                                                  \
                                     ".data.gap2"                                                  \
                                     ".data.gap2" far_data
#pragma section sec_data_gap2 begin

typedef struct {
    u32 w[1];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov014_02114768;

Lay0 data_ov014_02114768 = {{
    0x01000000,
}};

#pragma section sec_data_gap2 end
