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
extern Lay0 sSlotLamp1Sprite;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_0213ac34;

Lay0 sSlotLamp1Sprite = {
    &data_ov006_0213ac34,
};
Lay1 data_ov006_0213ac34 = {{
    0xc1e000e0,
    0xffff5018,
}};

#pragma section sec_data_gap43 end
