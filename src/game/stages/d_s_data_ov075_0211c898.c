#include "types.h"

#pragma define_section sec_data_entry_sprite_gap7 ".data.entry_sprite_gap7"                        \
                                                  ".data.entry_sprite_gap7"                        \
                                                  ".data.entry_sprite_gap7" far_data
#pragma section sec_data_entry_sprite_gap7 begin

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
typedef struct {
    void *f000;
    u32 f004;
} Lay8;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov075_0211c8d0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov075_0211c8c8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov075_0211c8c0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov075_0211c8b8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov075_0211c8b0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 data_ov075_0211c8a8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 data_ov075_0211c8a0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay7 data_ov075_0211c898;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay8 data_ov075_0211c8d8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dScEntry_c15UpdateStepDelayEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dScEntry_c17RenderRecruitTextEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dScEntry_c17EnterSessionStartEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dScEntry_c15UpdateSoloStartEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dScEntry_c17EnterMatchLoadingEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dScEntry_c16EnterQuitMessageEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dScEntry_c18UpdateCourseSelectEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dScEntry_c18UpdateSessionStartEv[];

Lay0 data_ov075_0211c8d0 = {
    &_ZN10dScEntry_c15UpdateStepDelayEv[0],
    0x00000000,
};
Lay1 data_ov075_0211c8c8 = {
    &_ZN10dScEntry_c17RenderRecruitTextEv[0],
    0x00000000,
};
Lay2 data_ov075_0211c8c0 = {
    &_ZN10dScEntry_c17EnterSessionStartEv[0],
    0x00000000,
};
Lay3 data_ov075_0211c8b8 = {
    &_ZN10dScEntry_c15UpdateSoloStartEv[0],
    0x00000000,
};
Lay4 data_ov075_0211c8b0 = {{
    0x01f480f8,
    0xffff14c0,
}};
Lay5 data_ov075_0211c8a8 = {
    &_ZN10dScEntry_c17EnterMatchLoadingEv[0],
    0x00000000,
};
Lay6 data_ov075_0211c8a0 = {
    &_ZN10dScEntry_c16EnterQuitMessageEv[0],
    0x00000000,
};
Lay7 data_ov075_0211c898 = {
    &_ZN10dScEntry_c18UpdateCourseSelectEv[0],
    0x00000000,
};
Lay8 data_ov075_0211c8d8 = {
    &_ZN10dScEntry_c18UpdateSessionStartEv[0],
    0x00000000,
};

#pragma section sec_data_entry_sprite_gap7 end
