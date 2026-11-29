#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov025_021138c4;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7daDkk_c16OnAimedAtWithEggEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN8dActor_c25OnAimedAtWithEggReturnVecEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dBgActor_c4KillEv[];

Lay0 data_ov025_021138c4 = {
    &_ZN7daDkk_c16OnAimedAtWithEggEv[0],
    &_ZN8dActor_c25OnAimedAtWithEggReturnVecEv[0],
    &_ZN10dBgActor_c4KillEv[0],
};
