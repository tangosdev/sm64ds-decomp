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
extern Lay0 g_profile_DONGURU;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z17daDgr_c_classInitv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI7daDgr_c[];

Lay0 g_profile_DONGURU = {
    &_Z17daDgr_c_classInitv[0],
    0x004900a3,
    0x12000002,
    0x00000000,
    0x00320000,
    0x02000000,
    0x02000000,
    0x00000000,
    &_ZTI7daDgr_c[0],
};
