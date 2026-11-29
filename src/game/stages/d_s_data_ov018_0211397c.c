#include "types.h"

typedef struct {
    void *f000;
} Lay0;
typedef struct {
    void *f000;
    void *f004;
} Lay1;
typedef struct {
    u32 w[4];
} Lay2;
typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
} Lay3;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI10daPgMthr_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov018_02113980;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 _ZTS10daPgMthr_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 g_profile_PENGUIN_MOTHER;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI8dActor_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z20daPgMthr_c_classInitv[];

Lay0 _ZTI10daPgMthr_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
};
Lay1 data_ov018_02113980 = {
    &_ZTS10daPgMthr_c,
    &_ZTI8dActor_c[0],
};
Lay2 _ZTS10daPgMthr_c = {{
    0x61643031,
    0x744d6750,
    0x635f7268,
    0x00000000,
}};
Lay3 g_profile_PENGUIN_MOTHER = {
    &_Z20daPgMthr_c_classInitv[0], 0x00730101, 0x00000003, 0x000a0000, 0x00096000, 0x01000000,
};
