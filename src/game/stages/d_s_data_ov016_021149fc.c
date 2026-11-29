#include "types.h"

#pragma define_section sec_data_morayTail ".data.morayTail"                                        \
                                          ".data.morayTail"                                        \
                                          ".data.morayTail" far_data
#pragma section sec_data_morayTail begin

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
extern Lay0 g_profile_KI_FUNE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z32daObjKi_Fune_c_classInit_KI_FUNEv[];

Lay0 g_profile_KI_FUNE = {
    &_Z32daObjKi_Fune_c_classInit_KI_FUNEv[0],
    0x00b40038,
    0x00000002,
    0x00600000,
    0x01500000,
    0x03000000,
    0x00000000,
};

#pragma section sec_data_morayTail end
