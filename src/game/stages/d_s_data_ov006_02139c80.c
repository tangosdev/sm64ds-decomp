#include "types.h"

#pragma define_section sec_data_gap33 ".data.gap33"                                                \
                                      ".data.gap33"                                                \
                                      ".data.gap33" far_data
#pragma section sec_data_gap33 begin

typedef struct {
    void *f000;
    void *f004;
} Lay0;
typedef struct {
    u32 w[16];
} Lay1;
typedef struct {
    u32 w[20];
} Lay2;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sSnowballObstacleSideSprites;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_02139c88;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov006_02139cc8;

Lay0 sSnowballObstacleSideSprites = {
    &data_ov006_02139c88,
    &data_ov006_02139cc8,
};
Lay1 data_ov006_02139c88 = {{
    0x41f900e0,
    0x0000504e,
    0x41f400f2,
    0x0000500d,
    0x01f40005,
    0x0000504d,
    0x01f3000d,
    0x0000506d,
    0x81f000e7,
    0x00005009,
    0x81f000f8,
    0x00005089,
    0x81e280e5,
    0x0000701c,
    0x41f280e5,
    0xffff701e,
}};
Lay2 data_ov006_02139cc8 = {{
    0x51f700e0, 0x0000504e, 0x41dc00ed, 0x00007019, 0x01ec80ed, 0x0000701b, 0x01dc40fd,
    0x00007059, 0x01ec00fd, 0x0000705b, 0x51fc00f2, 0x0000500d, 0x10040005, 0x0000504d,
    0x1005000d, 0x0000506d, 0x91f000e7, 0x00005009, 0x91f000f8, 0xffff5089,
}};

#pragma section sec_data_gap33 end
