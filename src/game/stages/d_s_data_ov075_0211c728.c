#include "types.h"

#pragma define_section sec_data_entry_sprite_gap2 ".data.entry_sprite_gap2"                        \
                                                  ".data.entry_sprite_gap2"                        \
                                                  ".data.entry_sprite_gap2" far_data
#pragma section sec_data_entry_sprite_gap2 begin

typedef struct {
    void *f000;
    u32 f004;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov075_0211c728;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dScEntry_c12EnterResultsEv[];

Lay0 data_ov075_0211c728 = {
    &_ZN10dScEntry_c12EnterResultsEv[0],
    0x00000000,
};

#pragma section sec_data_entry_sprite_gap2 end
