#include "types.h"

#pragma define_section sec_data_gap31 ".data.gap31"                                                \
                                      ".data.gap31"                                                \
                                      ".data.gap31" far_data
#pragma section sec_data_gap31 begin

typedef struct {
    u32 w[1];
} Lay0;
typedef struct {
    u32 w[1];
} Lay1;
typedef struct {
    void *f000;
    void *f004;
} Lay2;
typedef struct {
    u32 w[2];
} Lay3;
typedef struct {
    u32 w[2];
} Lay4;
typedef struct {
    u32 w[2];
} Lay5;
typedef struct {
    u32 w[2];
} Lay6;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_021375e8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_021375e4;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 sPachinkoFlyerSprites;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov006_021375fc;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov006_021375ec;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 data_ov006_02137604;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 data_ov006_0213760c;

Lay0 data_ov006_021375e8 = {{
    0xffff1090,
}};
Lay1 data_ov006_021375e4 = {{
    0x91f000f0,
}};
Lay2 sPachinkoFlyerSprites = {
    &data_ov006_021375ec,
    &data_ov006_021375e4,
};
Lay3 data_ov006_021375fc = {{
    0x81f040f8,
    0xffff1111,
}};
Lay4 data_ov006_021375ec = {{
    0x81f000f0,
    0xffff1090,
}};
Lay5 data_ov006_02137604 = {{
    0x81f040f8,
    0xffff1151,
}};
Lay6 data_ov006_0213760c = {{
    0xa1f040f8,
    0xffff1111,
}};

#pragma section sec_data_gap31 end
