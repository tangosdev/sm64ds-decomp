#include "types.h"

#pragma define_section sec_data_gap49 ".data.gap49"                                                \
                                      ".data.gap49"                                                \
                                      ".data.gap49" far_data
#pragma section sec_data_gap49 begin

typedef struct {
    u32 w[1];
} Lay0;
typedef struct {
    u32 w[1];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sTrmp3DLives;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 sTrmp2Lives;

Lay0 sTrmp3DLives = {{
    0x00000003,
}};
Lay1 sTrmp2Lives = {{
    0x00000003,
}};

#pragma section sec_data_gap49 end
