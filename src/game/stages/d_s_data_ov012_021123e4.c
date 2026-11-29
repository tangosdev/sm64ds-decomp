#include "types.h"

typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
    u32 f00c;
} Lay0;
typedef struct {
    u32 w[4];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 g_profile_C0_WATER;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov012_021123f4;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z24daObjC0Water_c_classInitv[];

Lay0 g_profile_C0_WATER = {
    &_Z24daObjC0Water_c_classInitv[0],
    0x00e50023,
    0x00000000,
    0x00000000,
};
Lay1 data_ov012_021123f4 = {{
    0x01000000,
    0x00000000,
    0x00000000,
    0x00000000,
}};
