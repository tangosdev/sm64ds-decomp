#include "types.h"

#pragma define_section sec_data_gap6 ".data_gap6"                                                  \
                                     ".data_gap6"                                                  \
                                     ".data_gap6" far_data
#pragma section sec_data_gap6 begin

typedef struct {
    u32 w[1];
} Lay0;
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
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov015_021148b4;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 g_profile_BK_DOWN_B;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z30daObjBk_Fall_Block_c_classInitv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI20daObjBk_Fall_Block_c[];

Lay0 data_ov015_021148b4 = {{
    0x0000635f,
}};
Lay1 g_profile_BK_DOWN_B = {
    &_Z30daObjBk_Fall_Block_c_classInitv[0],
    0x00c6002d,
    0x00000002,
    0x00000000,
    0x000f0000,
    0x01000000,
    0x00000000,
    0x00000000,
    &_ZTI20daObjBk_Fall_Block_c[0],
};

#pragma section sec_data_gap6 end
