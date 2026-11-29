#include "types.h"

#pragma define_section sec_data_entry_sprite_gap9 ".data.entry_sprite_gap9"                        \
                                                  ".data.entry_sprite_gap9"                        \
                                                  ".data.entry_sprite_gap9" far_data
#pragma section sec_data_entry_sprite_gap9 begin

typedef struct {
    u32 w[4];
} Lay0;
typedef struct {
    u32 w[10];
} Lay1;
typedef struct {
    u32 w[10];
} Lay2;
typedef struct {
    u32 w[10];
} Lay3;
typedef struct {
    u32 w[10];
} Lay4;
typedef struct {
    u32 w[10];
} Lay5;
typedef struct {
    void *f000;
    u32 f004;
    void *f008;
    u32 f00c;
    void *f010;
    u32 f014;
    void *f018;
    u32 f01c;
    void *f020;
    u32 f024;
} Lay6;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov075_0211cc7c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov075_0211cd04;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov075_0211ccdc;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov075_0211ccb4;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov075_0211cc8c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 data_ov075_0211cd2c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 data_ov075_0211cd54;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov075_0211cdd4[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov075_0211ce04[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov075_0211ce34[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov075_0211ce64[];

Lay0 data_ov075_0211cc7c = {{
    0x801200d0,
    0x0000038c,
    0x802e00d0,
    0xffff0390,
}};
Lay1 data_ov075_0211cd04 = {{
    0x81f000d8,
    0x0000a012,
    0x801080d8,
    0x0000a016,
    0x40188008,
    0x0000a208,
    0xc1d800e8,
    0x0000a180,
    0x401880e8,
    0xffffa188,
}};
Lay2 data_ov075_0211ccdc = {{
    0xc1d800e8,
    0x0000a180,
    0x401880e8,
    0x0000a188,
    0x40188008,
    0x0000a208,
    0x81f040d8,
    0x0000a143,
    0x401000d8,
    0xffffa147,
}};
Lay3 data_ov075_0211ccb4 = {{
    0x81b000d0,
    0x00001380,
    0x81d000d0,
    0x00001310,
    0x81f000d0,
    0x00001384,
    0x801000d0,
    0x00001388,
    0x803000d0,
    0xffff1310,
}};
Lay4 data_ov075_0211cc8c = {{
    0x81b100d0,
    0x00001394,
    0x81d100d0,
    0x00001398,
    0x81f100d0,
    0x0000138c,
    0x803100d0,
    0x0000138c,
    0x801100d0,
    0xffff139c,
}};
Lay5 data_ov075_0211cd2c = {{
    0x81f000d8,
    0x0000a00c,
    0x801080d8,
    0x0000a010,
    0xc1d800e8,
    0x0000a180,
    0x401880e8,
    0x0000a188,
    0x40188008,
    0xffffa208,
}};
Lay6 data_ov075_0211cd54 = {
    &data_ov075_0211cdd4[0], 0x0000001e, &data_ov075_0211ce04[0], 0x00000003,
    &data_ov075_0211ce34[0], 0x00000003, &data_ov075_0211ce64[0], 0x00000003,
    &data_ov075_0211ccdc,    0x00000028,
};

#pragma section sec_data_entry_sprite_gap9 end
