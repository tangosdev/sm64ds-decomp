#include "types.h"

#pragma define_section sec_data_ov060Tail ".data.ov060Tail"                                        \
                                          ".data.ov060Tail"                                        \
                                          ".data.ov060Tail" far_data
#pragma section sec_data_ov060Tail begin

typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
    u32 f01c;
    void *f020;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 g_profile_FIRERING;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z19daFRing_c_classInitv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI9daFRing_c[];

Lay0 g_profile_FIRERING = {
    &_Z19daFRing_c_classInitv[0],
    0x00940119,
    0x00000000,
    0x00064000,
    0x00064000,
    0x01000000,
    0x01000000,
    0x00000000,
    &_ZTI9daFRing_c[0],
};

#pragma section sec_data_ov060Tail end
