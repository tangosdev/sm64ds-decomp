#include "types.h"

typedef struct {
    u32 w[6];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sSlot1ReelPos;

Lay0 sSlot1ReelPos = {{
    0x00000038,
    0x00000078,
    0x00000080,
    0x00000078,
    0x000000c8,
    0x00000078,
}};
