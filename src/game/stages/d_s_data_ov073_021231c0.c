#include "types.h"

typedef struct {
    void *f000;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov073_021231c0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 gEwbIceACollisionFile[];

Lay0 data_ov073_021231c0 = {
    &gEwbIceACollisionFile[0],
};
