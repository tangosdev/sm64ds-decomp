#include "types.h"

#pragma define_section sec_data_gap38 ".data.gap38"                                                \
                                      ".data.gap38"                                                \
                                      ".data.gap38" far_data
#pragma section sec_data_gap38 begin

typedef struct {
    void *f000;
    u32 f004;
    void *f008;
    u32 f00c;
    void *f010;
    u32 f014;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_0213a314;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02139f1c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02139eec[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov006_02139fac[];

Lay0 data_ov006_0213a314 = {
    &data_ov006_02139f1c[0], 0x00000005, &data_ov006_02139eec[0], 0x00000005,
    &data_ov006_02139fac[0], 0x00000000,
};

#pragma section sec_data_gap38 end
