#include "types.h"

#pragma define_section sec_data_updownTail ".data.updownTail"                                      \
                                           ".data.updownTail"                                      \
                                           ".data.updownTail" far_data
#pragma section sec_data_updownTail begin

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
typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
} Lay5;
typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
} Lay6;
typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
} Lay7;
typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
} Lay8;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI17daObjSimpleLift_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTS17daObjSimpleLift_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 g_profile_RC_RIFT01;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 g_profile_KM3_DERU02;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 g_profile_KM3_DERU01;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 g_profile_KM2_RIFUT01;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 g_profile_KM1_DERU;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay7 g_profile_KM2_RIFUT02;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay8 g_profile_BK_TRANSBAR;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI10dBgActor_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z37daObjSimpleLift_c_classInit_RC_RIFT01v[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z38daObjSimpleLift_c_classInit_KM3_DERU02v[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z38daObjSimpleLift_c_classInit_KM3_DERU01v[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z39daObjSimpleLift_c_classInit_KM2_RIFUT01v[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z36daObjSimpleLift_c_classInit_KM1_DERUv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z39daObjSimpleLift_c_classInit_KM2_RIFUT02v[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z39daObjSimpleLift_c_classInit_BK_TRANSBARv[];

Lay0 _ZTI17daObjSimpleLift_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS17daObjSimpleLift_c,
    &_ZTI10dBgActor_c[0],
};
Lay1 _ZTS17daObjSimpleLift_c = {{
    0x61643731,
    0x536a624f,
    0x6c706d69,
    0x66694c65,
    0x00635f74,
}};
Lay2 g_profile_RC_RIFT01 = {
    &_Z37daObjSimpleLift_c_classInit_RC_RIFT01v[0],
    0x00fe007c,
    0x00000002,
    0x00000000,
    0x00350000,
    0x01000000,
    0x00000000,
};
Lay3 g_profile_KM3_DERU02 = {
    &_Z38daObjSimpleLift_c_classInit_KM3_DERU02v[0],
    0x00e2009b,
    0x00000002,
    0x00000000,
    0x00350000,
    0x02000000,
    0x00000000,
};
Lay4 g_profile_KM3_DERU01 = {
    &_Z38daObjSimpleLift_c_classInit_KM3_DERU01v[0],
    0x00e1009a,
    0x00000002,
    0x00000000,
    0x00350000,
    0x02000000,
    0x00000000,
};
Lay5 g_profile_KM2_RIFUT01 = {
    &_Z39daObjSimpleLift_c_classInit_KM2_RIFUT01v[0],
    0x00da0093,
    0x00000002,
    0x00000000,
    0x00350000,
    0x01000000,
    0x00000000,
};
Lay6 g_profile_KM1_DERU = {
    &_Z36daObjSimpleLift_c_classInit_KM1_DERUv[0],
    0x00b3008a,
    0x00000002,
    0x00000000,
    0x00400000,
    0x02000000,
    0x00000000,
};
Lay7 g_profile_KM2_RIFUT02 = {
    &_Z39daObjSimpleLift_c_classInit_KM2_RIFUT02v[0],
    0x00d90092,
    0x00000002,
    0x00000000,
    0x00350000,
    0x01000000,
    0x00000000,
};
Lay8 g_profile_BK_TRANSBAR = {
    &_Z39daObjSimpleLift_c_classInit_BK_TRANSBARv[0],
    0x00d00037,
    0x00000002,
    0x00000000,
    0x00350000,
    0x01000000,
    0x00000000,
};

#pragma section sec_data_updownTail end
