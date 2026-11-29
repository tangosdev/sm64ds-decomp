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
    u32 f01c;
    void *f020;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 g_profile_CT_MECHA02;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z41daObjCtRotateBlock_c_classInit_CT_MECHA02v[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI20daObjCtRotateBlock_c[];

Lay0 g_profile_CT_MECHA02 = {
    &_Z41daObjCtRotateBlock_c_classInit_CT_MECHA02v[0],
    0x00e8006d,
    0x00000000,
    0x00000000,
    0x00200000,
    0x01000000,
    0x02000000,
    0x00000000,
    &_ZTI20daObjCtRotateBlock_c[0],
};

#pragma section sec_data_afterDossy end
