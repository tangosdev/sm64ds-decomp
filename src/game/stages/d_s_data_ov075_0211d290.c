#include "types.h"

#pragma define_section sec_data_entry_sprite_gap11 ".data.entry_sprite_gap11"                      \
                                                   ".data.entry_sprite_gap11"                      \
                                                   ".data.entry_sprite_gap11" far_data
#pragma section sec_data_entry_sprite_gap11 begin

typedef struct {
    u32 w[7];
} Lay0;
typedef struct {
    u32 w[20];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov075_0211d290;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov075_0211d2ac;

Lay0 data_ov075_0211d290 = {{
    0x00001312,
    0x802680d0,
    0x0000138c,
    0x802f00d0,
    0x00001312,
    0x804400d0,
    0xffff1316,
}};
Lay1 data_ov075_0211d2ac = {{
    0x819980d0, 0x00000300, 0x81a300d0, 0x00000302, 0x81b800d0, 0x00000306, 0x81d500d0,
    0x0000030a, 0x81ea00d0, 0x00000306, 0x81ff00d0, 0x0000030e, 0x801400d0, 0x00000306,
    0x802900d0, 0x00000312, 0x803e00d0, 0x00000316, 0x805780d0, 0xffff031a,
}};

#pragma section sec_data_entry_sprite_gap11 end
