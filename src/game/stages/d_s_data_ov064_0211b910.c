#include "types.h"

#pragma define_section sec_data_coinClps ".data.coinClps"                                          \
                                         ".data.coinClps"                                          \
                                         ".data.coinClps" far_data
#pragma section sec_data_coinClps begin

typedef struct {
    u32 w[4];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTS12daBDonketu_c;

Lay0 _ZTS12daBDonketu_c = {{
    0x61643231,
    0x6e6f4442,
    0x7574656b,
    0x0000635f,
}};

#pragma section sec_data_coinClps end
