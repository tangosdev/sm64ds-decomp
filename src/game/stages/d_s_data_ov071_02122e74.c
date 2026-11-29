#include "types.h"

#pragma define_section sec_data_casketPmf ".data.casketPmf"                                        \
                                          ".data.casketPmf"                                        \
                                          ".data.casketPmf" far_data
#pragma section sec_data_casketPmf begin

typedef struct {
    u32 w[1];
} Lay0;
typedef struct {
    void *f000;
} Lay1;
typedef struct {
    void *f000;
    u32 f004;
} Lay2;
typedef struct {
    void *f000;
    u32 f004;
} Lay3;
typedef struct {
    void *f000;
    u32 f004;
} Lay4;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay5;
typedef struct {
    u32 w[4];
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
extern Lay0 data_ov071_02122e78;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov071_02122e74;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov071_02122e7c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov071_02122e84;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov071_02122e8c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 _ZTI13daObjCasket_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 _ZTS13daObjCasket_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay7 g_profile_CASKET;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN13daObjCasket_c12St_Wait_InitEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN13daObjCasket_c15St_StandUp_MainEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN13daObjCasket_c15St_StandUp_InitEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN13daObjCasket_c12St_Wait_MainEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI10dBgActor_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z23daObjCasket_c_classInitv[];

#pragma explicit_zero_data on
Lay0 data_ov071_02122e78 = {0};
#pragma explicit_zero_data off
Lay1 data_ov071_02122e74 = {
    &_ZN13daObjCasket_c12St_Wait_InitEv[0],
};
Lay2 data_ov071_02122e7c = {
    &_ZN13daObjCasket_c15St_StandUp_MainEv[0],
    0x00000000,
};
Lay3 data_ov071_02122e84 = {
    &_ZN13daObjCasket_c15St_StandUp_InitEv[0],
    0x00000000,
};
Lay4 data_ov071_02122e8c = {
    &_ZN13daObjCasket_c12St_Wait_MainEv[0],
    0x00000000,
};
Lay5 _ZTI13daObjCasket_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS13daObjCasket_c,
    &_ZTI10dBgActor_c[0],
};
Lay6 _ZTS13daObjCasket_c = {{
    0x61643331,
    0x436a624f,
    0x656b7361,
    0x00635f74,
}};
Lay7 g_profile_CASKET = {
    &_Z23daObjCasket_c_classInitv[0],
    0x009f0040,
    0x02000002,
    0x00100000,
    0x00300000,
    0x01000000,
    0x00000000,
};

#pragma section sec_data_casketPmf end
