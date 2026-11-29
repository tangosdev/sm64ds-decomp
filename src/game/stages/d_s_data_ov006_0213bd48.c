#include "types.h"

#pragma define_section sec_data_w13b814 ".data.w13b814"                                            \
                                        ".data.w13b814"                                            \
                                        ".data.w13b814" far_data
#pragma section sec_data_w13b814 begin

typedef struct {
    u32 w[7];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sCardHandPayouts;

Lay0 sCardHandPayouts = {{
    0x00000000,
    0x00000002,
    0x00000003,
    0x00000004,
    0x00000006,
    0x00000008,
    0x00000010,
}};

#pragma section sec_data_w13b814 end
