#include "types.h"

typedef struct {
    void *f000;
} Lay0;
typedef struct {
    u32 w[5];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov033_02112404;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTS14daObjTtWater_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI10dBgActor_c[];

Lay0 data_ov033_02112404 = {
    &_ZTI10dBgActor_c[0],
};
Lay1 _ZTS14daObjTtWater_c = {{
    0x61643431,
    0x546a624f,
    0x74615774,
    0x635f7265,
    0x00000000,
}};
