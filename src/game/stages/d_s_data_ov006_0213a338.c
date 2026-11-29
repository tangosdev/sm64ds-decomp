#include "types.h"

#pragma define_section sec_data_gap38 ".data.gap38"                                                \
                                      ".data.gap38"                                                \
                                      ".data.gap38" far_data
#pragma section sec_data_gap38 begin

typedef struct {
    void *f000;
} Lay0;
typedef struct {
    u32 w[8];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sAmidaHurryButtonSprite;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_0213a33c;

Lay0 sAmidaHurryButtonSprite = {
    &data_ov006_0213a33c,
};
Lay1 data_ov006_0213a33c = {{
    0x81ec40f8,
    0x0000009b,
    0x000c80f8,
    0x0000009f,
    0x81e000f0,
    0x0000001b,
    0x800000f0,
    0xffff001c,
}};

#pragma section sec_data_gap38 end
