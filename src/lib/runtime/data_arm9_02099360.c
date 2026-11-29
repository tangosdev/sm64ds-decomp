#include "types.h"

typedef struct {
    u32 f000;
    void *f004;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_02099360;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTI5dBgPi[];

Lay0 data_02099360 = {
    0x00000000,
    &_ZTI5dBgPi[0],
};
