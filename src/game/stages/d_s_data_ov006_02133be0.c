#include "types.h"

#pragma define_section sec_data_gap4 ".data.gap4"                                                  \
                                     ".data.gap4"                                                  \
                                     ".data.gap4" far_data
#pragma section sec_data_gap4 begin

typedef struct {
    u32 w[4];
} Lay0;
typedef struct {
    u32 w[4];
} Lay1;
typedef struct {
    u32 w[4];
} Lay2;
typedef struct {
    u32 w[6];
} Lay3;
typedef struct {
    u32 w[6];
} Lay4;
typedef struct {
    u32 w[6];
} Lay5;
typedef struct {
    u32 w[6];
} Lay6;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_02133c00;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_02133be0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov006_02133bf0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov006_02133c28;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov006_02133c10;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 data_ov006_02133c40;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 data_ov006_02133c58;

Lay0 data_ov006_02133c00 = {{
    0xc1e84000,
    0x00003017,
    0xc1e840e0,
    0xffff408f,
}};
Lay1 data_ov006_02133be0 = {{
    0xc1e84000,
    0x00003017,
    0x800000e0,
    0xffff4012,
}};
Lay2 data_ov006_02133bf0 = {{
    0xc1e04000,
    0x00003016,
    0xc1e040e0,
    0xffff4097,
}};
Lay3 data_ov006_02133c28 = {{
    0xc1e04000,
    0x00003016,
    0x81e800e0,
    0x00004101,
    0x800880e0,
    0xffff4105,
}};
Lay4 data_ov006_02133c10 = {{
    0xc1e04000,
    0x00003016,
    0x81e800e0,
    0x00004081,
    0x800880e0,
    0xffff4085,
}};
Lay5 data_ov006_02133c40 = {{
    0x81e040f0,
    0x00004040,
    0x800040f0,
    0x00004044,
    0xc1e04000,
    0xffff3016,
}};
Lay6 data_ov006_02133c58 = {{
    0x81e040f0,
    0x00004000,
    0x800040f0,
    0x00004004,
    0xc1e04000,
    0xffff3016,
}};

#pragma section sec_data_gap4 end
