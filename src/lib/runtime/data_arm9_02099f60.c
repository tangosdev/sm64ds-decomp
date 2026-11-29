#include "types.h"

typedef struct {
    void *f000;
    u32 f004;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_02099f60;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7fBase_c11connectProcEv[];

Lay0 data_02099f60 = {
    &_ZN7fBase_c11connectProcEv[0],
    0x00000000,
};
