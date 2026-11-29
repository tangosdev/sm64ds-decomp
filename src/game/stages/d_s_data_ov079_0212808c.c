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
extern Lay0 g_profile_BK_KABE01;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z34daObjBk_Kabe_c_classInit_BK_KABE01v[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI14daObjBk_Kabe_c[];

Lay0 g_profile_BK_KABE01 = {
    &_Z34daObjBk_Kabe_c_classInit_BK_KABE01v[0],
    0x00c8002f,
    0x00000000,
    0x00000000,
    0x00001000,
    0x00000000,
    0x00000000,
    0x00000000,
    &_ZTI14daObjBk_Kabe_c[0],
};
