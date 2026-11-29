#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTVN10dScStage_c15graphCallback_cE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dGraph_c10callback_c14GraphCallback0Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dScStage_c15graphCallback_c14GraphCallback1Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dScStage_c15graphCallback_c14GraphCallback2Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dGraph_c10callback_c14GraphCallback3Ev[];

Lay0 _ZTVN10dScStage_c15graphCallback_cE = {
    &_ZN8dGraph_c10callback_c14GraphCallback0Ev[0],
    &_ZN10dScStage_c15graphCallback_c14GraphCallback1Ev[0],
    &_ZN10dScStage_c15graphCallback_c14GraphCallback2Ev[0],
    &_ZN8dGraph_c10callback_c14GraphCallback3Ev[0],
};
