#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;
typedef struct {
    u32 w[5];
} Lay1;
typedef struct {
    u32 w[5];
} Lay2;
typedef struct {
    u32 w[5];
} Lay3;
typedef struct {
    u32 f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
    void *f01c;
} Lay4;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTV17dExtCommonModel_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTS17dExtSimpleModel_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 _ZTS17dExtCommonModel_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 _ZTS17dExtAnmMaterial_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 _ZTS19dExtBlendAnmModel_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN17dExtCommonModel_cD1Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN17dExtCommonModel_cD0Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN17dExtCommonModel_c9DoSetFileEPcii[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI17dExtSimpleModel_c[];

Lay0 _ZTV17dExtCommonModel_c = {
    &_ZN17dExtCommonModel_cD1Ev[0],
    &_ZN17dExtCommonModel_cD0Ev[0],
    &_ZN17dExtCommonModel_c9DoSetFileEPcii[0],
};
Lay1 _ZTS17dExtSimpleModel_c = {{
    0x45643731,
    0x69537478,
    0x656c706d,
    0x65646f4d,
    0x00635f6c,
}};
Lay2 _ZTS17dExtCommonModel_c = {{
    0x45643731,
    0x6f437478,
    0x6e6f6d6d,
    0x65646f4d,
    0x00635f6c,
}};
Lay3 _ZTS17dExtAnmMaterial_c = {{
    0x45643731,
    0x6e417478,
    0x74614d6d,
    0x61697265,
    0x00635f6c,
}};
Lay4 _ZTS19dExtBlendAnmModel_c = {
    0x45643931, 0x6c427478, 0x41646e65, 0x6f4d6d6e,
    0x5f6c6564, 0x00000063, 0x00000000, &_ZTI17dExtSimpleModel_c[0],
};
