#include "types.h"

#pragma define_section sec_data_gap50 ".data.gap50"                                                \
                                      ".data.gap50"                                                \
                                      ".data.gap50" far_data
#pragma section sec_data_gap50 begin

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
    u32 w[1];
} Lay4;
typedef struct {
    u32 w[1];
} Lay5;
typedef struct {
    u32 w[1];
} Lay6;
typedef struct {
    u32 w[1];
} Lay7;
typedef struct {
    u32 w[2];
} Lay8;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sTrmpLinePushWeakPitchEnd;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 sTrmpLinePushWeakPitchMid;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 sTrmpLinePushStrongPitchEnd;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 sTrmpLineStrongPitchMid;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 sTrmpLineWeakPitchMid;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 sTrmpLineWeakPitchEnd;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 sTrmpLineStrongPitchEnd;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay7 sTrmpLinePushStrongPitchMid;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay8 data_ov006_0213b314;

Lay0 sTrmpLinePushWeakPitchEnd = {{
    0xfffffeca,
}};
Lay1 sTrmpLinePushWeakPitchMid = {{
    0x00000118,
}};
Lay2 sTrmpLinePushStrongPitchEnd = {{
    0xfffffeca,
}};
Lay3 sTrmpLineStrongPitchMid = {{
    0x00000118,
}};
Lay4 sTrmpLineWeakPitchMid = {{
    0x00000118,
}};
Lay5 sTrmpLineWeakPitchEnd = {{
    0xfffffeca,
}};
Lay6 sTrmpLineStrongPitchEnd = {{
    0xfffffeca,
}};
Lay7 sTrmpLinePushStrongPitchMid = {{
    0x00000118,
}};
Lay8 data_ov006_0213b314 = {{
    0x676e6972,
    0x00000000,
}};

#pragma section sec_data_gap50 end
