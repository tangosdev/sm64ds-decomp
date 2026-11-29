#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay1;
typedef struct {
    u32 w[3];
} Lay2;
typedef struct {
    u32 w[4];
} Lay3;
typedef struct {
    u32 w[4];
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
typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
} Lay9;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI13daObjBlockL_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTI10dBgActor_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov002_021089e0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 _ZTS10dBgActor_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 _ZTS13daObjBlockL_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 g_profile_DP_BLOCK_L;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 g_profile_SW_BLOCK_L;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay7 g_profile_BLOCK_L;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay8 g_profile_BLOCK_LL;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay9 g_profile_BK_FUTA;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI8dActor_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z34daObjBlockL_c_classInit_DP_BLOCK_Lv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z34daObjBlockL_c_classInit_SW_BLOCK_Lv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z31daObjBlockL_c_classInit_BLOCK_Lv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z32daObjBlockL_c_classInit_BLOCK_LLv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z31daObjBlockL_c_classInit_BK_FUTAv[];

Lay0 _ZTI13daObjBlockL_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS13daObjBlockL_c,
    &_ZTI10dBgActor_c,
};
Lay1 _ZTI10dBgActor_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS10dBgActor_c,
    &_ZTI8dActor_c[0],
};
Lay2 data_ov002_021089e0 = {{
    0x00001800,
    0x00001800,
    0x00001800,
}};
Lay3 _ZTS10dBgActor_c = {{
    0x42643031,
    0x74634167,
    0x635f726f,
    0x00000000,
}};
Lay4 _ZTS13daObjBlockL_c = {{
    0x61643331,
    0x426a624f,
    0x6b636f6c,
    0x00635f4c,
}};
Lay5 g_profile_DP_BLOCK_L = {
    &_Z34daObjBlockL_c_classInit_DP_BLOCK_Lv[0],
    0x00210010,
    0x00000002,
    0x00096000,
    0x0012c000,
    0x04000000,
    0x04000000,
};
Lay6 g_profile_SW_BLOCK_L = {
    &_Z34daObjBlockL_c_classInit_SW_BLOCK_Lv[0],
    0x00240013,
    0x00000002,
    0x00064000,
    0x000c8000,
    0x01800000,
    0x01800000,
};
Lay7 g_profile_BLOCK_L = {
    &_Z31daObjBlockL_c_classInit_BLOCK_Lv[0],
    0x0020000f,
    0x00000002,
    0x00064000,
    0x000c8000,
    0x01800000,
    0x01800000,
};
Lay8 g_profile_BLOCK_LL = {
    &_Z32daObjBlockL_c_classInit_BLOCK_LLv[0],
    0x00220011,
    0x00000002,
    0x00096000,
    0x0012c000,
    0x01800000,
    0x01800000,
};
Lay9 g_profile_BK_FUTA = {
    &_Z31daObjBlockL_c_classInit_BK_FUTAv[0],
    0x00c7002e,
    0x00000002,
    0x00064000,
    0x000c8000,
    0x01800000,
    0x01800000,
};
