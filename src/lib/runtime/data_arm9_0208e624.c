#include "types.h"

typedef struct {
    u32 w[4];
} Lay0;
typedef struct {
    u32 w[5];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_0208e624;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_0208e634;

Lay0 data_0208e624 = {{
    0x746f6f52,
    0x70616548,
    0x6f724220,
    0x006e656b,
}};
Lay1 data_0208e634 = {{
    0x656d6147,
    0x70616548,
    0x2b643425,
    0x4b643425,
    0x00000042,
}};
