#include "types.h"

typedef struct {
    u32 w[1];
} Lay0;
typedef struct {
    u32 w[1];
} Lay1;
typedef struct {
    u32 w[1];
} Lay2;
typedef struct {
    u32 w[1];
} Lay3;
typedef struct {
    u32 w[2];
} Lay4;
typedef struct {
    u32 w[64];
} Lay5;

/* local extern: symbols.txt spelling, header decl not usable here */
extern const Lay0 sAmidaPatterns;
/* local extern: symbols.txt spelling, header decl not usable here */
extern const Lay1 sAmidaPatternRungSkip;
/* local extern: symbols.txt spelling, header decl not usable here */
extern const Lay2 sAmidaPatternSpeeds;
/* local extern: symbols.txt spelling, header decl not usable here */
extern const Lay3 sAmidaPatternGoalShuffle;
/* local extern: symbols.txt spelling, header decl not usable here */
extern const Lay4 sAmidaPatternExtraRungs;
/* local extern: symbols.txt spelling, header decl not usable here */
extern const Lay5 sAmidaPatternSpeedUp;

const Lay0 sAmidaPatterns = {{
    0x00000001,
}};
const Lay1 sAmidaPatternRungSkip = {{
    0x00000001,
}};
const Lay2 sAmidaPatternSpeeds = {{
    0x00000001,
}};
const Lay3 sAmidaPatternGoalShuffle = {{
    0x00000001,
}};
const Lay4 sAmidaPatternExtraRungs = {{
    0x00000000,
    0x00000000,
}};
const Lay5 sAmidaPatternSpeedUp = {{
    0x00000001, 0x00000001, 0x00000001, 0x00000003, 0x00000002, 0x00000000, 0x00000000, 0x00000001,
    0x00000002, 0x00000002, 0x00000001, 0x00000001, 0x00000000, 0x00000003, 0x00000001, 0x00000001,
    0x00000001, 0x00000004, 0x00000002, 0x00000001, 0x00000000, 0x00000000, 0x00000003, 0x00000003,
    0x00000003, 0x00000001, 0x00000000, 0x00000002, 0x00000001, 0x00000002, 0x00000002, 0x00000003,
    0x00000002, 0x00000000, 0x00000002, 0x00000001, 0x00000001, 0x00000001, 0x00000006, 0x00000002,
    0x00000001, 0x00000000, 0x00000001, 0x00000003, 0x00000003, 0x00000004, 0x00000001, 0x00000000,
    0x00000001, 0x00000001, 0x00000002, 0x00000001, 0x00000001, 0x00000001, 0x00000000, 0x00000003,
    0x00000001, 0x00000003, 0x00000002, 0x00000004, 0x00000002, 0x00000000, 0x00000004, 0x00000000,
}};
