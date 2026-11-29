#include "types.h"

typedef struct {
    void *f000;
    u32 f004;
} Lay0;
typedef struct {
    void *f000;
    u32 f004;
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov022_02114424;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov022_0211442c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN21daObj_volcanoCannon_c10ExecuteFlyEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN21daObj_volcanoCannon_c8EnterFlyEv[];

Lay0 data_ov022_02114424 = {
    &_ZN21daObj_volcanoCannon_c10ExecuteFlyEv[0],
    0x00000000,
};
Lay1 data_ov022_0211442c = {
    &_ZN21daObj_volcanoCannon_c8EnterFlyEv[0],
    0x00000000,
};
