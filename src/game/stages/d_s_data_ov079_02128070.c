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
extern Lay0 g_profile_BK_KABE00;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z34daObjBk_Kabe_c_classInit_BK_KABE00v[];

Lay0 g_profile_BK_KABE00 = {
    &_Z34daObjBk_Kabe_c_classInit_BK_KABE00v[0],
    0x00c90030,
    0x00000000,
    0x00000000,
    0x00001000,
    0x00000000,
    0x00000000,
};
