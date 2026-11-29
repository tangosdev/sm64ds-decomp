#include "types.h"

#pragma define_section sec_data_w13b814 ".data.w13b814"                                            \
                                        ".data.w13b814"                                            \
                                        ".data.w13b814" far_data
#pragma section sec_data_w13b814 begin

typedef struct {
    u32 w[5];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTS14dScMgD3DBase_c;

Lay0 _ZTS14dScMgD3DBase_c = {{
    0x53643431,
    0x44674d63,
    0x61424433,
    0x635f6573,
    0x00000000,
}};

#pragma section sec_data_w13b814 end
