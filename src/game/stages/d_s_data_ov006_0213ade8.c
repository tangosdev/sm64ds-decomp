#include "types.h"

#pragma define_section sec_data_gap45b ".data.gap45b"                                              \
                                       ".data.gap45b"                                              \
                                       ".data.gap45b" far_data
#pragma section sec_data_gap45b begin

typedef struct {
    u32 w[2];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_0213ade8;

Lay0 data_ov006_0213ade8 = {{
    0x79655f6d,
    0x006c5f65,
}};

#pragma section sec_data_gap45b end
