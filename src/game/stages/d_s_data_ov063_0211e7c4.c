#include "types.h"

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
extern Lay0 g_profile_ICON_TERESA;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z21daTrsIcon_c_classInitv[];

Lay0 g_profile_ICON_TERESA = {
    &_Z21daTrsIcon_c_classInitv[0],
    0x003300d3,
    0x00000000,
    0x00000000,
    0x00001000,
    0x00000000,
    0x00000000,
};
