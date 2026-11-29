#include "types.h"

#pragma define_section sec_data_gap54 ".data.gap54"                                                \
                                      ".data.gap54"                                                \
                                      ".data.gap54" far_data
#pragma section sec_data_gap54 begin

typedef struct {
    u32 f000;
    void *f004;
    void *f008;
    void *f00c;
    u32 f010;
    void *f014;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sEsp3DTextureAnim;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0212e584[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0212e580[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0212e62c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_0212e5a8[];

Lay0 sEsp3DTextureAnim = {
    0x00000078, &data_ov006_0212e584[0], &data_ov006_0212e580[0], &data_ov006_0212e62c[0],
    0x00000001, &data_ov006_0212e5a8[0],
};

#pragma section sec_data_gap54 end
