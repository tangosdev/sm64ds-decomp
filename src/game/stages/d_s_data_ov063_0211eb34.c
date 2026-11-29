#include "types.h"

#pragma define_section sec_data_tail ".data.tail"                                                  \
                                     ".data.tail"                                                  \
                                     ".data.tail" far_data
#pragma section sec_data_tail begin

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
extern Lay0 g_profile_TH_DOWN_B;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z30daObjTh_Fall_Block_c_classInitv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI20daObjTh_Fall_Block_c[];

Lay0 g_profile_TH_DOWN_B = {
    &_Z30daObjTh_Fall_Block_c_classInitv[0],
    0x00d10042,
    0x00000002,
    0x00000000,
    0x00080000,
    0x01000000,
    0x00000000,
    0x00000000,
    &_ZTI20daObjTh_Fall_Block_c[0],
};

#pragma section sec_data_tail end
