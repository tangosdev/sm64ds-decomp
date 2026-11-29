#include "types.h"

typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
} Lay0;
typedef struct {
    u32 w[3];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 g_profile_TT_WATER;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov033_02112428;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z24daObjTtWater_c_classInitv[];

Lay0 g_profile_TT_WATER = {
    &_Z24daObjTtWater_c_classInitv[0],
    0x010b0069,
    0x00000000,
};
Lay1 data_ov033_02112428 = {{
    0x00064000,
    0x000fa000,
    0x00c80000,
}};
