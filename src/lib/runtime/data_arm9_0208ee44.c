#include "types.h"

typedef struct {
    u32 w[1];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 gFrameStep;

Lay0 gFrameStep = {{
    0x00000001,
}};
