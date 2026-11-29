#include "types.h"

#pragma define_section sec_data_entry_sprite_gap10 ".data.entry_sprite_gap10"                      \
                                                   ".data.entry_sprite_gap10"                      \
                                                   ".data.entry_sprite_gap10" far_data
#pragma section sec_data_entry_sprite_gap10 begin

typedef struct {
    u32 w[1];
} Lay0;
typedef struct {
    u32 w[15];
} Lay1;
typedef struct {
    u32 w[16];
} Lay2;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov075_0211d0c4;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov075_0211d0c8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov075_0211d104;

Lay0 data_ov075_0211d0c4 = {{
    0x818d00d0,
}};
Lay1 data_ov075_0211d0c8 = {{
    0x00000300,
    0x81ad00d0,
    0x00000304,
    0x81cd00d0,
    0x00000308,
    0x81e700d0,
    0x0000030c,
    0x800200d0,
    0x00000310,
    0x802100d0,
    0x00000310,
    0x803e00d0,
    0x00000314,
    0x805800d0,
    0xffff0318,
}};
Lay2 data_ov075_0211d104 = {{
    0x818900d0,
    0x00001380,
    0x81a800d0,
    0x00001304,
    0x81c700d0,
    0x00001384,
    0x81e600d0,
    0x00001388,
    0x81ff00d0,
    0x0000130c,
    0x801900d0,
    0x00001304,
    0x803800d0,
    0x00001384,
    0x805600d0,
    0xffff1314,
}};

#pragma section sec_data_entry_sprite_gap10 end
