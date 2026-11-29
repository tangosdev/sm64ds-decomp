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
    u32 f01c;
    void *f020;
} Lay2;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI16daObjRcBuranko_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTS16daObjRcBuranko_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 g_profile_RC_BURANKO;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI10dBgActor_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z26daObjRcBuranko_c_classInitv[];

Lay0 _ZTI16daObjRcBuranko_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS16daObjRcBuranko_c,
    &_ZTI10dBgActor_c[0],
};
Lay1 _ZTS16daObjRcBuranko_c = {{
    0x61643631,
    0x526a624f,
    0x72754263,
    0x6f6b6e61,
    0x0000635f,
}};
Lay2 g_profile_RC_BURANKO = {
    &_Z26daObjRcBuranko_c_classInitv[0],
    0x0101007f,
    0x00000002,
    0x00000000,
    0x01000000,
    0x02000000,
    0x00000000,
    0x00000000,
    &_ZTI16daObjRcBuranko_c,
};
