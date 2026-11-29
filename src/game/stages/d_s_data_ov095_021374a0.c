#include "types.h"

typedef struct {
    void *f000;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov095_021374a0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 gObjSeesawModelFile[];

Lay0 data_ov095_021374a0 = {
    &gObjSeesawModelFile[0],
};
