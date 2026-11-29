#include "types.h"

#pragma define_section sec_rodata_after_sound ".rodata.after_sound"                                \
                                              ".rodata.after_sound"                                \
                                              ".rodata.after_sound" far_data
#pragma section sec_rodata_after_sound begin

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
    u32 w[10];
} Lay5;
typedef struct {
    u32 w[15];
} Lay6;
typedef struct {
    u32 w[15];
} Lay7;
typedef struct {
    u32 w[15];
} Lay8;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sTeresaBigBooFrameTimes;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 sTeresaBigBooHoverPicks;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 sTeresaRevealAnimFrames;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 sTeresaRevealSlideFrames;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 sTeresaBg3FlashTimes;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 sTeresaBooTouchOffsets;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 sTeresaSpawnCounts;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay7 sTeresaSpawnKinds;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay8 sTeresaSpawnBurst;

Lay0 sTeresaBigBooFrameTimes = {{
    0x000c0008,
}};
Lay1 sTeresaBigBooHoverPicks = {{
    0x00000302,
}};
Lay2 sTeresaRevealAnimFrames = {{
    0x03020100,
    0x01020304,
}};
Lay3 sTeresaRevealSlideFrames = {{
    0x03020100,
    0x01020304,
}};
Lay4 sTeresaBg3FlashTimes = {{
    0x00180018,
    0x00080008,
    0x00040004,
    0x00040004,
}};
Lay5 sTeresaBooTouchOffsets = {{
    0x00000000,
    0x00000000,
    0xfffffffa,
    0xfffffffa,
    0xfffffffa,
    0x00000006,
    0x00000006,
    0xfffffffa,
    0x00000006,
    0x00000006,
}};
Lay6 sTeresaSpawnCounts = {{
    0x00000001,
    0x00000002,
    0x00000003,
    0x00000002,
    0x00000003,
    0x00000004,
    0x00000003,
    0x00000005,
    0x00000004,
    0x00000002,
    0x00000005,
    0x00000004,
    0x00000006,
    0x00000004,
    0x00000008,
}};
Lay7 sTeresaSpawnKinds = {{
    0x00000001,
    0x00000001,
    0x00000001,
    0x00000003,
    0x00000003,
    0x00000001,
    0x00000005,
    0x00000001,
    0x00000002,
    0x00000006,
    0x00000003,
    0x00000004,
    0x00000001,
    0x00000005,
    0x00000008,
}};
Lay8 sTeresaSpawnBurst = {{
    0x00000000,
    0x00000000,
    0x00000002,
    0x00000000,
    0x00000000,
    0x00000002,
    0x00000000,
    0x00000002,
    0x00000000,
    0x00000000,
    0x00000002,
    0x00000000,
    0x00000002,
    0x00000000,
    0x00000000,
}};

#pragma section sec_rodata_after_sound end
