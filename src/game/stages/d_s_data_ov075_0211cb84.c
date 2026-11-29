#include "types.h"

#pragma define_section sec_data_entry_sprite_gap9 ".data.entry_sprite_gap9"                        \
                                                  ".data.entry_sprite_gap9"                        \
                                                  ".data.entry_sprite_gap9" far_data
#pragma section sec_data_entry_sprite_gap9 begin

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
typedef struct {
    void *f000;
    u32 f004;
    void *f008;
    u32 f00c;
    void *f010;
    u32 f014;
    void *f018;
    u32 f01c;
} Lay5;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov075_0211cc04;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov075_0211cbe4;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov075_0211cbc4;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov075_0211cba4;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov075_0211cb84;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 data_ov075_0211cc24;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov075_0211cef4[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov075_0211cf24[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov075_0211cf54[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov075_0211cf84[];

Lay0 data_ov075_0211cc04 = {{
    0x11de00f4,
    0x0000e11b,
    0x11d50001,
    0x0000e11c,
    0x11c5000e,
    0x0000e11e,
    0x11cd00f9,
    0xffffe11d,
}};
Lay1 data_ov075_0211cbe4 = {{
    0x000a00f4,
    0x0000e11b,
    0x00130001,
    0x0000e11c,
    0x0023000e,
    0x0000e11e,
    0x001b00f9,
    0xffffe11d,
}};
Lay2 data_ov075_0211cbc4 = {{
    0x81f000d8,
    0x0000a143,
    0x801080d8,
    0x0000a147,
    0xc1d800e8,
    0x0000a018,
    0xc00080e8,
    0xffffa18b,
}};
Lay3 data_ov075_0211cba4 = {{
    0xc18040f0,
    0x00000000,
    0xc1c040f0,
    0x00000008,
    0xc00040f0,
    0x00000010,
    0xc04040f0,
    0xffff0018,
}};
Lay4 data_ov075_0211cb84 = {{
    0xc18040f0,
    0x00002000,
    0xc1c040f0,
    0x00002008,
    0xc00040f0,
    0x00002010,
    0xc04040f0,
    0xffff2018,
}};
Lay5 data_ov075_0211cc24 = {
    &data_ov075_0211cef4[0], 0x00000004, &data_ov075_0211cf24[0], 0x00000002,
    &data_ov075_0211cf54[0], 0x00000004, &data_ov075_0211cf84[0], 0x00000002,
};

#pragma section sec_data_entry_sprite_gap9 end
