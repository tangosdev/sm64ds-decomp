#include "types.h"

#pragma define_section sec_data_entry_sprite_gap9 ".data.entry_sprite_gap9"                        \
                                                  ".data.entry_sprite_gap9"                        \
                                                  ".data.entry_sprite_gap9" far_data
#pragma section sec_data_entry_sprite_gap9 begin

typedef struct {
    u32 w[2];
} Lay0;
typedef struct {
    u32 f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    void *f018;
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov075_0211cd7c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov075_0211cd84;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov075_0211c914[];

Lay0 data_ov075_0211cd7c = {{
    0x00000000,
    0x0000001e,
}};
Lay1 data_ov075_0211cd84 = {
    0x00000000, 0x00000003, 0x00000000, 0x00000003, 0x00000000, 0x00000003, &data_ov075_0211c914[0],
};

#pragma section sec_data_entry_sprite_gap9 end
