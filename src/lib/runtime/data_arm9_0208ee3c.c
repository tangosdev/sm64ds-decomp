#include "types.h"

typedef struct {
    u32 w[1];
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 gBacklightEnabled;

Lay0 gBacklightEnabled = {{
    0x00000001,
}};
