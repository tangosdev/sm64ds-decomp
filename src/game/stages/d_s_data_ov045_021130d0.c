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
extern Lay0 g_profile_KM2_KUZURE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z31daObjKm2_Fall_Block_c_classInitv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI21daObjKm2_Fall_Block_c[];

Lay0 g_profile_KM2_KUZURE = {
    &_Z31daObjKm2_Fall_Block_c_classInitv[0],
    0x00d2008b,
    0x00000002,
    0x00060000,
    0x00150000,
    0x01000000,
    0x00000000,
    0x00000000,
    &_ZTI21daObjKm2_Fall_Block_c[0],
};
