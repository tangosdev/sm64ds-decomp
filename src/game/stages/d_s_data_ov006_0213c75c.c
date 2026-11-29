#include "types.h"

#pragma define_section sec_data_gap52 ".data.gap52"                                                \
                                      ".data.gap52"                                                \
                                      ".data.gap52" far_data
#pragma section sec_data_gap52 begin

typedef struct {
    u32 w[2];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_0213c75c;

Lay0 data_ov006_0213c75c = {{
    0x6d5f696b,
    0x00757a69,
}};

#pragma section sec_data_gap52 end
