#include "types.h"

#pragma define_section sec_data_w10b9e4 ".data.w10b9e4"                                            \
                                        ".data.w10b9e4"                                            \
                                        ".data.w10b9e4" far_data
#pragma section sec_data_w10b9e4 begin

typedef struct {
    u32 w[6];
} Lay0;
typedef struct {
    u32 w[6];
} Lay1;
typedef struct {
    u32 w[6];
} Lay2;
typedef struct {
    u32 w[6];
} Lay3;
typedef struct {
    u32 w[7];
} Lay4;
typedef struct {
    void *f000;
    u32 f004;
    u32 f008;
    u32 f00c;
    u32 f010;
    u32 f014;
    u32 f018;
} Lay5;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTSN8daDemo_c10anmModel_cE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov002_0210ba2c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov002_0210ba14;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_ov002_0210b9fc;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 _ZTSN8daDemo_c13simpleModel_cE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 g_profile_DEMO;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _Z18daDemo_c_classInitv[];

Lay0 _ZTSN8daDemo_c10anmModel_cE = {{
    0x6164384e,
    0x6f6d6544,
    0x3031635f,
    0x4d6d6e61,
    0x6c65646f,
    0x0045635f,
}};
Lay1 data_ov002_0210ba2c = {{
    0x81f880e8,
    0x00003015,
    0x01f84008,
    0x00003095,
    0x41f80008,
    0xffff70b5,
}};
Lay2 data_ov002_0210ba14 = {{
    0x81f880e8,
    0x00000006,
    0x01f84008,
    0x00000086,
    0x41f80008,
    0xffff70a6,
}};
Lay3 data_ov002_0210b9fc = {{
    0x81f040f0,
    0x00004037,
    0x81f04000,
    0x00005077,
    0x81f04008,
    0xffff70b7,
}};
Lay4 _ZTSN8daDemo_c13simpleModel_cE = {{
    0x6164384e,
    0x6f6d6544,
    0x3331635f,
    0x706d6973,
    0x6f4d656c,
    0x5f6c6564,
    0x00004563,
}};
Lay5 g_profile_DEMO = {
    &_Z18daDemo_c_classInitv[0],
    0x01600160,
    0x64800002,
    0x003e8000,
    0x003e8000,
    0x02710000,
    0x02710000,
};

#pragma section sec_data_w10b9e4 end
