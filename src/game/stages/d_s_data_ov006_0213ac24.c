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
extern Lay0 sPachinkoDecoSprite;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_0213ac28;

Lay0 sPachinkoDecoSprite = {
    &data_ov006_0213ac28,
};
Lay1 data_ov006_0213ac28 = {{
    0xc1e88000,
    0xffff211c,
}};

#pragma section sec_data_gap43 end
