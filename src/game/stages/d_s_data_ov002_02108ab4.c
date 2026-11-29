#include "types.h"

typedef struct {
    void *f000;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov002_02108ab4;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 data_ov002_0210dcb8[];

Lay0 data_ov002_02108ab4 = {
    &data_ov002_0210dcb8[0],
};
