#include "types.h"

typedef struct {
    u32 w[1];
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
extern Lay0 data_ov052_021124f8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 g_profile_EMM_LOG;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z23daObjEmmLog_c_classInitv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI13daObjEmmLog_c[];

Lay0 data_ov052_021124f8 = {{
    0x00635f67,
}};
Lay1 g_profile_EMM_LOG = {
    &_Z23daObjEmmLog_c_classInitv[0],
    0x001000ae,
    0x00000002,
    0xffb00000,
    0x00600000,
    0x04000000,
    0x00000000,
    0x00000000,
    &_ZTI13daObjEmmLog_c[0],
};
