#include "types.h"

#pragma define_section sec_data_entry_sprite_gap1 ".data.entry_sprite_gap1"                        \
                                                  ".data.entry_sprite_gap1"                        \
                                                  ".data.entry_sprite_gap1" far_data
#pragma section sec_data_entry_sprite_gap1 begin

typedef struct {
    u32 w[2];
} Lay0;
typedef struct {
    void *f000;
    u32 f004;
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov075_0211c710;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov075_0211c718;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dScEntry_c17RenderWaitingTextEv[];

Lay0 data_ov075_0211c710 = {{
    0x001c001f,
    0xffffe11f,
}};
Lay1 data_ov075_0211c718 = {
    &_ZN10dScEntry_c17RenderWaitingTextEv[0],
    0x00000000,
};

#pragma section sec_data_entry_sprite_gap1 end
