#include "types.h"

typedef struct {
    void *f000;
    void *f004;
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
    u32 w[5];
} Lay4;
typedef struct {
    u32 f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    void *f018;
} Lay5;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTV17dExtAnmMaterial_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTS15dExtAnmTexPat_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 _ZTS15dExtAnmTexSRT_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 _ZTS14dExtAnmModel_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 _ZTS15dExtAnm2Model_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 _ZTS15dExtFrameCtrl_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN17dExtAnmMaterial_cD1Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN17dExtAnmMaterial_cD0Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI17dExtShadowModel_c[];

Lay0 _ZTV17dExtAnmMaterial_c = {
    &_ZN17dExtAnmMaterial_cD1Ev[0],
    &_ZN17dExtAnmMaterial_cD0Ev[0],
};
Lay1 _ZTS15dExtAnmTexPat_c = {{
    0x45643531,
    0x6e417478,
    0x7865546d,
    0x5f746150,
    0x00000063,
}};
Lay2 _ZTS15dExtAnmTexSRT_c = {{
    0x45643531,
    0x6e417478,
    0x7865546d,
    0x5f545253,
    0x00000063,
}};
Lay3 _ZTS14dExtAnmModel_c = {{
    0x45643431,
    0x6e417478,
    0x646f4d6d,
    0x635f6c65,
    0x00000000,
}};
Lay4 _ZTS15dExtAnm2Model_c = {{
    0x45643531,
    0x6e417478,
    0x6f4d326d,
    0x5f6c6564,
    0x00000063,
}};
Lay5 _ZTS15dExtFrameCtrl_c = {
    0x45643531,
    0x72467478,
    0x43656d61,
    0x5f6c7274,
    0x00000063,
    0x00000000,
    &_ZTI17dExtShadowModel_c[0],
};
