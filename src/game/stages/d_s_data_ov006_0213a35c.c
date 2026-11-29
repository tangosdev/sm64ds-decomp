#include "types.h"

#pragma define_section sec_data_gap38 ".data.gap38"                                                \
                                      ".data.gap38"                                                \
                                      ".data.gap38" far_data
#pragma section sec_data_gap38 begin

typedef struct {
    void *f000;
} Lay0;
typedef struct {
    u32 w[3];
} Lay1;
typedef struct {
    u32 w[5];
} Lay2;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sAmidaSideSprite;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_0213a360;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov006_0213a36c;

Lay0 sAmidaSideSprite = {
    &data_ov006_0213a360,
};
Lay1 data_ov006_0213a360 = {{
    0x81f480ec,
    0x00000017,
    0x400480ec,
}};
Lay2 data_ov006_0213a36c = {{
    0x00000019,
    0x01f4400c,
    0x0000001a,
    0x0004000c,
    0xffff001c,
}};

#pragma section sec_data_gap38 end
