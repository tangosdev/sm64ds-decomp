#include "types.h"

#pragma define_section sec_rodata_gap3 ".rodata.gap3"                                              \
                                       ".rodata.gap3"                                              \
                                       ".rodata.gap3" far_data
#pragma section sec_rodata_gap3 begin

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
    u32 w[2];
} Lay4;
typedef struct {
    u32 w[2];
} Lay5;
typedef struct {
    u32 w[2];
} Lay6;
typedef struct {
    u32 w[2];
} Lay7;
typedef struct {
    u32 w[3];
} Lay8;
typedef struct {
    u32 w[4];
} Lay9;
typedef struct {
    u32 w[4];
} Lay10;
typedef struct {
    u32 w[4];
} Lay11;
typedef struct {
    u32 w[5];
} Lay12;
typedef struct {
    u32 w[6];
} Lay13;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sPachinkoPipeSinkStartFrames;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 sPachinkoPipeRiseStartFrames;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 sPachinkoPipeIdleFrames;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 sPachinkoPipeRiseFrames;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 sPachinkoPipeSinkFrames;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 sPachinkoPipeIdleTimes;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 data_ov006_0212eb24;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay7 sPachinkoPipeKinds;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay8 data_ov006_0212eb44;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay9 sPachinkoPipeSinkStops;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay10 sPachinkoTargetX;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay11 sPachinkoPipeRiseStops;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay12 sPachinkoWaveColumnX;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay13 sPachinkoPopSfx;

Lay0 sPachinkoPipeSinkStartFrames = {{
    0x00040506,
}};
Lay1 sPachinkoPipeRiseStartFrames = {{
    0x00060504,
}};
Lay2 sPachinkoPipeIdleFrames = {{
    0x0e0d0c0b,
    0x0c0d0e0f,
}};
Lay3 sPachinkoPipeRiseFrames = {{
    0x03020100,
    0x00000102,
}};
Lay4 sPachinkoPipeSinkFrames = {{
    0x0a090807,
    0x00000809,
}};
Lay5 sPachinkoPipeIdleTimes = {{
    0x02030204,
    0x02030204,
}};
Lay6 data_ov006_0212eb24 = {{
    0x00000038,
    0x000000c8,
}};
Lay7 sPachinkoPipeKinds = {{
    0x00000001,
    0x00000002,
}};
Lay8 data_ov006_0212eb44 = {{
    0x00000030,
    0x00000070,
    0x000000b0,
}};
Lay9 sPachinkoPipeSinkStops = {{
    0x0000006c,
    0x000000f0,
    0x0000005c,
    0x000000e0,
}};
Lay10 sPachinkoTargetX = {{
    0x00000038,
    0x00000068,
    0x00000098,
    0x000000c8,
}};
Lay11 sPachinkoPipeRiseStops = {{
    0x00000010,
    0x00000094,
    0x00000020,
    0x000000a4,
}};
Lay12 sPachinkoWaveColumnX = {{
    0x00000018,
    0x00000050,
    0x00000080,
    0x000000b0,
    0x000000e0,
}};
Lay13 sPachinkoPopSfx = {{
    0x0000017f,
    0x00000180,
    0x00000181,
    0x00000182,
    0x00000183,
    0x00000183,
}};

#pragma section sec_rodata_gap3 end
