#include "types.h"

#pragma define_section sec_data_updownTail ".data.updownTail"                                      \
                                           ".data.updownTail"                                      \
                                           ".data.updownTail" far_data
#pragma section sec_data_updownTail begin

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
extern Lay0 g_profile_KM3_LIFT;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z32daLinelift2_c_classInit_KM3_LIFTv[];

Lay0 g_profile_KM3_LIFT = {
    &_Z32daLinelift2_c_classInit_KM3_LIFTv[0],
    0x012e009d,
    0x00000002,
    0x00100000,
    0x00300000,
    0x01000000,
    0x00000000,
};

#pragma section sec_data_updownTail end
