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
extern Lay0 _ZTI12daObjAbuku_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTS12daObjAbuku_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 g_profile_OBJ_ABUKU;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI8dActor_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z22daObjAbuku_c_classInitv[];

Lay0 _ZTI12daObjAbuku_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS12daObjAbuku_c,
    &_ZTI8dActor_c[0],
};
Lay1 _ZTS12daObjAbuku_c = {{
    0x61643231,
    0x416a624f,
    0x756b7562,
    0x0000635f,
}};
Lay2 g_profile_OBJ_ABUKU = {
    &_Z22daObjAbuku_c_classInitv[0],
    0x00a10123,
    0x00000000,
    0x00060000,
    0x00200000,
    0x01000000,
    0x00000000,
};
