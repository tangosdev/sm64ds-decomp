#include "types.h"

#pragma define_section sec_data_coinClps ".data.coinClps"                                          \
                                         ".data.coinClps"                                          \
                                         ".data.coinClps" far_data
#pragma section sec_data_coinClps begin

typedef struct {
    u32 w[4];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTS11daDonketu_c;

Lay0 _ZTS11daDonketu_c = {{
    0x61643131,
    0x6b6e6f44,
    0x5f757465,
    0x00000063,
}};

#pragma section sec_data_coinClps end
