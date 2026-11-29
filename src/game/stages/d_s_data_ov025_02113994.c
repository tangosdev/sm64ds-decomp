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
    u32 f018;
    u32 f01c;
    void *f020;
} Lay3;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI10daDpLift_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov025_02113998;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 _ZTS10daDpLift_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 g_profile_DP_LIFT;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI10dBgActor_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z20daDpLift_c_classInitv[];

Lay0 _ZTI10daDpLift_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
};
Lay1 data_ov025_02113998 = {
    &_ZTS10daDpLift_c,
    &_ZTI10dBgActor_c[0],
};
Lay2 _ZTS10daDpLift_c = {{
    0x61643031,
    0x694c7044,
    0x635f7466,
    0x00000000,
}};
Lay3 g_profile_DP_LIFT = {
    &_Z20daDpLift_c_classInitv[0],
    0x00f70058,
    0x00000000,
    0x00000000,
    0x002bc000,
    0x00af0000,
    0x004b0000,
    0x00000000,
    &_ZTI10daDpLift_c,
};
