#include "types.h"

#pragma define_section sec_data_gap54 ".data.gap54"                                                \
                                      ".data.gap54"                                                \
                                      ".data.gap54" far_data
#pragma section sec_data_gap54 begin

typedef struct {
    u32 f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
    u32 f01c;
    u32 f020;
    u32 f024;
    u32 f028;
    u32 f02c;
    u32 f030;
    void *f034;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sEsp3DIdentityMtx;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI12dScMg3DEsp_c[];

Lay0 sEsp3DIdentityMtx = {
    0x00001000, 0x00000000, 0x00000000, 0x00000000, 0x00001000, 0x00000000, 0x00000000,
    0x00000000, 0x00001000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, &_ZTI12dScMg3DEsp_c[0],
};

#pragma section sec_data_gap54 end
