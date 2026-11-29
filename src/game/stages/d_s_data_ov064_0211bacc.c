#include "types.h"

#pragma define_section sec_data_amiliftClps ".data.amiliftClps"                                    \
                                            ".data.amiliftClps"                                    \
                                            ".data.amiliftClps" far_data
#pragma section sec_data_amiliftClps begin

typedef struct {
    u32 w[8];
} Lay0;
typedef struct {
    u32 w[8];
} Lay1;
typedef struct {
    u32 w[8];
} Lay2;
typedef struct {
    u32 w[8];
} Lay3;
typedef struct {
    u32 w[8];
} Lay4;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov064_0211bb2c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov064_0211bb0c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov064_0211baec;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov064_0211bacc;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov064_0211bb4c;

Lay0 data_ov064_0211bb2c = {{
    0x53504c43,
    0x00010008,
    0x01000fc0,
    0x000000ff,
    0xffffffff,
    0xffffffff,
    0xffffffff,
    0xffffffff,
}};
Lay1 data_ov064_0211bb0c = {{
    0x53504c43,
    0x00020008,
    0x00000fc4,
    0x000000ff,
    0x00000fc0,
    0x000000ff,
    0xffffffff,
    0xffffffff,
}};
Lay2 data_ov064_0211baec = {{
    0x53504c43,
    0x00010008,
    0x00002fc0,
    0x000000ff,
    0xffffffff,
    0xffffffff,
    0xffffffff,
    0xffffffff,
}};
Lay3 data_ov064_0211bacc = {{
    0x53504c43,
    0x00020008,
    0x00002fc0,
    0x000000ff,
    0x00000fc0,
    0x000000ff,
    0xffffffff,
    0xffffffff,
}};
Lay4 data_ov064_0211bb4c = {{
    0x53504c43,
    0x00020008,
    0x00000fc0,
    0x000000ff,
    0x00000fc4,
    0x000000ff,
    0xffffffff,
    0xffffffff,
}};

#pragma section sec_data_amiliftClps end
