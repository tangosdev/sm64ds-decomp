#include "types.h"

typedef struct {
    u32 w[4];
} Lay0;
typedef struct {
    u32 w[5];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_0208e5b0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_0208e5c0;

Lay0 data_0208e5b0 = {{
    0x656c6966,
    0x2064695f,
    0x78343025,
    0x00000000,
}};
Lay1 data_0208e5c0 = {{
    0x20515249,
    0x253a4549,
    0x20783830,
    0x253a4649,
    0x00783830,
}};
