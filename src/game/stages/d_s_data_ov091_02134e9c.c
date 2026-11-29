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
    u32 f01c;
    void *f020;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 g_profile_KM2_SUSUMU;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z34daLinelift2_c_classInit_KM2_SUSUMUv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI13daLinelift2_c[];

Lay0 g_profile_KM2_SUSUMU = {
    &_Z34daLinelift2_c_classInit_KM2_SUSUMUv[0],
    0x00d70090,
    0x00000002,
    0x00100000,
    0x00300000,
    0x01000000,
    0x00000000,
    0x00000000,
    &_ZTI13daLinelift2_c[0],
};

#pragma section sec_data_updownTail end
