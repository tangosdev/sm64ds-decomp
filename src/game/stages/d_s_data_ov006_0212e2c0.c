#include "types.h"

typedef struct {
    u32 w[2];
} Lay0;
typedef struct {
    u32 w[2];
} Lay1;
typedef struct {
    u32 w[2];
} Lay2;
typedef struct {
    u32 w[2];
} Lay3;
typedef struct {
    u32 w[2];
} Lay4;
typedef struct {
    u32 w[8];
} Lay5;

/* local extern: symbols.txt spelling, header decl not usable here */
extern const Lay0 sBomroomPenGateY;
/* local extern: symbols.txt spelling, header decl not usable here */
extern const Lay1 sBomroomHatchPanelX;
/* local extern: symbols.txt spelling, header decl not usable here */
extern const Lay2 sBomroomHatchPanelY;
/* local extern: symbols.txt spelling, header decl not usable here */
extern const Lay3 sBomroomPenGateX;
/* local extern: symbols.txt spelling, header decl not usable here */
extern const Lay4 sBomroomMarkerY;
/* local extern: symbols.txt spelling, header decl not usable here */
extern const Lay5 sBomroomSpawnDelays;

const Lay0 sBomroomPenGateY = {{
    0x00000050,
    0x00000050,
}};
const Lay1 sBomroomHatchPanelX = {{
    0x00000080,
    0x00000080,
}};
const Lay2 sBomroomHatchPanelY = {{
    0x00000008,
    0x000000b8,
}};
const Lay3 sBomroomPenGateX = {{
    0x00000000,
    0x00000100,
}};
const Lay4 sBomroomMarkerY = {{
    0x00000010,
    0x000000b4,
}};
const Lay5 sBomroomSpawnDelays = {{
    0x00600060,
    0x00480060,
    0x00600030,
    0x00480048,
    0x00200060,
    0x00480060,
    0x00600060,
    0x00600060,
}};
