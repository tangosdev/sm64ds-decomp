#include "types.h"

#pragma define_section sec_data_w10bb7c ".data.w10bb7c"                                            \
                                        ".data.w10bb7c"                                            \
                                        ".data.w10bb7c" far_data
#pragma section sec_data_w10bb7c begin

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
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTVN8daDemo_c10anmModel_cE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8daDemo_c10anmModel_cD1Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8daDemo_c10anmModel_cD0Ev[];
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
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTIN8daDemo_c10anmModel_cE[];

Lay0 _ZTVN8daDemo_c10anmModel_cE = {
    &_ZN8daDemo_c10anmModel_cD1Ev[0],
    &_ZN8daDemo_c10anmModel_cD0Ev[0],
    &_ZN17dExtSimpleModel_c9DoSetFileEPcii[0],
    &_ZN14dExtAnmModel_c11UpdateVertsEv[0],
    &_ZN14dExtAnmModel_c9Virtual10ER9Matrix4x3[0],
    &_ZN14dExtAnmModel_c6RenderEPK7Vector3[0],
    &_ZN14dExtAnmModel_c9Virtual18EjPK7Vector3[0],
    0xffffffb0,
    &_ZTIN8daDemo_c10anmModel_cE[0],
};

#pragma section sec_data_w10bb7c end
