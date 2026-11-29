#include "types.h"

#pragma define_section sec_data_entry_sprite_gap4 ".data.entry_sprite_gap4"                        \
                                                  ".data.entry_sprite_gap4"                        \
                                                  ".data.entry_sprite_gap4" far_data
#pragma section sec_data_entry_sprite_gap4 begin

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
typedef struct {
    void *f000;
    u32 f004;
} Lay3;
typedef struct {
    u32 w[2];
} Lay4;
typedef struct {
    void *f000;
    u32 f004;
} Lay5;
typedef struct {
    void *f000;
    u32 f004;
} Lay6;
typedef struct {
    void *f000;
    u32 f004;
} Lay7;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov075_0211c7b0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov075_0211c7a8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov075_0211c7a0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov075_0211c798;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov075_0211c790;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 g_profile_RESULT;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 data_ov075_0211c780;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay7 data_ov075_0211c7b8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dScEntry_c14EnterSoloStartEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dScEntry_c16EnterQuitConfirmEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dScEntry_c21RenderControlSettingsEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dScEntry_c15RenderWinCountsEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z27dScEntry_c_classInit_RESULTv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dScEntry_c17RenderWaitingTextEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dScEntry_c19func_ov075_02118a78Ev[];

Lay0 data_ov075_0211c7b0 = {
    &_ZN10dScEntry_c14EnterSoloStartEv[0],
    0x00000000,
};
Lay1 data_ov075_0211c7a8 = {
    &_ZN10dScEntry_c16EnterQuitConfirmEv[0],
    0x00000000,
};
Lay2 data_ov075_0211c7a0 = {
    &_ZN10dScEntry_c21RenderControlSettingsEv[0],
    0x00000000,
};
Lay3 data_ov075_0211c798 = {
    &_ZN10dScEntry_c15RenderWinCountsEv[0],
    0x00000000,
};
Lay4 data_ov075_0211c790 = {{
    0x41f800f8,
    0xfffff5d2,
}};
Lay5 g_profile_RESULT = {
    &_Z27dScEntry_c_classInit_RESULTv[0],
    0x000a0007,
};
Lay6 data_ov075_0211c780 = {
    &_ZN10dScEntry_c17RenderWaitingTextEv[0],
    0x00000000,
};
Lay7 data_ov075_0211c7b8 = {
    &_ZN10dScEntry_c19func_ov075_02118a78Ev[0],
    0x00000000,
};

#pragma section sec_data_entry_sprite_gap4 end
