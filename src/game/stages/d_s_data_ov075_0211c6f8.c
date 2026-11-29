#include "types.h"

#pragma define_section sec_data_entry_sprite_gap0 ".data.entry_sprite_gap0"                        \
                                                  ".data.entry_sprite_gap0"                        \
                                                  ".data.entry_sprite_gap0" far_data
#pragma section sec_data_entry_sprite_gap0 begin

typedef struct {
    void *f000;
    u32 f004;
} Lay0;
typedef struct {
    void *f000;
    u32 f004;
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov075_0211c6f8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov075_0211c700;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dScEntry_c16EnterSoloConfirmEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dScEntry_c16EnterStepFadeOutEv[];

Lay0 data_ov075_0211c6f8 = {
    &_ZN10dScEntry_c16EnterSoloConfirmEv[0],
    0x00000000,
};
Lay1 data_ov075_0211c700 = {
    &_ZN10dScEntry_c16EnterStepFadeOutEv[0],
    0x00000000,
};

#pragma section sec_data_entry_sprite_gap0 end
