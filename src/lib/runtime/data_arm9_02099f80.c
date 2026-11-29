#include "types.h"

typedef struct {
    u32 w[1];
} Lay0;
typedef struct {
    u32 w[1];
} Lay1;
typedef struct {
    u32 w[3];
} Lay2;
typedef struct {
    u32 w[4];
} Lay3;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_02099f80;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_02099f84;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_02099f88;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_02099f94;

Lay0 data_02099f80 = {{
    0x00040201,
}};
Lay1 data_02099f84 = {{
    0x00040201,
}};
Lay2 data_02099f88 = {{
    0x00001000,
    0x00001000,
    0x00001000,
}};
Lay3 data_02099f94 = {{
    0x00080004,
    0x00200010,
    0x00800040,
    0x02000100,
}};
