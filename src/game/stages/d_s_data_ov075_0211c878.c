#include "types.h"

#pragma define_section sec_data_entry_sprite_gap6 ".data.entry_sprite_gap6"                        \
                                                  ".data.entry_sprite_gap6"                        \
                                                  ".data.entry_sprite_gap6" far_data
#pragma section sec_data_entry_sprite_gap6 begin

typedef struct {
    void *f000;
    u32 f004;
} Lay0;
typedef struct {
    void *f000;
    u32 f004;
} Lay1;
typedef struct {
    void *f000;
    u32 f004;
} Lay2;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 g_profile_ENTRY;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov075_0211c878;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov075_0211c888;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z26dScEntry_c_classInit_ENTRYv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dScEntry_c15EnterPlayerSyncEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dScEntry_c15RenderWinCountsEv[];

Lay0 g_profile_ENTRY = {
    &_Z26dScEntry_c_classInit_ENTRYv[0],
    0x00090006,
};
Lay1 data_ov075_0211c878 = {
    &_ZN10dScEntry_c15EnterPlayerSyncEv[0],
    0x00000000,
};
Lay2 data_ov075_0211c888 = {
    &_ZN10dScEntry_c15RenderWinCountsEv[0],
    0x00000000,
};

#pragma section sec_data_entry_sprite_gap6 end
