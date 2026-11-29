#include "types.h"

#pragma define_section sec_data_gap55 ".data.gap55"                                                \
                                      ".data.gap55"                                                \
                                      ".data.gap55" far_data
#pragma section sec_data_gap55 begin

typedef struct {
    u32 w[4];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTS11dScMgJump_c;

Lay0 _ZTS11dScMgJump_c = {{
    0x53643131,
    0x4a674d63,
    0x5f706d75,
    0x00000063,
}};

#pragma section sec_data_gap55 end
