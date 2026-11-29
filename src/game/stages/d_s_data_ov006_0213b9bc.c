#include "types.h"

#pragma define_section sec_data_w13b814 ".data.w13b814"                                            \
                                        ".data.w13b814"                                            \
                                        ".data.w13b814" far_data
#pragma section sec_data_w13b814 begin

typedef struct {
    u32 w[1];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sBomroomBombFrameCounts;

Lay0 sBomroomBombFrameCounts = {{
    0x06040402,
}};

#pragma section sec_data_w13b814 end
