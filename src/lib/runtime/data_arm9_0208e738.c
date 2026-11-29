#include "types.h"

typedef struct {
    u32 w[1];
} Lay0;
typedef struct {
    void *f000;
    void *f004;
} Lay1;
typedef struct {
    void *f000;
    void *f004;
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
    void *f000;
    void *f004;
    void *f008;
} Lay6;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay7;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay8;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay9;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay10;
typedef struct {
    u32 f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    void *f014;
} Lay11;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_0208e738;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTI11dExtModel_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 _ZTI15dExtFrameCtrl_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 _ZTI19dExtBlendAnmModel_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 _ZTI15dExtAnm2Model_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 _ZTI17dExtAnmMaterial_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 _ZTI15dExtAnmTexPat_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay7 _ZTI17dExtShadowModel_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay8 _ZTI17dExtSimpleModel_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay9 _ZTI15dExtAnmTexSRT_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay10 _ZTI17dExtCommonModel_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay11 _ZTS11dExtModel_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi17__class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTS15dExtFrameCtrl_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTS19dExtBlendAnmModel_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI14dExtAnmModel_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTS15dExtAnm2Model_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTS17dExtAnmMaterial_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTS15dExtAnmTexPat_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTS17dExtShadowModel_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTS17dExtSimpleModel_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTS15dExtAnmTexSRT_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTS17dExtCommonModel_c[];

Lay0 data_0208e738 = {{
    0x00000001,
}};
Lay1 _ZTI11dExtModel_c = {
    &_ZTVN3abi17__class_type_infoE[0],
    &_ZTS11dExtModel_c,
};
Lay2 _ZTI15dExtFrameCtrl_c = {
    &_ZTVN3abi17__class_type_infoE[0],
    &_ZTS15dExtFrameCtrl_c[0],
};
Lay3 _ZTI19dExtBlendAnmModel_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS19dExtBlendAnmModel_c[0],
    &_ZTI14dExtAnmModel_c[0],
};
Lay4 _ZTI15dExtAnm2Model_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS15dExtAnm2Model_c[0],
    &_ZTI14dExtAnmModel_c[0],
};
Lay5 _ZTI17dExtAnmMaterial_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS17dExtAnmMaterial_c[0],
    &_ZTI15dExtFrameCtrl_c,
};
Lay6 _ZTI15dExtAnmTexPat_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS15dExtAnmTexPat_c[0],
    &_ZTI15dExtFrameCtrl_c,
};
Lay7 _ZTI17dExtShadowModel_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS17dExtShadowModel_c[0],
    &_ZTI11dExtModel_c,
};
Lay8 _ZTI17dExtSimpleModel_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS17dExtSimpleModel_c[0],
    &_ZTI11dExtModel_c,
};
Lay9 _ZTI15dExtAnmTexSRT_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS15dExtAnmTexSRT_c[0],
    &_ZTI15dExtFrameCtrl_c,
};
Lay10 _ZTI17dExtCommonModel_c = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTS17dExtCommonModel_c[0],
    &_ZTI11dExtModel_c,
};
Lay11 _ZTS11dExtModel_c = {
    0x45643131, 0x6f4d7478, 0x5f6c6564, 0x00000063, 0x00000000, &_ZTI15dExtAnmTexSRT_c,
};
