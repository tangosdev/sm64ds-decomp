#include "types.h"

#pragma define_section sec_data_gap43 ".data.gap43"                                                \
                                      ".data.gap43"                                                \
                                      ".data.gap43" far_data
#pragma section sec_data_gap43 begin

typedef struct {
    void *f000;
} Lay0;
typedef struct {
    u32 w[2];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sSlotLamp2Sprite;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_0213ac40;

Lay0 sSlotLamp2Sprite = {
    &data_ov006_0213ac40,
};
Lay1 data_ov006_0213ac40 = {{
    0x81f000f0,
    0xffff5074,
}};

#pragma section sec_data_gap43 end
