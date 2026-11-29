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
extern Lay0 g_profile_CT_MECHA08A;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z38daObjCtMecha08_c_classInit_CT_MECHA08Av[];

Lay0 g_profile_CT_MECHA08A = {
    &_Z38daObjCtMecha08_c_classInit_CT_MECHA08Av[0],
    0x00ef0074,
    0x00000002,
    0x00060000,
    0x00300000,
    0x01000000,
    0x00000000,
};

#pragma section sec_data_afterDossy end
