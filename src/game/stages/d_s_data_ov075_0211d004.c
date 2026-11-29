#include "types.h"

#pragma define_section sec_data_entry_sprite_gap9 ".data.entry_sprite_gap9"                        \
                                                  ".data.entry_sprite_gap9"                        \
                                                  ".data.entry_sprite_gap9" far_data
#pragma section sec_data_entry_sprite_gap9 begin

typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
    u32 f00c;
} Lay0;
typedef struct {
    u32 w[14];
} Lay1;
typedef struct {
    u32 w[14];
} Lay2;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov075_0211d004;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov075_0211d014;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov075_0211d04c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov075_0211c7e0[];

Lay0 data_ov075_0211d004 = {
    &data_ov075_0211c7e0[0],
    0x00000003,
    0x00000000,
    0x0000000a,
};
Lay1 data_ov075_0211d014 = {{
    0x819900d0,
    0x00000300,
    0x81c000d0,
    0x00000304,
    0x81de00d0,
    0x00000300,
    0x81fc00d0,
    0x00000304,
    0x801d00d0,
    0x0000030c,
    0x803b00d0,
    0x00000310,
    0x805d80d0,
    0xffff0314,
}};
Lay2 data_ov075_0211d04c = {{
    0x819300d0,
    0x00001300,
    0x81bd00d0,
    0x00001380,
    0x81dc00d0,
    0x00001310,
    0x81fb00d0,
    0x00001384,
    0x801a00d0,
    0x00001388,
    0x803800d0,
    0x00001308,
    0x805c80d0,
    0xffff1314,
}};

#pragma section sec_data_entry_sprite_gap9 end
