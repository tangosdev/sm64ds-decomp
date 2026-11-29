#include "types.h"

#pragma define_section sec_data_gap46 ".data.gap46"                                                \
                                      ".data.gap46"                                                \
                                      ".data.gap46" far_data
#pragma section sec_data_gap46 begin

typedef struct {
    u32 w[3];
} Lay0;
typedef struct {
    u32 w[7];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTV22dMg3DHeyhoObjAdapter_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTS22dMg3DHeyhoObjAdapter_c;

#pragma explicit_zero_data on
Lay0 _ZTV22dMg3DHeyhoObjAdapter_c = {0};
#pragma explicit_zero_data off
Lay1 _ZTS22dMg3DHeyhoObjAdapter_c = {{
    0x4d643232,
    0x48443367,
    0x6f687965,
    0x416a624f,
    0x74706164,
    0x635f7265,
    0x00000000,
}};

#pragma section sec_data_gap46 end
