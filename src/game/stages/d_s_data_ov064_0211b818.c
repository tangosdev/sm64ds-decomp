#include "types.h"

#pragma define_section sec_data_coinClps ".data.coinClps"                                          \
                                         ".data.coinClps"                                          \
                                         ".data.coinClps" far_data
#pragma section sec_data_coinClps begin

typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 g_profile_DONKETU;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z21daDonketu_c_classInitv[];

Lay0 g_profile_DONKETU = {
    &_Z21daDonketu_c_classInitv[0],
    0x003b00d7,
    0x10000006,
    0x00064000,
    0x00064000,
    0x01000000,
    0x01000000,
};

#pragma section sec_data_coinClps end
