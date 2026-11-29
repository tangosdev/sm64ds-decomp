#include "types.h"

typedef struct {
    void *f000;
} Lay0;
typedef struct {
    u32 w[6];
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
extern Lay0 g_profile_KM1_SEESAW;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov095_021373fc;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 g_profile_KM2_YOKOSEESAW;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 g_profile_KM3_SEESAW;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z34daObjSeesaw_c_classInit_KM1_SEESAWv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z38daObjSeesaw_c_classInit_KM2_YOKOSEESAWv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z34daObjSeesaw_c_classInit_KM3_SEESAWv[];

Lay0 g_profile_KM1_SEESAW = {
    &_Z34daObjSeesaw_c_classInit_KM1_SEESAWv[0],
};
Lay1 data_ov095_021373fc = {{
    0x00ae0085,
    0x00000002,
    0x00000000,
    0x00400000,
    0x01000000,
    0x00000000,
}};
Lay2 g_profile_KM2_YOKOSEESAW = {
    &_Z38daObjSeesaw_c_classInit_KM2_YOKOSEESAWv[0],
    0x00d6008f,
    0x00000002,
    0x00000000,
    0x00400000,
    0x01000000,
    0x00000000,
};
Lay3 g_profile_KM3_SEESAW = {
    &_Z34daObjSeesaw_c_classInit_KM3_SEESAWv[0],
    0x00dc0095,
    0x00000002,
    0x00000000,
    0x00400000,
    0x01000000,
    0x00000000,
};
