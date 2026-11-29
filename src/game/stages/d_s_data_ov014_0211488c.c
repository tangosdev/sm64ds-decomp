#include "types.h"

#pragma define_section sec_data_gap3 ".data.gap3"                                                  \
                                     ".data.gap3"                                                  \
                                     ".data.gap3" far_data
#pragma section sec_data_gap3 begin

typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
} Lay0;
typedef struct {
    u32 f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    void *f014;
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 g_profile_WANWAN_SHUTTER;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov014_02114898;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z30daObjWanwanShutter_c_classInitv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI20daObjWanwanShutter_c[];

Lay0 g_profile_WANWAN_SHUTTER = {
    &_Z30daObjWanwanShutter_c_classInitv[0],
    0x00440029,
    0x00000002,
};
Lay1 data_ov014_02114898 = {
    0x00100000, 0x00800000, 0x02000000, 0x00000000, 0x00000000, &_ZTI20daObjWanwanShutter_c[0],
};

#pragma section sec_data_gap3 end
