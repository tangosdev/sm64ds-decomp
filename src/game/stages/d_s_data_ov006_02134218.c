#include "types.h"

#pragma define_section sec_data_gap10 ".data.gap10"                                                \
                                      ".data.gap10"                                                \
                                      ".data.gap10" far_data
#pragma section sec_data_gap10 begin

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;
typedef struct {
    u32 w[10];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_02134218;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_02134224;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02134274[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02134200[];

Lay0 data_ov006_02134218 = {
    &data_ov006_02134274[0],
    &data_ov006_02134224,
    &data_ov006_02134200[0],
};
Lay1 data_ov006_02134224 = {{
    0x01f500f7,
    0x000011ef,
    0x01fc00f1,
    0x000011ef,
    0x01fa0000,
    0x000011ef,
    0x000200fd,
    0x000011ef,
    0x000200f5,
    0xffff11ef,
}};

#pragma section sec_data_gap10 end
