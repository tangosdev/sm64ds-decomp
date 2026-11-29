#include "types.h"

typedef struct {
    u32 w[1];
} Lay0;
typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov024_02113800;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 g_profile_DL_PYRAMID;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z26daObjDlPyramid_c_classInitv[];

Lay0 data_ov024_02113800 = {{
    0x00635f79,
}};
Lay1 g_profile_DL_PYRAMID = {
    &_Z26daObjDlPyramid_c_classInitv[0],
    0x00f80055,
    0x00000000,
    0x00064000,
    0x000fa000,
    0x00c80000,
    0x00640000,
};
