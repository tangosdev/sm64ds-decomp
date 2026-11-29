#include "types.h"

#pragma define_section sec_data_w10babc ".data.w10babc"                                            \
                                        ".data.w10babc"                                            \
                                        ".data.w10babc" far_data
#pragma section sec_data_w10babc begin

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
} Lay1;
typedef struct {
    u32 w[8];
} Lay2;
typedef struct {
    u32 w[8];
} Lay3;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTVN8daDemo_c13simpleModel_cE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTIN8daDemo_c13simpleModel_cE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov002_0210bb1c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov002_0210bb3c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8daDemo_c13simpleModel_cD1Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8daDemo_c13simpleModel_cD0Ev[];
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
extern u8 _ZTSN8daDemo_c13simpleModel_cE[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTIN8daDemo_c7param_cE[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI17dExtSimpleModel_c[];

Lay0 _ZTVN8daDemo_c13simpleModel_cE = {
    &_ZN8daDemo_c13simpleModel_cD1Ev[0],
    &_ZN8daDemo_c13simpleModel_cD0Ev[0],
    &_ZN17dExtSimpleModel_c9DoSetFileEPcii[0],
    &_ZN17dExtSimpleModel_c11UpdateVertsEv[0],
    &_ZN17dExtSimpleModel_c9Virtual10ER9Matrix4x3[0],
    &_ZN17dExtSimpleModel_c6RenderEPK7Vector3[0],
};
Lay1 _ZTIN8daDemo_c13simpleModel_cE = {
    &_ZTVN3abi21__vmi_class_type_infoE[0],
    &_ZTSN8daDemo_c13simpleModel_cE[0],
    0x00000000,
    0x00000002,
    &_ZTIN8daDemo_c7param_cE[0],
    0x00005002,
    &_ZTI17dExtSimpleModel_c[0],
    0x00000002,
};
Lay2 data_ov002_0210bb1c = {{
    0x81f480f0,
    0x00000023,
    0x400480f0,
    0x00000025,
    0x41f40008,
    0x000070a3,
    0x00048008,
    0xffff70a5,
}};
Lay3 data_ov002_0210bb3c = {{
    0x81f480f0,
    0x00002032,
    0x400480f0,
    0x00002034,
    0x41f40008,
    0x000070b2,
    0x00048008,
    0xffff70b4,
}};

#pragma section sec_data_w10babc end
