#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTV10dCcAcPos_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dCcAcPos_cD1Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dCcAcPos_cD0Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dCcAcPos_c6GetPosEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dCcAcPos_c10GetOwnerIDEv[];

Lay0 _ZTV10dCcAcPos_c = {
    &_ZN10dCcAcPos_cD1Ev[0],
    &_ZN10dCcAcPos_cD0Ev[0],
    &_ZN10dCcAcPos_c6GetPosEv[0],
    &_ZN10dCcAcPos_c10GetOwnerIDEv[0],
};
