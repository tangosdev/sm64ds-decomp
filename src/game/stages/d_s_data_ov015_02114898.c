#include "types.h"

#pragma define_section sec_data_gap6 ".data_gap6"                                                  \
                                     ".data_gap6"                                                  \
                                     ".data_gap6" far_data
#pragma section sec_data_gap6 begin

typedef struct {
    u32 w[2];
} Lay0;
typedef struct {
    u32 w[5];
} Lay1;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov015_02114898;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTS20daObjBk_Fall_Block_c;

Lay0 data_ov015_02114898 = {{
    0x6b636f6c,
    0x0000635f,
}};
Lay1 _ZTS20daObjBk_Fall_Block_c = {{
    0x61643032,
    0x426a624f,
    0x61465f6b,
    0x425f6c6c,
    0x6b636f6c,
}};

#pragma section sec_data_gap6 end
