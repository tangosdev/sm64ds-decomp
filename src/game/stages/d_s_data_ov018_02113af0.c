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
    u32 f014;
    u32 f018;
} Lay2;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI15daObjIceBoard_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTS15daObjIceBoard_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 g_profile_ICE_BOARD;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI10dBgActor_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z25daObjIceBoard_c_classInitv[];

Lay0 _ZTI15daObjIceBoard_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS15daObjIceBoard_c,
    &_ZTI10dBgActor_c[0],
};
Lay1 _ZTS15daObjIceBoard_c = {{
    0x61643531,
    0x496a624f,
    0x6f426563,
    0x5f647261,
    0x00000063,
}};
Lay2 g_profile_ICE_BOARD = {
    &_Z25daObjIceBoard_c_classInitv[0],
    0x00a80127,
    0x00000002,
    0x00000000,
    0x00200000,
    0x01000000,
    0x00000000,
};
