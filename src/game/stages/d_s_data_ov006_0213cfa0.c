#include "types.h"

#pragma define_section sec_data_gap58 ".data.gap58"                                                \
                                      ".data.gap58"                                                \
                                      ".data.gap58" far_data
#pragma section sec_data_gap58 begin

typedef struct {
    u32 w[8];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sLuigiBg1NcgPath;

Lay0 sLuigiBg1NcgPath = {{
    0x2f474d2f,
    0x64325f64,
    0x5f676d5f,
    0x6c5f6762,
    0x69676975,
    0x636e5f31,
    0x69622e67,
    0x0000006e,
}};

#pragma section sec_data_gap58 end
