#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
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
    u32 f018;
} Lay2;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI13daObjSeesaw_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTS13daObjSeesaw_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 g_profile_SEESAW;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI10dBgActor_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z30daObjSeesaw_c_classInit_SEESAWv[];

Lay0 _ZTI13daObjSeesaw_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS13daObjSeesaw_c,
    &_ZTI10dBgActor_c[0],
};
Lay1 _ZTS13daObjSeesaw_c = {{
    0x61643331,
    0x536a624f,
    0x61736565,
    0x00635f77,
}};
Lay2 g_profile_SEESAW = {
    &_Z30daObjSeesaw_c_classInit_SEESAWv[0],
    0x0128001c,
    0x00000002,
    0x00000000,
    0x00500000,
    0x01850000,
    0x00000000,
};
