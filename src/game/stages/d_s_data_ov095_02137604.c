#include "types.h"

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
extern Lay0 g_profile_RC_RIFT02;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z30daUdlift_c_classInit_RC_RIFT02v[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI10daUdlift_c[];

Lay0 g_profile_RC_RIFT02 = {
    &_Z30daUdlift_c_classInit_RC_RIFT02v[0],
    0x01050083,
    0x01000002,
    0x00000000,
    0x001f4000,
    0x00af0000,
    0x004b0000,
    0x00000000,
    &_ZTI10daUdlift_c[0],
};
