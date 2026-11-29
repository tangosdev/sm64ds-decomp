#include "types.h"

typedef struct {
    void *f000;
} Lay0;
typedef struct {
    u32 w[7];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 g_profile_SL_ICEBLOCK_SHOT;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov027_02113804;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z44daObjSlIceBlock_c_classInit_SL_ICEBLOCK_SHOTv[];

Lay0 g_profile_SL_ICEBLOCK_SHOT = {
    &_Z44daObjSlIceBlock_c_classInit_SL_ICEBLOCK_SHOTv[0],
};
Lay1 data_ov027_02113804 = {{
    0x0108005d,
    0x00000002,
    0x00060000,
    0x00500000,
    0x01500000,
    0x00000000,
    0x00000000,
}};
