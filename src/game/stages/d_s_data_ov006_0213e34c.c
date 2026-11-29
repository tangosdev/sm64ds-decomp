#include "types.h"

typedef struct {
    u32 w[1];
} Lay0;
typedef struct {
    u32 w[1];
} Lay1;
typedef struct {
    u32 w[7];
} Lay2;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_0213e350;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_0213e34c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov006_0213e354;

Lay0 data_ov006_0213e350 = {{
    0x00011000,
}};
#pragma explicit_zero_data on
Lay1 data_ov006_0213e34c = {0};
#pragma explicit_zero_data off
Lay2 data_ov006_0213e354 = {{
    0x0002d000,
    0x00000000,
    0x00012000,
    0x00000000,
    0x00000000,
    0x00004000,
    0x00004800,
}};
