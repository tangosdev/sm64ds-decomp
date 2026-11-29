#include "types.h"

typedef struct {
    u32 w[1];
} Lay0;
typedef struct {
    u32 w[3];
} Lay1;
typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
} Lay2;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTS10daPgDfdr_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov027_021139f4;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 g_profile_PENGUIN_DEFENDER;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z20daPgDfdr_c_classInitv[];

Lay0 _ZTS10daPgDfdr_c = {{
    0x61643031,
}};
Lay1 data_ov027_021139f4 = {{
    0x66446750,
    0x635f7264,
    0x00000000,
}};
Lay2 g_profile_PENGUIN_DEFENDER = {
    &_Z20daPgDfdr_c_classInitv[0],
    0x00740102,
    0x00800002,
    0x000a0000,
    0x009c4000,
    0x01000000,
    0x01000000,
};
