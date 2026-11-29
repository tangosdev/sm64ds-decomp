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
typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
} Lay3;
typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
} Lay4;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI13daObjEwbIce_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTS13daObjEwbIce_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 g_profile_EWB_ICE_A;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 g_profile_EWB_ICE_B;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 g_profile_EWB_ICE_C;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI10dBgActor_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z33daObjEwbIce_c_classInit_EWB_ICE_Av[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z33daObjEwbIce_c_classInit_EWB_ICE_Bv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z33daObjEwbIce_c_classInit_EWB_ICE_Cv[];

Lay0 _ZTI13daObjEwbIce_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS13daObjEwbIce_c,
    &_ZTI10dBgActor_c[0],
};
Lay1 _ZTS13daObjEwbIce_c = {{
    0x61643331,
    0x456a624f,
    0x63496277,
    0x00635f65,
}};
Lay2 g_profile_EWB_ICE_A = {
    &_Z33daObjEwbIce_c_classInit_EWB_ICE_Av[0],
    0x000c00aa,
    0x00000000,
    0x00000000,
    0x01000000,
    0x00000000,
    0x00000000,
};
Lay3 g_profile_EWB_ICE_B = {
    &_Z33daObjEwbIce_c_classInit_EWB_ICE_Bv[0],
    0x000d00ab,
    0x00000000,
    0x00000000,
    0x01000000,
    0x00000000,
    0x00000000,
};
Lay4 g_profile_EWB_ICE_C = {
    &_Z33daObjEwbIce_c_classInit_EWB_ICE_Cv[0],
    0x000e00ac,
    0x00000000,
    0x00000000,
    0x01000000,
    0x00000000,
    0x00000000,
};
