#include "types.h"

#pragma define_section sec_data_gap22 ".data.gap22"                                                \
                                      ".data.gap22"                                                \
                                      ".data.gap22" far_data
#pragma section sec_data_gap22 begin

typedef struct {
    u32 w[2];
} Lay0;
typedef struct {
    u32 w[2];
} Lay1;
typedef struct {
    void *f000;
    void *f004;
} Lay2;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov006_02136e04;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 data_ov006_02136dfc;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 sPachinkoTargetSprites;

Lay0 data_ov006_02136e04 = {{
    0x81f000f0,
    0xffff1054,
}};
Lay1 data_ov006_02136dfc = {{
    0x41f04008,
    0xffff10d4,
}};
Lay2 sPachinkoTargetSprites = {
    &data_ov006_02136e04,
    &data_ov006_02136dfc,
};

#pragma section sec_data_gap22 end
