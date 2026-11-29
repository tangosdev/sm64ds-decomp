#include "types.h"

#pragma define_section sec_data_gap18 ".data.gap18"                                                \
                                      ".data.gap18"                                                \
                                      ".data.gap18" far_data
#pragma section sec_data_gap18 begin

typedef struct {
    void *f000;
    void *f004;
} Lay0;
typedef struct {
    u32 w[8];
} Lay1;
typedef struct {
    u32 w[8];
} Lay2;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sPanelHudSprites;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_0213505c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov006_0213507c;

Lay0 sPanelHudSprites = {
    &data_ov006_0213505c,
    &data_ov006_0213507c,
};
Lay1 data_ov006_0213505c = {{
    0x81c040f8,
    0x00000080,
    0x81e040f8,
    0x00000084,
    0x800040f8,
    0x00000088,
    0x802040f8,
    0xffff008c,
}};
Lay2 data_ov006_0213507c = {{
    0x81c040f8,
    0x000000c0,
    0x81e040f8,
    0x000000c4,
    0x800040f8,
    0x000000c8,
    0x802040f8,
    0xffff00cc,
}};

#pragma section sec_data_gap18 end
