#include "types.h"

#pragma define_section sec_data_piano ".data.piano"                                                \
                                      ".data.piano"                                                \
                                      ".data.piano" far_data
#pragma section sec_data_piano begin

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
extern Lay0 g_profile_PIANO;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z19daPiano_c_classInitv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI9daPiano_c[];

Lay0 g_profile_PIANO = {
    &_Z19daPiano_c_classInitv[0],
    0x006b00f9,
    0x00000003,
    0x00060000,
    0x00200000,
    0x01000000,
    0x01000000,
    0x00000000,
    &_ZTI9daPiano_c[0],
};

#pragma section sec_data_piano end
