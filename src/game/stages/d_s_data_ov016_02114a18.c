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
    u32 f01c;
    void *f020;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 g_profile_KI_FUNE_UP;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z35daObjKi_Fune_c_classInit_KI_FUNE_UPv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI14daObjKi_Fune_c[];

Lay0 g_profile_KI_FUNE_UP = {
    &_Z35daObjKi_Fune_c_classInit_KI_FUNE_UPv[0],
    0x00b50039,
    0x00000002,
    0x00600000,
    0x01500000,
    0x03000000,
    0x00000000,
    0x00000000,
    &_ZTI14daObjKi_Fune_c[0],
};

#pragma section sec_data_morayTail end
