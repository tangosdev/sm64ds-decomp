#include "types.h"

#pragma define_section sec_data_w13b814 ".data.w13b814"                                            \
                                        ".data.w13b814"                                            \
                                        ".data.w13b814" far_data
#pragma section sec_data_w13b814 begin

typedef struct {
    u32 w[1];
} Lay0;
typedef struct {
    void *f000;
    void *f004;
} Lay1;
typedef struct {
    void *f000;
    u32 f004;
} Lay2;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay3;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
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
    u32 w[4];
} Lay7;
typedef struct {
    u32 w[5];
} Lay8;
typedef struct {
    u32 f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    void *f018;
} Lay9;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sCardDrawsLeft;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTI12dMgCardObj_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 g_profile_MG_CARD;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 _ZTI11dScMgCard_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 _ZTI17dMgDilarCardObj_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 _ZTI19dScMgSingle3DBase_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 _ZTS12dMgCardObj_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay7 _ZTS11dScMgCard_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay8 _ZTS17dMgDilarCardObj_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay9 sCardNcgByLanguage;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi17__class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z21dScMgCard_c_classInitv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTS19dScMgSingle3DBase_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI11dScMgBase_c[];

Lay0 sCardDrawsLeft = {{
    0x00000001,
}};
Lay1 _ZTI12dMgCardObj_c = {
    &_ZTVN3abi17__class_type_infoE[0],
    &_ZTS12dMgCardObj_c,
};
Lay2 g_profile_MG_CARD = {
    &_Z21dScMgCard_c_classInitv[0],
    0x017b017b,
};
Lay3 _ZTI11dScMgCard_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS11dScMgCard_c,
    &_ZTI19dScMgSingle3DBase_c,
};
Lay4 _ZTI17dMgDilarCardObj_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS17dMgDilarCardObj_c,
    &_ZTI12dMgCardObj_c,
};
Lay5 _ZTI19dScMgSingle3DBase_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS19dScMgSingle3DBase_c[0],
    &_ZTI11dScMgBase_c[0],
};
Lay6 _ZTS12dMgCardObj_c = {{
    0x4d643231,
    0x72614367,
    0x6a624f64,
    0x0000635f,
}};
Lay7 _ZTS11dScMgCard_c = {{
    0x53643131,
    0x43674d63,
    0x5f647261,
    0x00000063,
}};
Lay8 _ZTS17dMgDilarCardObj_c = {{
    0x4d643731,
    0x6c694467,
    0x61437261,
    0x624f6472,
    0x00635f6a,
}};
Lay9 sCardNcgByLanguage = {
    0x000000ba, 0x000000bc, 0x000000b7, 0x000000b8, 0x000000b9, 0x00000000, &_ZTI12dMgCardObj_c,
};

#pragma section sec_data_w13b814 end
