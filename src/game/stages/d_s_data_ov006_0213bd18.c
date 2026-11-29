#include "types.h"

#pragma define_section sec_data_w13b814 ".data.w13b814"                                            \
                                        ".data.w13b814"                                            \
                                        ".data.w13b814" far_data
#pragma section sec_data_w13b814 begin

typedef struct {
    u32 w[6];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sCardFaceWeights;

Lay0 sCardFaceWeights = {{
    0x00000005,
    0x00000005,
    0x00000005,
    0x00000005,
    0x00000005,
    0x00000005,
}};

#pragma section sec_data_w13b814 end
