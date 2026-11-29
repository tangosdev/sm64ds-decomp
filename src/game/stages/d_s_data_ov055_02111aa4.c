#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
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
} Lay2;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI9daLuigi_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTS9daLuigi_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 g_profile_LUIGI;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI8dActor_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z19daLuigi_c_classInitv[];

Lay0 _ZTI9daLuigi_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS9daLuigi_c,
    &_ZTI8dActor_c[0],
};
Lay1 _ZTS9daLuigi_c = {{
    0x4c616439,
    0x69676975,
    0x0000635f,
}};
Lay2 g_profile_LUIGI = {
    &_Z19daLuigi_c_classInitv[0], 0x001300c3, 0x00800002, 0x00050000, 0x00050000, 0x01f40000,
};
