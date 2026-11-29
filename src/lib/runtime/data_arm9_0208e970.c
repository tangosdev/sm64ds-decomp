#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    u32 f008;
    void *f00c;
} Lay0;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
    void *f014;
    void *f018;
    u32 f01c;
    void *f020;
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 VTable_dExtFrameCtrl_c_dExtBlendAnmModel_cThunk;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTV14dExtAnmModel_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZThn80_N19dExtBlendAnmModel_cD1Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZThn80_N19dExtBlendAnmModel_cD0Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI14dExtAnmModel_c[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN14dExtAnmModel_cD1Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN14dExtAnmModel_cD0Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN17dExtSimpleModel_c9DoSetFileEPcii[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN14dExtAnmModel_c11UpdateVertsEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN14dExtAnmModel_c9Virtual10ER9Matrix4x3[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN14dExtAnmModel_c6RenderEPK7Vector3[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN14dExtAnmModel_c9Virtual18EjPK7Vector3[];

Lay0 VTable_dExtFrameCtrl_c_dExtBlendAnmModel_cThunk = {
    &_ZThn80_N19dExtBlendAnmModel_cD1Ev[0],
    &_ZThn80_N19dExtBlendAnmModel_cD0Ev[0],
    0x00000000,
    &_ZTI14dExtAnmModel_c[0],
};
Lay1 _ZTV14dExtAnmModel_c = {
    &_ZN14dExtAnmModel_cD1Ev[0],
    &_ZN14dExtAnmModel_cD0Ev[0],
    &_ZN17dExtSimpleModel_c9DoSetFileEPcii[0],
    &_ZN14dExtAnmModel_c11UpdateVertsEv[0],
    &_ZN14dExtAnmModel_c9Virtual10ER9Matrix4x3[0],
    &_ZN14dExtAnmModel_c6RenderEPK7Vector3[0],
    &_ZN14dExtAnmModel_c9Virtual18EjPK7Vector3[0],
    0xffffffb0,
    &_ZTI14dExtAnmModel_c[0],
};
