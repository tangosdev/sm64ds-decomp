#include "types.h"

#pragma define_section sec_data_gap54 ".data.gap54"                                                \
                                      ".data.gap54"                                                \
                                      ".data.gap54" far_data
#pragma section sec_data_gap54 begin

typedef struct {
    u32 w[5];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTS15dScMgHanachan_c;

Lay0 _ZTS15dScMgHanachan_c = {{
    0x53643531,
    0x48674d63,
    0x63616e61,
    0x5f6e6168,
    0x00000063,
}};

#pragma section sec_data_gap54 end
