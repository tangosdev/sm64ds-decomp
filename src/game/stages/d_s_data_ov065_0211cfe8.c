#include "types.h"

#pragma define_section sec_data_afterDossy ".data.afterDossy"                                      \
                                           ".data.afterDossy"                                      \
                                           ".data.afterDossy" far_data
#pragma section sec_data_afterDossy begin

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
extern Lay0 g_profile_CT_MECHA01;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z41daObjCtRotateBlock_c_classInit_CT_MECHA01v[];

Lay0 g_profile_CT_MECHA01 = {
    &_Z41daObjCtRotateBlock_c_classInit_CT_MECHA01v[0],
    0x00e7006c,
    0x00000000,
    0x00000000,
    0x001c0000,
    0x01000000,
    0x02000000,
};

#pragma section sec_data_afterDossy end
