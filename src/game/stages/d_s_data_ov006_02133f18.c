#include "types.h"

#pragma define_section sec_data_gap5 ".data.gap5"                                                  \
                                     ".data.gap5"                                                  \
                                     ".data.gap5" far_data
#pragma section sec_data_gap5 begin

typedef struct {
    void *f000;
} Lay0;
typedef struct {
    u32 w[2];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sMCarloHudSprite;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_02133f1c;

Lay0 sMCarloHudSprite = {
    &data_ov006_02133f1c,
};
Lay1 data_ov006_02133f1c = {{
    0x81f880f0,
    0xffff0100,
}};

#pragma section sec_data_gap5 end
