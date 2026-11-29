#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 MSG_GEN_TEXT_FUNCS;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7Message13func_0201aca4Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7Message9AddChoiceEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7Message11AddCharPairEv[];

Lay0 MSG_GEN_TEXT_FUNCS = {
    &_ZN7Message13func_0201aca4Ev[0],
    &_ZN7Message9AddChoiceEv[0],
    &_ZN7Message11AddCharPairEv[0],
};
