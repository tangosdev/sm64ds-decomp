#include "types.h"

typedef struct {
    void *f000;
} Lay0;
typedef struct {
    u32 w[4];
} Lay1;
typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
} Lay2;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov027_021138c4;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTS12daIDonketu_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 g_profile_ICE_DONKETU;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI12dEnemyBase_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z22daIDonketu_c_classInitv[];

Lay0 data_ov027_021138c4 = {
    &_ZTI12dEnemyBase_c[0],
};
Lay1 _ZTS12daIDonketu_c = {{
    0x61643231,
    0x6e6f4449,
    0x7574656b,
    0x0000635f,
}};
Lay2 g_profile_ICE_DONKETU = {
    &_Z22daIDonketu_c_classInitv[0], 0x003d00d9, 0x10000006, 0x00064000, 0x00064000, 0x01000000,
};
