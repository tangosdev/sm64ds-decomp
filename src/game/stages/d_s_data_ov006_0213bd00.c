#include "types.h"

#pragma define_section sec_data_w13b814 ".data.w13b814"                                            \
                                        ".data.w13b814"                                            \
                                        ".data.w13b814" far_data
#pragma section sec_data_w13b814 begin

typedef struct {
    u32 w[6];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTS19dScMgSingle3DBase_c;

Lay0 _ZTS19dScMgSingle3DBase_c = {{
    0x53643931,
    0x53674d63,
    0x6c676e69,
    0x42443365,
    0x5f657361,
    0x00000063,
}};

#pragma section sec_data_w13b814 end
