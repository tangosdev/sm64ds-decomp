#include "types.h"

typedef struct {
    void *f000;
} Lay0;
typedef struct {
    u32 w[5];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov025_021138d8;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTS14daObjDpBrock_c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI10dBgActor_c[];

Lay0 data_ov025_021138d8 = {
    &_ZTI10dBgActor_c[0],
};
Lay1 _ZTS14daObjDpBrock_c = {{
    0x61643431,
    0x446a624f,
    0x6f724270,
    0x635f6b63,
    0x00000000,
}};
