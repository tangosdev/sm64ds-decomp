#include "types.h"

#pragma define_section sec_data_gap32 ".data.gap32"                                                \
                                      ".data.gap32"                                                \
                                      ".data.gap32" far_data
#pragma section sec_data_gap32 begin

typedef struct {
    void *f000;
} Lay0;
typedef struct {
    u32 w[2];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sRouletteRacerSprites;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_02138c40;

Lay0 sRouletteRacerSprites = {
    &data_ov006_02138c40,
};
Lay1 data_ov006_02138c40 = {{
    0x41f800f8,
    0xffff0008,
}};

#pragma section sec_data_gap32 end
