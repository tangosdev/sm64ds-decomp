#include "types.h"

#pragma define_section sec_data_gap32 ".data.gap32"                                                \
                                      ".data.gap32"                                                \
                                      ".data.gap32" far_data
#pragma section sec_data_gap32 begin

typedef struct {
    void *f000;
    void *f004;
} Lay0;
typedef struct {
    u32 w[8];
} Lay1;
typedef struct {
    u32 w[8];
} Lay2;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sSmartballSideSpritesAlt;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_02138a90;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_ov006_02138ab0;

Lay0 sSmartballSideSpritesAlt = {
    &data_ov006_02138a90,
    &data_ov006_02138ab0,
};
Lay1 data_ov006_02138a90 = {{
    0x81e800e8,
    0x0000300c,
    0x800880e8,
    0x00003010,
    0x81e84008,
    0x0000308c,
    0x40080008,
    0xffff3090,
}};
Lay2 data_ov006_02138ab0 = {{
    0x81e800e8,
    0x00003012,
    0x800880e8,
    0x00003016,
    0x81e84008,
    0x00003092,
    0x40080008,
    0xffff3096,
}};

#pragma section sec_data_gap32 end
