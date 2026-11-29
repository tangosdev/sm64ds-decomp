#include "types.h"

typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
    u32 f00c;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov025_02113a50;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN10dBgActor_c4KillEv[];

Lay0 data_ov025_02113a50 = {
    &_ZN10dBgActor_c4KillEv[0],
    0x00000000,
    0x00000000,
    0x00000000,
};
