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
extern Lay0 data_ov026_02113dd0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov026_02113dd8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN17daWater_Suikomi_c6State0Ev[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN17daWater_Suikomi_c10InitState0Ev[];

Lay0 data_ov026_02113dd0 = {
    &_ZN17daWater_Suikomi_c6State0Ev[0],
    0x00000000,
};
Lay1 data_ov026_02113dd8 = {
    &_ZN17daWater_Suikomi_c10InitState0Ev[0],
    0x00000000,
};
