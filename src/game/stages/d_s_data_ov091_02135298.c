#include "types.h"

#pragma define_section sec_data_w135120 ".data.w135120"                                            \
                                        ".data.w135120"                                            \
                                        ".data.w135120" far_data
#pragma section sec_data_w135120 begin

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
extern Lay0 g_profile_PILE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z21daObjPile_c_classInitv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI11daObjPile_c[];

Lay0 g_profile_PILE = {
    &_Z21daObjPile_c_classInitv[0],
    0x0127001b,
    0x08000002,
    0x00060000,
    0x000a0000,
    0x01000000,
    0x00000000,
    0x00000000,
    &_ZTI11daObjPile_c[0],
};

#pragma section sec_data_w135120 end
