#include "types.h"

#pragma define_section sec_data_gap18 ".data.gap18"                                                \
                                      ".data.gap18"                                                \
                                      ".data.gap18" far_data
#pragma section sec_data_gap18 begin

typedef struct {
    u32 w[1];
} Lay0;
typedef struct {
    u32 w[3];
} Lay1;
typedef struct {
    u32 w[4];
} Lay2;
typedef struct {
    u32 w[4];
} Lay3;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_02134fe8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_02134fec;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov006_02134ff8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov006_02135008;

Lay0 data_ov006_02134fe8 = {{
    0x41f800f7,
}};
Lay1 data_ov006_02134fec = {{
    0x000011d2,
    0x81f000f0,
    0xffff2102,
}};
Lay2 data_ov006_02134ff8 = {{
    0x41f800f7,
    0x000011d2,
    0x81f000f0,
    0xffff0102,
}};
Lay3 data_ov006_02135008 = {{
    0x41f800f7,
    0x000011d2,
    0x81f000f0,
    0xffff1102,
}};

#pragma section sec_data_gap18 end
