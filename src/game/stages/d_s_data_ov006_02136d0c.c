#include "types.h"

#pragma define_section sec_data_gap22 ".data.gap22"                                                \
                                      ".data.gap22"                                                \
                                      ".data.gap22" far_data
#pragma section sec_data_gap22 begin

typedef struct {
    u32 w[2];
} Lay0;
typedef struct {
    u32 w[2];
} Lay1;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay2;
typedef struct {
    u32 w[4];
} Lay3;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_02136d0c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_02136d14;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov006_02136d1c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov006_02136d28;

Lay0 data_ov006_02136d0c = {{
    0x41fc80f0,
    0xffff1006,
}};
Lay1 data_ov006_02136d14 = {{
    0x81f000f0,
    0xffff1007,
}};
Lay2 data_ov006_02136d1c = {
    &data_ov006_02136d14,
    &data_ov006_02136d28,
    &data_ov006_02136d0c,
};
Lay3 data_ov006_02136d28 = {{
    0x81f880f0,
    0x0000100b,
    0x400580f0,
    0xffff1006,
}};

#pragma section sec_data_gap22 end
