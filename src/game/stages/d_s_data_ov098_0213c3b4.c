#include "types.h"

#pragma define_section sec_data_blockHead ".data.blockHead"                                        \
                                          ".data.blockHead"                                        \
                                          ".data.blockHead" far_data
#pragma section sec_data_blockHead begin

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
extern Lay0 g_profile_YAJIRUSI_R;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z36daObjYajirusi_c_classInit_YAJIRUSI_Rv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI15daObjYajirusi_c[];

Lay0 g_profile_YAJIRUSI_R = {
    &_Z36daObjYajirusi_c_classInit_YAJIRUSI_Rv[0],
    0x00bd012c,
    0x00000002,
    0x000c0000,
    0x000e0000,
    0x01000000,
    0x01000000,
    0x00000000,
    &_ZTI15daObjYajirusi_c[0],
};

#pragma section sec_data_blockHead end
