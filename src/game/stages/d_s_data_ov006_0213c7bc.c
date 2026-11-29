#include "types.h"

#pragma define_section sec_data_gap54 ".data.gap54"                                                \
                                      ".data.gap54"                                                \
                                      ".data.gap54" far_data
#pragma section sec_data_gap54 begin

typedef struct {
    u32 w[3];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_0213c7bc;

Lay0 data_ov006_0213c7bc = {{
    0x00600040,
    0x00600080,
    0x006000c0,
}};

#pragma section sec_data_gap54 end
