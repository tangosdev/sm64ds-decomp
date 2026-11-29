#include "types.h"

#pragma define_section sec_data_gap54 ".data.gap54"                                                \
                                      ".data.gap54"                                                \
                                      ".data.gap54" far_data
#pragma section sec_data_gap54 begin

typedef struct {
    u32 w[4];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTS12dScMg3DEsp_c;

Lay0 _ZTS12dScMg3DEsp_c = {{
    0x53643231,
    0x33674d63,
    0x70734544,
    0x0000635f,
}};

#pragma section sec_data_gap54 end
