#include "types.h"

typedef struct {
    u32 w[6];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sRouletteSlowStops;

Lay0 sRouletteSlowStops = {{
    0x1fff0aaa,
    0x4aaa3554,
    0x75545fff,
    0x9fff8aaa,
    0xcaaab554,
    0xf554dfff,
}};
