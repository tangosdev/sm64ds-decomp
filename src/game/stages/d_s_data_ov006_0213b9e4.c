#include "types.h"

#pragma define_section sec_data_w13b814 ".data.w13b814"                                            \
                                        ".data.w13b814"                                            \
                                        ".data.w13b814" far_data
#pragma section sec_data_w13b814 begin

typedef struct {
    u32 w[2];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_0213b9e4;

Lay0 data_ov006_0213b9e4 = {{
    0x15141311,
    0x00001716,
}};

#pragma section sec_data_w13b814 end
