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
extern Lay0 g_profile_MONKEY_THIEF;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z30daMky_c_classInit_MONKEY_THIEFv[];

Lay0 g_profile_MONKEY_THIEF = {
    &_Z30daMky_c_classInit_MONKEY_THIEFv[0],
    0x007e010b,
    0x00008282,
    0x0005a000,
    0x0005a000,
    0x01000000,
    0x01000000,
};
