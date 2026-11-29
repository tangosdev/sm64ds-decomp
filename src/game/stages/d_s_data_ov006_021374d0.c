#include "types.h"

#pragma define_section sec_data_gap27 ".data.gap27"                                                \
                                      ".data.gap27"                                                \
                                      ".data.gap27" far_data
#pragma section sec_data_gap27 begin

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
    void *f000;
    void *f004;
    void *f008;
} Lay3;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_021374e0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_021374d8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov006_021374d0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov006_021374e8;

Lay0 data_ov006_021374e0 = {{
    0xc1f080e0,
    0xffff0014,
}};
Lay1 data_ov006_021374d8 = {{
    0xc1f080e0,
    0xffff4014,
}};
Lay2 data_ov006_021374d0 = {{
    0xc1f080e0,
    0xffff5014,
}};
Lay3 data_ov006_021374e8 = {
    &data_ov006_021374e0,
    &data_ov006_021374d8,
    &data_ov006_021374d0,
};

#pragma section sec_data_gap27 end
