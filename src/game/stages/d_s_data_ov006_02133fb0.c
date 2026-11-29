#include "types.h"

#pragma define_section sec_data_gap6 ".data.gap6"                                                  \
                                     ".data.gap6"                                                  \
                                     ".data.gap6" far_data
#pragma section sec_data_gap6 begin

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
    u32 w[4];
} Lay3;
typedef struct {
    u32 w[4];
} Lay4;
typedef struct {
    u32 w[4];
} Lay5;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
    void *f014;
} Lay6;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_02134000;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_02133ff0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov006_02133fe0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov006_02133fd0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov006_02133fc0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 data_ov006_02133fb0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 sCardPayoutRowSprites;

Lay0 data_ov006_02134000 = {{
    0x81e040f8,
    0x00000000,
    0x800040f8,
    0xffff0004,
}};
Lay1 data_ov006_02133ff0 = {{
    0x81e040f8,
    0x00000040,
    0x800040f8,
    0xffff0044,
}};
Lay2 data_ov006_02133fe0 = {{
    0x81e040f8,
    0x00000080,
    0x800040f8,
    0xffff0084,
}};
Lay3 data_ov006_02133fd0 = {{
    0x81e040f8,
    0x000000c0,
    0x800040f8,
    0xffff00c4,
}};
Lay4 data_ov006_02133fc0 = {{
    0x81e040f8,
    0x00000100,
    0x800040f8,
    0xffff0104,
}};
Lay5 data_ov006_02133fb0 = {{
    0x81e040f8,
    0x00000140,
    0x800040f8,
    0xffff0144,
}};
Lay6 sCardPayoutRowSprites = {
    &data_ov006_02134000, &data_ov006_02133ff0, &data_ov006_02133fe0,
    &data_ov006_02133fd0, &data_ov006_02133fc0, &data_ov006_02133fb0,
};

#pragma section sec_data_gap6 end
