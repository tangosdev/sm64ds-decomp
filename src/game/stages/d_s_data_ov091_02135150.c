#include "types.h"

#pragma define_section sec_data_w135120 ".data.w135120"                                            \
                                        ".data.w135120"                                            \
                                        ".data.w135120" far_data
#pragma section sec_data_w135120 begin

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
extern Lay0 g_profile_DOSUN;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z17daDsn_c_classInitv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI7daDsn_c[];

Lay0 g_profile_DOSUN = {
    &_Z17daDsn_c_classInitv[0],
    0x004700a1,
    0x12000002,
    0x00100000,
    0x00200000,
    0x01000000,
    0x01000000,
    0x00000000,
    &_ZTI7daDsn_c[0],
};

#pragma section sec_data_w135120 end
