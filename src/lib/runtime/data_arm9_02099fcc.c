#include "types.h"

typedef struct {
    u32 w[1];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sIsDispOn;

Lay0 sIsDispOn = {{
    0x00000001,
}};
