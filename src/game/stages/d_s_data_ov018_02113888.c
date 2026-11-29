#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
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
} Lay2;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI14daObjSm_Lift_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTS14daObjSm_Lift_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 g_profile_SM_LIFT;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI10dBgActor_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z24daObjSm_Lift_c_classInitv[];

Lay0 _ZTI14daObjSm_Lift_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS14daObjSm_Lift_c,
    &_ZTI10dBgActor_c[0],
};
Lay1 _ZTS14daObjSm_Lift_c = {{
    0x61643431,
    0x536a624f,
    0x694c5f6d,
    0x635f7466,
    0x00000000,
}};
Lay2 g_profile_SM_LIFT = {
    &_Z24daObjSm_Lift_c_classInitv[0], 0x00e6003f, 0x00000002, 0x00000000, 0x00300000,
};
