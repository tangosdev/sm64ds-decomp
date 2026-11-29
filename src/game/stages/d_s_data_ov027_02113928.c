#include "types.h"

typedef struct {
    u32 f000;
    void *f004;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov027_02113928;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI12daIDonketu_c[];

Lay0 data_ov027_02113928 = {
    0x00000000,
    &_ZTI12daIDonketu_c[0],
};
