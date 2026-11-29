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
    void *f000;
    void *f004;
} Lay4;
typedef struct {
    void *f000;
    u32 f004;
} Lay5;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    u32 f00c;
    void *f010;
} Lay6;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sMCarlo2DeckSize;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 sMCarlo2CardsWanted;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 sMCarlo2DealProgress;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 sMCarlo2PickAllowed;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 _ZTI19dMgMCarlo2CardObj_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 g_profile_MG_MCARLO2;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 _ZTI14dScMgMCarlo2_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi17__class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTS19dMgMCarlo2CardObj_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z24dScMgMCarlo2_c_classInitv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTS14dScMgMCarlo2_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI19dScMgSingle3DBase_c[];

Lay0 sMCarlo2DeckSize = {{
    0x00000028,
}};
Lay1 sMCarlo2CardsWanted = {{
    0x00000028,
}};
Lay2 sMCarlo2DealProgress = {{
    0x00014000,
}};
Lay3 sMCarlo2PickAllowed = {{
    0x00000001,
}};
Lay4 _ZTI19dMgMCarlo2CardObj_c = {
    &_ZTVN3abi17__class_type_infoE[0],
    &_ZTS19dMgMCarlo2CardObj_c[0],
};
Lay5 g_profile_MG_MCARLO2 = {
    &_Z24dScMgMCarlo2_c_classInitv[0],
    0x017e017e,
};
Lay6 _ZTI14dScMgMCarlo2_c = {
    &_ZTVN3abi20__si_class_type_infoE[0], &_ZTS14dScMgMCarlo2_c[0],
    &_ZTI19dScMgSingle3DBase_c[0],        0x00000000,
    &_ZTI19dMgMCarlo2CardObj_c,
};

#pragma section sec_data_gap59 end
