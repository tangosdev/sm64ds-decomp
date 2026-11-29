#include "types.h"

typedef struct {
    u32 f000;
    void *f004;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_02092718;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI7dView_c[];

Lay0 data_02092718 = {
    0x00000000,
    &_ZTI7dView_c[0],
};
