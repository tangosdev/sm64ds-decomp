#include "types.h"

#pragma define_section sec_data_gap59 ".data.gap59"                                                \
                                      ".data.gap59"                                                \
                                      ".data.gap59" far_data
#pragma section sec_data_gap59 begin

typedef struct {
    u32 w[1];
} Lay0;
typedef struct {
    u32 w[1];
} Lay1;
typedef struct {
    u32 w[1];
} Lay2;
typedef struct {
    u32 w[1];
} Lay3;
typedef struct {
    u32 w[1];
} Lay4;
typedef struct {
    void *f000;
    u32 f004;
} Lay5;
typedef struct {
    void *f000;
    void *f004;
} Lay6;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay7;
typedef struct {
    u32 f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    void *f014;
} Lay8;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sMCarloDeckSize;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 sMCarloPickAllowed;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 sMCarloPayout;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 sMCarloDealProgress;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 sMCarloCardTotal;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 g_profile_MG_MCARLO;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 _ZTI18dMgMCarloCardObj_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay7 _ZTI13dScMgMCarlo_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay8 _ZTS13dScMgMCarlo_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z23dScMgMCarlo_c_classInitv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi17__class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTS18dMgMCarloCardObj_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI19dScMgSingle3DBase_c[];

Lay0 sMCarloDeckSize = {{
    0x00000050,
}};
Lay1 sMCarloPickAllowed = {{
    0x00000001,
}};
Lay2 sMCarloPayout = {{
    0x00000005,
}};
Lay3 sMCarloDealProgress = {{
    0x00014000,
}};
Lay4 sMCarloCardTotal = {{
    0x00000050,
}};
Lay5 g_profile_MG_MCARLO = {
    &_Z23dScMgMCarlo_c_classInitv[0],
    0x017d017d,
};
Lay6 _ZTI18dMgMCarloCardObj_c = {
    &_ZTVN3abi17__class_type_infoE[0],
    &_ZTS18dMgMCarloCardObj_c[0],
};
Lay7 _ZTI13dScMgMCarlo_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS13dScMgMCarlo_c,
    &_ZTI19dScMgSingle3DBase_c[0],
};
Lay8 _ZTS13dScMgMCarlo_c = {
    0x53643331, 0x4d674d63, 0x6c726143, 0x00635f6f, 0x00000000, &_ZTI18dMgMCarloCardObj_c,
};

#pragma section sec_data_gap59 end
