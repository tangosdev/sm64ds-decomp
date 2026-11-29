#include "types.h"

#pragma define_section sec_data_gap15b ".data.gap15b"                                              \
                                       ".data.gap15b"                                              \
                                       ".data.gap15b" far_data
#pragma section sec_data_gap15b begin

typedef struct {
    void *f000;
} Lay0;
typedef struct {
    u32 w[8];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sTrmpLifeIconSprite;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_02134ed0;

Lay0 sTrmpLifeIconSprite = {
    &data_ov006_02134ed0,
};
Lay1 data_ov006_02134ed0 = {{
    0x41f100f4,
    0x00002049,
    0x000180f4,
    0x0000204b,
    0x01f14004,
    0x00002046,
    0x00010004,
    0xffff2048,
}};

#pragma section sec_data_gap15b end
