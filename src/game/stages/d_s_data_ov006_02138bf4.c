#include "types.h"

#pragma define_section sec_data_gap32 ".data.gap32"                                                \
                                      ".data.gap32"                                                \
                                      ".data.gap32" far_data
#pragma section sec_data_gap32 begin

typedef struct {
    void *f000;
} Lay0;
typedef struct {
    u32 w[8];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sSmartballTimerSpriteAlt;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_02138bf8;

Lay0 sSmartballTimerSpriteAlt = {
    &data_ov006_02138bf8,
};
Lay1 data_ov006_02138bf8 = {{
    0x81d440f8,
    0x000070cd,
    0x81f440f8,
    0x000070d1,
    0x401400f8,
    0x000070d5,
    0x002480f8,
    0xffff70d7,
}};

#pragma section sec_data_gap32 end
