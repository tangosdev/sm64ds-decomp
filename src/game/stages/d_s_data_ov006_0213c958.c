#include "types.h"

#pragma define_section sec_data_gap54 ".data.gap54"                                                \
                                      ".data.gap54"                                                \
                                      ".data.gap54" far_data
#pragma section sec_data_gap54 begin

typedef struct {
    u32 w[1];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sHanaFieldWigglerCount;

Lay0 sHanaFieldWigglerCount = {{
    0x00000003,
}};

#pragma section sec_data_gap54 end
