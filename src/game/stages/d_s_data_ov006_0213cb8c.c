#include "types.h"

#pragma define_section sec_data_gap55 ".data.gap55"                                                \
                                      ".data.gap55"                                                \
                                      ".data.gap55" far_data
#pragma section sec_data_gap55 begin

typedef struct {
    u32 w[3];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sJumpRenderScale;

Lay0 sJumpRenderScale = {{
    0x00002800,
    0x00002800,
    0x00001000,
}};

#pragma section sec_data_gap55 end
