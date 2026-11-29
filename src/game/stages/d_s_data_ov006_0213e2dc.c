#include "types.h"

typedef struct {
    u32 w[1];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sRouletteResultIndex;

Lay0 sRouletteResultIndex = {{
    0xffffffff,
}};
