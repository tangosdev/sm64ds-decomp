#include "types.h"

#pragma define_section sec_data_gap54 ".data.gap54"                                                \
                                      ".data.gap54"                                                \
                                      ".data.gap54" far_data
#pragma section sec_data_gap54 begin

typedef struct {
    u32 f000;
    void *f004;
    u32 f008;
    void *f00c;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sEsp3DMaterialAnim;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0212e5c4[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0212e5f0[];

Lay0 sEsp3DMaterialAnim = {
    0x00000028,
    &data_ov006_0212e5c4[0],
    0x00000001,
    &data_ov006_0212e5f0[0],
};

#pragma section sec_data_gap54 end
