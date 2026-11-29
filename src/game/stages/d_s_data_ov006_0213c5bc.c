#include "types.h"

#pragma define_section sec_data_w13b814 ".data.w13b814"                                            \
                                        ".data.w13b814"                                            \
                                        ".data.w13b814" far_data
#pragma section sec_data_w13b814 begin

typedef struct {
    u32 w[3];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_0213c5bc;

Lay0 data_ov006_0213c5bc = {{
    0x67636e5f,
    0x6e69622e,
    0x00000000,
}};

#pragma section sec_data_w13b814 end
