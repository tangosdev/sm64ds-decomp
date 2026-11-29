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
extern Lay0 g_profile_UDLIFT_TERESA;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z34daUdlift_c_classInit_UDLIFT_TERESAv[];

Lay0 g_profile_UDLIFT_TERESA = {
    &_Z34daUdlift_c_classInit_UDLIFT_TERESAv[0],
    0x012c0020,
    0x01000002,
    0x00000000,
    0x001f4000,
    0x00af0000,
    0x004b0000,
};
