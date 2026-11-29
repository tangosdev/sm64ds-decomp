#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    u32 f008;
} Lay0;
typedef struct {
    u32 f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    void *f018;
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTV11dExtModel_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTS17dExtShadowModel_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN11dExtModel_cD1Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN11dExtModel_cD0Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI17dExtCommonModel_c[];

Lay0 _ZTV11dExtModel_c = {
    &_ZN11dExtModel_cD1Ev[0],
    &_ZN11dExtModel_cD0Ev[0],
    0x00000000,
};
Lay1 _ZTS17dExtShadowModel_c = {
    0x45643731,
    0x68537478,
    0x776f6461,
    0x65646f4d,
    0x00635f6c,
    0x00000000,
    &_ZTI17dExtCommonModel_c[0],
};
