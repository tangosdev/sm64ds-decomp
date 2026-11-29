#include "types.h"

typedef struct {
    void *f000;
} Lay0;
typedef struct {
    u32 w[5];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov047_021124d4;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTS17daObjKm3_Dorifu_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI13daObjDorifu_c[];

Lay0 data_ov047_021124d4 = {
    &_ZTI13daObjDorifu_c[0],
};
Lay1 _ZTS17daObjKm3_Dorifu_c = {{
    0x61643731,
    0x4b6a624f,
    0x445f336d,
    0x6669726f,
    0x00635f75,
}};
