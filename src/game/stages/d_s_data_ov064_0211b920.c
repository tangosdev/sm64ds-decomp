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
extern Lay0 g_profile_BOSS_DONKETU;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z22daBDonketu_c_classInitv[];

Lay0 g_profile_BOSS_DONKETU = {
    &_Z22daBDonketu_c_classInitv[0],
    0x003c00d8,
    0x10000006,
    0x000c8000,
    0x000c8000,
    0x01000000,
    0x01000000,
};

#pragma section sec_data_coinClps end
