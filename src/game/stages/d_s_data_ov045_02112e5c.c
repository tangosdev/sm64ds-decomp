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
extern Lay0 g_profile_KM2_NOBIRU;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z27daObjKm2_Nobiru_c_classInitv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI17daObjKm2_Nobiru_c[];

Lay0 g_profile_KM2_NOBIRU = {
    &_Z27daObjKm2_Nobiru_c_classInitv[0],
    0x00db0094,
    0x00000007,
    0x003e8000,
    0x007d0000,
    0x03e80000,
    0x00050000,
    0x00000000,
    &_ZTI17daObjKm2_Nobiru_c[0],
};
