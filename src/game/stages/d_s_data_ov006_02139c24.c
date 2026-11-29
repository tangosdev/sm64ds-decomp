#include "types.h"

#pragma define_section sec_data_gap33 ".data.gap33"                                                \
                                      ".data.gap33"                                                \
                                      ".data.gap33" far_data
#pragma section sec_data_gap33 begin

typedef struct {
    void *f000;
} Lay0;
typedef struct {
    u32 w[4];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sSnowballBreakableSprite;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_02139c28;

Lay0 sSnowballBreakableSprite = {
    &data_ov006_02139c28,
};
Lay1 data_ov006_02139c28 = {{
    0x81f040f8,
    0x000010e0,
    0x41f04002,
    0xffff1120,
}};

#pragma section sec_data_gap33 end
