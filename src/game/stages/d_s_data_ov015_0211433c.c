#include "types.h"

#pragma define_section sec_data_gap2 ".data_gap2"                                                  \
                                     ".data_gap2"                                                  \
                                     ".data_gap2" far_data
#pragma section sec_data_gap2 begin

typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 g_profile_BK_BILLBOARD;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z28daObjBkBillboard_c_classInitv[];

Lay0 g_profile_BK_BILLBOARD = {
    &_Z28daObjBkBillboard_c_classInitv[0], 0x00c3002a, 0x00000000, 0x00000000, 0x00010000,
};

#pragma section sec_data_gap2 end
