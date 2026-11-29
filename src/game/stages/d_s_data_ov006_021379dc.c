#include "types.h"

#pragma define_section sec_data_gap31 ".data.gap31"                                                \
                                      ".data.gap31"                                                \
                                      ".data.gap31" far_data
#pragma section sec_data_gap31 begin

typedef struct {
    void *f000;
} Lay0;
typedef struct {
    u32 w[2];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sSmartballSlotFrameSprite;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_021379e0;

Lay0 sSmartballSlotFrameSprite = {
    &data_ov006_021379e0,
};
Lay1 data_ov006_021379e0 = {{
    0x81f000f0,
    0xffff2108,
}};

#pragma section sec_data_gap31 end
