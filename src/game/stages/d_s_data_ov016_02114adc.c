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
extern Lay0 g_profile_KI_HASIRA;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z26daObjKi_Hasira_c_classInitv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI16daObjKi_Hasira_c[];

Lay0 g_profile_KI_HASIRA = {
    &_Z26daObjKi_Hasira_c_classInitv[0],
    0x00b6003a,
    0x02000002,
    0x00100000,
    0x00500000,
    0x02000000,
    0x00000000,
    0x00000000,
    &_ZTI16daObjKi_Hasira_c[0],
};

#pragma section sec_data_morayTail end
