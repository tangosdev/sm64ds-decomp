#include "types.h"

#pragma define_section sec_rodata_gap0 ".rodata.gap0"                                              \
                                       ".rodata.gap0"                                              \
                                       ".rodata.gap0" far_data
#pragma section sec_rodata_gap0 begin

typedef struct {
    u32 w[1];
} Lay0;
typedef struct {
    u32 w[1];
} Lay1;
typedef struct {
    u32 w[2];
} Lay2;
typedef struct {
    u32 w[2];
} Lay3;
typedef struct {
    u32 w[4];
} Lay4;
typedef struct {
    u32 w[5];
} Lay5;
typedef struct {
    u32 w[5];
} Lay6;
typedef struct {
    u32 w[5];
} Lay7;
typedef struct {
    u32 w[5];
} Lay8;
typedef struct {
    u32 w[5];
} Lay9;
typedef struct {
    u32 w[6];
} Lay10;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sCurlingBitBStates;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 sCurlingBitAStates;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 sCurlingBitKinds;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 sCurlingScoreDelays;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 sCurlingStonesLeftX;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 sCurlingSlideZoneEdges;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 sCurlingSlideShiftRight;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay7 sCurlingSlideMinLeft;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay8 sCurlingSlideShiftLeft;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay9 sCurlingSlideMinRight;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay10 sCurlingHouseSpots;

Lay0 sCurlingBitBStates = {{
    0x00000201,
}};
Lay1 sCurlingBitAStates = {{
    0x00000201,
}};
Lay2 sCurlingBitKinds = {{
    0x00000001,
    0x00000002,
}};
Lay3 sCurlingScoreDelays = {{
    0x30486078,
    0x00000018,
}};
Lay4 sCurlingStonesLeftX = {{
    0x00000010,
    0x00000030,
    0x000000d0,
    0x000000f0,
}};
Lay5 sCurlingSlideZoneEdges = {{
    0x000000a0,
    0x00000080,
    0x00000060,
    0x00000040,
    0x00000020,
}};
Lay6 sCurlingSlideShiftRight = {{
    0x00000008,
    0x00000007,
    0x00000006,
    0x00000006,
    0x00000004,
}};
Lay7 sCurlingSlideMinLeft = {{
    0x00000180,
    0x00000140,
    0x00000100,
    0x000000c0,
    0x00000080,
}};
Lay8 sCurlingSlideShiftLeft = {{
    0x00000004,
    0x00000005,
    0x00000006,
    0x00000007,
    0x00000008,
}};
Lay9 sCurlingSlideMinRight = {{
    0x00000080,
    0x000000c0,
    0x00000100,
    0x00000140,
    0x00000180,
}};
Lay10 sCurlingHouseSpots = {{
    0x00000080,
    0x00000060,
    0x00000038,
    0x00000038,
    0x000000c8,
    0x00000038,
}};

#pragma section sec_rodata_gap0 end
