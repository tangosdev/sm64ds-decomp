#include "types.h"

#pragma define_section sec_data_gap53 ".data.gap53"                                                \
                                      ".data.gap53"                                                \
                                      ".data.gap53" far_data
#pragma section sec_data_gap53 begin

typedef struct {
    void *f000;
    u32 f004;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 g_profile_MG_3DESP;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z22dScMg3DEsp_c_classInitv[];

Lay0 g_profile_MG_3DESP = {
    &_Z22dScMg3DEsp_c_classInitv[0],
    0x01850185,
};

#pragma section sec_data_gap53 end
