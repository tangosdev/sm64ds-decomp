#include "types.h"

#pragma define_section sec_data_gap4 ".data_gap4"                                                  \
                                     ".data_gap4"                                                  \
                                     ".data_gap4" far_data
#pragma section sec_data_gap4 begin

typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
} Lay0;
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
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 g_profile_BK_DOSSUNBAR_S;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 g_profile_BK_DOSSUNBAR_L;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z44daObjBk_Dossunbar_c_classInit_BK_DOSSUNBAR_Sv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z44daObjBk_Dossunbar_c_classInit_BK_DOSSUNBAR_Lv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI19daObjBk_Dossunbar_c[];

Lay0 g_profile_BK_DOSSUNBAR_S = {
    &_Z44daObjBk_Dossunbar_c_classInit_BK_DOSSUNBAR_Sv[0],
    0x00ce0036,
    0x00000002,
    0x00000000,
    0x00500000,
    0x01000000,
    0x00000000,
};
Lay1 g_profile_BK_DOSSUNBAR_L = {
    &_Z44daObjBk_Dossunbar_c_classInit_BK_DOSSUNBAR_Lv[0],
    0x00cf0035,
    0x00000002,
    0x00000000,
    0x00500000,
    0x01000000,
    0x00000000,
    0x00000000,
    &_ZTI19daObjBk_Dossunbar_c[0],
};

#pragma section sec_data_gap4 end
