#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
    void *f014;
} Lay0;
typedef struct {
    void *f000;
    void *f004;
    u32 f008;
    u32 f00c;
    void *f010;
    u32 f014;
    void *f018;
    u32 f01c;
    u32 f020;
    void *f024;
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTV17dExtSimpleModel_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTI14dExtAnmModel_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN17dExtSimpleModel_cD1Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN17dExtSimpleModel_cD0Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN17dExtSimpleModel_c9DoSetFileEPcii[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN17dExtSimpleModel_c11UpdateVertsEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN17dExtSimpleModel_c9Virtual10ER9Matrix4x3[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN17dExtSimpleModel_c6RenderEPK7Vector3[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi21__vmi_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTS14dExtAnmModel_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI17dExtSimpleModel_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI15dExtFrameCtrl_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI19dExtBlendAnmModel_c[];

Lay0 _ZTV17dExtSimpleModel_c = {
    &_ZN17dExtSimpleModel_cD1Ev[0],
    &_ZN17dExtSimpleModel_cD0Ev[0],
    &_ZN17dExtSimpleModel_c9DoSetFileEPcii[0],
    &_ZN17dExtSimpleModel_c11UpdateVertsEv[0],
    &_ZN17dExtSimpleModel_c9Virtual10ER9Matrix4x3[0],
    &_ZN17dExtSimpleModel_c6RenderEPK7Vector3[0],
};
Lay1 _ZTI14dExtAnmModel_c = {
    &_ZTVN3abi21__vmi_class_type_infoE[0],
    &_ZTS14dExtAnmModel_c[0],
    0x00000000,
    0x00000002,
    &_ZTI17dExtSimpleModel_c[0],
    0x00000002,
    &_ZTI15dExtFrameCtrl_c[0],
    0x00005002,
    0x00000000,
    &_ZTI19dExtBlendAnmModel_c[0],
};
