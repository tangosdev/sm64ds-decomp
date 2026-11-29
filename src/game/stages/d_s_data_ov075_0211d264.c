#include "types.h"

#pragma define_section sec_data_entry_sprite_gap11 ".data.entry_sprite_gap11"                      \
                                                   ".data.entry_sprite_gap11"                      \
                                                   ".data.entry_sprite_gap11" far_data
#pragma section sec_data_entry_sprite_gap11 begin

typedef struct {
    u32 w[11];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov075_0211d264;

Lay0 data_ov075_0211d264 = {{
    0x819c00d0,
    0x00001302,
    0x81b100d0,
    0x00001306,
    0x81cf00d0,
    0x00001380,
    0x81e400d0,
    0x00001388,
    0x81f900d0,
    0x00001384,
    0x800e00d0,
}};

#pragma section sec_data_entry_sprite_gap11 end
