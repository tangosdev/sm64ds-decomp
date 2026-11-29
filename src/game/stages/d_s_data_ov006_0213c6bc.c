#include "types.h"

#pragma define_section sec_data_w13b814 ".data.w13b814"                                            \
                                        ".data.w13b814"                                            \
                                        ".data.w13b814" far_data
#pragma section sec_data_w13b814 begin

typedef struct {
    u32 w[2];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_0213c6bc;

Lay0 data_ov006_0213c6bc = {{
    0x6f6d6168,
    0x0000006e,
}};

#pragma section sec_data_w13b814 end
