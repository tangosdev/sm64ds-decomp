#include "types.h"

#pragma define_section sec_data_w10bb7c ".data.w10bb7c"                                            \
                                        ".data.w10bb7c"                                            \
                                        ".data.w10bb7c" far_data
#pragma section sec_data_w10bb7c begin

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
    u32 w[8];
} Lay4;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov002_0210c3a8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov002_0210c3a0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov002_0210c398;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov002_0210c390;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov002_0210c3b0;

Lay0 data_ov002_0210c3a8 = {{
    0x01fc80f8,
    0xfffff1c8,
}};
Lay1 data_ov002_0210c3a0 = {{
    0x01fc80f8,
    0xffffe1c8,
}};
Lay2 data_ov002_0210c398 = {{
    0x01f840f8,
    0xfffff1e6,
}};
Lay3 data_ov002_0210c390 = {{
    0x01f840f8,
    0xffffe1e6,
}};
Lay4 data_ov002_0210c3b0 = {{
    0x01f084f8,
    0x0000e1c5,
    0x100884f8,
    0x0000e1c5,
    0x01f844f0,
    0x0000e1c6,
    0x21f84408,
    0xffffe1c6,
}};

#pragma section sec_data_w10bb7c end
