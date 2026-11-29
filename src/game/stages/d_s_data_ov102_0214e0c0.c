#include "types.h"

#pragma define_section sec_data_meta ".data.meta"                                                  \
                                     ".data.meta"                                                  \
                                     ".data.meta" far_data
#pragma section sec_data_meta begin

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

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTI15daObjSimpleBg_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTS15daObjSimpleBg_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 g_profile_BK_TOWER;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 g_profile_KI_HASIRA_DAI;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 g_profile_DOKAN;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 g_profile_KI_IWA;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 g_profile_MC_DODAI;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay7 g_profile_MC_HAZAD;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI10dBgActor_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z34daObjSimpleBg_c_classInit_BK_TOWERv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z39daObjSimpleBg_c_classInit_KI_HASIRA_DAIv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z31daObjSimpleBg_c_classInit_DOKANv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z32daObjSimpleBg_c_classInit_KI_IWAv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z34daObjSimpleBg_c_classInit_MC_DODAIv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z34daObjSimpleBg_c_classInit_MC_HAZADv[];

Lay0 _ZTI15daObjSimpleBg_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS15daObjSimpleBg_c,
    &_ZTI10dBgActor_c[0],
};
Lay1 _ZTS15daObjSimpleBg_c = {{
    0x61643531,
    0x536a624f,
    0x6c706d69,
    0x5f674265,
    0x00000063,
}};
Lay2 g_profile_BK_TOWER = {
    &_Z34daObjSimpleBg_c_classInit_BK_TOWERv[0],
    0x00ca0031,
    0x00000000,
    0x00300000,
    0x00800000,
    0x01000000,
    0x00000000,
};
Lay3 g_profile_KI_HASIRA_DAI = {
    &_Z39daObjSimpleBg_c_classInit_KI_HASIRA_DAIv[0],
    0x00b7003b,
    0x00000002,
    0x00000000,
    0x00200000,
    0x02000000,
    0x00000000,
};
Lay4 g_profile_DOKAN = {
    &_Z31daObjSimpleBg_c_classInit_DOKANv[0],
    0x00bb012a,
    0x00000002,
    0x00000000,
    0x00200000,
    0x01000000,
    0x00000000,
};
Lay5 g_profile_KI_IWA = {
    &_Z32daObjSimpleBg_c_classInit_KI_IWAv[0],
    0x00b9003d,
    0x00000002,
    0x00000000,
    0x00500000,
    0x02000000,
    0x00000000,
};
Lay6 g_profile_MC_DODAI = {
    &_Z34daObjSimpleBg_c_classInit_MC_DODAIv[0],
    0x01540154,
    0x00000000,
    0x00060000,
    0x00300000,
    0x01000000,
    0x00000000,
};
Lay7 g_profile_MC_HAZAD = {
    &_Z34daObjSimpleBg_c_classInit_MC_HAZADv[0],
    0x01550155,
    0x00000000,
    0x00060000,
    0x00300000,
    0x01000000,
    0x00000000,
};

#pragma section sec_data_meta end
