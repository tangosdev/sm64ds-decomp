#include "types.h"

#pragma define_section sec_data_gap43 ".data.gap43"                                                \
                                      ".data.gap43"                                                \
                                      ".data.gap43" far_data
#pragma section sec_data_gap43 begin

typedef struct {
    u32 w[2];
} Lay0;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay1;
typedef struct {
    u32 w[6];
} Lay2;
typedef struct {
    u32 w[8];
} Lay3;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_0213abd8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_0213abe0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov006_0213abec;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov006_0213ac04;

Lay0 data_ov006_0213abd8 = {{
    0xc1e000e0,
    0xffff0000,
}};
Lay1 data_ov006_0213abe0 = {
    &data_ov006_0213abd8,
    &data_ov006_0213abec,
    &data_ov006_0213ac04,
};
Lay2 data_ov006_0213abec = {{
    0x81f080e8,
    0x00000022,
    0x41f00008,
    0x000000a2,
    0x01f800e0,
    0xffff0003,
}};
Lay3 data_ov006_0213ac04 = {{
    0x800080e8,
    0x00000024,
    0x40000008,
    0x000000a4,
    0x000000e0,
    0x00000004,
    0x001080f8,
    0xffff0066,
}};

#pragma section sec_data_gap43 end
