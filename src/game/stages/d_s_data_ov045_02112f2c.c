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
extern Lay0 g_profile_KM2_UKISHIMA;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z29daObjKm2_Ukishima_c_classInitv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI19daObjKm2_Ukishima_c[];

Lay0 g_profile_KM2_UKISHIMA = {
    &_Z29daObjKm2_Ukishima_c_classInitv[0],
    0x00d80091,
    0x00000002,
    0x00060000,
    0x01000000,
    0x02000000,
    0x00000000,
    0x00000000,
    &_ZTI19daObjKm2_Ukishima_c[0],
};
