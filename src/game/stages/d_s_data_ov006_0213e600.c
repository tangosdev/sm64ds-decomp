#include "types.h"

typedef struct {
    u32 w[5];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sSlotReelScrollSpeeds;

Lay0 sSlotReelScrollSpeeds = {{
    0x00006000,
    0x00007000,
    0x00008000,
    0x00009000,
    0x0000a000,
}};
