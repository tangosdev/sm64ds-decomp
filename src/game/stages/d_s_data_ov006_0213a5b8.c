#include "types.h"

#pragma define_section sec_data_gap38 ".data.gap38"                                                \
                                      ".data.gap38"                                                \
                                      ".data.gap38" far_data
#pragma section sec_data_gap38 begin

typedef struct {
    u32 w[2];
} Lay0;
typedef struct {
    u32 w[2];
} Lay1;
typedef struct {
    u32 w[2];
} Lay2;
typedef struct {
    u32 w[2];
} Lay3;
typedef struct {
    u32 w[2];
} Lay4;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
} Lay5;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_0213a5d8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_0213a5d0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov006_0213a5c8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov006_0213a5c0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov006_0213a5b8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 sCurlingBitSprites;

Lay0 data_ov006_0213a5d8 = {{
    0x01fc00fc,
    0xffff2048,
}};
Lay1 data_ov006_0213a5d0 = {{
    0x01fc00fc,
    0xffff2049,
}};
Lay2 data_ov006_0213a5c8 = {{
    0x01fc00fc,
    0xffff204a,
}};
Lay3 data_ov006_0213a5c0 = {{
    0x01fc00fc,
    0xffff204b,
}};
Lay4 data_ov006_0213a5b8 = {{
    0x01fc00fc,
    0xffff204c,
}};
Lay5 sCurlingBitSprites = {
    &data_ov006_0213a5d8, &data_ov006_0213a5d0, &data_ov006_0213a5c8,
    &data_ov006_0213a5c0, &data_ov006_0213a5b8,
};

#pragma section sec_data_gap38 end
