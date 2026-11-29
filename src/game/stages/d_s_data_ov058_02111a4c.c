#include "types.h"

typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
} Lay0;
typedef struct {
    u32 f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    void *f014;
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 g_profile_PL_CLOSET;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov058_02111a58;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z23daObjCloset_c_classInitv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI13daObjCloset_c[];

Lay0 g_profile_PL_CLOSET = {
    &_Z23daObjCloset_c_classInitv[0],
    0x00a500b6,
    0x00000000,
};
Lay1 data_ov058_02111a58 = {
    0x00000000, 0x01000000, 0x00000000, 0x00000000, 0x00000000, &_ZTI13daObjCloset_c[0],
};
