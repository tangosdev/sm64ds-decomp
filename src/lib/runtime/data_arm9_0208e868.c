#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
    u32 f00c;
    void *f010;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTV17dExtShadowModel_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN17dExtShadowModel_cD1Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN17dExtShadowModel_cD0Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN17dExtShadowModel_c9DoSetFileEPcii[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI11dExtModel_c[];

Lay0 _ZTV17dExtShadowModel_c = {
    &_ZN17dExtShadowModel_cD1Ev[0],
    &_ZN17dExtShadowModel_cD0Ev[0],
    &_ZN17dExtShadowModel_c9DoSetFileEPcii[0],
    0x00000000,
    &_ZTI11dExtModel_c[0],
};
