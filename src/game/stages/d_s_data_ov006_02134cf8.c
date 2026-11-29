#include "types.h"

#pragma define_section sec_data_gap14 ".data.gap14"                                                \
                                      ".data.gap14"                                                \
                                      ".data.gap14" far_data
#pragma section sec_data_gap14 begin

typedef struct {
    void *f000;
} Lay0;
typedef struct {
    u32 w[8];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 sJumpLifeIconSprite;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_02134cfc;

Lay0 sJumpLifeIconSprite = {
    &data_ov006_02134cfc,
};
Lay1 data_ov006_02134cfc = {{
    0x41f100f4,
    0x00001015,
    0x000180f4,
    0x00001017,
    0x01f14004,
    0x00001012,
    0x00010004,
    0xffff1014,
}};

#pragma section sec_data_gap14 end
