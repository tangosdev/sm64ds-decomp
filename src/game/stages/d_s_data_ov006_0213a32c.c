#include "types.h"

#pragma define_section sec_data_gap38 ".data.gap38"                                                \
                                      ".data.gap38"                                                \
                                      ".data.gap38" far_data
#pragma section sec_data_gap38 begin

typedef struct {
    void *f000;
} Lay0;
typedef struct {
    u32 w[2];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sAmidaWalkerSprite;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_0213a330;

Lay0 sAmidaWalkerSprite = {
    &data_ov006_0213a330,
};
Lay1 data_ov006_0213a330 = {{
    0x81f000f0,
    0xffff4013,
}};

#pragma section sec_data_gap38 end
