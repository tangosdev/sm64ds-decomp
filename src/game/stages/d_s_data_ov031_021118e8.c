#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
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

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI18daObjHsBillboard_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTS18daObjHsBillboard_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 g_profile_HS_MOON;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI8dActor_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z36daObjHsBillboard_c_classInit_HS_MOONv[];

Lay0 _ZTI18daObjHsBillboard_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS18daObjHsBillboard_c,
    &_ZTI8dActor_c[0],
};
Lay1 _ZTS18daObjHsBillboard_c = {{
    0x61643831,
    0x486a624f,
    0x6c694273,
    0x616f626c,
    0x635f6472,
    0x00000000,
}};
Lay2 g_profile_HS_MOON = {
    &_Z36daObjHsBillboard_c_classInit_HS_MOONv[0],
    0x00bf012e,
    0x00000000,
    0x00000000,
    0x00010000,
    0x00000000,
    0x00000000,
};
