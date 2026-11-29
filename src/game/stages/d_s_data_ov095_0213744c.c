#include "types.h"

typedef struct {
    void *f000;
    u32 f004;
} Lay0;
typedef struct {
    u32 w[5];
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
typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
} Lay3;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 g_profile_KM3_YOKOSEESAW;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov095_02137454;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 g_profile_RC_SEESAW;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 g_profile_BOMB_SEESAW;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z38daObjSeesaw_c_classInit_KM3_YOKOSEESAWv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z33daObjSeesaw_c_classInit_RC_SEESAWv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z35daObjSeesaw_c_classInit_BOMB_SEESAWv[];

Lay0 g_profile_KM3_YOKOSEESAW = {
    &_Z38daObjSeesaw_c_classInit_KM3_YOKOSEESAWv[0],
    0x00dd0096,
};
Lay1 data_ov095_02137454 = {{
    0x00000002,
    0x00000000,
    0x00800000,
    0x02000000,
    0x00000000,
}};
Lay2 g_profile_RC_SEESAW = {
    &_Z33daObjSeesaw_c_classInit_RC_SEESAWv[0],
    0x01020080,
    0x00000002,
    0x00000000,
    0x00400000,
    0x01000000,
    0x00000000,
};
Lay3 g_profile_BOMB_SEESAW = {
    &_Z35daObjSeesaw_c_classInit_BOMB_SEESAWv[0],
    0x00ad0027,
    0x00000002,
    0x00000000,
    0x00400000,
    0x01000000,
    0x00000000,
};
