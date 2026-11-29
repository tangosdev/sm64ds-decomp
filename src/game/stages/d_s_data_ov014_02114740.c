#include "types.h"

#pragma define_section sec_data_gap2 ".data.gap2"                                                  \
                                     ".data.gap2"                                                  \
                                     ".data.gap2" far_data
#pragma section sec_data_gap2 begin

typedef struct {
    u32 w[4];
} Lay0;
typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTS10daWanwan_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 g_profile_WANWAN;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z20daWanwan_c_classInitv[];

Lay0 _ZTS10daWanwan_c = {{
    0x61643031,
    0x776e6157,
    0x635f6e61,
    0x00000000,
}};
Lay1 g_profile_WANWAN = {
    &_Z20daWanwan_c_classInitv[0], 0x004300db, 0x10000003, 0x00120000, 0x00400000, 0x01000000,
};

#pragma section sec_data_gap2 end
