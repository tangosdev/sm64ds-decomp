#include "types.h"

#pragma define_section sec_data_gap45 ".data.gap45"                                                \
                                      ".data.gap45"                                                \
                                      ".data.gap45" far_data
#pragma section sec_data_gap45 begin

typedef struct {
    u32 w[2];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_0213add8;

Lay0 data_ov006_0213add8 = {{
    0x79655f6d,
    0x00725f65,
}};

#pragma section sec_data_gap45 end
