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
    u32 w[6];
} Lay3;
typedef struct {
    u32 w[6];
} Lay4;
typedef struct {
    u32 w[8];
} Lay5;
typedef struct {
    u32 w[8];
} Lay6;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sCurling2StepXPicks;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 sCurling2StepXFastPicks;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 sCurling2StepModes;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov006_0212e51c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_ov006_0212e504;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 sCurling2ScrollX;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 sCurling2ScrollY;

Lay0 sCurling2StepXPicks = {{
    0x00000201,
}};
Lay1 sCurling2StepXFastPicks = {{
    0x00000201,
}};
Lay2 sCurling2StepModes = {{
    0x00000001,
    0x00000002,
}};
Lay3 data_ov006_0212e51c = {{
    0x0000007c,
    0x0000007c,
    0x0000007c,
    0x00000060,
    0x00000060,
    0x00000044,
}};
Lay4 data_ov006_0212e504 = {{
    0x00000062,
    0x00000080,
    0x0000009e,
    0x00000071,
    0x0000008f,
    0x00000080,
}};
Lay5 sCurling2ScrollX = {{
    0x00000080,
    0x00000080,
    0x00000080,
    0x00000000,
    0x00000000,
    0x00000100,
    0x00000080,
    0x00000100,
}};
Lay6 sCurling2ScrollY = {{
    0x00000060,
    0x00000060,
    0x00000000,
    0x00000060,
    0x00000038,
    0x00000038,
    0x00000000,
    0x00000060,
}};

#pragma section sec_rodata_gap0 end
