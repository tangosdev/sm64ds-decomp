#include "types.h"

#pragma define_section sec_data_gap7 ".data.gap7"                                                  \
                                     ".data.gap7"                                                  \
                                     ".data.gap7" far_data
#pragma section sec_data_gap7 begin

typedef struct {
    u32 w[6];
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
extern Lay0 _ZTS19daObjRc_Kaitendai_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 g_profile_RC_KAITEN;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z29daObjRc_Kaitendai_c_classInitv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI19daObjRc_Kaitendai_c[];

Lay0 _ZTS19daObjRc_Kaitendai_c = {{
    0x61643931,
    0x526a624f,
    0x614b5f63,
    0x6e657469,
    0x5f696164,
    0x00000063,
}};
Lay1 g_profile_RC_KAITEN = {
    &_Z29daObjRc_Kaitendai_c_classInitv[0],
    0x01030081,
    0x00000002,
    0x00064000,
    0x003e8000,
    0x01c20000,
    0x00640000,
    0x00000000,
    &_ZTI19daObjRc_Kaitendai_c[0],
};

#pragma section sec_data_gap7 end
