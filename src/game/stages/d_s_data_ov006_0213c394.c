#include "types.h"

#pragma define_section sec_data_w13b814 ".data.w13b814"                                            \
                                        ".data.w13b814"                                            \
                                        ".data.w13b814" far_data
#pragma section sec_data_w13b814 begin

typedef struct {
    u32 w[1];
} Lay0;
typedef struct {
    u32 w[7];
} Lay1;
typedef struct {
    u32 w[8];
} Lay2;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sCurlingMgDirPath;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_0213c398;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 sCurlingBgCurling2NcgPath;

Lay0 sCurlingMgDirPath = {{
    0x2f474d2f,
}};
Lay1 data_ov006_0213c398 = {{
    0x64325f64,
    0x5f676d5f,
    0x635f6762,
    0x696c7275,
    0x5f31676e,
    0x2e67636e,
    0x006e6962,
}};
Lay2 sCurlingBgCurling2NcgPath = {{
    0x2f474d2f,
    0x64325f64,
    0x5f676d5f,
    0x635f6762,
    0x696c7275,
    0x5f32676e,
    0x2e67636e,
    0x006e6962,
}};

#pragma section sec_data_w13b814 end
