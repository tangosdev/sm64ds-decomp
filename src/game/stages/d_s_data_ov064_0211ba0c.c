#include "types.h"

#pragma define_section sec_data_coinClps ".data.coinClps"                                          \
                                         ".data.coinClps"                                          \
                                         ".data.coinClps" far_data
#pragma section sec_data_coinClps begin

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
extern Lay0 data_ov064_0211ba6c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov064_0211ba4c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov064_0211ba2c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov064_0211ba0c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov064_0211ba8c;

Lay0 data_ov064_0211ba6c = {{
    0x53504c43,
    0x00010008,
    0x00000fc5,
    0x000000ff,
    0xffffffff,
    0xffffffff,
    0xffffffff,
    0xffffffff,
}};
Lay1 data_ov064_0211ba4c = {{
    0x53504c43,
    0x00010008,
    0x00000fc0,
    0x000000ff,
    0xffffffff,
    0xffffffff,
    0xffffffff,
    0xffffffff,
}};
Lay2 data_ov064_0211ba2c = {{
    0x53504c43,
    0x00020008,
    0x00000fc0,
    0x000000ff,
    0x00000fc5,
    0x000000ff,
    0xffffffff,
    0xffffffff,
}};
Lay3 data_ov064_0211ba0c = {{
    0x53504c43,
    0x00020008,
    0x00000fc5,
    0x000000ff,
    0x00000fc0,
    0x000000ff,
    0xffffffff,
    0xffffffff,
}};
Lay4 data_ov064_0211ba8c = {{
    0x53504c43,
    0x00010008,
    0x01000fc0,
    0x000000ff,
    0xffffffff,
    0xffffffff,
    0xffffffff,
    0xffffffff,
}};

#pragma section sec_data_coinClps end
